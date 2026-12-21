/* gpu_glass.h - build 46g: the loader look drawn by the graphics card.
   Direct3D 11 draws the silk and the liquid glass (the approved concept's shaders, in HLSL, compiled when the launcher
   starts), Direct2D + DirectWrite draw the words and the small pictures into textures, DirectComposition shows the window
   with its own rounded corners, and a second see-through window carries the soft shadow.
   If the card can't be used (no Direct3D 11, no DirectComposition, a shader that doesn't compile) the launcher draws as 46f. */

#include "font_inter.h"
#include "gpu_icon.h"

#define GREL(p) do { if (p) { ((IUnknown *)(p))->lpVtbl->Release((IUnknown *)(p)); (p) = NULL; } } while (0)
#define GPI 3.14159265f

static const GUID GG_IID_DXGIDevice1 = { 0x77db970f, 0x6276, 0x48ba, { 0xba, 0x28, 0x07, 0x01, 0x43, 0xb4, 0x39, 0x2c } };
static const GUID GG_IID_DXGIDevice  = { 0x54ec77fa, 0x1377, 0x44e6, { 0x8c, 0x32, 0x88, 0xfd, 0x5f, 0x44, 0xc8, 0x4c } };
static const GUID GG_IID_DXGIFactory2 = { 0x50c83a1c, 0xe072, 0x4c48, { 0x87, 0xb0, 0x36, 0x30, 0xfa, 0x36, 0xa6, 0xd0 } };
static const GUID GG_IID_DXGISurface = { 0xcafcb56c, 0x6ac3, 0x4889, { 0xbf, 0x47, 0x9e, 0x23, 0xbb, 0xd2, 0x60, 0xec } };
static const GUID GG_IID_Tex2D = { 0x6f15aaf2, 0xd208, 0x4e89, { 0x9a, 0xb4, 0x48, 0x95, 0x35, 0xd3, 0x4f, 0x9c } };
static const GUID GG_IID_D2DFactory = { 0x06152247, 0x6f50, 0x465a, { 0x92, 0x45, 0x11, 0x8b, 0xfd, 0x3b, 0x60, 0x07 } };
static const GUID GG_IID_DWFactory = { 0xb859ee5a, 0xd838, 0x4b5b, { 0xa2, 0xe8, 0x1a, 0xdc, 0x7d, 0x93, 0xdb, 0x48 } };
static const GUID GG_IID_DWFactory5 = { 0x958db99a, 0xbe2a, 0x4f09, { 0xaf, 0x7d, 0x65, 0x18, 0x98, 0x03, 0xd1, 0xd3 } };
static const GUID GG_IID_DWFactory6 = { 0xf3744d80, 0x21f7, 0x42eb, { 0xb3, 0x5d, 0x99, 0x5b, 0xc7, 0x2f, 0xc2, 0x23 } };
static const GUID GG_IID_DWLayout1 = { 0x9064d822, 0x80a7, 0x465c, { 0xa9, 0x86, 0xdf, 0x65, 0xf7, 0x8b, 0x8f, 0xeb } };
static const GUID GG_IID_DCompDevice = { 0xc37ea93a, 0xe7aa, 0x450d, { 0xb1, 0x6f, 0x97, 0x46, 0xcb, 0x04, 0x07, 0xf3 } };

/* DirectComposition has only C++ headers: the few calls used here, by their place in the table */
typedef struct GgDcTgt GgDcTgt; typedef struct GgDcVis GgDcVis; typedef struct GgDcDev GgDcDev;
typedef struct { void *qi, *ar; ULONG (WINAPI *Release)(GgDcDev *); HRESULT (WINAPI *Commit)(GgDcDev *); void *wait, *stats;
                 HRESULT (WINAPI *CreateTargetForHwnd)(GgDcDev *, HWND, BOOL, GgDcTgt **); HRESULT (WINAPI *CreateVisual)(GgDcDev *, GgDcVis **); } GgDcDevVt;
typedef struct { void *qi, *ar; ULONG (WINAPI *Release)(GgDcTgt *); HRESULT (WINAPI *SetRoot)(GgDcTgt *, GgDcVis *); } GgDcTgtVt;
typedef struct { void *qi, *ar; ULONG (WINAPI *Release)(GgDcVis *); void *m3[12]; HRESULT (WINAPI *SetContent)(GgDcVis *, IUnknown *); } GgDcVisVt;
struct GgDcDev { const GgDcDevVt *v; }; struct GgDcTgt { const GgDcTgtVt *v; }; struct GgDcVis { const GgDcVisVt *v; };
#define DCREL(p) do { if (p) { (p)->v->Release(p); (p) = NULL; } } while (0)

typedef HRESULT (WINAPI *gg_cc_fn)(const void *, SIZE_T, const char *, const void *, void *, const char *, const char *, UINT, UINT, ID3DBlob **, ID3DBlob **);
typedef HRESULT (WINAPI *gg_d2_fn)(D2D1_FACTORY_TYPE, REFIID, const D2D1_FACTORY_OPTIONS *, void **);
typedef HRESULT (WINAPI *gg_dw_fn)(DWRITE_FACTORY_TYPE, REFIID, IUnknown **);
typedef HRESULT (WINAPI *gg_dc_fn)(IDXGIDevice *, REFIID, void **);

/* ---- the shaders: the concept's GLSL, the same maths in HLSL */
/*HLSL{*/
static const char GG_HLSL[] =
"cbuffer CE : register(b0) { float4 G0, G1, G2, TC, RR; float4 E[512]; };\n"
"cbuffer CS : register(b1) { float4 U0, U1, U2, U3, U4, U5, U6, U7, U8, U9, U10; };\n"
"Texture2D T0 : register(t0); Texture2D T1 : register(t1); Texture2D T2 : register(t2);\n"
"SamplerState SL : register(s0); SamplerState ST : register(s1);\n"
"struct VO { float4 p : SV_Position; float2 v : TEXCOORD0; };\n"
"VO VSF(uint id : SV_VertexID) { VO o; float2 a = float2((id << 1) & 2, id & 2); o.p = float4(a * float2(2, -2) + float2(-1, 1), 0, 1); o.v = a; return o; }\n"
"VO VSS(uint id : SV_VertexID) { VO o; float2 a = float2(id & 1, id >> 1); float2 q = U0.xy + a * U0.zw; o.p = float4(q.x / U1.x * 2 - 1, 1 - q.y / U1.y * 2, 0, 1); o.v = a; return o; }\n"
"float hs(float2 p) { float3 q = frac(float3(p.xyx) * .1031); q += dot(q, q.yzx + 33.33); return frac((q.x + q.y) * q.z); }\n"
"float3 silk(float2 q, float soft, float seed, float3 p0, float3 p1, float3 p2, float3 p3, float t, float RS) {\n"
"  float3 col = lerp(p0 * 1.25, p0 * .42, saturate(q.y));\n"
"  col += p2 * .2 * exp(-2.4 * length(q - float2(1.1, .1)));\n"
"  float aa = soft * 1.5 / (600. * RS);\n"
"  [unroll] for (int i = 0; i < 6; i++) { float fi = (float)i, k = fi / 5.;\n"
"    float c = .04 + fi * .165 + .11 * sin(q.x * (1.05 + .22 * fi) + t * (.045 + .01 * fi) + fi * 2.1 + seed) + .04 * sin(q.x * 2.6 - t * .035 + fi * 1.3 + seed * 1.7);\n"
"    float d = q.y - c; float3 sc = k < .5 ? lerp(p1, p2, k * 2.) : lerp(p2, p3, k * 2. - 1.);\n"
"    if (d < 0.) col *= 1. - .34 * exp(d / (.03 + soft * .0007));\n"
"    float3 s = sc * (.4 + .78 * exp(-max(d, 0.) / .11)) * (.88 + .12 * sin(q.x * 3. + fi * 1.9 + t * .03));\n"
"    s += .3 * exp(-max(d, 0.) / (.009 + soft * .0005));\n"
"    col = lerp(col, s, smoothstep(-aa, aa, d)); }\n"
"  return col; }\n"
"float dust(float2 L, float RS, float T, float cs, float sp, float sd, float oc) {\n"
"  float2 Q = float2(L.x, L.y + T * sp) / cs, id = floor(Q); float h1 = hs(id + sd), h2 = hs(id + sd + 19.19), h3 = hs(id + sd + 37.7);\n"
"  float o = 0.;\n"
"  [branch] if (h3 >= oc) { float2 pp = (.22 + .56 * float2(h1, h2)) * cs + 3. * sin(T * float2(.6, .45) + h3 * 40.);\n"
"    float d = length(frac(Q) * cs - pp), r = .5 + 1.1 * frac(h3 * 7.3);\n"
"    o = saturate((r - d) * RS + .5) * (.55 + .45 * sin(T * 2.2 + h1 * 6.283)); }\n"
"  return o; }\n"
"float3 lights(float2 L, float RS, float T) {\n"
"  float3 o = float3(0., 0., 0.); float I = 0.;\n"
"  [unroll] for (int i = 0; i < 5; i++) { float fi = (float)i, sx = 290. + 150. * fi, a = atan2(580. - sx, 360.) + .16 * sin(T * .33 + fi * 1.9);\n"
"    float2 v = L - float2(sx, -34.), dr = float2(sin(a), cos(a)); float al = dot(v, dr), e = abs(v.x * dr.y - v.y * dr.x) / (max(al, 1.) * .0852), u = al / 420.;\n"
"    float k = (.8 + .2 * sin(T * 1.7 + fi * 2.3)) * (1. - smoothstep(.7, 1.2, e)) * (u < .55 ? lerp(.42, .12, u / .55) : .12 * saturate((1. - u) / .45));\n"
"    o += lerp(float3(.8, .88, 1.), float3(.67, .78, 1.), saturate(u / .55)) * k;\n"
"    I = max(I, exp(-e * e) * saturate(1. - u));\n"
"    [branch] if (L.y < 62.) { float kf = .75 + .25 * sin(T * 2.1 + fi * 1.3), fr = length(L - float2(sx, -8.)) / 70.;\n"
"      o += (fr < .3 ? lerp(float3(.6, .6, .6), float3(.137, .161, .2), fr / .3) : float3(.137, .161, .2) * saturate((1. - fr) / .7)) * kf;\n"
"      o += float3(.206, .261, .35) * saturate(1. - length((L - float2(sx, -3.)) / float2(190., 11.4))) * kf; } }\n"
"  [branch] if (I > .02) o += float3(.88, .93, 1.) * I * (dust(L, RS, T, 46., 6.5, 0., .45) + dust(L, RS, T, 34., 3.8, 71., .65));\n"
"  return o; }\n"
"// Keep Prospect Park in the upper right, clear of text and lower panes.\n"
"float3 obsidian(float2 L, float RS) {\n"
"  float w, h; T0.GetDimensions(w,h);\n"
"  float2 size = max(float2(w,h), 1.);\n"
"  float fit = max(960./size.x, 600./size.y);\n"
"  float2 uv = (L - float2(480.,300.)) / (fit * size) + .5;\n"
"  float3 c = T0.SampleLevel(ST, uv, max(0., -log2(fit * RS)) + 1.65).rgb;\n"
"  float lum = dot(c, float3(.26,.62,.12));\n"
"// A grazing silver light picks out the edge of the in-game stadium.\n"
"  float mask = smoothstep(310.,800.,L.x) * (1.-smoothstep(126.,310.,L.y));\n"
"  float2 a = (L - float2(803., 2.)) / float2(268.,162.);\n"
"  float2 b = (L - float2(75., -40.)) / float2(300.,284.);\n"
"  float2 edge = (L - float2(975., 162.)) / float2(144.,155.);\n"
"  float3 base = float3(.021,.024,.031) + float3(.065,.071,.081)*exp(-dot(b,b));\n"
"  base += float3(.205,.216,.23)*exp(-dot(a,a));\n"
"  base += float3(.118,.012,.017)*exp(-dot(edge,edge));\n"
"  base += float3(.93,.96,1.) * (lum-.21) * mask * .36;\n"
"  return max(base, .012) * lerp(.72,1.08,U1.x);\n"
"}\n"
"// Liquid Glass. The palette changes independently of the movement and the scene.\n"
"float3 liquid(float2 p, float3 stone) {\n"
"  float t=U1.w, a=saturate(U8.x+U8.y+U8.z);\n"
"  float3 weights=U8.xyz/max(.001,a);\n"
"  float3 deep=weights.x*float3(.018,.066,.18)+weights.y*float3(.12,.042,.089)+weights.z*float3(.145,.013,.046);\n"
"  float3 dye=weights.x*float3(.065,.40,.94)+weights.y*float3(.99,.354,.118)+weights.z*float3(.94,.035,.143);\n"
"  float3 light=weights.x*float3(.41,.87,1.)+weights.y*float3(1.,.84,.47)+weights.z*float3(1.,.405,.5);\n"
"  float2 uv=p/float2(960.,600.);\n"
"  float2 focal=(p-float2(725.+133.*sin(.41*t),147.+80.*cos(.58*t)))/float2(270.,184.);\n"
"  float2 pool=(p-float2(135.+98.*cos(.53*t),490.+43.*sin(.7*t)))/float2(255.,190.);\n"
"  float3 c=stone*.83+deep*.34;\n"
"  c+=dye*(.39*exp(-dot(focal,focal))+.28*exp(-dot(pool,pool)));\n"
"  c+=light*.105*exp(-dot(focal,focal)*3.);\n"
"  float x=uv.x, y=uv.y, z=sin(t*.56);\n"
"  // Two broad curved glass surfaces. Concentrate the highlights near the edges.\n"
"  float d=y-.84+.61*x+.128*sin(5.13*x+.73*t)+.056*z;\n"
"  float j=y-.96+.49*x+.166*cos(4.1*x-.59*t)+.045*cos(t*.85);\n"
"  float side=.37+.63*smoothstep(.28,.67,abs(x-.34));\n"
"  float hi=exp(-abs(d)*73.)*.21 + exp(-abs(j)*42.)*.12;\n"
"  c+=side*(dye*(.25*exp(-abs(d)*9.)+.12*exp(-abs(j)*13.))+light*hi);\n"
"  c*=1.-side*.26*smoothstep(-.006,.004,d)*exp(-abs(d)*8.);\n"
"  // Ember keeps the original motion, with the brightest reflection along the glass edge.\n"
"  float3 ember=stone*.92 + float3(.020,.012,.019);\n"
"  ember+=dye*(.22*exp(-dot(focal,focal))+.12*exp(-dot(pool,pool)));\n"
"  ember+=side*(dye*(.27*exp(-abs(d)*10.)+.06*exp(-abs(j)*13.))+light*(.32*exp(-abs(d)*103.)+.06*exp(-abs(j)*50.)));\n"
"  ember*=1.-side*.28*smoothstep(-.006,.004,d)*exp(-abs(d)*8.);\n"
"  c=lerp(c,ember,weights.y);\n"
"  float2 hand=(p-U9.xy)/float2(129.,113.);\n"
"  c+=U9.z*exp(-dot(hand,hand))*(.074*light+.024);\n"
"  float2 play=(p-float2(296.,208.))/float2(116.,62.);\n"
"  c+=dye*exp(-dot(play,play))*(.076+.17*U9.w);\n"
"  if (U10.z<1.) {\n"
"    float r=length(p-U10.xy), age=U10.z, wave=r-650.*(1.-(1.-age)*(1.-age));\n"
"    c+=(light*.22+.07)*exp(-abs(wave)/22.)*(1.-age)*(1.-age);\n"
"  }\n"
"  return lerp(stone,c,a);\n"
"}\n"
"float3 wall(float2 L, float RS, float t) {\n"
"  float2 q = L / 600.; float mixRed = U1.z;\n"
"  [branch] if (mixRed >= 1.) return liquid(L, obsidian(L, RS));\n"
"  float hm = saturate(U1.y / max(1.-mixRed,.00001));\n"
"  float3 base = float3(0., 0., 0.), art = float3(0., 0., 0.);\n"
"  [branch] if (L.y > 200.) { base = silk(q, 46., 0., U2.xyz, float3(U2.w, U3.xy), float3(U3.zw, U4.x), U4.yzw, t, RS) * .3 + float3(.07, .07, .085);\n"
"    base *= lerp(.6, 1.1, U1.x); }\n"
"  [branch] if (L.y < 345.) {\n"
"  [branch] if (hm < 1.) art = silk(q * 1.25 + float2(.4, .02), 1., 3., U5.xyz, float3(U5.w, U6.xy), float3(U6.zw, U7.x), U7.yzw, t, RS);\n"
"  [branch] if (hm > 0.) { float iw, ih; T0.GetDimensions(iw, ih); float2 I = max(float2(iw, ih), 1.), hb = float2(960., 340.); float s = max(hb.x / I.x, hb.y / I.y) * 1.04;\n"
"    art = lerp(art, T0.SampleLevel(ST, (L - hb * .5) / (s * I) + .5, max(0., -log2(s * RS))).rgb * float3(.38, .43, .62), hm); }\n"
"  art *= lerp(.5, 1., smoothstep(150., 640., L.x)); }\n"
"  float3 c = lerp(base, art, 1. - smoothstep(200., 345., L.y));\n"
"  [branch] if (hm > 0. && L.y < 400.) c += hm * lights(L, RS, U1.w);\n"
"  [branch] if (mixRed > 0.) c = lerp(c, liquid(L, obsidian(L, RS)), mixRed);\n"
"  return c * (1. - .16 * smoothstep(.55, 1.25, length((L - float2(560., 240.)) / float2(720., 520.)))); }\n"
"// Private Phoenix background. Stadium and art are embedded locally.\n"
"float3 flareField(float2 p,float t) {\n"
"  float2 uv=p/float2(960.,600.);\n"
"  float w,h; T0.GetDimensions(w,h);\n"
"  float2 size=max(float2(w,h),1.);\n"
"  float fit=max(960./size.x,480./size.y);\n"
"  float2 tc=(p-float2(480.,224.))/(fit*size)+.5;\n"
"  float3 stadium=T0.SampleLevel(ST,tc,max(0.,-log2(fit*U0.z))+.8).rgb;\n"
"  float lum=dot(stadium,float3(.22,.64,.14));\n"
"  float3 bg=lerp(float3(.092,.027,.049),float3(.03,.031,.052),smoothstep(.12,.97,uv.y));\n"
"  float light=smoothstep(.28,1.,uv.x);\n"
"  bg+=lum*(.23+light*.7)*float3(.76,.45,.44)*(1.-smoothstep(.2,.77,uv.y));\n"
"  float2 origin=(p-float2(859.,134.))/float2(328.,176.);\n"
"  bg+=float3(.49,.055,.012)*exp2(-dot(origin,origin)*1.28);\n"
"  float2 foot=(p-float2(265.,485.))/float2(410.,228.);\n"
"  bg+=float3(.145,.022,.004)*exp2(-dot(foot,foot));\n"
"  // The three tapered streaks converge just behind the badge.\n"
"  float z=(p.x-548.)/402.;\n"
"  float breath=sin(t*.75+z*2.)*5.;\n"
"  float path=305.-222.*z*z+breath;\n"
"  float trail=smoothstep(.24,.83,uv.x);\n"
"  float d=abs(p.y-path);\n"
"  float side=abs(p.y-path-22.+z*42.);\n"
"  float crest=abs(p.y-path+45.-34.*z);\n"
"  bg+=trail*float3(.54,.084,.012)*(exp2(-d*.026)+.5*exp2(-crest*.072)+.32*exp2(-side*.13));\n"
"  bg+=trail*float3(.98,.53,.25)*(exp2(-d*.42)+.67*exp2(-crest*.79)+.38*exp2(-side*1.3));\n"
"  bg+=trail*float3(.57,.32,.23)*exp2(-d*.029)*exp2(-abs(frac(t*.21-z*.36)-.5)*14.);\n"
"  // A sparse drifting field of sparks, each with its own phase.\n"
"  float2 a=(p+float2(-20.,28.)*t)/float2(48.,39.);\n"
"  float2 cell=floor(a);\n"
"  float3 noise=frac(cell.xyx*float3(.1031,.1030,.0973));\n"
"  noise+=dot(noise,noise.yzx+33.33);\n"
"  float seed=frac((noise.x+noise.y)*noise.z);\n"
"  float2 f=(frac(a)-.15-.7*frac(seed*float2(19.,71.)))*float2(48.,39.);\n"
"  float2 v=float2(f.x*.6-f.y*.8,f.x*.8+f.y*.6);\n"
"  float s=abs(v.x)*(.40+.60*seed)+abs(v.y)*1.92;\n"
"  float pulse=.55+.45*sin(seed*33.+t*1.8);\n"
"  bg+=float3(1.,.51,.18)*smoothstep(.38,.86,seed)*pulse*trail*(1.-smoothstep(.41,.69,uv.y))*(exp2(-s*.26)*.36+exp2(-s*1.02)*2.8);\n"
"  float2 readable=(p-float2(841.,249.))/float2(175.,27.);\n"
"  bg*=1.-.75*exp2(-dot(readable,readable));\n"
"  bg*=1.-.28*(1.-smoothstep(270.,660.,p.x))*(1.-smoothstep(112.,235.,p.y));\n"
"  return bg;\n"
"}\n"
"float4 PBG(VO i) : SV_Target {\n"
"  float2 p=i.p.xy/U0.z;\n"
"  float pct=U8.w;\n"
"  [branch] if(pct<=0.) return float4(wall(p,U0.z,14.+U0.w),1.);\n"
"  float3 fire=flareField(p,U0.w);\n"
"  [branch] if(pct>=1.) return float4(fire,1.);\n"
"  float3 old=wall(p,U0.z,14.+U0.w);\n"
"  float r=length((p-float2(493.,208.))*float2(.98,1.12));\n"
"  float front=pct*974.-166.-r;\n"
"  float3 c=lerp(old,fire,smoothstep(-115.,115.,front));\n"
"  float glow=exp2(-abs(front)*.033)*.46+exp2(-abs(front)*.28)*.4;\n"
"  return float4(c+float3(1.,.38,.11)*glow*4.*pct*(1.-pct),1.);\n"
"}\n"
"float4 PWP(VO i) : SV_Target {\n"
"  float rad = U0.z * (960. / 176.) * 10.; float2 p = i.p.xy - U0.xy, h = float2(480., 300.) * U0.z, d = abs(p - h) - h + rad;\n"
"  float e = length(max(d, 0.)) + min(max(d.x, d.y), 0.) - rad;\n"
"  return float4(wall(p / U0.z, U0.z, 14. + U0.w), 1.) * saturate(.5 - e); }\n"
"float4 PDN(VO i) : SV_Target { float2 u = i.p.xy / U0.zw, hp = U0.xy; float4 s = T0.SampleLevel(SL, u, 0) * 4.;\n"
"  s += T0.SampleLevel(SL, u - hp, 0); s += T0.SampleLevel(SL, u + hp, 0); s += T0.SampleLevel(SL, u + float2(hp.x, -hp.y), 0); s += T0.SampleLevel(SL, u - float2(hp.x, -hp.y), 0); return s / 8.; }\n"
"float4 PUP(VO i) : SV_Target { float2 u = i.p.xy / U0.zw, hp = U0.xy; float4 s = T0.SampleLevel(SL, u + float2(-hp.x * 2., 0.), 0);\n"
"  s += T0.SampleLevel(SL, u + float2(-hp.x, hp.y), 0) * 2.; s += T0.SampleLevel(SL, u + float2(0., hp.y * 2.), 0); s += T0.SampleLevel(SL, u + float2(hp.x, hp.y), 0) * 2.;\n"
"  s += T0.SampleLevel(SL, u + float2(hp.x * 2., 0.), 0); s += T0.SampleLevel(SL, u + float2(hp.x, -hp.y), 0) * 2.; s += T0.SampleLevel(SL, u + float2(0., -hp.y * 2.), 0);\n"
"  s += T0.SampleLevel(SL, u + float2(-hp.x, -hp.y), 0) * 2.; return s / 12.; }\n"
"float4 F(int i, int f) { return E[i * 8 + f]; }\n"
"float sdRB(float2 p, float4 r, float rad) { float2 h = r.zw * .5; float2 q = abs(p - r.xy - h) - h + rad; return length(max(q, 0.)) + min(max(q.x, q.y), 0.) - rad; }\n"
"float2 gRB(float2 p, float4 r, float rad) { float2 h = r.zw * .5, c = p - r.xy - h, q = abs(c) - h + rad, sg = float2(c.x < 0. ? -1. : 1., c.y < 0. ? -1. : 1.);\n"
"  if (q.x > 0. || q.y > 0.) return sg * max(q, 0.); return q.x > q.y ? float2(sg.x, 0.) : float2(0., sg.y); }\n"
"float sdE(float2 p, int i, float4 r, float4 a) { float d = sdRB(p, r, a.x);\n"
"  if (a.w > .5) { int N = (int)RR.w; float k = 26. * RR.z;\n"
"    [loop] for (int j = 0; j < N; j++) { if (j == i) continue; float4 aj = F(j, 1); if (abs(aj.w - a.w) > .1) continue;\n"
"      float d2 = sdRB(p, F(j, 0), aj.x); float h = saturate(.5 + .5 * (d2 - d) / k); d = lerp(d2, d, h) - k * h * (1. - h); } }\n"
"  return d; }\n"
"float3 smp(float2 p, float f) { float2 u = p / RR.xy; float3 a = T0.SampleLevel(SL, u, 0).rgb; if (f < .002) return a;\n"
"  float3 b = T1.SampleLevel(SL, u, 0).rgb; if (f <= .5) return lerp(a, b, f * 2.); return lerp(b, T2.SampleLevel(SL, u, 0).rgb, f * 2. - 1.); }\n"
"float4 PLV(VO vi) : SV_Target {\n"
"  float2 p = vi.p.xy; float RS = RR.z; int N = (int)RR.w;\n"
"  float3 col = smp(p, 0.);\n"
"  [loop] for (int i = 0; i < N; i++) {\n"
"    float4 bb = F(i, 6); if (p.x < bb.x || p.y < bb.y || p.x > bb.z || p.y > bb.w) continue;\n"
"    float4 e5 = F(i, 5), a = F(i, 1); float sh = e5.y * saturate(a.z); if (sh < .003 || e5.w > .5) continue;\n"
"    float4 r = F(i, 0); float lift = e5.z; float ds = sdE(p - float2(0., (2.5 + 7. * lift) * RS), i, r, a); float bl = (9. + 16. * lift) * RS;\n"
"    col *= 1. - sh * (1. - smoothstep(-bl * .5, bl, ds)); }\n"
"  [loop] for (int m = 0; m < N; m++) {\n"
"    float4 bb = F(m, 6); if (p.x < bb.x || p.y < bb.y || p.x > bb.z || p.y > bb.w) continue;\n"
"    float4 e5 = F(m, 5); if (e5.w > .5) continue;\n"
"    float4 r = F(m, 0), a = F(m, 1); float al = saturate(a.z); if (al < .003) continue; int k = (int)(a.y + .5);\n"
"    float d = sdE(p, m, r, a); if (d > 1.) continue;\n"
"    float cov = 1. - smoothstep(-.7, .7, d);\n"
"    float4 e4 = F(m, 4);\n"
"    if (k == 3) { col = lerp(col, e4.rgb, cov * e4.a * al); continue; }\n"
"    float2 n;\n"
"    if (a.w > .5) { float2 ex = float2(.75, 0.); n = float2(sdE(p + ex.xy, m, r, a) - sdE(p - ex.xy, m, r, a), sdE(p + ex.yx, m, r, a) - sdE(p - ex.yx, m, r, a)); }\n"
"    else n = gRB(p, r, a.x);\n"
"    n /= max(length(n), 1e-4);\n"
"    float4 e2 = F(m, 2), e3 = F(m, 3);\n"
"    float hv = e2.x, pr = e2.y, lens = e2.z * G0.y * al, fr = saturate(e2.w * G0.z) * lerp(.3, 1., al);\n"
"    float w = min(18. * RS, .3 * min(r.z, r.w)); float s = saturate(-d / w); float bend = pow(1. - s, 2.4);\n"
"    float2 c = r.xy + r.zw * .5;\n"
"    float2 sp = c + (p - c) / max(e3.w, .2) + n * bend * w * .95 * lens;\n"
"    float ca = bend * lens * 1.7 * RS;\n"
"    float3 g; g.r = smp(sp + n * ca, fr).r; g.g = smp(sp, fr).g; g.b = smp(sp - n * ca, fr).b;\n"
"    float lu = dot(g, float3(.2126, .7152, .0722));\n"
"    if (k != 5) { g = lerp(float3(lu, lu, lu), g, G0.w); g = g * .9 + .035; g = lerp(g, g * .78, smoothstep(.42, .95, lu) * .8); g = lerp(g, TC.rgb * (.3 + .8 * lu), G2.z); }\n"
"    if (e4.a > 0. && k != 4) g = lerp(g, e4.rgb * (.45 + .7 * lu), e4.a);\n"
"    float yy = (p.y - r.y) / max(r.w, 1.);\n"
"    if (G2.w > .5 && k == 0) {\n"
"      float xx = (p.x-r.x)/max(r.z,1.);\n"
"      float sheen = saturate(1.-yy*1.7-xx*.55);\n"
"      g += float3(.067,.07,.076)*sheen*sheen * G0.x;\n"
"    }\n"
"    if (k == 1 && e4.a >= .99) { g = lerp(e4.rgb * (1.06 - .15*yy) + .045*hv, g + .075, .21*bend); }\n"
"    else if (k == 1) { g = lerp(g * 1.05 + .08, float3(.975, .975, .975), 1. - .24 * bend); g -= .05 * yy; if (e4.a > 0.) g = lerp(g, e4.rgb, e4.a); }\n"
"    if (k == 2) g = g * 1.03 + .055;\n"
"    if (k == 4) { float kg = F(m, 7).x; g = lerp(float3(.99, .99, .99) - .06 * yy, g * 1.03 + .05, kg); }\n"
"    float2 Ld = normalize(G1.xy); float f1 = max(dot(n, Ld), 0.), f2 = max(dot(n, -Ld), 0.);\n"
"    float ln = exp(-abs(d + .55 * RS) / (.8 * RS)), band = exp(d / (5. * RS)), wide = exp(d / (16. * RS));\n"
"    float rim = ln * (.10 + .80 * f1 * f1 + .38 * f2 * f2) + band * (.09 * f1 + .045 * f2) + wide * .018;\n"
"    if (G2.x > .5) { float2 dp = p - G1.zw; float gs = 72. * RS; float gg = exp(-dot(dp, dp) / (2. * gs * gs)); rim += ln * 1.1 * gg + band * .18 * gg; }\n"
"    float form = 4. * al * (1. - al);\n"
"    if (G2.y > .5) {\n"
"      float arc=dot(n,float2(cos(TC.w*.83+c.x*.003/RS),sin(TC.w*.83+c.x*.003/RS)));\n"
"      float flash=pow(saturate(arc),12.);\n"
"      rim+=flash*(.43*ln+.10*band);\n"
"      if (k==1) { float t=(p.x-r.x)/r.z-.22*yy; float v=t-(frac(TC.w*.20)*2.-.62); g+=.15*exp(-v*v*27.); }\n"
"    }\n"
"    rim *= G0.x * e5.x * (1. + .55 * hv + 1.3 * form);\n"
"    if (k == 1) rim *= .45;\n"
"    g += rim;\n"
"    g *= 1. - .11 * exp(d / (9. * RS)) * max(n.y, 0.);\n"
"    g += .05 * exp(d / (3.5 * RS)) * max(-n.y, 0.);\n"
"    g += .022 * hv;\n"
"    if (pr > .002) { float dd = length(p - e3.xy), R0 = max(e3.z, 1.); float3 pc = k == 1 ? float3(.6, .78, 1.) : float3(1., 1., 1.); float z = (dd - R0 * 1.35) / (10. * RS);\n"
"      g += pc * pr * (.16 * exp(-dd * dd / (2. * R0 * R0)) + .09 * exp(-z * z)); }\n"
"    col = lerp(col, g, cov * smoothstep(0., .45, al)); }\n"
"  return float4(col, 1.); }\n"
"float4 PSP(VO i) : SV_Target {\n"
"  float2 p = i.p.xy; float m = 1.;\n"
"  if (U2.z > 0.) { float e = min(min(p.x - U2.x, U2.x + U2.z - p.x), min(p.y - U2.y, U2.y + U2.w - p.y)); m = saturate(e / U3.x); m = m * m * (3. - 2. * m); }\n"
"  float4 c = T0.SampleLevel(ST, i.v, U1.w + (1. - m) * 2.5) * (U1.z * m);\n"
"  if (U3.y > 0.) { float s = T0.SampleLevel(ST, i.v, U3.z).a * U3.y * U1.z * m; c += (1. - c.a) * float4(0., 0., 0., s); }\n"
"  if (U3.w > 0.) { float rs = U1.x / 960., d = dot(p - float2(U3.w, 0.), float2(.781, .625)) / rs; float2 ed = min(i.v, 1. - i.v) * U0.zw / rs;\n"
"    c.rgb += float3(.67, .82, 1.) * ((.55 * T0.SampleLevel(ST, i.v, U3.z + .4).a + .45 * T0.SampleLevel(ST, i.v, U3.z + 1.6).a) * exp(-d * d / 1458.) * saturate(min(ed.x, ed.y) / 14.) * U1.z * m); }\n"
"  return c; }\n"
"float erfa(float x) { float x2 = x * x, t = 1. - exp(-x2 * (1.2732395 + .147 * x2) / (1. + .147 * x2)); float r = sqrt(max(t, 0.)); return x < 0. ? -r : r; }\n"
"float4 PRG(VO i) : SV_Target {\n"
"  float SZ = U2.x, Rr = U2.y, sw = U2.z; float2 lp = i.v * U2.w; float px1 = U2.w / max(U0.z, 1.);\n"
"  float2 c = float2(SZ, SZ) * .5, d = lp - c; float rr = length(d), band = abs(rr - Rr); float3 col = U4.rgb;\n"
"  float ct = saturate((sw * .5 - band) / px1 + .5); float4 o = float4(col, 1.) * (.2 * ct);\n"
"  float a0 = U3.x, sweep = U3.y;\n"
"  if (sweep > .02) { float t = frac((atan2(d.y, d.x) - a0) / 6.2831853); float dist = band;\n"
"    if (t * 6.2831853 > sweep) { float2 P0 = c + Rr * float2(cos(a0), sin(a0)), P1 = c + Rr * float2(cos(a0 + sweep), sin(a0 + sweep)); dist = min(length(lp - P0), length(lp - P1)); }\n"
"    float f = min(.995, sweep / 6.2831853); float3 c0 = col * .68, c1 = lerp(col, float3(1., 1., 1.), .12);\n"
"    float3 ac = t <= f ? lerp(c0, c1, t / f) : col;\n"
"    float sg = .45 * sw * 1.41421356; float G = .5 * (erfa((sw * .5 - dist) / sg) + erfa((sw * .5 + dist) / sg)); float ga = lerp(.55,.24,U4.w) * saturate(G);\n"
"    o = float4(col * ga, ga) + (1. - ga) * o;\n"
"    float ca = saturate((sw * .5 - dist) / px1 + .5); o = float4(ac * ca, ca) + (1. - ca) * o; }\n"
"  float da = U3.w;\n"
"  if (da > 0.) { float2 P = c + Rr * float2(cos(U3.z), sin(U3.z));\n"
"    float ks = saturate((sw * .5 + 1. - length(lp - P - float2(0., 1.))) / px1 + .5) * .35 * da; o = float4(0., 0., 0., ks) + (1. - ks) * o;\n"
"    float kw = saturate((sw * .5 - lerp(2.5, 1., U4.w) - length(lp - P)) / px1 + .5) * da; o = float4(kw, kw, kw, kw) + (1. - kw) * o; }\n"
"  return o * U1.z; }\n"
"float4 PFN(VO i) : SV_Target {\n"
"  float2 R = U0.xy, p = i.p.xy, O = R * float2(.5, .55); float s = max(U0.w, .05);\n"
"  float2 c = O + (p - O - float2(0., U1.x)) / s;\n"
"  float3 col = T0.SampleLevel(SL, c / R, 0).rgb;\n"
"  float rad = 24. * U0.z; float2 h = R * .5; float2 q = abs(c - h) - h + rad; float d = (length(max(q, 0.)) + min(max(q.x, q.y), 0.) - rad) * s;\n"
"  float cov = saturate(.5 - d); float lw = .5 * U0.z * s; float hl = saturate(lw + .5 + d) * cov;\n"
"  col = lerp(col, float3(1., 1., 1.), .16 * hl);\n"
"  col += (hs(p) - .5) / 255.;\n"
"  float a = cov * U1.y; return float4(col * a, a); }\n";
/*}HLSL*/

/* ---- the card, the window's own picture and the drawing kit */
typedef struct { float G0[4], G1[4], G2[4], TC[4], RR[4]; float E[512][4]; } GgCE;
typedef struct { ID3D11Texture2D *t; ID3D11RenderTargetView *r; ID3D11ShaderResourceView *v; int w, h; } GgT;
static HMODULE gd_m3d, gd_mcc, gd_m2d, gd_mdw, gd_mdc;
static gg_cc_fn gd_compile; static PFN_D3D11_CREATE_DEVICE gd_create; static gg_dc_fn gd_dcc;
static ID3D11Device *gd_dev; static ID3D11DeviceContext *gd_ctx; static IDXGIDevice1 *gd_dxd; static IDXGISwapChain1 *gd_sc; static ID3D11RenderTargetView *gd_bb;
static GgDcDev *gd_dc; static GgDcTgt *gd_tg; static GgDcVis *gd_vs;
static ID3D11VertexShader *gd_vsf, *gd_vss; static ID3D11PixelShader *gd_pbg, *gd_pdn, *gd_pup, *gd_plv, *gd_psp, *gd_prg, *gd_pfn, *gd_pwp;
static ID3D11Buffer *gd_cbe, *gd_cbs; static ID3D11SamplerState *gd_sl, *gd_st; static ID3D11BlendState *gd_bpm; static ID3D11RasterizerState *gd_ras, *gd_rss;
static ID2D1Factory *gd_d2f; static ID2D1StrokeStyle *gd_round;
static IDWriteFactory *gd_dwf; static IDWriteFactory6 *gd_dwf6; static IDWriteFontCollection *gd_fc; static const wchar_t *gd_fam = L"Segoe UI"; static int gd_typo;
static IDWriteTypography *gd_tnum; static IDWriteRenderingParams *gd_trp;
static ID3D11Texture2D *gd_scr; static ID2D1RenderTarget *gd_rt; static ID2D1SolidColorBrush *gd_sb; static int gd_scw, gd_sch;
static int gd_W, gd_H, gd_warp; static float gd_RS = 1;
static GgT gt_A, gt_B, gt_BG, gt_P1, gt_D[6], gt_L2, gt_LI, gt_H4, gt_H3, gt_H2, gt_HE; static int gt_on, gt_new;   /* BG: the silk, kept; P1: the first glass, kept */
static void *gg_icon;                                                   /* the PSO UE4 logo (icon.png of the concept) */

static HMODULE gd_lib(const wchar_t *n) { return LoadLibraryExW(n, NULL, 0x00000800 /* LOAD_LIBRARY_SEARCH_SYSTEM32 */); }
static ID3DBlob *gd_cc(const char *entry, const char *target) {
    ID3DBlob *code = NULL, *err = NULL;
    HRESULT hr = gd_compile(GG_HLSL, sizeof GG_HLSL - 1, "gpu_glass", NULL, NULL, entry, target, 0, 0, &code, &err);
    if (FAILED(hr) || !code) { llog("gpu: shader %s did not compile: %s", entry, err ? (const char *)ID3D10Blob_GetBufferPointer(err) : "?"); GREL(err); GREL(code); return NULL; }
    GREL(err); return code;
}
static int gd_shaders(void) {
    ID3DBlob *b; struct { const char *e; ID3D11PixelShader **p; } ps[8] = { { "PBG", &gd_pbg }, { "PDN", &gd_pdn }, { "PUP", &gd_pup }, { "PLV", &gd_plv }, { "PSP", &gd_psp }, { "PRG", &gd_prg }, { "PFN", &gd_pfn }, { "PWP", &gd_pwp } };
    if (!(b = gd_cc("VSF", "vs_4_0"))) return 0;
    ID3D11Device_CreateVertexShader(gd_dev, ID3D10Blob_GetBufferPointer(b), ID3D10Blob_GetBufferSize(b), NULL, &gd_vsf); GREL(b);
    if (!(b = gd_cc("VSS", "vs_4_0"))) return 0;
    ID3D11Device_CreateVertexShader(gd_dev, ID3D10Blob_GetBufferPointer(b), ID3D10Blob_GetBufferSize(b), NULL, &gd_vss); GREL(b);
    for (int i = 0; i < 8; i++) { if (!(b = gd_cc(ps[i].e, "ps_4_0"))) return 0;
        ID3D11Device_CreatePixelShader(gd_dev, ID3D10Blob_GetBufferPointer(b), ID3D10Blob_GetBufferSize(b), NULL, ps[i].p); GREL(b); if (!*ps[i].p) return 0; }
    return gd_vsf && gd_vss;
}
static int gd_states(void) {
    D3D11_BUFFER_DESC bd; memset(&bd, 0, sizeof bd); bd.ByteWidth = sizeof(GgCE); bd.Usage = D3D11_USAGE_DEFAULT; bd.BindFlags = D3D11_BIND_CONSTANT_BUFFER;
    if (FAILED(ID3D11Device_CreateBuffer(gd_dev, &bd, NULL, &gd_cbe))) return 0;
    bd.ByteWidth = 44*sizeof(float); if (FAILED(ID3D11Device_CreateBuffer(gd_dev, &bd, NULL, &gd_cbs))) return 0;
    D3D11_SAMPLER_DESC sm; memset(&sm, 0, sizeof sm); sm.Filter = D3D11_FILTER_MIN_MAG_LINEAR_MIP_POINT; sm.AddressU = sm.AddressV = sm.AddressW = D3D11_TEXTURE_ADDRESS_CLAMP;
    sm.ComparisonFunc = D3D11_COMPARISON_NEVER; sm.MaxLOD = D3D11_FLOAT32_MAX;
    if (FAILED(ID3D11Device_CreateSamplerState(gd_dev, &sm, &gd_sl))) return 0;
    sm.Filter = D3D11_FILTER_MIN_MAG_MIP_LINEAR; if (FAILED(ID3D11Device_CreateSamplerState(gd_dev, &sm, &gd_st))) return 0;
    D3D11_BLEND_DESC bl; memset(&bl, 0, sizeof bl); bl.RenderTarget[0].BlendEnable = TRUE; bl.RenderTarget[0].SrcBlend = D3D11_BLEND_ONE; bl.RenderTarget[0].DestBlend = D3D11_BLEND_INV_SRC_ALPHA;
    bl.RenderTarget[0].BlendOp = D3D11_BLEND_OP_ADD; bl.RenderTarget[0].SrcBlendAlpha = D3D11_BLEND_ONE; bl.RenderTarget[0].DestBlendAlpha = D3D11_BLEND_INV_SRC_ALPHA;
    bl.RenderTarget[0].BlendOpAlpha = D3D11_BLEND_OP_ADD; bl.RenderTarget[0].RenderTargetWriteMask = D3D11_COLOR_WRITE_ENABLE_ALL;
    if (FAILED(ID3D11Device_CreateBlendState(gd_dev, &bl, &gd_bpm))) return 0;
    D3D11_RASTERIZER_DESC rd; memset(&rd, 0, sizeof rd); rd.FillMode = D3D11_FILL_SOLID; rd.CullMode = D3D11_CULL_NONE; rd.DepthClipEnable = TRUE;
    if (FAILED(ID3D11Device_CreateRasterizerState(gd_dev, &rd, &gd_ras))) return 0;
    rd.ScissorEnable = TRUE; return SUCCEEDED(ID3D11Device_CreateRasterizerState(gd_dev, &rd, &gd_rss));     /* the same, kept inside boxes */
}

/* the words: Inter from inside the exe (the concept's font), its weights and optical sizes as the concept sets them */
static void gw_fonts(void) {
    IDWriteFactory5 *f5 = NULL; UINT32 ix = 0; BOOL ex = FALSE;
    IDWriteFactory_QueryInterface(gd_dwf, &GG_IID_DWFactory5, (void **)&f5);
    IDWriteFactory_QueryInterface(gd_dwf, &GG_IID_DWFactory6, (void **)&gd_dwf6);
    if (f5) {
        IDWriteInMemoryFontFileLoader *ld = NULL; IDWriteFontFile *ff = NULL; IDWriteFontSetBuilder1 *sb = NULL; IDWriteFontSet *fs = NULL;
        if (SUCCEEDED(IDWriteFactory5_CreateInMemoryFontFileLoader(f5, &ld)) && SUCCEEDED(IDWriteFactory5_RegisterFontFileLoader(f5, (IDWriteFontFileLoader *)ld))
            && SUCCEEDED(IDWriteInMemoryFontFileLoader_CreateInMemoryFontFileReference(ld, (IDWriteFactory *)f5, FONT_INTER_VAR, (UINT32)sizeof FONT_INTER_VAR, NULL, &ff))
            && SUCCEEDED(IDWriteFactory5_CreateFontSetBuilder(f5, &sb)) && SUCCEEDED(IDWriteFontSetBuilder1_AddFontFile(sb, ff)) && SUCCEEDED(IDWriteFontSetBuilder1_CreateFontSet(sb, &fs))) {
            if (gd_dwf6) { IDWriteFontCollection2 *c2 = NULL; if (SUCCEEDED(IDWriteFactory6_CreateFontCollectionFromFontSet(gd_dwf6, fs, DWRITE_FONT_FAMILY_MODEL_TYPOGRAPHIC, &c2)) && c2) { gd_fc = (IDWriteFontCollection *)c2; gd_typo = 1; } }
            if (!gd_fc) { IDWriteFontCollection1 *c1 = NULL; if (SUCCEEDED(IDWriteFactory5_CreateFontCollectionFromFontSet(f5, fs, &c1)) && c1) gd_fc = (IDWriteFontCollection *)c1; }
        }
        GREL(fs); GREL(sb); GREL(ff); GREL(ld); GREL(f5);
    }
    if (gd_fc) { static const wchar_t *nm[2] = { L"Inter Variable", L"Inter" };
        for (int i = 0; i < 2 && !ex; i++) if (SUCCEEDED(IDWriteFontCollection_FindFamilyName(gd_fc, nm[i], &ix, &ex)) && ex) gd_fam = nm[i];
        if (!ex) { GREL(gd_fc); gd_typo = 0; } }
    if (!gd_fc) { IDWriteFontCollection *sys = NULL; ex = FALSE; IDWriteFactory_GetSystemFontCollection(gd_dwf, &sys, FALSE);
        if (sys) IDWriteFontCollection_FindFamilyName(sys, L"Segoe UI Variable Display", &ix, &ex); gd_fam = ex ? L"Segoe UI Variable Display" : L"Segoe UI"; GREL(sys); }
    if (SUCCEEDED(IDWriteFactory_CreateTypography(gd_dwf, &gd_tnum))) { DWRITE_FONT_FEATURE ft = { DWRITE_FONT_FEATURE_TAG_TABULAR_FIGURES, 1 }; IDWriteTypography_AddFontFeature(gd_tnum, ft); }
    {   IDWriteRenderingParams *dp = NULL; float gm = 1.8f, ec = 0.5f;
        if (SUCCEEDED(IDWriteFactory_CreateRenderingParams(gd_dwf, &dp)) && dp) { gm = IDWriteRenderingParams_GetGamma(dp); ec = IDWriteRenderingParams_GetEnhancedContrast(dp); GREL(dp); }
        IDWriteFactory_CreateCustomRenderingParams(gd_dwf, gm, ec, 0, DWRITE_PIXEL_GEOMETRY_FLAT, DWRITE_RENDERING_MODE_NATURAL_SYMMETRIC, &gd_trp); }
    llog("gpu: font %ls (%ls)", gd_fam, gd_typo ? L"variable" : L"fixed weights");
}
typedef struct { int key; IDWriteTextFormat *f; IDWriteInlineObject *dots; } GgFmt;
static GgFmt gw_fc[64]; static int gw_nf;
#define GG_TAG(a, b, c, d) ((UINT32)(a) | ((UINT32)(b) << 8) | ((UINT32)(c) << 16) | ((UINT32)(d) << 24))
static GgFmt *gw_fmt(float wgt, float sz) {
    int key = (int)(wgt + 0.5f) * 10000 + (int)(sz * 10 + 0.5f); IDWriteTextFormat *f = NULL;
    for (int i = 0; i < gw_nf; i++) if (gw_fc[i].key == key) return &gw_fc[i];
    if (gw_nf >= 64) return gw_nf ? &gw_fc[0] : NULL;
    if (gd_dwf6 && gd_fc && gd_typo) {
        DWRITE_FONT_AXIS_VALUE ax[2]; ax[0].axisTag = (DWRITE_FONT_AXIS_TAG)GG_TAG('w', 'g', 'h', 't'); ax[0].value = wgt;
        ax[1].axisTag = (DWRITE_FONT_AXIS_TAG)GG_TAG('o', 'p', 's', 'z'); ax[1].value = sz < 14 ? 14 : sz > 32 ? 32 : sz;
        IDWriteTextFormat3 *f3 = NULL; if (SUCCEEDED(IDWriteFactory6_CreateTextFormat(gd_dwf6, gd_fam, gd_fc, ax, 2, sz, L"en-us", &f3)) && f3) f = (IDWriteTextFormat *)f3; }
    if (!f) IDWriteFactory_CreateTextFormat(gd_dwf, gd_fam, gd_fc, (DWRITE_FONT_WEIGHT)(int)(wgt + 0.5f), DWRITE_FONT_STYLE_NORMAL, DWRITE_FONT_STRETCH_NORMAL, sz, L"en-us", &f);
    if (!f) return NULL;
    IDWriteTextFormat_SetWordWrapping(f, DWRITE_WORD_WRAPPING_NO_WRAP);
    gw_fc[gw_nf].key = key; gw_fc[gw_nf].f = f; gw_fc[gw_nf].dots = NULL; IDWriteFactory_CreateEllipsisTrimmingSign(gd_dwf, f, &gw_fc[gw_nf].dots);
    return &gw_fc[gw_nf++];
}
/* a laid-out line (or lines): letter spacing as the concept's canvas does it (after every letter), tabular digits */
static IDWriteTextLayout *gw_lay(const wchar_t *s, float wgt, float sz, float ls, float boxw, int wrap, int al) {
    GgFmt *fm = gw_fmt(wgt, sz); IDWriteTextLayout *l = NULL; UINT32 n = s ? (UINT32)wcslen(s) : 0;
    if (!fm || !n || FAILED(IDWriteFactory_CreateTextLayout(gd_dwf, s, n, fm->f, boxw > 0 ? boxw : 100000.f, 100000.f, &l)) || !l) return NULL;
    DWRITE_TEXT_RANGE r; r.startPosition = 0; r.length = n;
    if (wrap) IDWriteTextLayout_SetWordWrapping(l, DWRITE_WORD_WRAPPING_EMERGENCY_BREAK);
    else if (boxw > 0 && fm->dots) { DWRITE_TRIMMING tr; memset(&tr, 0, sizeof tr); tr.granularity = DWRITE_TRIMMING_GRANULARITY_CHARACTER; IDWriteTextLayout_SetTrimming(l, &tr, fm->dots); }
    if (boxw > 0) IDWriteTextLayout_SetTextAlignment(l, al == 1 ? DWRITE_TEXT_ALIGNMENT_CENTER : al == 2 ? DWRITE_TEXT_ALIGNMENT_TRAILING : DWRITE_TEXT_ALIGNMENT_LEADING);
    if (gd_tnum) IDWriteTextLayout_SetTypography(l, gd_tnum, r);
    if (ls != 0) { IDWriteTextLayout1 *l1 = NULL; if (SUCCEEDED(IDWriteTextLayout_QueryInterface(l, &GG_IID_DWLayout1, (void **)&l1)) && l1) { IDWriteTextLayout1_SetCharacterSpacing(l1, 0, ls, 0, r); GREL(l1); } }
    return l;
}
static float gw_w(const wchar_t *s, float wgt, float sz, float ls) {     /* how wide (the concept's measureText) */
    IDWriteTextLayout *l = gw_lay(s, wgt, sz, ls, 0, 0, 0); DWRITE_TEXT_METRICS tm; float w = 0;
    if (l) { if (SUCCEEDED(IDWriteTextLayout_GetMetrics(l, &tm))) w = tm.widthIncludingTrailingWhitespace; GREL(l); }
    return w;
}
static int gw_lines(const wchar_t *s, float wgt, float sz, float mw) {   /* how many lines it takes at this width */
    IDWriteTextLayout *l = gw_lay(s, wgt, sz, 0, mw, 1, 0); DWRITE_TEXT_METRICS tm; int n = 0;
    if (l) { if (SUCCEEDED(IDWriteTextLayout_GetMetrics(l, &tm))) n = (int)tm.lineCount; GREL(l); }
    return n;
}

/* ---- the drawing kit, used two ways: drawing (Direct2D) or only noting what would be drawn (a hash: a picture is
   drawn again only when what it shows has changed) */
typedef struct { float r, g, b, a; } GgC;
typedef struct { int k; GgC c[3]; float s1, x0, y0, x1, y1, r; } GgB;     /* 0 one colour, 1 straight gradient, 2 round gradient */
static int dg_sig; static unsigned dg_h; static float dg_bx, dg_by;
static void dg_hash(const void *p, size_t n) { const unsigned char *b = (const unsigned char *)p; while (n--) { dg_h ^= *b++; dg_h *= 16777619u; } }
static void dg_hi(int i) { dg_hash(&i, sizeof i); }
static void dg_hf(float f) { int q = (int)lrintf(f * 256.f); dg_hash(&q, sizeof q); }
static void dg_hs(const wchar_t *s) { if (s) dg_hash(s, wcslen(s) * sizeof *s); dg_hi(-7); }
static void dg_hc(GgC c) { dg_hf(c.r); dg_hf(c.g); dg_hf(c.b); dg_hf(c.a); }
static void dg_hb(const GgB *b) { dg_hi(b->k); for (int i = 0; i < 3; i++) dg_hc(b->c[i]); dg_hf(b->s1); dg_hf(b->x0); dg_hf(b->y0); dg_hf(b->x1); dg_hf(b->y1); dg_hf(b->r); }
static GgC gc(uint32_t h, float a) { GgC c; c.r = ((h >> 16) & 255) / 255.f; c.g = ((h >> 8) & 255) / 255.f; c.b = (h & 255) / 255.f; c.a = a; return c; }
static GgC gc_mix(uint32_t a, uint32_t b, float t, float al) { GgC x = gc(a, al), y = gc(b, al); x.r += (y.r - x.r) * t; x.g += (y.g - x.g) * t; x.b += (y.b - x.b) * t; return x; }
static GgB gb_s(GgC c) { GgB b; memset(&b, 0, sizeof b); b.c[0] = c; return b; }
static GgB gb_v(float y0, float y1, GgC a, GgC c) { GgB b; memset(&b, 0, sizeof b); b.k = 1; b.c[0] = a; b.c[1] = c; b.y0 = y0; b.y1 = y1; b.s1 = -1; return b; }
static GgB gb_v3(float y0, float y1, GgC a, float m, GgC c, GgC e) { GgB b = gb_v(y0, y1, a, c); b.s1 = m; b.c[2] = e; return b; }
static GgB gb_r(float cx, float cy, float r, float ox, float oy, GgC a, float m, GgC c, GgC e) { GgB b; memset(&b, 0, sizeof b); b.k = 2; b.x0 = cx; b.y0 = cy; b.r = r; b.x1 = ox; b.y1 = oy; b.c[0] = a; b.s1 = m; b.c[1] = c; b.c[2] = e; return b; }
static D2D1_COLOR_F dg_col(GgC c) { D2D1_COLOR_F d; d.r = c.r; d.g = c.g; d.b = c.b; d.a = c.a; return d; }
static ID2D1Brush *dg_br(const GgB *b) {
    if (b->k == 0) { D2D1_COLOR_F c = dg_col(b->c[0]); ID2D1SolidColorBrush_SetColor(gd_sb, &c); return (ID2D1Brush *)gd_sb; }
    D2D1_GRADIENT_STOP st[3]; int n = 2; ID2D1GradientStopCollection *sc = NULL; ID2D1Brush *br = NULL;
    st[0].position = 0; st[0].color = dg_col(b->c[0]);
    if (b->s1 >= 0) { st[1].position = b->s1; st[1].color = dg_col(b->c[1]); st[2].position = 1; st[2].color = dg_col(b->c[2]); n = 3; }
    else { st[1].position = 1; st[1].color = dg_col(b->c[1]); }
    if (FAILED(gd_rt->lpVtbl->CreateGradientStopCollection(gd_rt, st, (UINT32)n, D2D1_GAMMA_2_2, D2D1_EXTEND_MODE_CLAMP, &sc))) return (ID2D1Brush *)gd_sb;
    if (b->k == 1) { D2D1_LINEAR_GRADIENT_BRUSH_PROPERTIES lp; lp.startPoint.x = b->x0; lp.startPoint.y = b->y0; lp.endPoint.x = b->x1; lp.endPoint.y = b->y1;
        ID2D1LinearGradientBrush *lb = NULL; ID2D1RenderTarget_CreateLinearGradientBrush(gd_rt, &lp, NULL, sc, &lb); br = (ID2D1Brush *)lb; }
    else { D2D1_RADIAL_GRADIENT_BRUSH_PROPERTIES rp; rp.center.x = b->x0; rp.center.y = b->y0; rp.gradientOriginOffset.x = b->x1; rp.gradientOriginOffset.y = b->y1; rp.radiusX = rp.radiusY = b->r;
        ID2D1RadialGradientBrush *rb = NULL; ID2D1RenderTarget_CreateRadialGradientBrush(gd_rt, &rp, NULL, sc, &rb); br = (ID2D1Brush *)rb; }
    GREL(sc); return br ? br : (ID2D1Brush *)gd_sb;
}
static void dg_brd(ID2D1Brush *b) { if (b && b != (ID2D1Brush *)gd_sb) ID2D1Brush_Release(b); }
static void dg_mx(float tx, float ty, float sc, float rot) {             /* world transform: (p rotated, * sc, + t) * RS */
    D2D1_MATRIX_3X2_F m; float c = cosf(rot) * sc * gd_RS, s = sinf(rot) * sc * gd_RS;
    m._11 = c; m._12 = s; m._21 = -s; m._22 = c; m._31 = (tx + dg_bx) * gd_RS; m._32 = (ty + dg_by) * gd_RS; ID2D1RenderTarget_SetTransform(gd_rt, &m);
}
static void dg_tf(float tx, float ty, float sc) { if (dg_sig) { dg_hi(11); dg_hf(tx); dg_hf(ty); dg_hf(sc); return; } dg_mx(tx, ty, sc, 0); }
static void dg_tf0(void) { if (dg_sig) { dg_hi(12); return; } dg_mx(0, 0, 1, 0); }
static D2D1_ROUNDED_RECT dg_rrect(float x, float y, float w, float h, float r) { D2D1_ROUNDED_RECT q; q.rect.left = x; q.rect.top = y; q.rect.right = x + w; q.rect.bottom = y + h; q.radiusX = q.radiusY = r; return q; }
static void dg_rr(float x, float y, float w, float h, float r, const GgB *b) {
    if (dg_sig) { dg_hi(1); dg_hf(x); dg_hf(y); dg_hf(w); dg_hf(h); dg_hf(r); dg_hb(b); return; }
    D2D1_ROUNDED_RECT q = dg_rrect(x, y, w, h, r); ID2D1Brush *br = dg_br(b); ID2D1RenderTarget_FillRoundedRectangle(gd_rt, &q, br); dg_brd(br);
}
static void dg_rrs(float x, float y, float w, float h, float r, float lw, const GgB *b) {
    if (dg_sig) { dg_hi(2); dg_hf(x); dg_hf(y); dg_hf(w); dg_hf(h); dg_hf(r); dg_hf(lw); dg_hb(b); return; }
    D2D1_ROUNDED_RECT q = dg_rrect(x, y, w, h, r); ID2D1Brush *br = dg_br(b); ID2D1RenderTarget_DrawRoundedRectangle(gd_rt, &q, br, lw, gd_round); dg_brd(br);
}
static void dg_re(float x, float y, float w, float h, const GgB *b) {
    if (dg_sig) { dg_hi(3); dg_hf(x); dg_hf(y); dg_hf(w); dg_hf(h); dg_hb(b); return; }
    D2D1_RECT_F q; q.left = x; q.top = y; q.right = x + w; q.bottom = y + h; ID2D1Brush *br = dg_br(b); ID2D1RenderTarget_FillRectangle(gd_rt, &q, br); dg_brd(br);
}
static void dg_ci(float cx, float cy, float r, const GgB *b) {
    if (dg_sig) { dg_hi(4); dg_hf(cx); dg_hf(cy); dg_hf(r); dg_hb(b); return; }
    D2D1_ELLIPSE e; e.point.x = cx; e.point.y = cy; e.radiusX = e.radiusY = r; ID2D1Brush *br = dg_br(b); ID2D1RenderTarget_FillEllipse(gd_rt, &e, br); dg_brd(br);
}
static void dg_cis(float cx, float cy, float r, float lw, const GgB *b) {
    if (dg_sig) { dg_hi(5); dg_hf(cx); dg_hf(cy); dg_hf(r); dg_hf(lw); dg_hb(b); return; }
    D2D1_ELLIPSE e; e.point.x = cx; e.point.y = cy; e.radiusX = e.radiusY = r; ID2D1Brush *br = dg_br(b); ID2D1RenderTarget_DrawEllipse(gd_rt, &e, br, lw, gd_round); dg_brd(br);
}
static void dg_ln(float x0, float y0, float x1, float y1, float lw, const GgB *b) {
    if (dg_sig) { dg_hi(6); dg_hf(x0); dg_hf(y0); dg_hf(x1); dg_hf(y1); dg_hf(lw); dg_hb(b); return; }
    D2D1_POINT_2F p0, p1; p0.x = x0; p0.y = y0; p1.x = x1; p1.y = y1; ID2D1Brush *br = dg_br(b); ID2D1RenderTarget_DrawLine(gd_rt, p0, p1, br, lw, gd_round); dg_brd(br);
}
static void dg_el(float cx, float cy, float rx, float ry, float rot, const GgB *b) {     /* a turned ellipse (the orbs' shine) */
    if (dg_sig) { dg_hi(7); dg_hf(cx); dg_hf(cy); dg_hf(rx); dg_hf(ry); dg_hf(rot); dg_hb(b); return; }
    D2D1_ELLIPSE e; e.point.x = 0; e.point.y = 0; e.radiusX = rx; e.radiusY = ry; dg_mx(cx, cy, 1, rot);
    ID2D1Brush *br = dg_br(b); ID2D1RenderTarget_FillEllipse(gd_rt, &e, br); dg_brd(br); dg_mx(0, 0, 1, 0);
}
static void dg_geo(int key, ID2D1Geometry *g, float tx, float ty, float sc, float lw, const GgB *b) {     /* a shape in its own grid: lw 0 fills */
    if (dg_sig) { dg_hi(8); dg_hi(key); dg_hf(tx); dg_hf(ty); dg_hf(sc); dg_hf(lw); dg_hb(b); return; }
    if (!g) return; dg_mx(tx, ty, sc, 0); ID2D1Brush *br = dg_br(b);
    if (lw > 0) ID2D1RenderTarget_DrawGeometry(gd_rt, g, br, lw, gd_round); else ID2D1RenderTarget_FillGeometry(gd_rt, g, br, NULL);
    dg_brd(br); dg_mx(0, 0, 1, 0);
}
static void dg_arc(float cx, float cy, float r, float a0, float a1, float lw, const GgB *b) {      /* the canvas arc, stroked (clockwise) */
    if (dg_sig) { dg_hi(9); dg_hf(cx); dg_hf(cy); dg_hf(r); dg_hf(a0); dg_hf(a1); dg_hf(lw); dg_hb(b); return; }
    ID2D1PathGeometry *pg = NULL; ID2D1GeometrySink *sk = NULL; D2D1_POINT_2F p; D2D1_ARC_SEGMENT as;
    if (FAILED(ID2D1Factory_CreatePathGeometry(gd_d2f, &pg)) || FAILED(ID2D1PathGeometry_Open(pg, &sk))) { GREL(pg); return; }
    p.x = cx + cosf(a0) * r; p.y = cy + sinf(a0) * r; ID2D1GeometrySink_BeginFigure(sk, p, D2D1_FIGURE_BEGIN_HOLLOW);
    as.point.x = cx + cosf(a1) * r; as.point.y = cy + sinf(a1) * r; as.size.width = as.size.height = r; as.rotationAngle = 0;
    as.sweepDirection = D2D1_SWEEP_DIRECTION_CLOCKWISE; as.arcSize = a1 - a0 > GPI ? D2D1_ARC_SIZE_LARGE : D2D1_ARC_SIZE_SMALL;
    ID2D1GeometrySink_AddArc(sk, &as); ID2D1GeometrySink_EndFigure(sk, D2D1_FIGURE_END_OPEN); ID2D1GeometrySink_Close(sk); GREL(sk);
    ID2D1Brush *br = dg_br(b); ID2D1RenderTarget_DrawGeometry(gd_rt, (ID2D1Geometry *)pg, br, lw, gd_round); dg_brd(br); GREL(pg);
}
static void dg_clip(float x, float y, float w, float h) {
    if (dg_sig) { dg_hi(10); dg_hf(x); dg_hf(y); dg_hf(w); dg_hf(h); return; }
    D2D1_RECT_F q; q.left = x; q.top = y; q.right = x + w; q.bottom = y + h; ID2D1RenderTarget_PushAxisAlignedClip(gd_rt, &q, D2D1_ANTIALIAS_MODE_ALIASED);
}
static void dg_unclip(void) { if (!dg_sig) ID2D1RenderTarget_PopAxisAlignedClip(gd_rt); }
/* one line of words with its baseline at y: al 0 left, 1 centre, 2 right of x; mw > 0 = at most that wide, with "..." */
static float dg_tx(const wchar_t *s, float x, float y, float wgt, float sz, GgC c, int al, float ls, float mw) {
    if (!s || !*s) return 0;
    if (dg_sig) { dg_hi(20); dg_hs(s); dg_hf(x); dg_hf(y); dg_hf(wgt); dg_hf(sz); dg_hc(c); dg_hi(al); dg_hf(ls); dg_hf(mw); return 0; }
    IDWriteTextLayout *l = gw_lay(s, wgt, sz, ls, mw, 0, al); DWRITE_TEXT_METRICS tm; DWRITE_LINE_METRICS lm[4]; UINT32 nl = 0; float w = 0, x0 = x;
    if (!l) return 0;
    if (SUCCEEDED(IDWriteTextLayout_GetMetrics(l, &tm))) w = tm.widthIncludingTrailingWhitespace;
    IDWriteTextLayout_GetLineMetrics(l, lm, 4, &nl);
    if (mw > 0) x0 = al == 1 ? x - mw * 0.5f : al == 2 ? x - mw : x; else x0 = al == 1 ? x - w * 0.5f : al == 2 ? x - w : x;
    {   D2D1_POINT_2F o; o.x = x0; o.y = y - (nl ? lm[0].baseline : sz * 0.8f); GgB b = gb_s(c); ID2D1Brush *br = dg_br(&b);
        ID2D1RenderTarget_DrawTextLayout(gd_rt, o, l, br, D2D1_DRAW_TEXT_OPTIONS_NONE); dg_brd(br); }
    GREL(l); return mw > 0 && w > mw ? mw : w;
}
/* words that wrap at mw, line after line lh apart, the first baseline at yb (at most maxl lines) */
static int dg_txw(const wchar_t *s, float x, float yb, float wgt, float sz, GgC c, float mw, float lh, int maxl, int al) {
    if (!s || !*s) return 0;
    if (dg_sig) { dg_hi(21); dg_hs(s); dg_hf(x); dg_hf(yb); dg_hf(wgt); dg_hf(sz); dg_hc(c); dg_hf(mw); dg_hf(lh); dg_hi(maxl); dg_hi(al); return 1; }
    IDWriteTextLayout *l = gw_lay(s, wgt, sz, 0, mw, 1, al); DWRITE_TEXT_METRICS tm; int n = 1; float base = lh * 0.75f;
    if (!l) return 0;
    IDWriteTextLayout_SetLineSpacing(l, DWRITE_LINE_SPACING_METHOD_UNIFORM, lh, base);
    if (SUCCEEDED(IDWriteTextLayout_GetMetrics(l, &tm))) n = (int)tm.lineCount;
    if (maxl > 0 && n > maxl) { IDWriteTextLayout_SetMaxHeight(l, lh * maxl); n = maxl; }
    {   D2D1_POINT_2F o; o.x = x; o.y = yb - base; GgB b = gb_s(c); ID2D1Brush *br = dg_br(&b);
        ID2D1RenderTarget_DrawTextLayout(gd_rt, o, l, br, maxl > 0 ? D2D1_DRAW_TEXT_OPTIONS_CLIP : D2D1_DRAW_TEXT_OPTIONS_NONE); dg_brd(br); }
    GREL(l); return n;
}
/* pictures (the logo, Ballers League's badge, the Steam picture): scaled once by GDI+ to the exact size, then filled into a
   rounded shape. slot is the launcher's own image pointer, read under its lock (the other threads may swap it) */
typedef struct { void *img; int pw, ph; ID2D1Bitmap *bm; } GgImg;
static GgImg gi_c[12]; static int gi_n, gi_next;
static void gi_free(void) { for (int i = 0; i < gi_n; i++) GREL(gi_c[i].bm); gi_n = 0; gi_next = 0; }
static ID2D1Bitmap *gi_get(void **slot, int pw, int ph) {
    void *img; ID2D1Bitmap *bm = NULL; BYTE *px; void *gb = NULL, *g2 = NULL;
    EnterCriticalSection(&g_imgcs); img = *slot;
    for (int i = 0; i < gi_n; i++) if (gi_c[i].img == img && gi_c[i].pw == pw && gi_c[i].ph == ph) { LeaveCriticalSection(&g_imgcs); return gi_c[i].bm; }
    if (!img || pw <= 0 || ph <= 0 || pw > 4096 || ph > 4096 || !(px = (BYTE *)calloc((size_t)pw * ph, 4))) { LeaveCriticalSection(&g_imgcs); return NULL; }
    if (GdipCreateBitmapFromScan0(pw, ph, pw * 4, 0x000E200B /* 32bpp premultiplied */, px, &gb) == 0 && gb) {
        if (GdipGetImageGraphicsContext(gb, &g2) == 0 && g2) { GdipSetInterpolationMode(g2, 7); GdipSetPixelOffsetMode(g2, 4); draw_img(g2, img, 0, 0, pw, ph); GdipFlush(g2, 1); GdipDeleteGraphics(g2); }
        GdipDisposeImage(gb); }
    LeaveCriticalSection(&g_imgcs);
    {   D2D1_BITMAP_PROPERTIES bp; D2D1_SIZE_U sz; bp.pixelFormat.format = DXGI_FORMAT_B8G8R8A8_UNORM; bp.pixelFormat.alphaMode = D2D1_ALPHA_MODE_PREMULTIPLIED; bp.dpiX = bp.dpiY = 96;
        sz.width = (UINT32)pw; sz.height = (UINT32)ph; ID2D1RenderTarget_CreateBitmap(gd_rt, sz, px, (UINT32)pw * 4, &bp, &bm); }
    free(px); if (!bm) return NULL;
    {   int k = gi_n < 12 ? gi_n++ : gi_next; if (k == gi_next && gi_n >= 12) { GREL(gi_c[k].bm); gi_next = (gi_next + 1) % 12; }
        gi_c[k].img = img; gi_c[k].pw = pw; gi_c[k].ph = ph; gi_c[k].bm = bm; }
    return bm;
}
/* build 46g: the game's stadium picture (the Stadium wallpaper), put on the card once, with its mips */
static ID3D11Texture2D *gd_stt; static ID3D11ShaderResourceView *gd_stv; static int gd_sttry;
static ID3D11ShaderResourceView *gd_stad(void) {
    void *img, *gb = NULL, *g2 = NULL; UINT w = 0, h = 0; BYTE *px = NULL; D3D11_TEXTURE2D_DESC d;
    if (gd_stv || gd_sttry || !gd_dev) return gd_stv;
    gd_sttry = 1;
    EnterCriticalSection(&g_imgcs); img = g_pso_bg;
    if (img) { GdipGetImageWidth(img, &w); GdipGetImageHeight(img, &h); }
    if (w >= 16 && h >= 16 && w <= 4096 && h <= 4096 && (px = (BYTE *)calloc((size_t)w * h, 4))) {
        if (GdipCreateBitmapFromScan0((INT)w, (INT)h, (INT)w * 4, 0x000E200B /* 32bpp premultiplied */, px, &gb) == 0 && gb) {
            if (GdipGetImageGraphicsContext(gb, &g2) == 0 && g2) { GdipSetInterpolationMode(g2, 7); GdipSetPixelOffsetMode(g2, 4); draw_img(g2, img, 0, 0, (int)w, (int)h); GdipFlush(g2, 1); GdipDeleteGraphics(g2); }
            GdipDisposeImage(gb); } }
    LeaveCriticalSection(&g_imgcs);
    if (!px) return NULL;
    memset(&d, 0, sizeof d); d.Width = w; d.Height = h; d.MipLevels = 0; d.ArraySize = 1; d.Format = DXGI_FORMAT_B8G8R8A8_UNORM; d.SampleDesc.Count = 1; d.Usage = D3D11_USAGE_DEFAULT;
    d.BindFlags = D3D11_BIND_SHADER_RESOURCE | D3D11_BIND_RENDER_TARGET; d.MiscFlags = D3D11_RESOURCE_MISC_GENERATE_MIPS;
    if (SUCCEEDED(ID3D11Device_CreateTexture2D(gd_dev, &d, NULL, &gd_stt)) && gd_stt) {
        ID3D11DeviceContext_UpdateSubresource(gd_ctx, (ID3D11Resource *)gd_stt, 0, NULL, px, w * 4, 0);
        ID3D11Device_CreateShaderResourceView(gd_dev, (ID3D11Resource *)gd_stt, NULL, &gd_stv);
        if (gd_stv) ID3D11DeviceContext_GenerateMips(gd_ctx, gd_stv); }
    free(px); if (!gd_stv) GREL(gd_stt);
    return gd_stv;
}
static void dg_img(void **slot, float x, float y, float w, float h, float rad) {
    if (dg_sig) { dg_hi(30); { void *p_ = *slot; dg_hash(&p_, sizeof p_); } dg_hf(x); dg_hf(y); dg_hf(w); dg_hf(h); dg_hf(rad); return; }
    int pw = (int)ceilf(w * gd_RS - 0.01f), ph = (int)ceilf(h * gd_RS - 0.01f); ID2D1Bitmap *bm = gi_get(slot, pw, ph); ID2D1BitmapBrush *bb = NULL;
    if (!bm) return;
    {   D2D1_BITMAP_BRUSH_PROPERTIES bp; D2D1_BRUSH_PROPERTIES pp; bp.extendModeX = bp.extendModeY = D2D1_EXTEND_MODE_CLAMP; bp.interpolationMode = D2D1_BITMAP_INTERPOLATION_MODE_LINEAR;
        pp.opacity = 1; pp.transform._11 = w / pw; pp.transform._12 = 0; pp.transform._21 = 0; pp.transform._22 = h / ph; pp.transform._31 = x; pp.transform._32 = y;
        if (FAILED(gd_rt->lpVtbl->CreateBitmapBrush(gd_rt, bm, &bp, &pp, &bb)) || !bb) return; }
    if (rad > 0) { D2D1_ROUNDED_RECT q = dg_rrect(x, y, w, h, rad); ID2D1RenderTarget_FillRoundedRectangle(gd_rt, &q, (ID2D1Brush *)bb); }
    else { D2D1_RECT_F q; q.left = x; q.top = y; q.right = x + w; q.bottom = y + h; ID2D1RenderTarget_FillRectangle(gd_rt, &q, (ID2D1Brush *)bb); }
    GREL(bb);
}

/* ---- shapes: the concept's icons (SVG paths on a 24 grid) and its filled glyphs */
typedef struct { ID2D1PathGeometry *g; ID2D1GeometrySink *s; float x, y, sx, sy; int open; } GgPB;
static int pb_begin(GgPB *p, int evenodd) { memset(p, 0, sizeof *p);
    if (FAILED(ID2D1Factory_CreatePathGeometry(gd_d2f, &p->g)) || FAILED(ID2D1PathGeometry_Open(p->g, &p->s))) { GREL(p->g); return 0; }
    ID2D1GeometrySink_SetFillMode(p->s, evenodd ? D2D1_FILL_MODE_ALTERNATE : D2D1_FILL_MODE_WINDING); return 1; }
static D2D1_POINT_2F pb_pt(float x, float y) { D2D1_POINT_2F q; q.x = x; q.y = y; return q; }
static void pb_move(GgPB *p, float x, float y) { if (p->open) ID2D1GeometrySink_EndFigure(p->s, D2D1_FIGURE_END_OPEN); ID2D1GeometrySink_BeginFigure(p->s, pb_pt(x, y), D2D1_FIGURE_BEGIN_FILLED); p->open = 1; p->x = p->sx = x; p->y = p->sy = y; }
static void pb_line(GgPB *p, float x, float y) { if (!p->open) pb_move(p, p->x, p->y); ID2D1GeometrySink_AddLine(p->s, pb_pt(x, y)); p->x = x; p->y = y; }
static void pb_close(GgPB *p) { if (p->open) ID2D1GeometrySink_EndFigure(p->s, D2D1_FIGURE_END_CLOSED); p->open = 0; p->x = p->sx; p->y = p->sy; }
static void pb_arcto(GgPB *p, float x1, float y1, float x2, float y2, float r) {      /* the canvas arcTo */
    float ux = p->x - x1, uy = p->y - y1, vx = x2 - x1, vy = y2 - y1, lu = sqrtf(ux * ux + uy * uy), lv = sqrtf(vx * vx + vy * vy);
    if (lu < 1e-6f || lv < 1e-6f) { pb_line(p, x1, y1); return; }
    ux /= lu; uy /= lu; vx /= lv; vy /= lv;
    {   float cs = ux * vx + uy * vy, th = acosf(cs < -1 ? -1 : cs > 1 ? 1 : cs), t = r / tanf(th * 0.5f), cr = (-ux) * vy - (-uy) * vx; D2D1_ARC_SEGMENT as;
        if (th < 1e-4f || th > GPI - 1e-4f) { pb_line(p, x1, y1); return; }
        pb_line(p, x1 + ux * t, y1 + uy * t);
        as.point = pb_pt(x1 + vx * t, y1 + vy * t); as.size.width = as.size.height = r; as.rotationAngle = 0;
        as.sweepDirection = cr > 0 ? D2D1_SWEEP_DIRECTION_CLOCKWISE : D2D1_SWEEP_DIRECTION_COUNTER_CLOCKWISE; as.arcSize = D2D1_ARC_SIZE_SMALL;
        ID2D1GeometrySink_AddArc(p->s, &as); p->x = as.point.x; p->y = as.point.y; }
}
static ID2D1Geometry *pb_end(GgPB *p) { if (p->open) ID2D1GeometrySink_EndFigure(p->s, D2D1_FIGURE_END_OPEN); ID2D1GeometrySink_Close(p->s); GREL(p->s); return (ID2D1Geometry *)p->g; }
static const char *sv_ws(const char *s) { while (*s == ' ' || *s == ',') s++; return s; }
static int sv_num(const char **ps, float *v) {
    const char *s = sv_ws(*ps), *b = s; int dot = 0;
    if (*s == '-' || *s == '+') s++;
    while ((*s >= '0' && *s <= '9') || (*s == '.' && !dot)) { if (*s == '.') dot = 1; s++; }
    if (s == b || (s == b + 1 && (*b == '-' || *b == '+' || *b == '.'))) return 0;
    *v = (float)strtod(b, NULL); *ps = s; return 1;
}
static int sv_flag(const char **ps, float *v) { const char *s = sv_ws(*ps); if (*s != '0' && *s != '1') return 0; *v = (float)(*s - '0'); *ps = s + 1; return 1; }
static ID2D1Geometry *sv_path(const char *d) {                          /* an SVG path (M L H V C S Q A Z, either case) */
    GgPB p; char cmd = 0; float lcx = 0, lcy = 0; int lc = 0;
    if (!pb_begin(&p, 0)) return NULL;
    for (;;) {
        const char *s = sv_ws(d); float a[7];
        if (!*s) break;
        if ((*s >= 'A' && *s <= 'Z') || (*s >= 'a' && *s <= 'z')) { cmd = *s++; d = s; if (cmd == 'z' || cmd == 'Z') { pb_close(&p); lc = 0; continue; } }
        else if (!cmd) break;
        {   int rel = cmd >= 'a', k = 0, ok = 1; char c = (char)(rel ? cmd - 32 : cmd); float ox = rel ? p.x : 0, oy = rel ? p.y : 0;
            int need = c == 'M' || c == 'L' || c == 'T' ? 2 : c == 'H' || c == 'V' ? 1 : c == 'C' ? 6 : c == 'S' || c == 'Q' ? 4 : c == 'A' ? 7 : 0;
            if (!need) break;
            for (k = 0; k < need && ok; k++) ok = (c == 'A' && (k == 3 || k == 4)) ? sv_flag(&d, &a[k]) : sv_num(&d, &a[k]);
            if (!ok) break;
            switch (c) {
            case 'M': pb_move(&p, a[0] + ox, a[1] + oy); cmd = rel ? 'l' : 'L'; lc = 0; break;
            case 'L': pb_line(&p, a[0] + ox, a[1] + oy); lc = 0; break;
            case 'H': pb_line(&p, a[0] + ox, p.y); lc = 0; break;
            case 'V': pb_line(&p, p.x, a[0] + oy); lc = 0; break;
            case 'C': case 'S': {
                D2D1_BEZIER_SEGMENT bz; float c1x, c1y;
                if (c == 'C') { c1x = a[0] + ox; c1y = a[1] + oy; bz.point2 = pb_pt(a[2] + ox, a[3] + oy); bz.point3 = pb_pt(a[4] + ox, a[5] + oy); }
                else { c1x = lc ? 2 * p.x - lcx : p.x; c1y = lc ? 2 * p.y - lcy : p.y; bz.point2 = pb_pt(a[0] + ox, a[1] + oy); bz.point3 = pb_pt(a[2] + ox, a[3] + oy); }
                bz.point1 = pb_pt(c1x, c1y); if (!p.open) pb_move(&p, p.x, p.y);
                ID2D1GeometrySink_AddBezier(p.s, &bz); lcx = bz.point2.x; lcy = bz.point2.y; lc = 1; p.x = bz.point3.x; p.y = bz.point3.y; break; }
            case 'Q': { D2D1_QUADRATIC_BEZIER_SEGMENT q; q.point1 = pb_pt(a[0] + ox, a[1] + oy); q.point2 = pb_pt(a[2] + ox, a[3] + oy); if (!p.open) pb_move(&p, p.x, p.y);
                ID2D1GeometrySink_AddQuadraticBezier(p.s, &q); p.x = q.point2.x; p.y = q.point2.y; lc = 0; break; }
            case 'A': { D2D1_ARC_SEGMENT as; as.point = pb_pt(a[5] + ox, a[6] + oy); as.size.width = a[0]; as.size.height = a[1]; as.rotationAngle = a[2];
                as.arcSize = a[3] > 0.5f ? D2D1_ARC_SIZE_LARGE : D2D1_ARC_SIZE_SMALL; as.sweepDirection = a[4] > 0.5f ? D2D1_SWEEP_DIRECTION_CLOCKWISE : D2D1_SWEEP_DIRECTION_COUNTER_CLOCKWISE;
                if (!p.open) pb_move(&p, p.x, p.y); ID2D1GeometrySink_AddArc(p.s, &as); p.x = as.point.x; p.y = as.point.y; lc = 0; break; }
            default: break; }
        }
    }
    return pb_end(&p);
}
enum { GI_GLOBE, GI_WINDOW, GI_BOLT, GI_FOLDER, GI_WRENCH, GI_TRASH, GI_ARROW, GI_CHEV, GI_CLOCK, GI_CHECK, GI_DROP, GI_LENS, GI_SUN, GI_EYE, GI_PALETTE, GI_SLIDERS, GI_CURSOR, GI_DOWN, GI_N,
       GL_PLAY = 100, GL_DOC, GL_SERVERS, GL_GEAR };
static const char *const GI_SVG[GI_N] = {
    "M12 3.5a8.5 8.5 0 100 17 8.5 8.5 0 000-17z M3.5 12h17 M12 3.5c2.4 2.4 3.6 5.2 3.6 8.5s-1.2 6.1-3.6 8.5c-2.4-2.4-3.6-5.2-3.6-8.5s1.2-6.1 3.6-8.5z",
    "M5.5 4.5h13a2 2 0 012 2v11a2 2 0 01-2 2h-13a2 2 0 01-2-2v-11a2 2 0 012-2z M3.5 9h17",
    "M13.5 3L5.5 13.6h6.2L10.5 21l8-10.6h-6.2z",
    "M3.5 7.2a2 2 0 012-2h4.1l2 2.1h6.9a2 2 0 012 2v8.4a2 2 0 01-2 2h-13a2 2 0 01-2-2z",
    "M15.2 4.2a4.6 4.6 0 00-5.6 6l-5.3 5.3a1.8 1.8 0 002.5 2.5l5.3-5.3a4.6 4.6 0 006-5.6l-2.8 2.8-2.4-.6-.6-2.4z",
    "M4.5 6.8h15 M9.3 6.8V4.6h5.4v2.2 M6.6 6.8l.9 12.6a1.4 1.4 0 001.4 1.3h6.2a1.4 1.4 0 001.4-1.3l.9-12.6 M10.3 10.6v6.2 M13.7 10.6v6.2",
    "M8 16L16 8 M9.6 8H16v6.4",
    "M9.5 6l6 6-6 6",
    "M12 3.8a8.2 8.2 0 100 16.4 8.2 8.2 0 000-16.4z M12 7.6V12l2.9 1.8",
    "M6.5 12.6l3.6 3.6 7.4-8.2",
    "M12 3.6c3.6 4.3 5.6 7.4 5.6 10.1a5.6 5.6 0 01-11.2 0c0-2.7 2-5.8 5.6-10.1z",
    "M12 4a8 8 0 100 16 8 8 0 000-16z M7 10c.9-1.9 2.6-3 5-3",
    "M12 8.2a3.8 3.8 0 100 7.6 3.8 3.8 0 000-7.6z M12 3v1.8 M12 19.2V21 M3 12h1.8 M19.2 12H21 M5.6 5.6l1.3 1.3 M17.1 17.1l1.3 1.3 M5.6 18.4l1.3-1.3 M17.1 6.9l1.3-1.3",
    "M2.8 12s3.4-6.2 9.2-6.2 9.2 6.2 9.2 6.2-3.4 6.2-9.2 6.2S2.8 12 2.8 12z M12 9.2a2.8 2.8 0 100 5.6 2.8 2.8 0 000-5.6z",
    "M12 3.6a8.4 8.4 0 000 16.8c1.1 0 1.7-.8 1.7-1.6 0-1.1-.9-1.5-.9-2.5 0-.9.8-1.6 1.7-1.6h2.1a3.9 3.9 0 003.9-3.9c0-4-3.8-7.2-8.5-7.2z M8 10.6h.01 M11 7.6h.01 M15 8.6h.01",
    "M4 8h9 M17 8h3 M15 6v4 M4 16h3 M11 16h9 M9 14v4",
    "M6.3 3.8l11.4 6.6-5 1.4-2.3 4.8z",
    "M12 4.5v10 M7.8 10.6L12 14.8l4.2-4.2 M6 19.5h12" };
static ID2D1Geometry *gi_geo[GI_N], *gl_play, *gl_doc, *gl_doc1, *gl_doc2, *gl_gear, *gl_dc;
static void gg_shapes(void) {
    GgPB p;
    for (int i = 0; i < GI_N; i++) gi_geo[i] = sv_path(GI_SVG[i]);
    if (pb_begin(&p, 0)) { pb_move(&p, 8.2f, 12); pb_arcto(&p, 8.2f, 19.4f, 19.6f, 12, 2.7f); pb_arcto(&p, 19.6f, 12, 8.2f, 4.6f, 2.7f); pb_arcto(&p, 8.2f, 4.6f, 8.2f, 19.4f, 2.7f); pb_close(&p); gl_play = pb_end(&p); }
    if (pb_begin(&p, 0)) { pb_move(&p, 8, 3); pb_line(&p, 13.7f, 3); pb_line(&p, 19.2f, 8.5f); pb_line(&p, 19.2f, 18.6f); pb_arcto(&p, 19.2f, 21, 16.8f, 21, 2.4f); pb_line(&p, 7.2f, 21);
        pb_arcto(&p, 4.8f, 21, 4.8f, 18.6f, 2.4f); pb_line(&p, 4.8f, 5.4f); pb_arcto(&p, 4.8f, 3, 7.2f, 3, 2.4f); pb_close(&p); gl_doc = pb_end(&p); }
    gl_doc1 = sv_path("M13.7 1.8L13.7 7.1Q13.7 8.5 15.1 8.5L20.4 8.5");
    gl_doc2 = sv_path("M8.3 12L15.7 12M8.3 15L15.7 15M8.3 18L12.4 18");
    if (pb_begin(&p, 0)) { const float N = 8, R0 = 7.5f, R1 = 10.1f, k = 2.6f, b = .18f, lo = tanhf(k * (-1 - b)), hi = tanhf(k * (1 - b));
        for (int i = 0; i <= 320; i++) { float a = i / 320.f * 2 * GPI - GPI / 2, t = (tanhf(k * (cosf(N * a) - b)) - lo) / (hi - lo), r = R0 + (R1 - R0) * t;
            if (i) pb_line(&p, 12 + r * cosf(a), 12 + r * sinf(a)); else pb_move(&p, 12 + r * cosf(a), 12 + r * sinf(a)); }
        pb_close(&p); gl_gear = pb_end(&p); }
    if (pb_begin(&p, 1)) { const float *q = DC_PTS; for (int f = 0; f < 3; f++) { for (int i = 0; i < DC_N[f]; i++, q += 2) { if (i) pb_line(&p, q[0], q[1]); else pb_move(&p, q[0], q[1]); } pb_close(&p); } gl_dc = pb_end(&p); }
}
static void gg_shapes_free(void) { for (int i = 0; i < GI_N; i++) GREL(gi_geo[i]); GREL(gl_play); GREL(gl_doc); GREL(gl_doc1); GREL(gl_doc2); GREL(gl_gear); GREL(gl_dc); }

/* ---- the targets the picture is made in (16-bit float colour, like the concept), and the scratch page for words */
static int gt_mk(GgT *t, int w, int h) {
    D3D11_TEXTURE2D_DESC d; memset(&d, 0, sizeof d); d.Width = (UINT)w; d.Height = (UINT)h; d.MipLevels = 1; d.ArraySize = 1; d.Format = DXGI_FORMAT_R16G16B16A16_FLOAT;
    d.SampleDesc.Count = 1; d.Usage = D3D11_USAGE_DEFAULT; d.BindFlags = D3D11_BIND_RENDER_TARGET | D3D11_BIND_SHADER_RESOURCE;
    if (FAILED(ID3D11Device_CreateTexture2D(gd_dev, &d, NULL, &t->t))) return 0;
    ID3D11Device_CreateRenderTargetView(gd_dev, (ID3D11Resource *)t->t, NULL, &t->r); ID3D11Device_CreateShaderResourceView(gd_dev, (ID3D11Resource *)t->t, NULL, &t->v);
    t->w = w; t->h = h; return t->r && t->v;
}
static void gt_rel(GgT *t) { GREL(t->v); GREL(t->r); GREL(t->t); }
static void gt_free(void) { gt_rel(&gt_A); gt_rel(&gt_B); gt_rel(&gt_BG); gt_rel(&gt_P1); for (int k = 0; k < 6; k++) gt_rel(&gt_D[k]); gt_rel(&gt_L2); gt_rel(&gt_LI); gt_rel(&gt_H4); gt_rel(&gt_H3); gt_rel(&gt_H2); gt_rel(&gt_HE); gt_on = 0; }
static int gt_dim(int v, int k) { int r = (int)((float)v / (float)(1 << k) + 0.5f); return r < 1 ? 1 : r; }
static int gt_alloc(void) {
    int W = gd_W, H = gd_H, ok = 1;
    if (W < 8 || H < 8) return 0;
    ok &= gt_mk(&gt_A, W, H); ok &= gt_mk(&gt_B, W, H); ok &= gt_mk(&gt_BG, W, H); ok &= gt_mk(&gt_P1, W, H);
    for (int k = 1; k <= 5; k++) ok &= gt_mk(&gt_D[k], gt_dim(W, k), gt_dim(H, k));
    ok &= gt_mk(&gt_L2, gt_dim(W, 2), gt_dim(H, 2)); ok &= gt_mk(&gt_LI, gt_dim(W, 1), gt_dim(H, 1)); ok &= gt_mk(&gt_H4, gt_dim(W, 4), gt_dim(H, 4));
    ok &= gt_mk(&gt_H3, gt_dim(W, 3), gt_dim(H, 3)); ok &= gt_mk(&gt_H2, gt_dim(W, 2), gt_dim(H, 2)); ok &= gt_mk(&gt_HE, gt_dim(W, 1), gt_dim(H, 1));
    if (!ok) { gt_free(); return 0; }
    gt_on = 1; gt_new = 1; return 1;
}
static void gd_scratch_free(void) { gi_free(); GREL(gd_sb); GREL(gd_rt); GREL(gd_scr); gd_scw = gd_sch = 0; }
static int gd_scratch(void) {
    int w = (int)ceilf(720 * gd_RS) + 4, h = (int)ceilf(512 * gd_RS) + 4; IDXGISurface *sf = NULL; D2D1_RENDER_TARGET_PROPERTIES rp; D2D1_COLOR_F c = { 1, 1, 1, 1 };
    if (gd_rt && gd_scw >= w && gd_sch >= h) return 1;
    gd_scratch_free();
    {   D3D11_TEXTURE2D_DESC d; memset(&d, 0, sizeof d); d.Width = (UINT)w; d.Height = (UINT)h; d.MipLevels = 1; d.ArraySize = 1; d.Format = DXGI_FORMAT_B8G8R8A8_UNORM;
        d.SampleDesc.Count = 1; d.Usage = D3D11_USAGE_DEFAULT; d.BindFlags = D3D11_BIND_RENDER_TARGET | D3D11_BIND_SHADER_RESOURCE;
        if (FAILED(ID3D11Device_CreateTexture2D(gd_dev, &d, NULL, &gd_scr))) return 0; }
    if (FAILED(ID3D11Texture2D_QueryInterface(gd_scr, &GG_IID_DXGISurface, (void **)&sf)) || !sf) { gd_scratch_free(); return 0; }
    memset(&rp, 0, sizeof rp); rp.type = D2D1_RENDER_TARGET_TYPE_DEFAULT; rp.pixelFormat.format = DXGI_FORMAT_B8G8R8A8_UNORM; rp.pixelFormat.alphaMode = D2D1_ALPHA_MODE_PREMULTIPLIED;
    rp.dpiX = rp.dpiY = 96; rp.usage = D2D1_RENDER_TARGET_USAGE_NONE; rp.minLevel = D2D1_FEATURE_LEVEL_DEFAULT;
    ID2D1Factory_CreateDxgiSurfaceRenderTarget(gd_d2f, sf, &rp, &gd_rt); GREL(sf);
    if (!gd_rt) { llog("gpu: no Direct2D on the card's surface"); gd_scratch_free(); return 0; }
    ID2D1RenderTarget_SetAntialiasMode(gd_rt, D2D1_ANTIALIAS_MODE_PER_PRIMITIVE);
    ID2D1RenderTarget_SetTextAntialiasMode(gd_rt, D2D1_TEXT_ANTIALIAS_MODE_GRAYSCALE); if (gd_trp) ID2D1RenderTarget_SetTextRenderingParams(gd_rt, gd_trp);
    ID2D1RenderTarget_CreateSolidColorBrush(gd_rt, &c, NULL, &gd_sb);
    if (!gd_sb) { gd_scratch_free(); return 0; }
    gd_scw = w; gd_sch = h; return 1;
}

/* ---- passes */
static ID3D11ShaderResourceView *gd_nul[4];
static void gd_cbs_set(const float *u, int n4) { float b[44]; memset(b, 0, sizeof b); memcpy(b, u, (size_t)n4 * 16); ID3D11DeviceContext_UpdateSubresource(gd_ctx, (ID3D11Resource *)gd_cbs, 0, NULL, b, 0, 0); }
static void gd_target(ID3D11RenderTargetView *rtv, int w, int h) {
    D3D11_VIEWPORT vp; vp.TopLeftX = 0; vp.TopLeftY = 0; vp.Width = (float)w; vp.Height = (float)h; vp.MinDepth = 0; vp.MaxDepth = 1;
    ID3D11DeviceContext_PSSetShaderResources(gd_ctx, 0, 4, gd_nul); ID3D11DeviceContext_OMSetRenderTargets(gd_ctx, 1, &rtv, NULL); ID3D11DeviceContext_RSSetViewports(gd_ctx, 1, &vp);
}
static void gd_full(ID3D11PixelShader *ps, ID3D11ShaderResourceView *a, ID3D11ShaderResourceView *b, ID3D11ShaderResourceView *c) {
    ID3D11ShaderResourceView *v[3]; v[0] = a; v[1] = b; v[2] = c;
    ID3D11DeviceContext_VSSetShader(gd_ctx, gd_vsf, NULL, 0); ID3D11DeviceContext_PSSetShader(gd_ctx, ps, NULL, 0);
    ID3D11DeviceContext_PSSetShaderResources(gd_ctx, 0, 3, v); ID3D11DeviceContext_IASetPrimitiveTopology(gd_ctx, D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST); ID3D11DeviceContext_Draw(gd_ctx, 3, 0);
}
static void gd_quad(ID3D11PixelShader *ps, ID3D11ShaderResourceView *tex, const float *u, int n4) {
    gd_cbs_set(u, n4); ID3D11DeviceContext_VSSetShader(gd_ctx, gd_vss, NULL, 0); ID3D11DeviceContext_PSSetShader(gd_ctx, ps, NULL, 0);
    ID3D11DeviceContext_PSSetShaderResources(gd_ctx, 0, 1, &tex); ID3D11DeviceContext_IASetPrimitiveTopology(gd_ctx, D3D11_PRIMITIVE_TOPOLOGY_TRIANGLESTRIP); ID3D11DeviceContext_Draw(gd_ctx, 4, 0);
}
/* boxes (device pixels: x0 y0 x1 y1) a pass is drawn in: the glass only looks at the picture near its panes */
typedef struct { int n; float r[8][4]; } GgRL;
static void rl_add(GgRL *l, float x0, float y0, float x1, float y1) {   /* boxes that touch become one */
    if (x1 <= x0 || y1 <= y0) return;
    for (int i = 0; i < l->n; ) { const float *q = l->r[i];
        if (x0 <= q[2] && x1 >= q[0] && y0 <= q[3] && y1 >= q[1]) { x0 = fminf(x0, q[0]); y0 = fminf(y0, q[1]); x1 = fmaxf(x1, q[2]); y1 = fmaxf(y1, q[3]);
            memmove(l->r[i], l->r[l->n - 1], sizeof l->r[0]); l->n--; i = 0; continue; }
        i++; }
    if (l->n == 8) { for (int i = 0; i < 8; i++) { x0 = fminf(x0, l->r[i][0]); y0 = fminf(y0, l->r[i][1]); x1 = fmaxf(x1, l->r[i][2]); y1 = fmaxf(y1, l->r[i][3]); } l->n = 0; }
    l->r[l->n][0] = x0; l->r[l->n][1] = y0; l->r[l->n][2] = x1; l->r[l->n][3] = y1; l->n++;
}
static void rl_grow(const GgRL *a, float m, GgRL *o) { o->n = 0; for (int i = 0; i < a->n; i++) rl_add(o, a->r[i][0] - m, a->r[i][1] - m, a->r[i][2] + m, a->r[i][3] + m); }
static void rl_grow2(const GgRL *a, float ma, const GgRL *b, float mb, GgRL *o) { rl_grow(a, ma, o); for (int i = 0; i < b->n; i++) rl_add(o, b->r[i][0] - mb, b->r[i][1] - mb, b->r[i][2] + mb, b->r[i][3] + mb); }
static void gd_boxes(GgT *d, const GgRL *rl, ID3D11PixelShader *ps, ID3D11ShaderResourceView *a, ID3D11ShaderResourceView *b, ID3D11ShaderResourceView *c) {
    float sx = (float)d->w / (float)gd_W, sy = (float)d->h / (float)gd_H;   /* each box on d's own grid, a texel more round it */
    ID3D11DeviceContext_RSSetState(gd_ctx, gd_rss);
    for (int i = 0; i < rl->n; i++) { const float *r = rl->r[i]; D3D11_RECT q;
        q.left = (LONG)floorf(r[0] * sx) - 1; q.top = (LONG)floorf(r[1] * sy) - 1; q.right = (LONG)ceilf(r[2] * sx) + 1; q.bottom = (LONG)ceilf(r[3] * sy) + 1;
        if (q.left < 0) q.left = 0; if (q.top < 0) q.top = 0; if (q.right > d->w) q.right = d->w; if (q.bottom > d->h) q.bottom = d->h;
        if (q.right <= q.left || q.bottom <= q.top) continue;
        ID3D11DeviceContext_RSSetScissorRects(gd_ctx, 1, &q); gd_full(ps, a, b, c); }
    ID3D11DeviceContext_RSSetState(gd_ctx, gd_ras);
}
static void gd_pp(ID3D11PixelShader *ps, GgT *s, GgT *d, const GgRL *rl) {
    float u[4]; if (!rl->n) return;
    u[0] = 0.5f / s->w; u[1] = 0.5f / s->h; u[2] = (float)d->w; u[3] = (float)d->h; gd_cbs_set(u, 1); gd_target(d->r, d->w, d->h); gd_boxes(d, rl, ps, s->v, NULL, NULL);
}
/* the light blur (LI) where qL's panes read it, the heavy one (HE) where qH's do (qH's panes are in qL too); every step is
   drawn where the next step reads it (a step up reads 2 of its texels round a point, a step down its 2x2) */
static void gd_pyr(GgT *s, const GgRL *qL, const GgRL *qH) {
    GgRL a;
    if (!qL->n) return;
    rl_grow2(qL, 52, qH, 231, &a); gd_pp(gd_pdn, s, &gt_D[1], &a);
    rl_grow2(qL, 47, qH, 226, &a); gd_pp(gd_pdn, &gt_D[1], &gt_D[2], &a);
    rl_grow2(qL, 37, qH, 216, &a); gd_pp(gd_pdn, &gt_D[2], &gt_D[3], &a);
    rl_grow(qL, 16, &a); gd_pp(gd_pup, &gt_D[3], &gt_L2, &a); rl_grow(qL, 4, &a); gd_pp(gd_pup, &gt_L2, &gt_LI, &a);
    if (!qH->n) return;
    rl_grow(qH, 198, &a); gd_pp(gd_pdn, &gt_D[3], &gt_D[4], &a); rl_grow(qH, 162, &a); gd_pp(gd_pdn, &gt_D[4], &gt_D[5], &a);
    rl_grow(qH, 79, &a); gd_pp(gd_pup, &gt_D[5], &gt_H4, &a); rl_grow(qH, 37, &a); gd_pp(gd_pup, &gt_H4, &gt_H3, &a);
    rl_grow(qH, 16, &a); gd_pp(gd_pup, &gt_H3, &gt_H2, &a); rl_grow(qH, 4, &a); gd_pp(gd_pup, &gt_H2, &gt_HE, &a);
}
static int gd_bbuf(void) {
    ID3D11Texture2D *t = NULL; HRESULT hr;
    if (FAILED(IDXGISwapChain1_GetBuffer(gd_sc, 0, &GG_IID_Tex2D, (void **)&t)) || !t) return 0;
    hr = ID3D11Device_CreateRenderTargetView(gd_dev, (ID3D11Resource *)t, NULL, &gd_bb); GREL(t); return SUCCEEDED(hr) && gd_bb;
}

/* ---- the shadow: its own see-through window under the card (Windows draws no shadow for a window drawn this way) */
static HWND gs_w; static int gs_ml, gs_mt, gs_built; static float gs_a = -1;
static LRESULT CALLBACK gs_proc(HWND h, UINT m, WPARAM w, LPARAM l) { if (m == WM_NCHITTEST) return HTTRANSPARENT; if (m == WM_MOUSEACTIVATE) return MA_NOACTIVATE; return DefWindowProcW(h, m, w, l); }
static float gs_erf(float x) { float x2 = x * x, t = 1 - expf(-x2 * (1.2732395f + 0.147f * x2) / (1 + 0.147f * x2)), r = sqrtf(t > 0 ? t : 0); return x < 0 ? -r : r; }
static float gs_sd(float px, float py, float W, float H, float rad) {
    float qx = fabsf(px - W * 0.5f) - W * 0.5f + rad, qy = fabsf(py - H * 0.5f) - H * 0.5f + rad, ax = qx > 0 ? qx : 0, ay = qy > 0 ? qy : 0, m = qx > qy ? qx : qy;
    return sqrtf(ax * ax + ay * ay) + (m < 0 ? m : 0) - rad;
}
static void gs_make(HWND owner) {
    WNDCLASSW wc; memset(&wc, 0, sizeof wc); wc.lpfnWndProc = gs_proc; wc.hInstance = GetModuleHandleW(NULL); wc.lpszClassName = L"PSOLauncherShadow"; RegisterClassW(&wc);
    gs_w = CreateWindowExW(WS_EX_LAYERED | WS_EX_TRANSPARENT | WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE, wc.lpszClassName, L"", WS_POPUP, 0, 0, 1, 1, owner, NULL, wc.hInstance, NULL);
}
static void gs_build(HWND main, float vis) {      /* "0 38px 90px rgba(0,0,0,.62), 0 10px 28px rgba(0,0,0,.45)" round the card, nothing under it */
    RECT wr; int W, H, ml, mt, mb, tw, th; float rs = gd_RS, rad, s1, s2, o1, o2; BITMAPINFO bi; void *bits = NULL; HDC sdc, mdc; HBITMAP hb; HGDIOBJ old;
    if (!gs_w || !GetWindowRect(main, &wr)) return;
    W = wr.right - wr.left; H = wr.bottom - wr.top; ml = (int)(140 * rs + 0.5f); mt = (int)(100 * rs + 0.5f); mb = (int)(180 * rs + 0.5f); tw = W + 2 * ml; th = H + mt + mb;
    rad = 24 * rs; s1 = 45 * rs * 1.41421356f; s2 = 14 * rs * 1.41421356f; o1 = 38 * rs; o2 = 10 * rs;
    memset(&bi, 0, sizeof bi); bi.bmiHeader.biSize = sizeof bi.bmiHeader; bi.bmiHeader.biWidth = tw; bi.bmiHeader.biHeight = -th; bi.bmiHeader.biPlanes = 1; bi.bmiHeader.biBitCount = 32;
    sdc = GetDC(NULL); mdc = CreateCompatibleDC(sdc); hb = CreateDIBSection(sdc, &bi, DIB_RGB_COLORS, &bits, NULL, 0);
    if (!hb || !bits) { if (hb) DeleteObject(hb); DeleteDC(mdc); ReleaseDC(NULL, sdc); return; }
    old = SelectObject(mdc, hb);
    for (int y = 0; y < th; y++) { uint32_t *row = (uint32_t *)bits + (size_t)y * tw; float cy = y + 0.5f - mt;
        for (int x = 0; x < (tw + 1) / 2; x++) { float cx = x + 0.5f - ml, dc = gs_sd(cx, cy, (float)W, (float)H, rad), a = 0;
            if (dc > -1) { float d1 = gs_sd(cx, cy - o1, (float)W, (float)H, rad), d2 = gs_sd(cx, cy - o2, (float)W, (float)H, rad);
                float a1 = 0.62f * 0.5f * (1 - gs_erf(d1 / s1)), a2 = 0.45f * 0.5f * (1 - gs_erf(d2 / s2)), cut = dc + 0.5f;
                a = (1 - (1 - a1) * (1 - a2)) * (cut < 0 ? 0 : cut > 1 ? 1 : cut); }
            row[x] = row[tw - 1 - x] = (uint32_t)(a * 255 + 0.5f) << 24; } }
    {   POINT pos, zero = { 0, 0 }; SIZE sz; BLENDFUNCTION bf; pos.x = wr.left - ml; pos.y = wr.top - mt; sz.cx = tw; sz.cy = th;
        bf.BlendOp = AC_SRC_OVER; bf.BlendFlags = 0; bf.SourceConstantAlpha = (BYTE)(vis * 255 + 0.5f); bf.AlphaFormat = AC_SRC_ALPHA;
        UpdateLayeredWindow(gs_w, sdc, &pos, &sz, mdc, &zero, 0, &bf, ULW_ALPHA); gs_a = vis; }
    SelectObject(mdc, old); DeleteObject(hb); DeleteDC(mdc); ReleaseDC(NULL, sdc);
    gs_ml = ml; gs_mt = mt; gs_built = 1;
}
static void gs_alpha(float a) {
    BLENDFUNCTION bf; a = a < 0 ? 0 : a > 1 ? 1 : a;
    if (!gs_built || fabsf(a - gs_a) < 0.004f) return;
    bf.BlendOp = AC_SRC_OVER; bf.BlendFlags = 0; bf.SourceConstantAlpha = (BYTE)(a * 255 + 0.5f); bf.AlphaFormat = AC_SRC_ALPHA;
    UpdateLayeredWindow(gs_w, NULL, NULL, NULL, NULL, NULL, 0, &bf, ULW_ALPHA); gs_a = a;
}
static void gs_follow(HWND main) { RECT wr; if (gs_w && gs_built && GetWindowRect(main, &wr)) SetWindowPos(gs_w, NULL, wr.left - gs_ml, wr.top - gs_mt, 0, 0, SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE); }

/* ---- start, stop */
static void gd_release_device(void) {
    gt_free(); gd_scratch_free(); gg_shapes_free();
    GREL(gd_bb); DCREL(gd_vs); DCREL(gd_tg); DCREL(gd_dc); GREL(gd_sc);
    GREL(gd_vsf); GREL(gd_vss); GREL(gd_pbg); GREL(gd_pdn); GREL(gd_pup); GREL(gd_plv); GREL(gd_psp); GREL(gd_prg); GREL(gd_pfn); GREL(gd_pwp); GREL(gd_stv); GREL(gd_stt); gd_sttry = 0;
    GREL(gd_cbe); GREL(gd_cbs); GREL(gd_sl); GREL(gd_st); GREL(gd_bpm); GREL(gd_ras); GREL(gd_rss); GREL(gd_dxd);
    if (gd_ctx) ID3D11DeviceContext_ClearState(gd_ctx);
    GREL(gd_ctx); GREL(gd_dev);
}
static int gd_device(void) {
    D3D_FEATURE_LEVEL fl[4] = { D3D_FEATURE_LEVEL_11_1, D3D_FEATURE_LEVEL_11_0, D3D_FEATURE_LEVEL_10_1, D3D_FEATURE_LEVEL_10_0 }, got = D3D_FEATURE_LEVEL_10_0;
    UINT fg = D3D11_CREATE_DEVICE_BGRA_SUPPORT; HRESULT hr;
    gd_warp = 0;
    hr = gd_create(NULL, D3D_DRIVER_TYPE_HARDWARE, NULL, fg, fl, 4, D3D11_SDK_VERSION, &gd_dev, &got, &gd_ctx);
    if (hr == E_INVALIDARG) hr = gd_create(NULL, D3D_DRIVER_TYPE_HARDWARE, NULL, fg, fl + 1, 3, D3D11_SDK_VERSION, &gd_dev, &got, &gd_ctx);
    if (FAILED(hr)) { gd_warp = 1; hr = gd_create(NULL, D3D_DRIVER_TYPE_WARP, NULL, fg, fl, 4, D3D11_SDK_VERSION, &gd_dev, &got, &gd_ctx);
        if (hr == E_INVALIDARG) hr = gd_create(NULL, D3D_DRIVER_TYPE_WARP, NULL, fg, fl + 1, 3, D3D11_SDK_VERSION, &gd_dev, &got, &gd_ctx); }
    if (FAILED(hr) || !gd_dev) { llog("gpu: no Direct3D 11 device (0x%08lx)", (unsigned long)hr); return 0; }
    if (FAILED(ID3D11Device_QueryInterface(gd_dev, &GG_IID_DXGIDevice1, (void **)&gd_dxd)) || !gd_dxd) return 0;
    IDXGIDevice1_SetMaximumFrameLatency(gd_dxd, 1);
    llog("gpu: Direct3D 11 on %s, level %x", gd_warp ? "WARP (software)" : "the graphics card", (unsigned)got);
    if (!gd_shaders() || !gd_states()) return 0;
    gg_shapes();
    return 1;
}
static int gd_attach_hwnd(HWND h, int w, int ht) {     /* the window's own picture: a composition swap chain shown by DirectComposition */
    IDXGIAdapter *ad = NULL; IDXGIFactory2 *fa = NULL; DXGI_SWAP_CHAIN_DESC1 sd; HRESULT hr;
    if (FAILED(IDXGIDevice1_GetAdapter(gd_dxd, &ad)) || !ad) return 0;
    IDXGIAdapter_GetParent(ad, &GG_IID_DXGIFactory2, (void **)&fa); GREL(ad);
    if (!fa) { llog("gpu: no DXGI 1.2"); return 0; }
    memset(&sd, 0, sizeof sd); sd.Width = (UINT)w; sd.Height = (UINT)ht; sd.Format = DXGI_FORMAT_B8G8R8A8_UNORM; sd.SampleDesc.Count = 1; sd.BufferUsage = DXGI_USAGE_RENDER_TARGET_OUTPUT;
    sd.BufferCount = 2; sd.Scaling = DXGI_SCALING_STRETCH; sd.SwapEffect = DXGI_SWAP_EFFECT_FLIP_SEQUENTIAL; sd.AlphaMode = DXGI_ALPHA_MODE_PREMULTIPLIED;
    hr = IDXGIFactory2_CreateSwapChainForComposition(fa, (IUnknown *)gd_dev, &sd, NULL, &gd_sc); GREL(fa);
    if (FAILED(hr) || !gd_sc) { llog("gpu: no composition swap chain (0x%08lx)", (unsigned long)hr); return 0; }
    if (FAILED(gd_dcc((IDXGIDevice *)gd_dxd, &GG_IID_DCompDevice, (void **)&gd_dc)) || !gd_dc) { llog("gpu: no DirectComposition"); return 0; }
    if (FAILED(gd_dc->v->CreateTargetForHwnd(gd_dc, h, TRUE, &gd_tg)) || !gd_tg || FAILED(gd_dc->v->CreateVisual(gd_dc, &gd_vs)) || !gd_vs) return 0;
    if (FAILED(gd_vs->v->SetContent(gd_vs, (IUnknown *)gd_sc)) || FAILED(gd_tg->v->SetRoot(gd_tg, gd_vs)) || FAILED(gd_dc->v->Commit(gd_dc))) return 0;
    gd_W = w; gd_H = ht; gd_RS = w / 960.f;
    return gd_bbuf();
}
static int gd_load(void) {                                              /* the DLLs, the shared factories, the fonts: once */
    gg_d2_fn d2; gg_dw_fn dw; D2D1_STROKE_STYLE_PROPERTIES sp;
    if (!(gd_m3d = gd_lib(L"d3d11.dll")) || !(gd_mcc = gd_lib(L"d3dcompiler_47.dll")) || !(gd_m2d = gd_lib(L"d2d1.dll")) || !(gd_mdw = gd_lib(L"dwrite.dll")) || !(gd_mdc = gd_lib(L"dcomp.dll"))) {
        llog("gpu: a graphics DLL is missing"); return 0; }
    gd_create = (PFN_D3D11_CREATE_DEVICE)(void *)GetProcAddress(gd_m3d, "D3D11CreateDevice"); gd_compile = (gg_cc_fn)(void *)GetProcAddress(gd_mcc, "D3DCompile");
    d2 = (gg_d2_fn)(void *)GetProcAddress(gd_m2d, "D2D1CreateFactory"); dw = (gg_dw_fn)(void *)GetProcAddress(gd_mdw, "DWriteCreateFactory"); gd_dcc = (gg_dc_fn)(void *)GetProcAddress(gd_mdc, "DCompositionCreateDevice");
    if (!gd_create || !gd_compile || !d2 || !dw || !gd_dcc) { llog("gpu: a graphics call is missing"); return 0; }
    if (FAILED(d2(D2D1_FACTORY_TYPE_SINGLE_THREADED, &GG_IID_D2DFactory, NULL, (void **)&gd_d2f)) || !gd_d2f) return 0;
    if (FAILED(dw(DWRITE_FACTORY_TYPE_SHARED, &GG_IID_DWFactory, (IUnknown **)&gd_dwf)) || !gd_dwf) return 0;
    memset(&sp, 0, sizeof sp); sp.startCap = sp.endCap = sp.dashCap = D2D1_CAP_STYLE_ROUND; sp.lineJoin = D2D1_LINE_JOIN_ROUND; sp.miterLimit = 10; sp.dashStyle = D2D1_DASH_STYLE_SOLID;
    ID2D1Factory_CreateStrokeStyle(gd_d2f, &sp, NULL, 0, &gd_round);
    gw_fonts();
    return 1;
}

#include "gpu_scene.h"
