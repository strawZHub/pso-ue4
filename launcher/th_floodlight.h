/* th_floodlight.h - build 35, the standard look: "Floodlight".
 * A night match under the lights, in the manner of a television broadcast: near-black panels with one thin line of light
 * along their top, one red, tall narrow letters and numbers (Bahnschrift Condensed, part of Windows 10 and 11), and one
 * slant that comes back everywhere - the right end of the main button and the two stripes beside it, the small tabs in
 * front of the headings, the separators, the ends of the download bar. The arrangement is the one players know: title
 * bar, picture panel, play bar, patch notes beside the server card. The picture - the far stand full of people, the
 * floodlights on its roof, the lit boards, the mown pitch - is worked out by the launcher itself, pixel by pixel. */
enum { FL_RED = 0xFF3B3B, FL_DIM = 0xA3A3AD, FL_LBL = 0x7E7E89, FL_FAINT = 0x5A5A64, FL_GOOD = 0x62E08C, FL_WARN = 0xFFC043, FL_BAD = 0xFF4D4D };
#define FL_SLANT 0.2126f                                                 /* 12 degrees */
static HFONT fl_f_lbl, fl_f_val, fl_f_body, fl_f_small, fl_f_h2, fl_f_title, fl_f_name, fl_f_btn;
static const wchar_t *fl_cond = L"Bahnschrift Condensed", *fl_semi = L"Bahnschrift SemiCondensed";
static void fl_fonts(void) {
    static int looked; HFONT *all[] = { &fl_f_lbl, &fl_f_val, &fl_f_body, &fl_f_small, &fl_f_h2, &fl_f_title, &fl_f_name, &fl_f_btn };
    if (!looked) { looked = 1; fl_cond = font_pick(L"Bahnschrift Condensed", L"Arial Narrow", f_disp(1)); fl_semi = font_pick(L"Bahnschrift SemiCondensed", L"Bahnschrift", F_BODY); }
    for (unsigned i = 0; i < sizeof all / sizeof *all; i++) if (*all[i]) DeleteObject(*all[i]);
    fl_f_lbl = mkfont(11, g_fonts_ok ? 500 : 700, f_disp(0)); fl_f_title = mkfont(12, 700, f_disp(1)); fl_f_h2 = mkfont(17, 700, f_disp(1)); fl_f_btn = mkfont(12, 700, f_disp(1));
    fl_f_val = mkfont(21, 600, fl_semi); fl_f_body = mkfont(14, 400, F_BODY); fl_f_small = mkfont(12, 400, F_BODY); fl_f_name = mkfont(15, 600, F_BODY);
}
static void fl_layout(void) {
    int gap = S(12), acth = S(92), rw = L.W * 27 / 100;
    if (rw < S(318)) rw = S(318); if (rw > S(400)) rw = S(400);
    L.M = S(20); L.tb = S(54); L.ipad = S(40);
    int heroH = (L.W - 2 * L.M) / 4, maxH = L.H - L.tb - gap - acth - gap - S(196) - L.M;
    if (heroH > maxH) heroH = maxH; if (heroH > S(360)) heroH = S(360); if (heroH < S(150)) heroH = S(150);
    SetRect(&L.hero, L.M, L.tb, L.W - L.M, L.tb + heroH);
    SetRect(&L.act, L.M, L.hero.bottom + gap, L.W - L.M, L.hero.bottom + gap + acth);
    SetRect(&L.play, L.act.left + S(14), L.act.top + S(14), L.act.left + S(14) + S(212), L.act.bottom - S(14));
    SetRect(&L.title, L.M, S(11), L.M + S(240), S(43));
    { int lg = S(22), ty = (L.title.top + L.title.bottom - lg) / 2; SetRect(&L.logo, L.M + S(2), ty, L.M + S(2) + lg, ty + lg); }
    { int bw = S(36), bh = S(30), by = S(12), x = L.W - L.M; SetRect(&L.bclose, x - bw, by, x, by + bh); SetRect(&L.bmin, x - 2 * bw - S(4), by, x - bw - S(4), by + bh); SetRect(&L.gear, x - 3 * bw - S(8), by, x - 2 * bw - S(8), by + bh); }
    { int r = L.act.right - S(262) - S(24), w = S(90), hh = S(30), y = L.act.top + (acth - hh) / 2; SetRect(&L.change, r - w, y, r, y + hh); }
    { int cy = L.act.bottom + gap; SetRect(&L.notes, L.M, cy, L.W - L.M - rw - gap, L.H - L.M); SetRect(&L.server, L.W - L.M - rw, cy, L.W - L.M, L.H - L.M); }
    SetRect(&L.ntext, L.notes.left + S(22), L.notes.top + S(52), L.notes.right - S(26), L.notes.bottom - S(14));
    L.nparts = 5; SetRect(&L.part[0], 0, 0, L.W, L.tb - S(4)); L.part[1] = rc_grow(L.hero, S(3), S(3)); L.part[2] = rc_grow(L.act, S(3), S(3)); L.part[3] = rc_grow(L.notes, S(3), S(3)); L.part[4] = rc_grow(L.server, S(3), S(3));
    L.dlmask = (1u << 2) | (1u << 4);
    {   int top = set_card(S(580), S(60), S(74), S(46)), row = L.srow, x = L.set.left, y = L.set.top, cw = L.set.right - L.set.left, rx = x + cw - S(24);
        SetRect(&L.sclose, x + cw - S(52), y + S(15), x + cw - S(18), y + S(45));
        for (int i = 0; i < 2; i++) SetRect(&L.tog[i], rx - S(46), top + i * row + S(25), rx, top + i * row + S(49));
        { int d = S(34), g2 = S(8), x0 = rx - (NTHEMES * d + (NTHEMES - 1) * g2), sy = top + 2 * row + S(20); for (int i = 0; i < NTHEMES; i++) SetRect(&L.sw[i], x0 + i * (d + g2), sy, x0 + i * (d + g2) + d, sy + d); }
        SetRect(&L.sfolder, rx - S(104), top + 3 * row + S(22), rx, top + 3 * row + S(52));
        SetRect(&L.sunin, rx - S(104), top + 4 * row + S(22), rx, top + 4 * row + S(52)); }
}

/* ---- small shapes */
static void *fl_slab_path(float x, float y, float w, float h, float r) {      /* a box whose right end leans forward */
    void *p; float k = h * FL_SLANT, d = 2 * r; GdipCreatePath(0, &p);
    GdipAddPathArc(p, x, y, d, d, 180, 90); GdipAddPathLine(p, x + r, y, x + w, y); GdipAddPathLine(p, x + w, y, x + w - k, y + h); GdipAddPathArc(p, x, y + h - d, d, d, 90, 90);
    GdipClosePathFigure(p); return p;
}
static void fl_tab(void *G, float x, float y, float w, float h, DWORD argb) {      /* a leaning bar */
    float k = h * FL_SLANT; GpPointF p[4] = { { x + k, y }, { x + w + k, y }, { x + w, y + h }, { x, y + h } }; g_poly(G, p, 4, argb);
}
static void fl_sep(void *G, float x, float y, float h) { g_seg(G, x + h * FL_SLANT, y, x, y + h, AC(0.12f, 0xFFFFFF), SF(1), 0); }
static void fl_focus(void *G, float x, float y, float w, float h, float rad, float a) {      /* where the keyboard is */
    if (a > 0.01f) g_rr_line(G, x - SF(3.5f), y - SF(3.5f), w + SF(7), h + SF(7), rad + SF(3.5f), AC(0.92f * a, 0xFFFFFF), SF(2));
}
static float fl_px(void) { float l = floorf(DP + 0.25f); return l < 1 ? 1 : l; }      /* a hairline on this screen */
static void fl_panel(Surf *s, RECT r) {
    float x = (float)r.left, y = (float)r.top, w = (float)(r.right - r.left), h = (float)(r.bottom - r.top), rad = SF(10);
    sf_rr_soft(s, x, y + SF(3), w, h, rad, SF(12), 0x000000, 0.5f, 0, 0);
    sf_rr_g(s, x, y, w, h, rad, 0x121216, 0x0B0B0E, 1, 1, 0);
    sf_rr_line(s, x, y, w, h, rad, fl_px(), 0xFFFFFF, 0.115f, 0.04f);
}

/* ---- the picture */
static int fl_art_on, fl_hello_on; static float fl_lampx[4], fl_lampk[4], fl_lampy, fl_hh; static int fl_hello_x, fl_hello_y, fl_hello_w;
static void fl_board(float px, float H, int row, float *r, float *g, float *b) {      /* the lit boards along the pitch: what colour at px */
    float segw = H * 1.32f, q = (px + segw * 0.37f) / segw, fq = q - floorf(q); int k = (int)floorf(q), kind = (int)(sc_hash(k, 17) * 3.0f) % 3;
    float cell = fq * 48.0f, fc = cell - floorf(cell); int ci = (int)cell, wi = ci / 8, nl = 3 + (int)(sc_hash(k * 31 + wi, 5) * 3.99f);      /* "words": three to six letters, then a gap */
    int mark = row && sc_hash(k * 17 + wi, 9) < 0.84f && ci % 8 < nl && fc > 0.16f && fc < 0.84f;
    if (fq < 0.012f || fq > 0.988f) { *r = *g = *b = 6; return; }
    if (kind == 0) { *r = 232; *g = 40; *b = 44; if (mark) { *r = 255; *g = 236; *b = 232; } }
    else if (kind == 1) { *r = 20; *g = 20; *b = 26; if (mark) { *r = 236; *g = 48; *b = 50; } }
    else { *r = 196; *g = 204; *b = 220; if (mark) { *r = 26; *g = 26; *b = 34; } }
}
static void fl_stadium(Surf *s, RECT hr, float tx1, float ty0, float ty1) {      /* tx1, ty0, ty1: where the headline ends and stands - the picture steps back behind it */
    int hw = hr.right - hr.left, hh = hr.bottom - hr.top; float W = (float)hw, H = (float)hh, rad = SF(10), rcx = (float)hr.left + W * 0.5f, rcy = (float)hr.top + H * 0.5f;
    const float vl = 0.064f, vroof = 0.128f, vst = 0.452f, vbd = 0.522f, vh = 0.300f;      /* of the height: the lamps, the roof's edge, the foot of the stand, the foot of the boards; where the mown stripes meet */
    static const float lax[4] = { -0.36f, -0.12f, 0.12f, 0.36f };          /* the four banks of lamps, as parts of the width from the middle */
    float cell = H / 46.0f, *col, *rowe; if (cell < 3.0f) cell = 3.0f;
    if (hw < 8 || hh < 8) return;
    col = malloc(sizeof(float) * (size_t)hw * 5); rowe = malloc(sizeof(float) * (size_t)hh * 3); if (!col || !rowe) { free(col); free(rowe); return; }
    for (int x = 0; x < hw; x++) { float ax = ((float)x + 0.5f - W * 0.5f) / H, a0 = 0, a1 = 0, a2 = 0, nrst = 0;      /* per column: the lamps' light at three reaches, the lit middle of the pitch */
        for (int i = 0; i < 4; i++) { float d = ax - lax[i] * W / H, e; e = d / 0.105f; a0 += expf(-e * e); e = d / 0.30f; a1 += expf(-e * e); e = d / 0.85f; a2 += expf(-e * e); e = d / 0.55f; e = expf(-e * e); if (e > nrst) nrst = e; }
        col[x * 5] = a0; col[x * 5 + 1] = a1; col[x * 5 + 2] = a2; col[x * 5 + 3] = nrst; { float e = ax / 1.5f; col[x * 5 + 4] = expf(-e * e); } }
    for (int y = 0; y < hh; y++) { float d = ((float)y + 0.5f) / H - vl, e; e = d / 0.105f; rowe[y * 3] = expf(-e * e); e = d / 0.30f; rowe[y * 3 + 1] = expf(-e * e); e = d / 0.85f; rowe[y * 3 + 2] = expf(-e * e); }
    for (int i = 0; i < 4; i++) { fl_lampx[i] = rcx + lax[i] * W; fl_lampk[i] = 0.42f + 0.58f * smooth01((0.5f + lax[i] - 0.02f) / 0.56f); } fl_lampy = (float)hr.top + vl * H; fl_hh = H;
    for (int yy = imax(hr.top, s->y0); yy < imin(hr.bottom, s->y1); yy++) { int y = yy - hr.top; float py = (float)y + 0.5f, v = py / H; uint32_t *row = s->px + (size_t)yy * s->W;
        for (int xx = imax(hr.left, s->x0); xx < imin(hr.right, s->x1); xx++) { int x = xx - hr.left; float px = (float)x + 0.5f, u = px / W, ax = (px - W * 0.5f) / H, r, g, b, cov = 1;
            if (x < (int)rad + 1 || x >= hw - (int)rad - 1 || y < (int)rad + 1 || y >= hh - (int)rad - 1) { cov = 0.5f - sd_rr((float)xx + 0.5f, (float)yy + 0.5f, rcx, rcy, W * 0.5f, H * 0.5f, rad); if (cov <= 0) continue; if (cov > 1) cov = 1; }
            const float *c = col + x * 5; float bloom = 0.62f * rowe[y * 3] * c[0] + 0.20f * rowe[y * 3 + 1] * c[1] + 0.055f * rowe[y * 3 + 2] * c[2];
            if (v < vroof) {                                             /* the roof against the night sky */
                r = 7 + 5 * v / vroof; g = 8 + 5 * v / vroof; b = 12 + 7 * v / vroof;
                if (v > vroof - 0.02f) { r += 9; g += 10; b += 14; }      /* (its front edge catches a little light) */
            } else if (v < vst) {                                        /* the stand: rows of people, each a small soft dot */
                float sy = (v - vroof) * H / cell; int ri = (int)sy; float fy = sy - (float)ri, sx = (px + (ri & 1 ? cell * 0.5f : 0)) / cell; int ci = (int)sx; float fx = sx - (float)ci;
                float jx = sc_hash(ci, ri * 7 + 1) * 0.24f - 0.12f, jy = sc_hash(ci * 3 + 2, ri) * 0.2f - 0.1f, dx = fx - 0.5f - jx, dy = fy - 0.52f - jy, d = sqrtf(dx * dx + dy * dy);
                float h1 = sc_hash(ci * 5 + 11, ri * 13 + 7), h2 = sc_hash(ci + 101, ri + 59), dotk = d < 0.40f ? (0.40f - d) / 0.22f : 0; if (dotk > 1) dotk = 1;
                float depth = (v - vroof) / (vst - vroof), tl = (0.34f + 0.66f * depth) * (0.62f + 0.38f * c[3]);
                if (h1 > 0.72f) dotk = 0;                                 /* (an empty seat) */
                if (ri % 9 == 8) dotk *= 0.12f;                           /* (a walkway between the tiers) */
                { int ai = (ci + (ri / 9) * 5) % 17; if (ai == 0) dotk *= 0.15f; }      /* (stairs) */
                r = 9 + 6 * depth; g = 10 + 6 * depth; b = 15 + 8 * depth;
                if (dotk > 0) { float cr = 200, cg = 184, cb = 170, k2 = dotk * tl * (0.26f + 0.34f * h2);
                    if (h2 < 0.20f) { cr = 236; cg = 60; cb = 58; } else if (h2 < 0.42f) { cr = 232; cg = 234; cb = 242; } else if (h2 < 0.55f) { cr = 70; cg = 96; cb = 150; }
                    r += cr * k2; g += cg * k2; b += cb * k2; }
            } else if (v < vbd) {                                        /* the boards */
                float t = (v - vst) / (vbd - vst); int mid = t > 0.26f && t < 0.76f;
                fl_board(px, H, mid, &r, &g, &b);
                if (t < 0.10f) { r *= 0.25f; g *= 0.25f; b *= 0.25f; } else { float sl = (yy & 1) ? 0.90f : 1.0f; r *= sl; g *= sl; b *= sl; }
            } else {                                                     /* the pitch */
                float t = (v - vbd) / (1 - vbd), pv = v - vh, wx = ax / pv, sw = wx / 0.40f + 64.0f, fs = sw - floorf(sw), lightk = (0.34f + 0.66f * c[4]) * (0.70f + 0.30f * t);
                int odd = (int)floorf(sw) & 1; float edge = fs < 0.5f ? fs : 1 - fs, aa = 1.2f / (H * pv * 0.40f), m = edge < aa ? 0.5f + 0.5f * edge / aa : 1.0f, st = odd ? m : 1 - m;      /* (the stripes' edges, softened) */
                float nz = sc_hash(xx / 2, yy) * 2.0f - 1.0f;
                r = (9.0f + 4.5f * st) * lightk * 1.9f + nz; g = (40.0f + 15.0f * st) * lightk * 1.9f + nz * 1.6f; b = (21.0f + 7.5f * st) * lightk * 1.9f + nz;
                { float hz = (1 - t) * (1 - t) * 0.30f; r += (26 - r) * hz; g += (44 - g) * hz; b += (40 - b) * hz; }      /* (far away it pales) */
                {   /* the lines, as wide as paint on grass at that distance: the far touchline, the halfway line, the centre circle */
                    const float tX = 0.0090f; float ln = 0, X = wx, Z = 1.0f / pv, q;
                    { float d = fabsf(v - (vbd + 0.030f)) * H, tk = fmaxf(0.55f, H * 0.0032f); if (d < tk + 0.5f) ln = fmaxf(ln, clamp01(tk + 0.5f - d)); }
                    if (v > vbd + 0.030f) { float d = fabsf(ax) * H - fmaxf(0.5f, tX * H * pv); if (d < 0.5f) ln = fmaxf(ln, clamp01(0.5f - d)); }
                    q = sqrtf((X / 1.22f) * (X / 1.22f) + ((Z - 2.0f) / 0.52f) * ((Z - 2.0f) / 0.52f));
                    if (q > 0.4f && q < 1.8f) { float dqx = X / (1.4884f * q), dqz = (Z - 2.0f) / (0.2704f * q), gx = dqx / (H * pv), gy = -dqx * X * Z / H - dqz * Z * Z / H, gl = sqrtf(gx * gx + gy * gy);      /* (how fast the circle's measure changes per pixel here) */
                        if (gl > 1e-7f) { float d = fabsf(q - 1.0f) / gl - fmaxf(0.5f, tX / 1.22f / gl); if (d < 0.5f) ln = fmaxf(ln, clamp01(0.5f - d)); } }
                    if (ln > 0) { float lk = ln * (0.50f + 0.40f * c[4]); r += (226 - r) * lk; g += (236 - g) * lk; b += (226 - b) * lk; } }
                if (t < 0.30f) { float br, bg, bb, k2 = (1 - t / 0.30f); k2 = k2 * k2 * 0.20f; fl_board(px + sc_hash(xx, yy) * 3.0f, H, 0, &br, &bg, &bb); r += br * k2; g += bg * k2; b += bb * k2; }      /* (the boards shine on the grass) */
            }
            {   /* the lamps' light in the air, and a beam of haze under every bank */
                float beam = 0; if (v > vl) for (int i = 0; i < 4; i++) { float d = (ax - lax[i] * W / H) / (0.06f + 0.50f * (v - vl)), k2 = 1.0f / (1.0f + d * d); beam += k2 * k2; }
                beam *= 0.050f * (1.0f - 0.75f * smooth01((v - 0.45f) / 0.5f));
                r += 255 * (bloom * 0.86f + beam * 0.80f); g += 255 * (bloom * 0.92f + beam * 0.90f); b += 255 * (bloom + beam); }
            {   /* the left side goes dark, for the headline; a breath of red from the lower left; darker corners */
                float dk = 0.10f + 0.90f * smooth01((u - 0.20f) / 0.50f), ev = (v - 0.5f) * 2.0f, hx = 1.0f - smooth01(((float)xx + 0.5f - tx1 - 0.012f * W) / (0.20f * W)), hy = fmaxf(fmaxf(ty0 - py - (float)hr.top, py + (float)hr.top - ty1), 0.0f), vg = 1.0f - 0.30f * ev * ev * ev * ev - 0.22f * smooth01((u - 0.86f) / 0.14f);
                float rw = (1 - smooth01(u / 0.50f)) * v * v * 0.11f;
                dk *= 1.0f - 0.80f * hx * (1.0f - smooth01(hy / (0.16f * H)));
                r *= dk * vg; g *= dk * vg; b *= dk * vg; r += 255 * rw; g += 40 * rw; b += 44 * rw; }
            {   /* the lamps themselves: six by two on every bank */
                for (int i = 0; i < 4; i++) { float lx = (ax - lax[i] * W / H) / 0.031f, ly = (v - vl) / 0.031f; if (fabsf(lx) > 3.4f || fabsf(ly) > 1.4f) continue;
                    float gx = floorf(lx) + 0.5f, gy = floorf(ly) + 0.5f; if (fabsf(gx) > 2.6f || fabsf(gy) > 0.6f) { r += 3; g += 3; b += 4; continue; }
                    float d = sqrtf((lx - gx) * (lx - gx) + (ly - gy) * (ly - gy)), k2 = clamp01((0.36f - d) / 0.16f) * fl_lampk[i]; r += 255 * k2; g += 255 * k2; b += 255 * k2; } }
            { uint32_t o = px_f(r, g, b, xx, yy); if (cov >= 1) row[xx] = o; else px_over(row + xx, o & 0xFFFFFF, cov); } } }
    free(col); free(rowe);
}
static void fl_hero(HDC m, void *G, Surf *s) {
    RECT hr = L.hero; int hw = hr.right - hr.left, hh = hr.bottom - hr.top; float rad = SF(10), x = (float)hr.left, y = (float)hr.top; const uint32_t *ban = banner_px(hw, hh);
    fl_art_on = !ban; fl_hello_on = 0;
    sf_rr_soft(s, x, y + SF(3), (float)hw, (float)hh, rad, SF(12), 0x000000, 0.5f, 0, 0);
    if (ban) {                                                           /* the server's own picture, as it is */
        for (int yy = imax(hr.top, s->y0); yy < imin(hr.bottom, s->y1); yy++) for (int xx = imax(hr.left, s->x0); xx < imin(hr.right, s->x1); xx++) {
            float cov = 0.5f - sd_rr((float)xx + 0.5f, (float)yy + 0.5f, x + (float)hw * 0.5f, y + (float)hh * 0.5f, (float)hw * 0.5f, (float)hh * 0.5f, rad);
            if (cov > 0) px_over(s->px + (size_t)yy * s->W + xx, ban[(size_t)(yy - hr.top) * hw + (xx - hr.left)] & 0xFFFFFF, cov > 1 ? 1 : cov); }
    } else {
        {   /* the headline: a small red line above it, the name of the game, a red bar under it */
            float px = fminf((float)hh * 0.300f, (float)hw * 0.066f), cap = px * 0.70f, x0 = (float)(hr.left + S(36));
            float total = SF(14) + SF(13) + cap + SF(17) + SF(4), top; int hello = (float)hh >= total + SF(34) + SF(40);
            if (hello) total += SF(13) + SF(20);
            top = y + ((float)hh - total) * 0.5f;
            fl_stadium(s, hr, x0 + type_width(fl_cond, 700, 0, px, L"PRO SOCCER ONLINE", SF(1.4f)), top + SF(27), top + SF(27) + cap);
            fl_tab(G, x0, top + SF(1), SF(5), SF(12), AC(1, FL_RED));
            gflush(G); text_sp(m, fl_f_lbl, CR(0xFF6A60), (int)x0 + S(15), (int)top - S(3), S(300), S(20), L"COMMUNITY SERVER", DT_SINGLELINE | DT_VCENTER, S(3));
            { float cy = top + SF(27) + cap * 0.5f;
              type_line(G, fl_cond, 700, 0, px, L"PRO SOCCER ONLINE", SF(1.4f), x0, cy + SF(3), 0, AC(0.55f, 0x000000), AC(0.55f, 0x000000));
              type_line(G, fl_cond, 700, 0, px, L"PRO SOCCER ONLINE", SF(1.4f), x0, cy, 0, 0xFFFFFFFF, 0xFFD2D2DA); }
            { float by = top + SF(27) + cap + SF(17); fl_tab(G, x0, by, SF(58), SF(4), AC(1, FL_RED)); fl_tab(G, x0 + SF(66), by + SF(1.5f), SF(132), fl_px(), AC(0.26f, 0xFFFFFF));
              fl_hello_on = hello; fl_hello_x = (int)x0; fl_hello_y = (int)(by + SF(4) + SF(13)); fl_hello_w = hw / 2 - S(40); }
        }
    }
    sf_rr_line(s, x, y, (float)hw, (float)hh, rad, fl_px(), 0xFFFFFF, 0.16f, 0.05f);
}
static void fl_backdrop(HDC m, void *G, Surf *s, int phase) {
    if (!phase) {                                                        /* the wall: near-black, a breath of red from the lower left, of cold light from the upper right */
        float W = (float)s->W, H = (float)s->H;
        for (int yy = s->y0; yy < s->y1; yy++) { uint32_t *row = s->px + (size_t)yy * s->W; float v = ((float)yy + 0.5f) / H;
            for (int xx = s->x0; xx < s->x1; xx++) { float fx = (float)xx + 0.5f, fy = (float)yy + 0.5f, r = 8 - 3.5f * v, g = 8 - 3.5f * v, b = 10 - 4 * v, d, f;
                d = sqrtf((fx - 0.06f * W) * (fx - 0.06f * W) + (fy - 1.08f * H) * (fy - 1.08f * H)) / (0.62f * W); if (d < 1) { f = (1 - d) * (1 - d); r += 30 * f; g += 3 * f; b += 5 * f; }
                d = sqrtf((fx - 0.94f * W) * (fx - 0.94f * W) + (fy + 0.10f * H) * (fy + 0.10f * H)) / (0.55f * W); if (d < 1) { f = (1 - d) * (1 - d); r += 7 * f; g += 9 * f; b += 15 * f; }
                row[xx] = px_f(r, g, b, xx, yy); } }
        return;
    }
    fl_panel(s, L.act); fl_panel(s, L.notes); fl_panel(s, L.server);
    fl_hero(m, G, s);
}

/* ---- the title bar */
static void fl_title(HDC m, void *G) {
    RECT lr = L.logo; int lg = lr.right - lr.left, sp = S(2), tx = lr.right + S(11), h = L.title.bottom - L.title.top, w1 = text_w_sp(m, fl_f_title, L"PSO Phoenix", sp);
    EnterCriticalSection(&g_imgcs);
    if (g_logo) GdipDrawImageRectRectI(G, g_logo, lr.left, lr.top, lg, lg, 0, 0, 128, 128, 2, NULL, NULL, NULL);
    LeaveCriticalSection(&g_imgcs);
    gflush(G);
    text_sp(m, fl_f_title, CR(0xFFFFFF), tx, L.title.top, w1 + S(8), h, L"PSO Phoenix", DT_SINGLELINE | DT_VCENTER, sp);
    text_sp(m, fl_f_title, CR(FL_LBL), tx + w1 + S(9), L.title.top, S(130), h, L"LAUNCHER", DT_SINGLELINE | DT_VCENTER, sp);
}
static void fl_winbtn(void *G, RECT r, int id, int kind) {              /* 0 settings, 1 minimise, 2 close */
    float hot = av_hot[id], dn = av_dn[id], x = (float)r.left, y = (float)r.top, w = (float)(r.right - r.left), h = (float)(r.bottom - r.top), cx = x + w * 0.5f, cy = y + h * 0.5f, k = SF(4.5f), lw = SF(1.35f);
    DWORD c = AC(0.60f + 0.40f * hot, 0xFFFFFF);
    if (hot > 0.01f) g_rr(G, x, y, w, h, SF(6), kind == 2 ? AC(hot * (1 - 0.22f * dn), 0xE5262D) : AC((0.085f + 0.06f * dn) * hot, 0xFFFFFF));
    if (kind == 0) { float q = SF(6.5f), o = SF(3.6f);                   /* two sliders */
        g_seg(G, cx - q, cy - o, cx + q, cy - o, c, lw, 1); g_seg(G, cx - q, cy + o, cx + q, cy + o, c, lw, 1);
        g_disc(G, cx + SF(2.6f), cy - o, SF(2.7f), c); g_disc(G, cx - SF(2.6f), cy + o, SF(2.7f), c); }
    else if (kind == 1) g_seg(G, cx - k, cy, cx + k, cy, c, lw, 1);
    else { g_seg(G, cx - k, cy - k, cx + k, cy + k, c, lw, 1); g_seg(G, cx - k, cy + k, cx + k, cy - k, c, lw, 1); }
    fl_focus(G, x, y, w, h, SF(6), av_foc[id]);
}

/* ---- the play bar */
static int fl_busy_on, fl_run_on, fl_bar_on; static float fl_ic_x, fl_ic_y; static DWORD fl_ic_col; static RECT fl_bar;      /* what the per-frame part needs to know */
static void fl_icon(void *G, int icon, float cx, float cy, uint32_t rgb) {
    DWORD c = AC(1, rgb); void *pen;
    if (icon == IC_PLAY) { GpPointF t[3] = { { cx - SF(5.5f), cy - SF(8) }, { cx - SF(5.5f), cy + SF(8) }, { cx + SF(8.5f), cy } }; void *p; GdipCreatePath(0, &p); GdipAddPathPolygon(p, t, 3);
        g_fill(G, p, c); g_line_path(G, p, c, SF(2)); GdipDeletePath(p); }
    else if (icon == IC_INSTALL) { GdipCreatePen1(c, SF(2.3f), 2, &pen); GdipSetPenStartCap(pen, 2); GdipSetPenEndCap(pen, 2);
        GdipDrawLine(G, pen, cx, cy - SF(9), cx, cy + SF(3)); GdipDrawLine(G, pen, cx - SF(5.5f), cy - SF(2.5f), cx, cy + SF(3)); GdipDrawLine(G, pen, cx + SF(5.5f), cy - SF(2.5f), cx, cy + SF(3));
        GdipDrawLine(G, pen, cx - SF(8), cy + SF(8.5f), cx + SF(8), cy + SF(8.5f)); GdipDeletePen(pen); }
    else if (icon == IC_ARROW) draw_update_arrow(G, cx, cy, SF(8), 0, c);
    else if (icon == IC_RUNNING) { g_disc(G, cx, cy, SF(9), AC(0.20f, FL_GOOD)); g_disc(G, cx, cy, SF(4.6f), AC(1, FL_GOOD)); }
}
static void fl_play(HDC m, void *G, Surf *s, const View *v) {
    RECT r = L.play; float hot = v->en ? av_hot[HOT_PLAY] : 0, dn = v->en ? av_dn[HOT_PLAY] : 0;
    float x = (float)r.left, y = (float)r.top + SF(2) * dn, w = (float)(r.right - r.left), h = (float)(r.bottom - r.top), rad = SF(7), k = h * FL_SLANT;
    int go = v->kind == 0, upd = v->kind == 1; uint32_t ink; void *p; (void)m;
    fl_busy_on = fl_run_on = 0;
    if (go || upd) {
        gflush(G);
        sf_rr_soft(s, x + SF(12), y + SF(14), w - SF(34), h - SF(12), SF(8), SF(22) + SF(8) * hot, go ? FL_RED : 0xFFFFFF, (go ? 0.26f : 0.07f) + (go ? 0.22f : 0.07f) * hot - (go ? 0.16f : 0.05f) * dn, 1, 0);
        {   /* the two stripes that run ahead of it: further out under the mouse, pulled in when pressed */
            float g0 = SF(6) + SF(6) * hot - SF(4) * dn, g1 = g0 + SF(9) + SF(6) + SF(4) * hot - SF(3) * dn, sx; uint32_t c = go ? FL_RED : 0xFFFFFF;
            sx = x + w - k + g0; { GpPointF q[4] = { { sx + k, y }, { sx + SF(9) + k, y }, { sx + SF(9), y + h }, { sx, y + h } }; g_poly(G, q, 4, AC(0.46f + 0.26f * hot, c)); }
            sx = x + w - k + g1; { GpPointF q[4] = { { sx + k, y }, { sx + SF(5) + k, y }, { sx + SF(5), y + h }, { sx, y + h } }; g_poly(G, q, 4, AC(0.20f + 0.20f * hot, c)); } }
        p = fl_slab_path(x, y, w, h, rad);
        if (go) g_fill_v(G, p, y, y + h, AC(1, rgb_mix(0xFF4B45, 0xFF6C62, hot)), AC(1, rgb_mix(0xDB2028, 0xEE3B3C, hot)));
        else g_fill_v(G, p, y, y + h, 0xFFFFFFFF, AC(1, rgb_mix(0xD2D2DA, 0xE8E8EE, hot)));
        GdipSetClipPath(G, p, 1); g_rect(G, x, y, w, fl_px(), AC(go ? 0.42f : 1.0f, 0xFFFFFF)); g_rect(G, x, y + h - SF(2), w, SF(2), AC(0.18f, 0x000000));
        if (dn > 0.01f) g_rect(G, x, y, w, h, AC(0.13f * dn, 0x000000));
        GdipResetClip(G); GdipDeletePath(p);
        ink = go ? 0xFFFFFF : 0x0A0A0C;
    } else {
        p = fl_slab_path(x, y, w, h, rad);
        g_fill_v(G, p, y, y + h, AC(1, rgb_mix(0x1B1B20, 0x26262C, hot)), AC(1, rgb_mix(0x131317, 0x1C1C21, hot)));
        g_line_path(G, p, AC(v->en ? 0.24f + 0.30f * hot : 0.09f, 0xFFFFFF), fl_px());
        if (dn > 0.01f) g_fill(G, p, AC(0.20f * dn, 0x000000));
        GdipDeletePath(p);
        ink = v->en ? 0xFFFFFF : v->st == ST_RUNNING ? 0xE4E4EA : 0xB4B4BE;
    }
    {   /* the sign and the word, together in the middle (a long word gets smaller letters) */
        float px = SF(31), avail = w - k - SF(64), tw = type_width(fl_cond, 700, 0, px, v->btn, SF(1.3f)), gx, cy = y + h * 0.5f;
        if (tw > avail && tw > 1) { px *= avail / tw; tw = avail; }
        gx = x + (w - k * 0.5f - (SF(22) + SF(13) + tw)) * 0.5f; if (gx < x + SF(14)) gx = x + SF(14);
        fl_ic_x = gx + SF(11); fl_ic_y = cy; fl_ic_col = AC(1, ink);
        if (v->icon == IC_BUSY) fl_busy_on = 1; else fl_icon(G, v->icon, fl_ic_x, fl_ic_y, ink);
        if (v->icon == IC_RUNNING) fl_run_on = 1;
        type_line(G, fl_cond, 700, 0, px, v->btn, SF(1.3f), gx + SF(22) + SF(13), cy + SF(0.5f), 0, AC(1, ink), AC(1, ink));
    }
    fl_focus(G, x, y, w, h, rad, av_foc[HOT_PLAY]);
}
/* small buttons: kind 0 = a white outline that fills under the mouse; 1 = red (it deletes) */
static void fl_button(HDC m, void *G, RECT b, const wchar_t *label, int en, int id, int kind) {
    float hot = en ? av_hot[id] : 0, dn = en ? av_dn[id] : 0, x = (float)b.left, y = (float)b.top, w = (float)(b.right - b.left), h = (float)(b.bottom - b.top), k = h * FL_SLANT;
    uint32_t c = kind ? FL_RED : 0xFFFFFF, tc = !en ? FL_FAINT : rgb_mix(kind ? 0xFF8078 : 0xFFFFFF, kind ? 0xFFFFFF : 0x0A0A0C, hot); void *p = fl_slab_path(x, y, w, h, SF(4));
    if (hot > 0.01f) g_fill(G, p, AC(hot * (1 - 0.16f * dn), c));
    g_line_path(G, p, AC(en ? 0.36f + 0.34f * hot : 0.10f, c), SF(1.2f)); GdipDeletePath(p);
    gflush(G); text_sp(m, fl_f_btn, CR(tc), b.left, b.top - S(1), b.right - b.left - (int)(k * 0.5f), b.bottom - b.top, label, DT_CENTER | DT_VCENTER | DT_SINGLELINE, S(1));
    fl_focus(G, x, y, w, h, SF(4), av_foc[id]);
}
static void fl_action(HDC m, void *G, Surf *s, const View *v) {
    RECT a = L.act; int cy = (a.top + a.bottom) / 2, sx = L.play.right + S(46), right = a.right - S(262) - S(26), lsp = S(2);
    fl_play(m, G, s, v); fl_bar_on = 0;
    if (v->mode == 1) {                                                  /* the download: how far in big numbers, what has come in, how fast, the bar */
        int bx = sx + S(96), bw = right - bx, by = cy + S(5), bh = S(6); if (bw > S(540)) bw = S(540);
        type_line(G, fl_cond, 700, 0, SF(40), v->pct, SF(0.5f), (float)sx, (float)cy + SF(1), 0, 0xFFFFFFFF, 0xFFDADAE0);
        if (bw > S(60)) {
            fl_tab(G, (float)bx, (float)by, (float)bw, (float)bh, AC(0.11f, 0xFFFFFF));
            gflush(G);
            text(m, fl_f_small, CR(0xD4D4DA), bx + S(2), cy - S(22), bw, S(18), v->amt, DT_SINGLELINE);
            text(m, fl_f_small, CR(FL_DIM), bx, cy - S(22), bw, S(18), v->sp[0] ? v->sp : (v->st == ST_DOWNLOADING ? L"" : L"Paused"), DT_SINGLELINE | DT_RIGHT);
            SetRect(&fl_bar, bx, by, bx + bw, by + bh); fl_bar_on = 1; }
    } else if (v->mode == 2) {                                           /* before the first install: where the game will go, and a button to choose another place */
        int ix = sx, iy = cy - S(10), tx = sx + S(36), tw = L.change.left - S(18) - tx; DWORD c = AC(0.78f, 0xFFFFFF); void *pen, *p; const wchar_t *lbl = v->loc;
        GdipCreatePen1(c, SF(1.5f), 2, &pen); GdipSetPenLineJoin(pen, 2);
        p = rrp((float)ix, (float)iy + SF(4), SF(24), SF(16), SF(2.5f)); GdipDrawPath(G, pen, p); GdipDeletePath(p);
        GdipDrawLine(G, pen, (float)ix + SF(2), (float)iy + SF(4), (float)ix + SF(2), (float)iy + SF(1)); GdipDrawLine(G, pen, (float)ix + SF(2), (float)iy + SF(1), (float)ix + SF(9), (float)iy + SF(1)); GdipDrawLine(G, pen, (float)ix + SF(9), (float)iy + SF(1), (float)ix + SF(12), (float)iy + SF(4));
        GdipDeletePen(pen); gflush(G);
        if (text_w_sp(m, fl_f_lbl, lbl, lsp) > tw) lbl = L"INSTALL LOCATION";
        if (text_w_sp(m, fl_f_lbl, lbl, lsp) > tw) lbl = L"LOCATION";
        text_sp(m, fl_f_lbl, CR(FL_LBL), tx, cy - S(21), tw, S(18), lbl, DT_SINGLELINE | DT_END_ELLIPSIS, lsp);
        text(m, fl_f_name, CR(0xFFFFFF), tx, cy - S(3), tw, S(24), g_game, DT_SINGLELINE | DT_PATH_ELLIPSIS);
        fl_button(m, G, L.change, L"CHANGE", v->can_change, HOT_CHANGE, 0);
    } else {                                                             /* last played and play time */
        const wchar_t *lbl[2] = { L"LAST PLAYED", L"PLAY TIME" }, *val[2] = { v->last, v->hours }; int x = sx;
        for (int i = 0; i < 2; i++) { int wl = text_w_sp(m, fl_f_lbl, lbl[i], lsp), wv = text_w(m, fl_f_val, val[i]), wc = imax(wl, wv);
            if (x + wc > right) break;
            if (i) fl_sep(G, (float)(x - S(26)), (float)(cy - S(19)), SF(38));
            gflush(G);
            text_sp(m, fl_f_lbl, CR(FL_LBL), x, cy - S(22), wl + S(8), S(18), lbl[i], DT_SINGLELINE, lsp);
            text(m, fl_f_val, CR(0xFFFFFF), x, cy - S(5), wv + S(8), S(30), val[i], DT_SINGLELINE);
            x += wc + S(52); }
    }
    {   /* the Steam account */
        int ax = a.right - S(262) + S(14), av = S(44), ay = cy - av / 2, tx = ax + av + S(13), tw = a.right - S(16) - tx;
        fl_sep(G, (float)(a.right - S(262) - S(8)), (float)(cy - S(21)), SF(42));
        if (v->steam) {
            void *clip = rrp((float)ax, (float)ay, (float)av, (float)av, SF(6)); wchar_t ini[2] = { (wchar_t)towupper(v->name[0]), 0 };
            g_fill_v(G, clip, (float)ay, (float)(ay + av), 0xFF26262C, 0xFF18181C);
            if (!g_avatar) { gflush(G); text(m, fl_f_h2, CR(0x9A9AA5), ax, ay, av, av, ini, DT_CENTER | DT_VCENTER | DT_SINGLELINE); }
            GdipSetClipPath(G, clip, 0); avatar_draw(G, ax, ay, av); GdipResetClip(G); GdipDeletePath(clip);
            g_rr_line(G, (float)ax - SF(1), (float)ay - SF(1), (float)av + SF(2), (float)av + SF(2), SF(7), AC(0.20f, 0xFFFFFF), fl_px());
            g_disc(G, (float)tx + SF(3.5f), (float)ay + SF(33), SF(3.2f), AC(1, FL_GOOD));
            gflush(G);
            text(m, fl_f_name, CR(0xFFFFFF), tx, ay + S(1), tw, S(22), v->name, DT_SINGLELINE | DT_END_ELLIPSIS);
            text(m, fl_f_small, CR(FL_DIM), tx + S(13), ay + S(24), tw - S(13), S(18), v->acct2, DT_SINGLELINE | DT_END_ELLIPSIS);
        } else {
            float hx = (float)ax + (float)av * 0.5f, hy = (float)cy;       /* nobody there: an empty head and shoulders */
            g_rr_line(G, (float)ax, (float)ay, (float)av, (float)av, SF(6), AC(0.14f, 0xFFFFFF), fl_px());
            g_ring(G, hx, hy - SF(5), SF(5.5f), AC(0.42f, 0xFFFFFF), SF(1.5f)); g_arc(G, hx, hy + SF(15), SF(11), 205, 130, AC(0.42f, 0xFFFFFF), SF(1.5f), 1);
            gflush(G);
            text(m, fl_f_name, CR(FL_DIM), tx, ay + S(1), tw, S(22), L"Steam not found", DT_SINGLELINE | DT_END_ELLIPSIS);
            text(m, fl_f_small, CR(FL_FAINT), tx, ay + S(24), tw, S(18), L"Open Steam to see your stats", DT_SINGLELINE | DT_END_ELLIPSIS);
        }
    }
}

/* ---- patch notes and the server card */
static void fl_head(HDC m, void *G, RECT r, const wchar_t *label) {      /* a panel's heading: a red tab and small spread capitals */
    fl_tab(G, (float)(r.left + S(20)), (float)(r.top + S(18)), SF(4.5f), SF(12), AC(1, FL_RED)); gflush(G);
    text_sp(m, fl_f_lbl, CR(0xE2E2E8), r.left + S(34), r.top + S(14), S(220), S(20), label, DT_SINGLELINE | DT_VCENTER, S(2));
}
static void fl_tag(HDC m, void *G, int right, int top, const wchar_t *s, uint32_t rgb, int dotted) {      /* a small leaning frame with a word in it, ending at right */
    int sp = S(1), tw = text_w_sp(m, fl_f_lbl, s, sp), lead = dotted ? S(12) : 0, w = tw + S(20) + lead, h = S(22), x = right - w; float k = (float)h * FL_SLANT;
    GpPointF q[4] = { { (float)x + k, (float)top }, { (float)(x + w) + k, (float)top }, { (float)(x + w), (float)(top + h) }, { (float)x, (float)(top + h) } }; void *p;
    GdipCreatePath(0, &p); GdipAddPathPolygon(p, q, 4); g_fill(G, p, AC(0.07f, rgb)); g_line_path(G, p, AC(0.36f, rgb), fl_px()); GdipDeletePath(p);
    if (dotted) g_disc(G, (float)x + SF(13) + k * 0.5f, (float)top + (float)h * 0.5f, SF(3), AC(1, rgb));
    gflush(G); text_sp(m, fl_f_lbl, CR(rgb), x + S(10) + lead + (int)(k * 0.5f), top, tw + S(8), h, s, DT_SINGLELINE | DT_VCENTER, sp);
}
static void fl_note_tick(void *G, int x, int y, int lh) { fl_tab(G, (float)x + SF(1), (float)y + (float)lh * 0.5f - SF(4.5f), SF(3.5f), SF(9), AC(1, FL_RED)); }
static void fl_notes(HDC m, void *G, Surf *s, const View *v) {
    RECT n = L.notes, b = L.ntext; int bw = b.right - b.left, bh = b.bottom - b.top;
    fl_head(m, G, n, L"PATCH NOTES");
    if (v->ver) fl_tag(m, G, n.right - S(18) - S(4), n.top + S(13), v->vtxt, 0xB9B9C4, 0);
    g_rect(G, (float)(n.left + S(20)), (float)(n.top + S(44)), (float)(n.right - n.left - S(40)), fl_px(), AC(0.065f, 0xFFFFFF));
    if (bh < S(30) || bw < S(80)) return;
    if (v->empty) {                                                      /* nothing to read: say so, or - while the server hasn't answered yet - show where the text will be */
        gflush(G);
        if (v->loading) { static const int wd[4] = { 46, 78, 64, 70 }; for (int i = 0; i < 4 && S(8) + i * S(24) + S(12) < bh; i++) sf_rr(s, (float)b.left, (float)(b.top + S(6) + i * S(24)), (float)bw * (float)wd[i] / 100.0f, i ? SF(9) : SF(13), SF(3), 0xFFFFFF, i ? 0.045f : 0.075f); }
        else { int cy = b.top + bh / 2 - S(8); float cx = (float)(b.left + bw / 2), iy = (float)cy - SF(30); void *p = rrp(cx - SF(13), iy - SF(16), SF(26), SF(32), SF(3));
            g_line_path(G, p, AC(0.30f, 0xFFFFFF), SF(1.5f)); GdipDeletePath(p);
            for (int i = 0; i < 3; i++) g_seg(G, cx - SF(7), iy - SF(7) + SF(7) * (float)i, cx + (i == 2 ? SF(2) : SF(7)), iy - SF(7) + SF(7) * (float)i, AC(0.30f, 0xFFFFFF), SF(1.5f), 1);
            gflush(G);
            text(m, fl_f_name, CR(0xD8D8DE), b.left, cy + S(2), bw, S(22), L"No patch notes yet", DT_CENTER | DT_SINGLELINE);
            text(m, fl_f_small, CR(FL_LBL), b.left, cy + S(25), bw, S(18), L"They show up here with the next update.", DT_CENTER | DT_SINGLELINE | DT_END_ELLIPSIS); }
        return; }
    {   NoteStyle ns = { fl_f_h2, fl_f_body, CR(0xFFFFFF), CR(0xC6C6CE), S(12), S(6), S(10), S(18), fl_note_tick }; int maxs = notes_box(m, G, &ns, b), pos, len;
        gflush(G); notes_fades(s, b, maxs, S(26));
        if (notes_thumb(maxs, b.top, bh, S(28), &pos, &len)) sf_rr(s, (float)(n.right - S(12)), (float)pos, SF(3), (float)len, SF(1.5f), 0xFFFFFF, 0.13f + 0.30f * av_thumb); }
}
/* a small pitch seen from above, in thin lines; the dots on it (one for every player in a match) are drawn per frame */
static int fl_mp_on; static float fl_mp_x, fl_mp_y, fl_mp_w, fl_mp_h;
static void fl_minipitch(void *G, float x, float y, float w, float h) {
    DWORD c = AC(0.125f, 0xFFFFFF); float lw = fl_px(), cx = floorf(x + w * 0.5f), cy = y + h * 0.5f, bw = floorf(w * 0.15f), bh = floorf(h * 0.58f), gw = floorf(w * 0.055f), gh = floorf(h * 0.27f);
    g_rr(G, x, y, w, h, SF(5), AC(0.028f, 0xFFFFFF)); g_rr_line(G, x, y, w, h, SF(5), c, lw);
    g_rect(G, cx, y + lw, lw, h - 2 * lw, c); g_ring(G, cx + lw * 0.5f, cy, h * 0.17f, c, lw); g_disc(G, cx + lw * 0.5f, cy, SF(1.6f), c);
    for (int k = 0; k < 2; k++) {                                        /* the two areas, each with its small box */
        float by = floorf(cy - bh * 0.5f), gy = floorf(cy - gh * 0.5f), bx = k ? x + w - lw - bw : x + lw, gx = k ? x + w - lw - gw : x + lw;
        g_rect(G, bx, by, bw, lw, c); g_rect(G, bx, by + bh - lw, bw, lw, c); g_rect(G, k ? bx : bx + bw - lw, by + lw, lw, bh - 2 * lw, c);
        g_rect(G, gx, gy, gw, lw, c); g_rect(G, gx, gy + gh - lw, gw, lw, c); g_rect(G, k ? gx : gx + gw - lw, gy + lw, lw, gh - 2 * lw, c); }
}
static void fl_server(HDC m, void *G, const View *v) {
    RECT s = L.server; int sw = s.right - s.left, sh = s.bottom - s.top, half = (sw - S(44)) / 2; uint32_t sc = v->conn ? FL_WARN : v->on ? FL_GOOD : FL_BAD;
    static const wchar_t *lbl[2] = { L"LOBBIES OPEN", L"IN MATCHES" };
    fl_head(m, G, s, L"SERVER");
    fl_tag(m, G, s.right - S(18) - S(4), s.top + S(13), v->srv, sc, 1);
    g_rect(G, (float)(s.left + S(20)), (float)(s.top + S(44)), (float)(sw - S(40)), fl_px(), AC(0.065f, 0xFFFFFF));
    for (int i = 0; i < 2; i++) { int tx = s.left + S(22) + i * half; int known = v->num[i][0] != 0x2014;
        if (i) fl_sep(G, (float)(tx - S(32)), (float)(s.top + S(60)), SF(62));
        if (known) type_line(G, fl_cond, 700, 0, SF(54), v->num[i], 0, (float)tx, (float)(s.top + S(81)), 0, 0xFFFFFFFF, 0xFFD6D6DE);
        else fl_tab(G, (float)tx, (float)(s.top + S(78)), SF(24), SF(6), AC(0.20f, 0xFFFFFF));      /* (not known yet: a quiet dash) */
        gflush(G); text_sp(m, fl_f_lbl, CR(FL_LBL), tx, s.top + S(108), half - S(18), S(18), lbl[i], DT_SINGLELINE | DT_END_ELLIPSIS, S(1)); }
    if (sh >= S(178)) {                                                  /* where things stand, in a sentence */
        int y0 = s.top + S(140), ok = v->on && v->st != ST_ERROR; uint32_t dc = v->conn || v->st == ST_CHECKING || v->st == ST_WAITING ? FL_WARN : ok ? FL_GOOD : FL_BAD;
        g_rect(G, (float)(s.left + S(20)), (float)(y0 - S(9)), (float)(sw - S(40)), fl_px(), AC(0.065f, 0xFFFFFF));
        g_disc(G, (float)(s.left + S(26)), (float)(y0 + S(9)), SF(3.2f), AC(1, dc)); gflush(G);
        { RECT rc = { s.left + S(38), y0, s.right - S(20), s.bottom - S(12) }; int lh, lines, need, py, ph, pw; TEXTMETRICW tm; SelectObject(m, fl_f_small); GetTextMetricsW(m, &tm); lh = tm.tmHeight;
          need = (text_h(m, fl_f_small, v->status, rc.right - rc.left) + lh - 1) / lh; lines = imax(1, (rc.bottom - rc.top) / lh); if (lines > need) lines = imax(1, need);
          if (lines > 3 && sh >= S(300)) lines = 3;                        /* (a tall card keeps room for the small pitch) */
          rc.bottom = rc.top + lines * lh; SelectObject(m, fl_f_small); SetTextColor(m, CR(0xBDBDC6)); DrawTextW(m, v->status, -1, &rc, DT_WORDBREAK | DT_EDITCONTROL | DT_END_ELLIPSIS | DT_NOPREFIX);
          py = rc.bottom + S(40); ph = s.bottom - S(20) - py; pw = sw - S(40); fl_mp_on = 0;
          if (ph >= S(70) && v->on) {                                    /* who is on the pitch right now */
              if (ph > pw * 60 / 100) ph = pw * 60 / 100; else if (ph < pw * 34 / 100) pw = ph * 100 / 34;
              g_rect(G, (float)(s.left + S(20)), (float)(rc.bottom + S(12)), (float)(sw - S(40)), fl_px(), AC(0.065f, 0xFFFFFF)); gflush(G);
              text_sp(m, fl_f_lbl, CR(FL_LBL), s.left + S(20), py - S(21), sw - S(40), S(18), L"ON THE PITCH NOW", DT_SINGLELINE | DT_END_ELLIPSIS, S(1));
              fl_mp_x = (float)(s.left + S(20)); fl_mp_y = (float)py; fl_mp_w = (float)pw; fl_mp_h = (float)ph; fl_mp_on = 1;
              fl_minipitch(G, fl_mp_x, fl_mp_y, fl_mp_w, fl_mp_h); } }
    } else fl_mp_on = 0;
}
static void fl_paint(HDC m, void *G, Surf *s, const RECT *clip) {
    View v; view_get(&v);
    if (hits(&L.part[0], clip)) { fl_title(m, G); fl_winbtn(G, L.gear, HOT_GEAR, 0); fl_winbtn(G, L.bmin, HOT_MIN, 1); fl_winbtn(G, L.bclose, HOT_CLOSE, 2); }
    if (hits(&L.part[1], clip) && fl_art_on && fl_hello_on && v.steam && v.name[0]) { wchar_t t[120]; swprintf(t, 120, L"Welcome back, %.40ls.", v.name);
        gflush(G); text(m, fl_f_body, CR(0xC4C4CC), fl_hello_x, fl_hello_y, fl_hello_w, S(20), t, DT_SINGLELINE | DT_END_ELLIPSIS); }
    if (hits(&L.part[2], clip)) fl_action(m, G, s, &v);
    if (hits(&L.part[3], clip)) fl_notes(m, G, s, &v);
    if (hits(&L.part[4], clip)) fl_server(m, G, &v);
}

/* ---- Settings */
static void fl_toggle(void *G, RECT r, float on, int id) {              /* a flat switch with a square knob */
    float hot = av_hot[id], x = (float)r.left, y = (float)r.top, w = (float)(r.right - r.left), h = (float)(r.bottom - r.top), ks = h - SF(8), kx = x + SF(4) + on * (w - SF(8) - ks);
    g_rr(G, x, y, w, h, SF(5), AC(1, rgb_mix(rgb_mix(0x25252B, 0x34343B, hot), rgb_mix(FL_RED, 0xFF5C56, hot), on)));
    g_rr_line(G, x, y, w, h, SF(5), AC(0.10f * (1 - on), 0xFFFFFF), fl_px());
    g_rr(G, kx, y + SF(5), ks, ks, SF(3), AC(0.25f, 0x000000)); g_rr(G, kx, y + SF(4), ks, ks, SF(3), AC(1, rgb_mix(0x8E8E99, 0xFFFFFF, on)));
    fl_focus(G, x, y, w, h, SF(5), av_foc[id]);
}
static void fl_pick(void *G, RECT r, int i) {                            /* a look in the picker: its small sign; the one in use has a red frame */
    float sel = av_sel[i], hot = av_hot[HOT_THEME + i], dn = av_dn[HOT_THEME + i], foc = av_foc[HOT_THEME + i], lift = floorf(SF(2) * hot * (1 - dn) + 0.5f);
    float x = (float)r.left, y = (float)r.top - lift, w = (float)(r.right - r.left); void *p; RECT q = { r.left, r.top - (int)lift, r.right, r.bottom - (int)lift };
    g_rr(G, x, y + SF(3) + lift, w, w, SF(7), AC(0.40f, 0x000000));
    p = rrp(x, y, w, w, SF(7)); GdipSetClipPath(G, p, 0); THEMES[i].skin->chip(G, q); GdipResetClip(G); GdipDeletePath(p);
    g_rr_line(G, x, y, w, w, SF(7), AC(0.20f + 0.25f * hot, 0xFFFFFF), fl_px());
    if (sel > 0.01f) g_rr_line(G, x - SF(3.5f), y - SF(3.5f), w + SF(7), w + SF(7), SF(10), AC(sel, FL_RED), SF(2));
    if (foc > 0.01f) g_rr_line(G, x - SF(7), y - SF(7), w + SF(14), w + SF(14), SF(13), AC(0.9f * foc, 0xFFFFFF), SF(1.6f));
}
static void fl_settings(HDC m, void *G, Surf *s) {
    RECT c = L.set; float x = (float)c.left, y = (float)c.top, w = (float)(c.right - c.left), h = (float)(c.bottom - c.top), rad = SF(12);
    int lx = c.left + S(24), rw = c.right - c.left - S(48), top = c.top + S(60), row = L.srow; View v; view_get(&v);
    gflush(G);
    sf_rr_soft(s, x, y + SF(10), w, h, rad, SF(30), 0x000000, 0.62f, 0, 0);
    sf_rr_g(s, x, y, w, h, rad, 0x141418, 0x0C0C0F, 1, 1, 0); sf_rr_line(s, x, y, w, h, rad, fl_px(), 0xFFFFFF, 0.16f, 0.06f);
    fl_tab(G, (float)lx, (float)(c.top + S(24)), SF(4.5f), SF(12), AC(1, FL_RED)); gflush(G);
    text_sp(m, fl_f_lbl, CR(0xE2E2E8), lx + S(14), c.top + S(20), S(200), S(20), L"SETTINGS", DT_SINGLELINE | DT_VCENTER, S(2));
    fl_winbtn(G, L.sclose, HOT_SCLOSE, 3);
    for (int i = 0; i <= 5; i++) g_rect(G, (float)lx, (float)(top + i * row), (float)rw, fl_px(), AC(0.065f, 0xFFFFFF));
    gflush(G);
    for (int i = 0; i < 2; i++) { int ty = top + i * row, tw = L.tog[i].left - S(20) - lx;
        text(m, fl_f_name, CR(0xFFFFFF), lx, ty + S(14), tw, S(22), SET_T[i], DT_SINGLELINE | DT_END_ELLIPSIS);
        text(m, fl_f_small, CR(FL_DIM), lx, ty + S(37), tw, S(32), SET_S[i], DT_WORDBREAK | DT_END_ELLIPSIS | DT_EDITCONTROL);
        fl_toggle(G, L.tog[i], av_tog[i], i ? HOT_TOG2 : HOT_TOG1); gflush(G); }
    {   int ty = top + 2 * row, tw = L.sw[0].left - S(20) - lx, show = theme_shown(); wchar_t line[96]; swprintf(line, 96, L"%ls  \x2022  %ls", THEMES[show].name, THEMES[show].about);
        text(m, fl_f_name, CR(0xFFFFFF), lx, ty + S(14), tw, S(22), L"Theme", DT_SINGLELINE);
        text(m, fl_f_small, CR(FL_DIM), lx, ty + S(37), tw, S(32), line, DT_WORDBREAK | DT_END_ELLIPSIS | DT_EDITCONTROL);
        for (int i = 0; i < NTHEMES; i++) fl_pick(G, L.sw[i], i); gflush(G); }
    {   int ty = top + 3 * row, tw = L.sfolder.left - S(20) - lx;
        text(m, fl_f_name, CR(0xFFFFFF), lx, ty + S(14), tw, S(22), L"Game folder", DT_SINGLELINE);
        text(m, fl_f_small, CR(FL_DIM), lx, ty + S(37), tw, S(18), g_game, DT_SINGLELINE | DT_PATH_ELLIPSIS);
        fl_button(m, G, L.sfolder, L"OPEN", v.have_dir, HOT_SFOLDER, 0); }
    {   int ty = top + 4 * row, tw = L.sunin.left - S(20) - lx;
        text(m, fl_f_name, CR(0xFFFFFF), lx, ty + S(14), tw, S(22), L"Uninstall the game", DT_SINGLELINE);
        text(m, fl_f_small, CR(FL_DIM), lx, ty + S(37), tw, S(32), v.unin_sub, DT_WORDBREAK | DT_END_ELLIPSIS | DT_EDITCONTROL);
        fl_button(m, G, L.sunin, L"UNINSTALL", v.can_unin, HOT_SUNIN, 1); }
    text(m, fl_f_small, CR(FL_FAINT), lx, c.bottom - S(33), rw, S(18), v.foot, DT_SINGLELINE | DT_END_ELLIPSIS);
}

/* ---- per frame: the lamps breathe, dust drifts in their light, now and then a light passes over the picture; the busy
   sign turns, the download bar fills, a ring leaves the main button when it is pressed */
static void fl_fx(HDC m, Surf *s, float fade) {
    double now = now_s(); void *G = NULL;
    if (fade > 0.004f && fl_art_on && fl_hh > 8) {
        Surf h = *s; RECT hr = L.hero; float t = (float)g_amb_t, W = (float)(hr.right - hr.left), H = fl_hh, rad = SF(10);
        h.x0 = imax(s->x0, hr.left + 1); h.x1 = imin(s->x1, hr.right - 1); h.y0 = imax(s->y0, hr.top + 1); h.y1 = imin(s->y1, hr.bottom - 1);
        for (int i = 0; i < 4; i++) { float br = 0.5f + 0.5f * sinf(t * 0.62f + (float)i * 1.9f); sf_glow(&h, fl_lampx[i], fl_lampy, H * (0.25f + 0.07f * br), 0xBFD4FF, (0.030f + 0.050f * br) * fade * fl_lampk[i]); }
        for (int i = 0; i < 24; i++) { float a = sc_hash(i, 3), b = sc_hash(i, 7), c = sc_hash(i, 13), sp = 0.010f + 0.022f * c, fx = a + t * sp * 0.55f, fy = b - t * sp * 0.20f;      /* dust */
            float px = (float)hr.left + (0.30f + 0.66f * (fx - floorf(fx))) * W, py = (float)hr.top + (0.06f + 0.50f * (fy - floorf(fy))) * H, tw = 0.5f + 0.5f * sinf(t * (0.5f + c) + a * 6.28f);
            sf_glow(&h, px, py, SF(1.8f) + SF(2.2f) * c, 0xDCE6FF, (0.05f + 0.13f * tw) * fade); }
        {   float ph = (float)fmod(g_amb_t, 13.0) / 2.2f;                   /* the passing light */
            if (ph < 1.0f) { float e = ease_io(ph), band = SF(70), cx = (float)hr.left - band * 2 + (W + band * 4) * e, k0 = 0.05f * fade * sinf(ph * 3.14159f);
                float rcx = (float)hr.left + W * 0.5f, rcy = (float)hr.top + H * 0.5f;
                for (int yy = h.y0; yy < h.y1; yy++) { uint32_t *row = h.px + (size_t)yy * h.W; float off = (float)(hr.bottom - yy) * FL_SLANT * 2.0f; int xa = imax(h.x0, (int)(cx + off - band)), xb = imin(h.x1, (int)(cx + off + band) + 1);
                    for (int xx = xa; xx < xb; xx++) { float d = fabsf((float)xx + 0.5f - cx - off) / band, k = (1 - d) * (1 - d) * k0; int v2;
                        if ((xx < hr.left + (int)rad || xx >= hr.right - (int)rad) && (yy < hr.top + (int)rad || yy >= hr.bottom - (int)rad) && sd_rr((float)xx + 0.5f, (float)yy + 0.5f, rcx, rcy, W * 0.5f, H * 0.5f, rad) > -0.5f) continue;
                        v2 = (int)(255.0f * k); if (v2 > 0) px_plus(row + xx, v2, v2, v2); } } } }
    }
    if (fl_mp_on && fade > 0.004f) {                                     /* one dot for every player in a match, red against white, never quite still */
        static const float ux[11] = { 0.44f, 0.31f, 0.19f, 0.06f, 0.42f, 0.33f, 0.17f, 0.30f, 0.36f, 0.20f, 0.21f }, uy[11] = { 0.38f, 0.56f, 0.40f, 0.50f, 0.66f, 0.30f, 0.64f, 0.84f, 0.12f, 0.16f, 0.86f };
        float t = (float)g_amb_t, n = av_num[1] < 0 ? 0 : av_num[1]; if (n > 22) n = 22;
        for (int i = 0; i < 22; i++) { float a = clamp01(n - (float)i) * fade, h1 = sc_hash(i, 41), h2 = sc_hash(i, 77), x, y; int away = i & 1, k = i >> 1; if (a <= 0.01f) break;
            x = fl_mp_x + fl_mp_w * (away ? 1.0f - ux[k] : ux[k]) + SF(3.0f) * sinf(t * (0.35f + 0.40f * h1) + h2 * 6.28f);
            y = fl_mp_y + fl_mp_h * (away ? 1.0f - uy[k] : uy[k]) + SF(2.4f) * sinf(t * (0.30f + 0.40f * h2) + h1 * 6.28f);
            sf_glow(s, x, y, SF(8), away ? 0xFFFFFF : FL_RED, 0.15f * a); sf_disc(s, x, y, SF(2.7f), 0, away ? 0xF2F2F6 : FL_RED, a); }
    }
    if (!g_fx_dyn) return;
    if (fl_bar_on && av_prog > 0.0005f) {                                /* the bar: red from the left, a light running along it, a glow at its head */
        float bx = (float)fl_bar.left, by = (float)fl_bar.top, bw = (float)(fl_bar.right - fl_bar.left), bh = (float)(fl_bar.bottom - fl_bar.top), fw = bw * av_prog, k = bh * FL_SLANT; void *p;
        if (fw < bh) fw = bh;
        sf_glow(s, bx + fw, by + bh * 0.5f, SF(15), FL_RED, 0.42f);
        G = graphics_on(m);
        { GpPointF q[4] = { { bx + k, by }, { bx + fw + k, by }, { bx + fw, by + bh }, { bx, by + bh } }; GdipCreatePath(0, &p); GdipAddPathPolygon(p, q, 4); g_fill_h(G, p, bx, bx + fw, AC(1, 0xE0262C), AC(1, 0xFF5A52)); }
        if (g_motion && g_state == ST_DOWNLOADING) { float ph = (float)fmod(now * 0.62, 1.0), sx = bx - SF(40) + (fw + SF(80)) * ph;
            GdipSetClipPath(G, p, 0); fl_tab(G, sx, by, SF(22), bh, AC(0.40f, 0xFFFFFF)); GdipResetClip(G); }
        GdipDeletePath(p);
    }
    if (fl_busy_on && spinning()) { if (!G) G = graphics_on(m);
        g_ring(G, fl_ic_x, fl_ic_y, SF(8), (fl_ic_col & 0xFFFFFF) | 0x38000000, SF(2.2f)); g_arc(G, fl_ic_x, fl_ic_y, SF(8), g_spin, 105, fl_ic_col, SF(2.2f), 1); }
    else if (fl_busy_on) { if (!G) G = graphics_on(m); draw_update_arrow(G, fl_ic_x, fl_ic_y, SF(8), 0, fl_ic_col); }
    if (fl_run_on && g_motion) { float ph = (float)fmod(now, 2.2) / 2.2f; if (!G) G = graphics_on(m);
        g_ring(G, fl_ic_x, fl_ic_y, SF(5) + SF(11) * ease_out(ph), AC(0.55f * (1 - ph) * (1 - ph), FL_GOOD), SF(1.5f)); }
    if (g_motion && now - g_pulse_t0 >= 0 && now - g_pulse_t0 < 0.55) {  /* pressed: a ring leaves the button */
        float ph = (float)((now - g_pulse_t0) / 0.55), e = ease_out(ph), o = SF(3) + SF(20) * e; RECT r = L.play; if (!G) G = graphics_on(m);
        g_rr_line(G, (float)r.left - o, (float)r.top - o, (float)(r.right - r.left) + 2 * o, (float)(r.bottom - r.top) + 2 * o, SF(7) + o, AC(0.50f * (1 - ph) * (1 - ph), 0xFF6A60), SF(2)); }
    if (G) { gflush(G); GdipDeleteGraphics(G); }
}
/* this look as a small sign: three lamps in the night over a red slope */
static void fl_chip(void *G, RECT r) {
    if (look_pic(G, r, T_FLOOD)) return;      /* build 39: a piece of this look's own picture; below, the sign of the builds before, if the picture is not there */
    float x = (float)r.left, y = (float)r.top, w = (float)(r.right - r.left), h = (float)(r.bottom - r.top), u = w / 28.0f; void *p = rrp(x, y, w, h, 0);
    g_fill_v(G, p, y, y + h, 0xFF191920, 0xFF050506); GdipDeletePath(p);
    for (int i = 0; i < 3; i++) { float cx = x + (7.0f + 7.0f * (float)i) * u, cy = y + 8.6f * u; g_disc(G, cx, cy, 4.8f * u, AC(0.14f, 0xBFD4FF)); g_disc(G, cx, cy, 2.7f * u, AC(0.30f, 0xDCE6FF)); g_disc(G, cx, cy, 1.4f * u, 0xFFFFFFFF); }
    { GpPointF q[4] = { { x, y + 21.0f * u }, { x + w, y + 15.0f * u }, { x + w, y + h }, { x, y + h } }; g_poly(G, q, 4, AC(1, FL_RED)); }
}
static const Skin SK_FLOOD = { fl_fonts, fl_layout, fl_backdrop, fl_paint, fl_settings, fl_fx, fl_chip, 30.0f, 0 };
