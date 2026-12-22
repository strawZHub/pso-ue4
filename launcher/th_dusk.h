/* th_dusk.h - build 35, the look "Dusk": the last light over the stadium.
 * The arrangement is the one players know (title bar, picture panel, play bar, patch notes beside the server card), on
 * flat dark panels - neutral, with only a breath of plum - each with one hairline and a soft shadow. The picture is worked
 * out by the launcher itself, pixel by pixel: the far stand and its roof against an evening sky - deep violet at the top,
 * rose and orange down at the roof - the sun going down behind it, long bands of cloud lit from below, the floodlight masts
 * in silhouette with their lamps just coming on, and the pitch catching the low golden light between the stands' long
 * shadows. One accent, amber, and little of it: the main button, what is switched on or chosen, one thin line under the
 * headline, the small bar in front of a heading. The main button alone has a shape of its own (two corners cut off);
 * everything else is a plain box with one small radius. The big letters are tall, narrow capitals (Bahnschrift Condensed)
 * leaning a little forward, in plain white.
 * What moves (60 times a second, calmly) is inside the picture: the sun's glow breathes, thin rays turn slowly, clouds drift
 * across at different speeds and pass behind the masts, dust floats in the light, the lamps shimmer, now and then a few
 * birds cross far away; the mouse moves the light a little. On the main button a light passes once when the mouse arrives. */
enum { DK_INK = 0xF8F3EF, DK_DIM = 0xC6BBBB, DK_LBL = 0x9B8F94, DK_FAINT = 0x776C72, DK_BODY = 0xD8CFCD,      /* text; second lines; small labels; switched off; the notes */
       DK_AMBER = 0xFFC56B, DK_MARK = 0xDBA65C, DK_DARK = 0x1E1208, DK_CREAM = 0xFFF0C8, DK_NIGHT = 0x0F0716, DK_EDGE = 0xFFF1E6,      /* the accent; the same, quieter (small marks); letters on it; the keyboard's line; the picture's silhouettes; hairlines */
       DK_GOOD = 0x7BE495, DK_WARN = 0xFFD166, DK_BAD = 0xFF5D6C };
#define DK_LEAN 0.13f                                                    /* how far the big letters lean forward */
#define DK_R SF(6)                                                       /* the one radius of panels */
#define DK_r SF(3)                                                       /* ... and of small things */
int WINAPI GdipSetLinePresetBlend(void *, const DWORD *, const float *, INT);
static HFONT dk_f_lbl, dk_f_val, dk_f_body, dk_f_small, dk_f_h2, dk_f_title, dk_f_name, dk_f_btn;
static const wchar_t *dk_cond = L"Bahnschrift Condensed", *dk_semi = L"Bahnschrift SemiCondensed";
static void dk_fonts(void) {
    static int looked; HFONT *all[] = { &dk_f_lbl, &dk_f_val, &dk_f_body, &dk_f_small, &dk_f_h2, &dk_f_title, &dk_f_name, &dk_f_btn };
    if (!looked) { looked = 1; dk_cond = font_pick(L"Bahnschrift Condensed", L"Arial Narrow", f_disp(1)); dk_semi = font_pick(L"Bahnschrift SemiCondensed", L"Bahnschrift", F_BODY); }
    for (unsigned i = 0; i < sizeof all / sizeof *all; i++) if (*all[i]) DeleteObject(*all[i]);
    dk_f_lbl = mkfont(12, 500, dk_semi); dk_f_title = mkfont(14, 700, dk_semi); dk_f_h2 = mkfont(20, 600, dk_semi); dk_f_btn = mkfont(13, 700, dk_semi);
    dk_f_val = mkfont(21, 600, dk_semi); dk_f_body = mkfont(14, 400, F_BODY); dk_f_small = mkfont(12, 400, F_BODY); dk_f_name = mkfont(15, 600, F_BODY);
}
static void dk_layout(void) {
    int gap = S(12), acth = S(92), rw = L.W * 27 / 100;
    if (rw < S(318)) rw = S(318); if (rw > S(400)) rw = S(400);
    L.M = S(20); L.tb = S(54); L.ipad = S(10);
    int heroH = (L.W - 2 * L.M) / 4, maxH = L.H - L.tb - gap - acth - gap - S(196) - L.M;
    if (heroH > maxH) heroH = maxH; if (heroH > S(360)) heroH = S(360); if (heroH < S(150)) heroH = S(150);
    SetRect(&L.hero, L.M, L.tb, L.W - L.M, L.tb + heroH);
    SetRect(&L.act, L.M, L.hero.bottom + gap, L.W - L.M, L.hero.bottom + gap + acth);
    SetRect(&L.play, L.act.left + S(14), L.act.top + S(14), L.act.left + S(14) + S(212), L.act.bottom - S(14));
    SetRect(&L.title, L.M, S(11), L.M + S(240), S(43));
    { int lg = S(22), ty = (L.title.top + L.title.bottom - lg) / 2; SetRect(&L.logo, L.M + S(2), ty, L.M + S(2) + lg, ty + lg); }
    { int bw = S(36), bh = S(30), by = S(12), x = L.W - L.M; SetRect(&L.bclose, x - bw, by, x, by + bh); SetRect(&L.bmin, x - 2 * bw - S(4), by, x - bw - S(4), by + bh); SetRect(&L.gear, x - 3 * bw - S(8), by, x - 2 * bw - S(8), by + bh); }
    { int r = L.act.right - S(262) - S(24), w = S(92), hh = S(30), y = L.act.top + (acth - hh) / 2; SetRect(&L.change, r - w, y, r, y + hh); }
    { int cy = L.act.bottom + gap; SetRect(&L.notes, L.M, cy, L.W - L.M - rw - gap, L.H - L.M); SetRect(&L.server, L.W - L.M - rw, cy, L.W - L.M, L.H - L.M); }
    SetRect(&L.ntext, L.notes.left + S(22), L.notes.top + S(54), L.notes.right - S(26), L.notes.bottom - S(14));
    L.nparts = 5; SetRect(&L.part[0], 0, 0, L.W, L.tb - S(4)); L.part[1] = rc_grow(L.hero, S(3), S(3)); L.part[2] = rc_grow(L.act, S(3), S(3)); L.part[3] = rc_grow(L.notes, S(3), S(3)); L.part[4] = rc_grow(L.server, S(3), S(3));
    L.dlmask = (1u << 2) | (1u << 4);
    {   int top = set_card(S(580), S(62), S(74), S(46)), row = L.srow, x = L.set.left, y = L.set.top, cw = L.set.right - L.set.left, rx = x + cw - S(26);
        SetRect(&L.sclose, x + cw - S(54), y + S(16), x + cw - S(18), y + S(46));
        for (int i = 0; i < 2; i++) SetRect(&L.tog[i], rx - S(48), top + i * row + S(25), rx, top + i * row + S(49));
        { int d = S(34), g2 = S(9), x0 = rx - (NTHEMES * d + (NTHEMES - 1) * g2), sy = top + 2 * row + S(20); for (int i = 0; i < NTHEMES; i++) SetRect(&L.sw[i], x0 + i * (d + g2), sy, x0 + i * (d + g2) + d, sy + d); }
        SetRect(&L.sfolder, rx - S(106), top + 3 * row + S(22), rx, top + 3 * row + S(52));
        SetRect(&L.sunin, rx - S(106), top + 4 * row + S(22), rx, top + 4 * row + S(52)); }
}

/* ---- shapes. A box with round corners (r) - and, for the main button only, its top left corner cut off by ca and its bottom right one by cb */
static float dk_px(void) { float l = floorf(DP + 0.25f); return l < 1 ? 1 : l; }      /* a hairline on this screen */
static inline float dk_sd(float px, float py, float cx, float cy, float hw, float hh, float r, float ca, float cb) {      /* how far outside it a point is */
    float d = sd_rr(px, py, cx, cy, hw, hh, r), e;
    if (ca > 0) { e = ((cx - hw + ca - px) + (cy - hh - py)) * 0.70710678f; if (e > d) d = e; }
    if (cb > 0) { e = ((px - (cx + hw - cb)) + (py - (cy + hh))) * 0.70710678f; if (e > d) d = e; }
    return d;
}
static void *dk_cutp(float x, float y, float w, float h, float r, float ca, float cb) {      /* its outline */
    void *p; float d = 2 * r; GdipCreatePath(0, &p);
    if (ca > 0.2f) GdipAddPathLine(p, x, y + ca, x + ca, y); else if (r > 0.4f) GdipAddPathArc(p, x, y, d, d, 180, 90); else GdipAddPathLine(p, x, y, x, y);
    if (r > 0.4f) GdipAddPathArc(p, x + w - d, y, d, d, 270, 90); else GdipAddPathLine(p, x + w, y, x + w, y);
    if (cb > 0.2f) GdipAddPathLine(p, x + w, y + h - cb, x + w - cb, y + h); else if (r > 0.4f) GdipAddPathArc(p, x + w - d, y + h - d, d, d, 0, 90); else GdipAddPathLine(p, x + w, y + h, x + w, y + h);
    if (r > 0.4f) GdipAddPathArc(p, x, y + h - d, d, d, 90, 90); else GdipAddPathLine(p, x, y + h, x, y + h);
    GdipClosePathFigure(p); return p;
}
static void dk_cut(void *G, float x, float y, float w, float h, float r, float ca, float cb, DWORD argb) { void *p = dk_cutp(x, y, w, h, r, ca, cb); g_fill(G, p, argb); GdipDeletePath(p); }
static void dk_cut_line(void *G, float x, float y, float w, float h, float r, float ca, float cb, DWORD argb, float lw) {      /* its edge, lying just inside it */
    float i = lw * 0.5f, k = lw * 0.293f; void *p = dk_cutp(x + i, y + i, w - lw, h - lw, r > i ? r - i : 0, ca > 0 ? ca - k : 0, cb > 0 ? cb - k : 0);
    g_line_path(G, p, argb, lw); GdipDeletePath(p);
}
/* the same in pixels, with exact soft edges: filled (its colour going from c0 at the top to c1 at the bottom, without bands) */
static void dk_box(Surf *s, float x, float y, float w, float h, float r, float ca, float cb, uint32_t c0, uint32_t c1, float a) {
    float hw = w * 0.5f, hh = h * 0.5f, cx = x + hw, cy = y + hh, ma = fmaxf(r, ca), mb = fmaxf(r, cb); int X0, X1, Y0, Y1;
    if (w <= 0 || h <= 0 || a <= 0) return;
    X0 = imax(s->x0, (int)floorf(x - 1)); X1 = imin(s->x1, (int)ceilf(x + w + 1)); Y0 = imax(s->y0, (int)floorf(y - 1)); Y1 = imin(s->y1, (int)ceilf(y + h + 1));
    for (int yy = Y0; yy < Y1; yy++) { uint32_t *row = s->px + (size_t)yy * s->W; float py = (float)yy + 0.5f, t = clamp01((py - y) / h); int inner = py > y + ma + 1 && py < y + h - mb - 1;
        float cr = mixf((float)((c0 >> 16) & 255), (float)((c1 >> 16) & 255), t), cg = mixf((float)((c0 >> 8) & 255), (float)((c1 >> 8) & 255), t), cb2 = mixf((float)(c0 & 255), (float)(c1 & 255), t);
        for (int xx = X0; xx < X1; xx++) { float pxx = (float)xx + 0.5f, cov = 1; uint32_t c = px_f(cr, cg, cb2, xx, yy);
            if (!(inner && pxx > x + 1 && pxx < x + w - 1)) { cov = 0.5f - dk_sd(pxx, py, cx, cy, hw, hh, r, ca, cb); if (cov <= 0) continue; if (cov > 1) cov = 1; }
            if (a * cov >= 1) row[xx] = c; else px_over(row + xx, c & 0xFFFFFF, a * cov); } }
}
/* its edge, lw wide, strength a0 at the top going to a1 at the bottom */
static void dk_box_line(Surf *s, float x, float y, float w, float h, float r, float ca, float cb, float lw, uint32_t rgb, float a0, float a1) {
    float hw = w * 0.5f, hh = h * 0.5f, cx = x + hw, cy = y + hh, mm = fmaxf(r, fmaxf(ca, cb)); int X0, X1, Y0, Y1;
    if (w <= 0 || h <= 0) return;
    X0 = imax(s->x0, (int)floorf(x - 1)); X1 = imin(s->x1, (int)ceilf(x + w + 1)); Y0 = imax(s->y0, (int)floorf(y - 1)); Y1 = imin(s->y1, (int)ceilf(y + h + 1));
    for (int yy = Y0; yy < Y1; yy++) { uint32_t *row = s->px + (size_t)yy * s->W; float py = (float)yy + 0.5f, av = mixf(a0, a1, clamp01((py - y) / h));
        int inner = py > y + lw + mm + 1 && py < y + h - lw - mm - 1;
        for (int xx = X0; xx < X1; xx++) { float pxx = (float)xx + 0.5f, d, cov;
            if (inner && pxx > x + lw + 1 && pxx < x + w - lw - 1) { xx = (int)(x + w - lw - 2); continue; }
            d = dk_sd(pxx, py, cx, cy, hw, hh, r, ca, cb); cov = clamp01(0.5f - d) * clamp01(0.5f + d + lw);
            if (cov > 0) px_over(row + xx, rgb, av * cov); } }
}
/* a soft shadow (or, lit = 1, a soft coloured light) around it: full at its edge, gone blur pixels out */
static void dk_box_soft(Surf *s, float x, float y, float w, float h, float r, float ca, float cb, float blur, uint32_t rgb, float a, int lit) {
    float hw = w * 0.5f, hh = h * 0.5f, cx = x + hw, cy = y + hh, mm = fmaxf(r, fmaxf(ca, cb)); int X0, X1, Y0, Y1;
    if (w <= 0 || h <= 0 || blur <= 0 || a <= 0) return;
    X0 = imax(s->x0, (int)floorf(x - blur - 1)); X1 = imin(s->x1, (int)ceilf(x + w + blur + 1)); Y0 = imax(s->y0, (int)floorf(y - blur - 1)); Y1 = imin(s->y1, (int)ceilf(y + h + blur + 1));
    for (int yy = Y0; yy < Y1; yy++) { uint32_t *row = s->px + (size_t)yy * s->W; float py = (float)yy + 0.5f; int inner = py > y + mm + 1 && py < y + h - mm - 1;
        for (int xx = X0; xx < X1; xx++) { float pxx = (float)xx + 0.5f, f = 1;
            if (!(inner && pxx > x + 1 && pxx < x + w - 1)) { float d = dk_sd(pxx, py, cx, cy, hw, hh, r, ca, cb); if (d >= blur) continue; if (d > 0) { f = 1 - d / blur; f = f * f; } }
            if (lit) px_light(row + xx, rgb, a * f); else px_over(row + xx, rgb, a * f); } }
}
static void dk_mark(void *G, float x, float y, float h) { g_rect(G, floorf(x), floorf(y), floorf(SF(3) + 0.5f), floorf(h + 0.5f), AC(1, DK_MARK)); }      /* in front of a heading: a short flat bar */
static void dk_sep(void *G, float x, float y, float h) { g_rect(G, floorf(x), floorf(y), dk_px(), floorf(h), AC(0.10f, DK_EDGE)); }      /* between two things: a hairline */
static void dk_focus(void *G, float x, float y, float w, float h, float r, float ca, float cb, float a) {      /* where the keyboard is: a cream line a little way out */
    float o = SF(3.5f); if (a > 0.01f) dk_cut_line(G, x - o, y - o, w + 2 * o, h + 2 * o, r + o * 0.5f, ca > 0 ? ca + o * 0.586f : 0, cb > 0 ? cb + o * 0.586f : 0, AC(0.95f * a, DK_CREAM), SF(2));
}
/* one line of the big letters, leaning forward. align 0: the ink begins at x, 1: its middle is at x, 2: it ends at x; cy = the middle of its height */
static void *dk_tpath(const wchar_t *face, int weight, float px, const wchar_t *s, float track, GpRectF *bd) {
    void *p = tpath(face, weight, 0, px, s, track, bd), *mx;
    if (bd->Width > 0) { GdipCreateMatrix2(1, 0, -DK_LEAN, 1, DK_LEAN * (bd->Y + bd->Height * 0.5f), 0, &mx); GdipTransformPath(p, mx); GdipDeleteMatrix(mx); GdipGetPathWorldBounds(p, bd, NULL, NULL); }
    return p;
}
static float dk_type(void *G, const wchar_t *face, int weight, float px, const wchar_t *s, float track, float x, float cy, int align, DWORD top, DWORD bot) {
    GpRectF bd; void *p = dk_tpath(face, weight, px, s, track, &bd); float w = bd.Width, ox = align == 1 ? x - w * 0.5f : align == 2 ? x - w : x;
    if (w > 0) { if (top == bot) tp_fill(G, p, &bd, ox, cy - bd.Height * 0.5f, top); else tp_fill_v(G, p, &bd, ox, cy - bd.Height * 0.5f, top, bot); }
    GdipDeletePath(p); return w;
}
static float dk_type_w(const wchar_t *face, int weight, float px, const wchar_t *s, float track) { GpRectF bd; void *p = dk_tpath(face, weight, px, s, track, &bd); GdipDeletePath(p); return bd.Width; }
static void dk_caps(HDC m, HFONT f, COLORREF c, int x, int y, int w, int h, const wchar_t *s, int sp) {      /* spread capitals, their middle in the middle of the box */
    int tw = text_w_sp(m, f, s, sp); text_sp(m, f, c, x + (w - tw) / 2, y, tw + sp + S(4), h, s, DT_SINGLELINE | DT_VCENTER, sp);
}
static void dk_panel(Surf *s, RECT r) {                                  /* a panel: flat and dark, one hairline, a soft shadow */
    float x = (float)r.left, y = (float)r.top, w = (float)(r.right - r.left), h = (float)(r.bottom - r.top);
    dk_box_soft(s, x, y + SF(3), w, h, DK_R, 0, 0, SF(12), 0x000000, 0.46f, 0);
    dk_box(s, x, y, w, h, DK_R, 0, 0, 0x19151C, 0x110E14, 1);
    dk_box_line(s, x, y, w, h, DK_R, 0, 0, dk_px(), DK_EDGE, 0.115f, 0.045f);
}

/* ---- icons: one family, lines with round ends, drawn for a box of 16 design pixels (k makes them bigger) */
enum { DK_I_SET, DK_I_MIN, DK_I_CLOSE, DK_I_PLAY, DK_I_DOWN, DK_I_REFRESH, DK_I_FOLDER, DK_I_USER, DK_I_NOTE };
static void *dk_pen(DWORD argb, float lw) { void *pen; GdipCreatePen1(argb, lw, 2, &pen); GdipSetPenStartCap(pen, 2); GdipSetPenEndCap(pen, 2); GdipSetPenLineJoin(pen, 2); return pen; }
static void dk_icon(void *G, int kind, float cx, float cy, float k, DWORD c, float lw) {
    float u = DP * k; void *pen = dk_pen(c, lw), *p;
    switch (kind) {
    case DK_I_MIN: GdipDrawLine(G, pen, cx - 4.6f * u, cy + 0.2f * u, cx + 4.6f * u, cy + 0.2f * u); break;
    case DK_I_CLOSE: GdipDrawLine(G, pen, cx - 4.0f * u, cy - 4.0f * u, cx + 4.0f * u, cy + 4.0f * u); GdipDrawLine(G, pen, cx - 4.0f * u, cy + 4.0f * u, cx + 4.0f * u, cy - 4.0f * u); break;
    case DK_I_SET: {                                                     /* two sliders: a line with a small ring on it, twice */
        float y1 = cy - 3.3f * u, y2 = cy + 3.3f * u, r = 2.1f * u, x1 = cx + 2.2f * u, x2 = cx - 2.4f * u;
        GdipDrawLine(G, pen, cx - 6.2f * u, y1, x1 - r, y1); GdipDrawLine(G, pen, x1 + r, y1, cx + 6.2f * u, y1); GdipDrawEllipse(G, pen, x1 - r, y1 - r, 2 * r, 2 * r);
        GdipDrawLine(G, pen, cx - 6.2f * u, y2, x2 - r, y2); GdipDrawLine(G, pen, x2 + r, y2, cx + 6.2f * u, y2); GdipDrawEllipse(G, pen, x2 - r, y2 - r, 2 * r, 2 * r); } break;
    case DK_I_PLAY: { GpPointF pt[3] = { { cx - 2.9f * u, cy - 4.6f * u }, { cx - 2.9f * u, cy + 4.6f * u }, { cx + 5.0f * u, cy } }; void *b;      /* a full triangle with round corners */
        GdipCreatePath(0, &p); GdipAddPathPolygon(p, pt, 3); GdipCreateSolidFill(c, &b); GdipFillPath(G, b, p); GdipDeleteBrush(b); GdipDrawPath(G, pen, p); GdipDeletePath(p); } break;
    case DK_I_DOWN: GdipDrawLine(G, pen, cx, cy - 6.0f * u, cx, cy + 1.6f * u); GdipDrawLine(G, pen, cx - 3.6f * u, cy - 2.0f * u, cx, cy + 1.6f * u); GdipDrawLine(G, pen, cx + 3.6f * u, cy - 2.0f * u, cx, cy + 1.6f * u);
        GdipDrawLine(G, pen, cx - 6.0f * u, cy + 5.6f * u, cx + 6.0f * u, cy + 5.6f * u); break;
    case DK_I_REFRESH: { float r = 5.5f * u, a = 320.0f * 3.14159265f / 180.0f, ex = cx + r * cosf(a), ey = cy + r * sinf(a), tx = sinf(a), ty = -cosf(a), q = 0.70f, hl = 3.6f * u;
        GdipDrawArc(G, pen, cx - r, cy - r, 2 * r, 2 * r, 20.0f, 300.0f);
        GdipDrawLine(G, pen, ex, ey, ex + (tx * cosf(q) - ty * sinf(q)) * hl, ey + (tx * sinf(q) + ty * cosf(q)) * hl);
        GdipDrawLine(G, pen, ex, ey, ex + (tx * cosf(-q) - ty * sinf(-q)) * hl, ey + (tx * sinf(-q) + ty * cosf(-q)) * hl); } break;
    case DK_I_FOLDER: p = rrp(cx - 6.3f * u, cy - 2.6f * u, 12.6f * u, 7.6f * u, 1.2f * u); GdipDrawPath(G, pen, p); GdipDeletePath(p);
        GdipDrawLine(G, pen, cx - 5.6f * u, cy - 2.6f * u, cx - 5.6f * u, cy - 4.6f * u); GdipDrawLine(G, pen, cx - 5.6f * u, cy - 4.6f * u, cx - 1.8f * u, cy - 4.6f * u); GdipDrawLine(G, pen, cx - 1.8f * u, cy - 4.6f * u, cx - 0.4f * u, cy - 2.6f * u); break;
    case DK_I_USER: GdipDrawEllipse(G, pen, cx - 2.8f * u, cy - 5.8f * u, 5.6f * u, 5.6f * u); GdipDrawArc(G, pen, cx - 6.0f * u, cy + 1.5f * u, 12.0f * u, 12.0f * u, 204.0f, 132.0f); break;
    case DK_I_NOTE: p = rrp(cx - 5.4f * u, cy - 7.0f * u, 10.8f * u, 14.0f * u, 1.4f * u); GdipDrawPath(G, pen, p); GdipDeletePath(p);
        for (int i = 0; i < 3; i++) GdipDrawLine(G, pen, cx - 2.4f * u, cy - 3.0f * u + 3.0f * u * (float)i, cx + (i == 2 ? 0.4f : 2.4f) * u, cy - 3.0f * u + 3.0f * u * (float)i); break;
    }
    GdipDeletePen(pen);
}

/* ---- the picture
 * Worked out once for a size and kept (dk_art), together with what the moving things need to know: where the sky is open
 * (dk_sky: 255 = open sky in the part of the picture that is not stepped back for the headline, 0 = roof, mast, stand;
 * below the boards the same table holds how much of the low sun's gold each piece of grass carries). */
static uint32_t *dk_art; static uint8_t *dk_sky; static int dk_art_w, dk_art_h, dk_art_on, dk_hello_on, dk_hello_x, dk_hello_y, dk_hello_w; static uint64_t dk_art_key;
static struct { float sx, sy, sr, tx1, lx[3], ly[3], lr[3], lk[3]; int skyb, pit; } dk_sc;      /* the sun; where the headline ends; the masts' lamps; the last row of sky, the first of grass */
static float dk_ramp[258][3]; static int dk_ramp_ok;
static void dk_mkramp(void) {                                            /* the sky's colours, from the zenith (0) to the horizon under the sun (1) */
    static const struct { float t; uint32_t c; } st[] = { { 0.00f, 0x140A2A }, { 0.30f, 0x2B1247 }, { 0.55f, 0x5A1E63 }, { 0.75f, 0xA8355F }, { 0.90f, 0xE8623E }, { 1.00f, 0xFFB259 } };
    for (int i = 0; i < 258; i++) { float t = (float)i / 256.0f, f; int k = 0; if (t > 1) t = 1;
        while (k < 4 && t > st[k + 1].t) k++;
        f = clamp01((t - st[k].t) / (st[k + 1].t - st[k].t));
        for (int c = 0; c < 3; c++) { int sh = 16 - 8 * c; dk_ramp[i][c] = mixf((float)((st[k].c >> sh) & 255), (float)((st[k + 1].c >> sh) & 255), f); } }
}
static void dk_board(float px, float H, int row, float *r, float *g, float *b) {      /* the lit boards along the pitch: what colour at px */
    float segw = H * 0.86f, q = (px + segw * 0.37f) / segw, fq = q - floorf(q); int k = (int)floorf(q), kind = (int)(sc_hash(k, 17) * 3.0f) % 3;
    float cell = fq * 32.0f, fc = cell - floorf(cell); int ci = (int)cell, wi = ci / 8, nl = 3 + (int)(sc_hash(k * 31 + wi, 5) * 3.99f);      /* "words": three to six letters, then a gap */
    int mark = row && sc_hash(k * 17 + wi, 9) < 0.84f && ci % 8 < nl && fc > 0.16f && fc < 0.84f;
    if (fq < 0.012f || fq > 0.988f) { *r = 8; *g = 4; *b = 11; return; }
    if (kind == 0) { *r = 226; *g = 100; *b = 60; if (mark) { *r = 255; *g = 236; *b = 206; } }
    else if (kind == 1) { *r = 32; *g = 15; *b = 38; if (mark) { *r = 255; *g = 190; *b = 104; } }
    else { *r = 226; *g = 198; *b = 172; if (mark) { *r = 46; *g = 18; *b = 48; } }
}
typedef struct { float u, top, wp, hw, hh; int nx, ny; } DkMast;         /* a floodlight mast: where (of the width), its top (of the height), how thick, its head's half width and height, its lamps */
static const DkMast DK_MAST[3] = { { 0.215f, 0.092f, 0.011f, 0.034f, 0.040f, 4, 2 }, { 0.842f, 0.088f, 0.011f, 0.034f, 0.040f, 4, 2 }, { 0.968f, 0.034f, 0.019f, 0.056f, 0.064f, 5, 3 } };
static void dk_fx_build(int hw, int hh);
static void dk_scene(int hw, int hh, float tx1, float ty0, float ty1) {      /* tx1, ty0, ty1: where the headline ends and stands - the picture steps back behind it */
    const float vst = 0.565f, vbd = 0.606f, vh = 0.400f, vsky = 0.400f, pcu = 0.688f;      /* of the height: the foot of the stand, the foot of the boards, where the mown stripes meet, the sky's horizon; of the width: the middle of the pitch */
    float W = (float)hw, H = (float)hh, sx = W * pcu, sy = H * 0.290f, sr = H * 0.086f, R1 = H * 2.05f, R2 = H * 0.80f, cell = H / 46.0f, strut = H * 0.118f, swid = fmaxf(1.3f, H * 0.0065f), rimh = fmaxf(1.0f, H * 0.006f);
    int qw = hw / 2 + 2, skyh = (int)(vsky * H) + 2, qh = skyh / 2 + 4, ks = imax(1, (int)(H * 0.006f + 0.5f)); float *colv, *D; Surf a;
    if (sr < SF(11)) sr = SF(11); if (cell < 3.0f) cell = 3.0f;
    if (!dk_ramp_ok) { dk_ramp_ok = 1; dk_mkramp(); }
    free(dk_art); free(dk_sky); dk_art = malloc(sizeof(uint32_t) * (size_t)hw * hh); dk_sky = malloc((size_t)hw * hh); dk_art_w = hw; dk_art_h = hh;
    colv = malloc(sizeof(float) * (size_t)hw * 6); D = malloc(sizeof(float) * (size_t)qw * qh);
    if (!dk_art || !dk_sky || !colv || !D) { free(dk_art); free(dk_sky); free(colv); free(D); dk_art = NULL; dk_sky = NULL; dk_art_w = dk_art_h = 0; return; }
    for (int x = 0; x < hw; x++) { float px = (float)x + 0.5f, u = px / W, e = (u - 0.57f) / 0.46f, rise = powf(fabsf(e), 2.6f), d = (px - sx) / W, *c = colv + x * 6;      /* per column: the roof's top and underside, the top of the stand, how warm the sky is, how near the stand, how much of the picture shows */
        if (rise > 1.7f) rise = 1.7f;
        c[0] = H * (0.352f - 0.205f * rise); c[1] = c[0] + fmaxf(2.0f, H * 0.016f) * (1.0f + 1.3f * rise); c[2] = c[1] + H * (0.034f + 0.042f * rise);
        c[3] = 1.0f - 0.44f * smooth01(fabsf(d) / (d < 0 ? 0.60f : 0.70f)); c[4] = rise; c[5] = 0.20f + 0.80f * smooth01((u - 0.17f) / 0.45f); }
    {   /* the clouds: long bands, worked out at half size */
        static const float bc[4] = { 0.15f, 0.40f, 0.63f, 0.86f }, bwd[4] = { 0.105f, 0.085f, 0.070f, 0.060f }, ba[4] = { 0.85f, 1.00f, 0.92f, 0.80f };
        for (int j = 0; j < qh; j++) for (int i = 0; i < qw; i++) { float xh = (float)(i * 2) / H, yh = (float)(j * 2) / H, v = yh / vsky, wob = (fbm(xh * 0.45f + 9.2f, 3.3f, 2) - 0.5f) * 0.22f, e = 0, n;
            for (int k = 0; k < 4; k++) { float dv = (v + wob * (0.6f + 0.25f * (float)k) - bc[k]) / bwd[k], g = ba[k] * expf(-dv * dv); if (g > e) e = g; }
            n = fbm(xh * 1.30f + 1.3f, yh * 20.0f + 4.1f, 4);
            D[(size_t)j * qw + i] = smooth01((n - (0.735f - 0.260f * e)) / 0.17f) * smooth01(e * 2.4f); } }
    for (int y = 0; y < hh; y++) { float py = (float)y + 0.5f, v = py / H, tv = v / vsky, dy = py - sy, dy2 = dy * 1.35f, fy = py / 2.0f - 0.5f, wy; int j0 = (int)fy, j1, j2; uint32_t *row = dk_art + (size_t)y * hw; uint8_t *mrow = dk_sky + (size_t)y * hw;
        tv = tv >= 1 ? 1.0f : powf(tv, 1.15f); if (j0 < 0) j0 = 0; if (j0 > qh - 1) j0 = qh - 1; wy = clamp01(fy - (float)j0); j1 = imin(j0 + 1, qh - 1); j2 = imin(j0 + ks, qh - 1);
        for (int x = 0; x < hw; x++) { const float *c = colv + x * 6; float px = (float)x + 0.5f, u = px / W, ax = (px - W * pcu) / H, dx = px - sx, r = 0, g = 0, b = 0, open = 0, gold = 0, dkf, d;
            float dsun = sqrtf(dx * dx + dy * dy), sun_k = expf(-(dx * dx + dy * dy) / (H * 1.7f * H * 1.7f));
            if (py < c[2] + 0.5f) {                                      /* the sky: darkest at the top, warm down at the roof - and warmest around the sun */
                float t = tv * c[3] * 256.0f, f, k; int i = (int)t;
                f = t - (float)i; r = dk_ramp[i][0] + (dk_ramp[i + 1][0] - dk_ramp[i][0]) * f; g = dk_ramp[i][1] + (dk_ramp[i + 1][1] - dk_ramp[i][1]) * f; b = dk_ramp[i][2] + (dk_ramp[i + 1][2] - dk_ramp[i][2]) * f;
                d = sqrtf(dx * dx + dy2 * dy2);
                if (d < R1) { k = 1 - d / R1; k = k * k * 0.36f; r += (255 - r) * k; g += (138 - g) * k * 0.9f; b += (61 - b) * k * 0.6f; }      /* the wide glow */
                if (d < R2) { k = 1 - d / R2; k = k * k * k * 0.62f; r += (255 - r) * k; g += (208 - g) * k; b += (138 - b) * k; }
                { float ay = fabsf(dy) / SF(2.2f); if (ay < 3.0f) { k = 1 - fabsf(dx) / (H * 1.25f); if (k > 0) { k = k * k * 0.24f * expf(-ay * ay); r += (255 - r) * k; g += (214 - g) * k; b += (160 - b) * k; } } }      /* a thin streak of light through the sun */
                if (dsun < sr + SF(3)) { float al = smooth01((sr + SF(1.2f) - dsun) / SF(3.4f)), e = dsun / sr; if (e > 1) e = 1; e = e * e;      /* the sun: cream in the middle, gold at its edge */
                    r += (255 - r) * al; g += (mixf(242, 206, e) - g) * al; b += (mixf(204, 132, e) - b) * al; }
                {   /* the clouds: dark bodies, their undersides catching the sun */
                    float fx = px / 2.0f - 0.5f, wx, d0, d1; int i0 = (int)fx, i1; const float *q0 = D + (size_t)j0 * qw, *q1 = D + (size_t)j1 * qw, *q2 = D + (size_t)j2 * qw, *q3 = D + (size_t)imin(j2 + 1, qh - 1) * qw;
                    if (i0 < 0) i0 = 0; wx = clamp01(fx - (float)i0); i1 = imin(i0 + 1, qw - 1);
                    d0 = mixf(mixf(q0[i0], q0[i1], wx), mixf(q1[i0], q1[i1], wx), wy);
                    if (d0 > 0.004f) { float vv = clamp01(v / vsky), lit, br, bg, bb, al;
                        d1 = mixf(mixf(q2[i0], q2[i1], wx), mixf(q3[i0], q3[i1], wx), wy);      /* (the cloud a little further down: where it ends, its underside shows) */
                        lit = clamp01((d0 - d1) * 1.7f) * (0.07f + 0.93f * sun_k * sun_k) * c[3] * c[3];
                        br = mixf(44, 112, vv * vv) + 40 * sun_k; bg = mixf(20, 38, vv * vv) + 8 * sun_k; bb = mixf(66, 92, vv * vv) - 8 * sun_k;
                        br += (255 - br) * lit; bg += (mixf(104, 170, sun_k) - bg) * lit; bb += (mixf(112, 96, sun_k) - bb) * lit;
                        al = d0 * (0.78f - 0.12f * sun_k); r += (br - r) * al; g += (bg - g) * al; b += (bb - b) * al; } }
                { float hk = 1.0f - (c[0] - py) / (H * 0.15f); if (hk > 0) { if (hk > 1) hk = 1; hk = hk * hk * 0.30f * c[3] * (0.35f + 0.65f * sun_k); r += (255 - r) * hk; g += (150 - g) * hk; b += (92 - b) * hk; } }      /* (haze glowing along the roof) */
                open = 1;
                if (py > c[0] - 0.5f) {                                  /* the roof: a thin plate held over the stand - the sky shows under it, between the struts; its top edge catches the last light */
                    float rc = clamp01(py - c[0] + 0.5f) * clamp01(c[1] - py + 0.5f);
                    if (rc > 0) { float rim = clamp01(1.0f - (py - c[0] - 0.5f) / rimh) * (0.14f + 0.66f * expf(-dx * dx / (H * 0.62f * H * 0.62f))), rr = 15 + 240 * rim, gg = 8 + 160 * rim, bb = 21 + 80 * rim;
                        r += (rr - r) * rc; g += (gg - g) * rc; b += (bb - b) * rc; open *= 1 - rc; }
                    if (py > c[1] - 0.5f) { float q = px / strut, f = fabsf(q - floorf(q + 0.5f)) * strut, sc2 = clamp01(swid * 0.5f + 0.5f - f) * clamp01(py - c[1] + 0.5f);
                        if (sc2 > 0) { r += (13 - r) * sc2; g += (7 - g) * sc2; b += (19 - b) * sc2; open *= 1 - sc2; } } } }
            if (py > c[2] - 0.5f) { float cv = clamp01(py - c[2] + 0.5f), qr, qg, qb;
                if (v < vst) {                                           /* the stand, in its own shade: rows of people, each a small soft dot */
                    float sy2 = (py - c[2]) / cell; int ri = (int)sy2; float fy2 = sy2 - (float)ri, sx2 = (px + (ri & 1 ? cell * 0.5f : 0)) / cell; int ci = (int)sx2; float fx2 = sx2 - (float)ci;
                    float jx = sc_hash(ci, ri * 7 + 1) * 0.24f - 0.12f, jy = sc_hash(ci * 3 + 2, ri) * 0.2f - 0.1f, ddx = fx2 - 0.5f - jx, ddy = fy2 - 0.52f - jy, dd = sqrtf(ddx * ddx + ddy * ddy);
                    float h1 = sc_hash(ci * 5 + 11, ri * 13 + 7), h2 = sc_hash(ci + 101, ri + 59), dotk = dd < 0.40f ? (0.40f - dd) / 0.22f : 0, depth = clamp01((py - c[2]) / (vst * H - c[2])), nearer = 1.0f - 0.30f * clamp01(c[4]);
                    if (dotk > 1) dotk = 1; if (h1 > 0.74f) dotk = 0; if (ri % 9 == 8) dotk *= 0.10f; { int ai = (ci + (ri / 9) * 5) % 17; if (ai == 0) dotk *= 0.15f; }
                    qr = (17 + 11 * depth) * nearer; qg = (9 + 5 * depth) * nearer; qb = (25 + 12 * depth) * nearer;
                    if (dotk > 0) { float cr = 190, cg = 120, cb = 160, k2 = dotk * (0.45f + 0.55f * depth) * (0.055f + 0.10f * h2) * (0.6f + 0.8f * sun_k);
                        if (h2 < 0.22f) { cr = 255; cg = 150; cb = 96; } else if (h2 < 0.44f) { cr = 236; cg = 214; cb = 226; } else if (h2 < 0.58f) { cr = 120; cg = 104; cb = 190; }
                        if (h1 < 0.010f) { cr = 255; cg = 220; cb = 160; k2 = dotk * 0.55f; }      /* (here and there a small light) */
                        qr += cr * k2; qg += cg * k2; qb += cb * k2; }
                    { float k = clamp01(1.0f - (py - c[2]) / (rimh * 1.5f)) * 0.50f * expf(-dx * dx / (H * 0.5f * H * 0.5f)); qr += (255 - qr) * k; qg += (150 - qg) * k; qb += (90 - qb) * k; }      /* (its top row, lit through the gap) */
                } else if (v < vbd) {                                    /* the boards */
                    float t = (v - vst) / (vbd - vst); int mid = t > 0.26f && t < 0.76f;
                    dk_board(px, H, mid, &qr, &qg, &qb);
                    if (t < 0.12f) { qr *= 0.22f; qg *= 0.22f; qb *= 0.22f; } else { float sl = ((y & 1) ? 0.44f : 0.52f); qr *= sl; qg *= sl; qb *= sl; }
                } else {                                                 /* the pitch: mown stripes, the low light lying on them in a path under the sun, long shadows between */
                    float t = (v - vbd) / (1 - vbd), pv = v - vh, wx = ax / pv, sw = wx / 0.36f + 64.0f, fs = sw - floorf(sw);
                    int odd = (int)floorf(sw) & 1; float edge = fs < 0.5f ? fs : 1 - fs, aa = 1.2f / (H * pv * 0.36f), mm = edge < aa ? 0.5f + 0.5f * edge / aa : 1.0f, st = odd ? mm : 1 - mm;      /* (the stripes' edges, softened) */
                    float sp = expf(-wx * wx / 0.95f), ts = 0.015f + 0.70f * (1.0f - expf(-wx * wx / 3.4f)), ssh = 1.0f - smooth01((t - ts) / (0.13f + 0.30f * ts)), lit = 1.0f - 0.86f * ssh, amb = lit * (0.30f + 0.70f * expf(-wx * wx / 10.0f)), nz = sc_hash(x / 2, y) * 2.0f - 1.0f, hz;      /* (the stripes run to the point under the sun: there the low light lies on them; the stands' long shadows lie over the far strip and reach in from both sides) */
                    gold = lit * sp * (1.0f - 0.38f * t);
                    qr = 9 + 3 * st + (19 + 12 * st) * amb; qg = 22 + 7 * st + (25 + 12 * st) * amb; qb = 21 + 4 * st + (1 + 2 * st) * amb;
                    qr += ((104 + 112 * st) - qr) * gold * 0.86f; qg += ((84 + 78 * st) - qg) * gold * 0.86f; qb += ((30 + 24 * st) - qb) * gold * 0.86f;
                    qr += nz * (1 + 5 * gold); qg += nz * (1.5f + 4 * gold); qb += nz;
                    hz = (1 - t) * (1 - t) * 0.32f; qr += (104 + 80 * sp - qr) * hz; qg += (52 + 44 * sp - qg) * hz; qb += (58 - qb) * hz;      /* (far away it pales into the haze) */
                    {   /* the lines, as wide as paint on grass at that distance: the far touchline, the halfway line, the centre circle */
                        const float tX = 0.0090f, Z0 = 2.55f; float ln = 0, X = wx, Z = 1.0f / pv, q;
                        { float dd = fabsf(v - (vbd + 0.030f)) * H, tk = fmaxf(0.55f, H * 0.0032f); if (dd < tk + 0.5f) ln = fmaxf(ln, clamp01(tk + 0.5f - dd)); }
                        if (v > vbd + 0.030f) { float dd = fabsf(ax) * H - fmaxf(0.5f, tX * H * pv); if (dd < 0.5f) ln = fmaxf(ln, clamp01(0.5f - dd)); }
                        q = sqrtf((X / 1.22f) * (X / 1.22f) + ((Z - Z0) / 0.62f) * ((Z - Z0) / 0.62f));
                        if (q > 0.4f && q < 1.8f) { float dqx = X / (1.4884f * q), dqz = (Z - Z0) / (0.3844f * q), gx = dqx / (H * pv), gy = -dqx * X * Z / H - dqz * Z * Z / H, gl = sqrtf(gx * gx + gy * gy);      /* (how fast the circle's measure changes per pixel here) */
                            if (gl > 1e-7f) { float dd = fabsf(q - 1.0f) / gl - fmaxf(0.5f, tX / 1.22f / gl); if (dd < 0.5f) ln = fmaxf(ln, clamp01(0.5f - dd)); } }
                        if (ln > 0) { float lk = ln * (0.24f + 0.34f * lit + 0.36f * gold); qr += (255 - qr) * lk; qg += (232 - qg) * lk; qb += (204 - qb) * lk; } }
                    if (t < 0.30f) { float br, bg, bb, k2 = (1 - t / 0.30f); k2 = k2 * k2 * 0.11f; dk_board(px + sc_hash(x, y) * 3.0f, H, 0, &br, &bg, &bb); qr += br * k2; qg += bg * k2; qb += bb * k2; }      /* (the boards shine on the grass) */
                }
                if (v < vbd) { d = sqrtf(dx * dx + dy2 * dy2); if (d < R2) { float k = 1 - d / R2; k = k * k * 0.24f; qr += 150 * k; qg += 62 * k; qb += 40 * k; } }      /* (the sun's glow hangs in the air in front of the stand) */
                if (open > 0) { r += (qr - r) * cv; g += (qg - g) * cv; b += (qb - b) * cv; open *= 1 - cv; } else { r = qr; g = qg; b = qb; } }
            {   /* the left side goes dark, for the headline; darker corners */
                float ev = (v - 0.5f) * 2.0f, hx = 1.0f - smooth01((px - tx1 - 0.012f * W) / (0.20f * W)), hy = fmaxf(fmaxf(ty0 - py, py - ty1), 0.0f), vg = 1.0f - 0.24f * ev * ev * ev * ev - 0.12f * smooth01((u - 0.90f) / 0.10f);
                dkf = c[5] * (1.0f - 0.78f * hx * (1.0f - smooth01(hy / (0.17f * H))));
                r = r * dkf * vg + 10 * (1 - dkf); g = g * dkf * vg + 5 * (1 - dkf); b = b * dkf * vg + 16 * (1 - dkf); }
            row[x] = px_f(r, g, b, x, y);
            mrow[x] = (uint8_t)(py >= vbd * H ? clamp01(gold) * dkf * 255.0f + 0.5f : open * smooth01((dkf - 0.30f) / 0.50f) * 255.0f + 0.5f); } }
    a.px = dk_art; a.W = hw; a.H = hh; a.x0 = 0; a.y0 = 0; a.x1 = hw; a.y1 = hh;
    for (int i = 0; i < 3; i++) { const DkMast *mm = &DK_MAST[i]; int xi = imin(hw - 1, (int)(mm->u * W)); const float *c = colv + xi * 6;      /* the masts: dark against the sky, a warm edge on the side of the sun, their lamps just coming on */
        float mx = floorf(mm->u * W) + 0.5f, top = floorf(mm->top * H), wp = fmaxf(mm->wp * H, 1.6f), hwid = mm->hw * H, hht = mm->hh * H, base = c[1], dc = c[5], rimw = fmaxf(1.0f, wp * 0.28f), sun_k = expf(-(mx - sx) * (mx - sx) / (H * 1.2f * H * 1.2f));
        float lr = fminf(hwid * 0.86f / (float)mm->nx, hht * 0.5f / (float)mm->ny) * 0.60f;
        sf_rr(&a, mx - wp * 0.5f, top + hht * 0.5f, wp, base - top - hht * 0.5f + 1, 0, DK_NIGHT, 1);
        sf_rr(&a, sx > mx ? mx + wp * 0.5f - rimw : mx - wp * 0.5f, top + hht, rimw, base - top - hht, 0, 0xFFA868, (0.16f + 0.50f * sun_k) * dc);
        sf_rr(&a, mx - hwid, top, 2 * hwid, hht, fmaxf(1.0f, H * 0.004f), 0x150A1C, 1);
        sf_rr(&a, sx > mx ? mx + hwid - rimw : mx - hwid, top + 1, rimw, hht - 2, 0, 0xFFA868, (0.14f + 0.40f * sun_k) * dc);
        sf_glow(&a, mx, top + hht * 0.5f, hwid * 2.4f, 0xFFC890, 0.20f * dc);
        for (int j = 0; j < mm->ny; j++) for (int k = 0; k < mm->nx; k++)
            sf_disc(&a, mx + (((float)k + 0.5f) / (float)mm->nx - 0.5f) * 2.0f * hwid * 0.86f, top + (((float)j + 0.5f) / (float)mm->ny) * hht, fmaxf(lr, 0.8f), 0, 0xFFF2DE, (0.50f + 0.50f * sc_hash(i * 16 + k, j + 3)) * (0.35f + 0.65f * dc));
        for (int y = imax(0, (int)top - 1); y < imin(hh, (int)base + 1); y++) { int x0 = (float)y < top + hht + 1 ? (int)(mx - hwid) - 1 : (int)(mx - wp * 0.5f) - 1, x1 = (float)y < top + hht + 1 ? (int)(mx + hwid) + 2 : (int)(mx + wp * 0.5f) + 2;
            for (int x = imax(0, x0); x < imin(hw, x1); x++) dk_sky[(size_t)y * hw + x] = 0; }
        dk_sc.lx[i] = mx; dk_sc.ly[i] = top + hht * 0.5f; dk_sc.lr[i] = hwid * 2.6f; dk_sc.lk[i] = dc; }
    dk_sc.sx = sx; dk_sc.sy = sy; dk_sc.sr = sr; dk_sc.tx1 = tx1; dk_sc.skyb = imin(hh, (int)(0.43f * H)); dk_sc.pit = imin(hh, (int)ceilf(vbd * H));
    free(colv); free(D);
    dk_fx_build(hw, hh);
}
static int dk_busy_on, dk_run_on, dk_bar_on, dk_lit_on; static float dk_ic_x, dk_ic_y; static uint32_t dk_ic_rgb; static RECT dk_bar;      /* what the per-frame part needs to know */
static void dk_hero(HDC m, void *G, Surf *s) {
    RECT hr = L.hero; int hw = hr.right - hr.left, hh = hr.bottom - hr.top; float rad = DK_R, cut = 0, x = (float)hr.left, y = (float)hr.top, W = (float)hw, H = (float)hh; const uint32_t *ban = banner_px(hw, hh), *src = ban;
    float px = fminf(H * 0.300f, W * 0.066f), cap = px * 0.70f, x0 = (float)(hr.left + S(36)), total = SF(14) + SF(13) + cap + SF(17) + SF(4), top, fullw = 0; int hello = H >= total + SF(34) + SF(40);
    dk_art_on = !ban; dk_hello_on = 0;
    if (hw < 8 || hh < 8) return;
    gflush(G);
    dk_box_soft(s, x, y + SF(3), W, H, rad, 0, cut, SF(12), 0x000000, 0.46f, 0);
    if (hello) total += SF(13) + SF(20);
    top = y + (H - total) * 0.5f;
    if (!ban) {                                                          /* (the server's own picture, when it has one, is shown as it is) */
        uint64_t key; fullw = dk_type_w(dk_cond, 700, px, L"PRO SOCCER ONLINE", SF(1.4f));
        key = ((uint64_t)(uint32_t)hw << 40) ^ ((uint64_t)(uint32_t)hh << 24) ^ ((uint64_t)(uint32_t)g_dpi << 52) ^ ((uint64_t)(uint32_t)(int)(x0 - x + fullw) << 10) ^ (uint64_t)(uint32_t)(int)(top - y);
        if (!dk_art || dk_art_w != hw || dk_art_h != hh || dk_art_key != key) { dk_scene(hw, hh, x0 - x + fullw, top - y + SF(27), top - y + SF(27) + cap); dk_art_key = key; }
        src = dk_art; }
    if (src) for (int yy = imax(hr.top, s->y0); yy < imin(hr.bottom, s->y1); yy++) { uint32_t *row = s->px + (size_t)yy * s->W; const uint32_t *sr = src + (size_t)(yy - hr.top) * hw - hr.left; float py = (float)yy + 0.5f; int inner = py > y + rad + 1 && py < y + H - cut - 1;
        for (int xx = imax(hr.left, s->x0); xx < imin(hr.right, s->x1); xx++) { float pxx = (float)xx + 0.5f, cov;
            if (inner && pxx > x + 1 && pxx < x + W - 1) { row[xx] = 0xFF000000u | sr[xx]; continue; }
            cov = 0.5f - dk_sd(pxx, py, x + W * 0.5f, y + H * 0.5f, W * 0.5f, H * 0.5f, rad, 0, cut); if (cov > 0) px_over(row + xx, sr[xx] & 0xFFFFFF, cov > 1 ? 1 : cov); } }
    if (!ban) {   /* the headline: a small line above it, the name of the game, one thin line of amber under it */
        float cy = top + SF(27) + cap * 0.5f, by = top + SF(27) + cap + SF(17);
        dk_mark(G, x0, top + SF(1), SF(12));
        gflush(G); text_sp(m, dk_f_lbl, CR(0xDDD3D0), (int)x0 + S(11), (int)top - S(3), S(300), S(20), L"COMMUNITY SERVER", DT_SINGLELINE | DT_VCENTER, S(1));
        dk_type(G, dk_cond, 700, px, L"PRO SOCCER ONLINE", SF(1.4f), x0, cy + SF(2.5f), 0, AC(0.50f, 0x000000), AC(0.50f, 0x000000));
        dk_type(G, dk_cond, 700, px, L"PRO SOCCER ONLINE", SF(1.4f), x0, cy, 0, 0xFFFFFFFF, 0xFFFFFFFF);
        g_rect(G, floorf(x0), floorf(by), floorf(SF(48)), floorf(SF(3) + 0.5f), AC(1, DK_AMBER));
        dk_hello_on = hello; dk_hello_x = (int)x0; dk_hello_y = (int)(by + SF(4) + SF(13)); dk_hello_w = hw / 2 - S(40);
        gflush(G); }
    dk_box_line(s, x, y, W, H, rad, 0, cut, dk_px(), DK_EDGE, 0.17f, 0.06f);
}
static void dk_backdrop(HDC m, void *G, Surf *s, int phase) {
    if (!phase) {                                                        /* the wall: near-black, a breath of plum from the lower left and the upper right */
        float W = (float)s->W, H = (float)s->H;
        for (int yy = s->y0; yy < s->y1; yy++) { uint32_t *row = s->px + (size_t)yy * s->W; float v = ((float)yy + 0.5f) / H;
            for (int xx = s->x0; xx < s->x1; xx++) { float fx = (float)xx + 0.5f, fy = (float)yy + 0.5f, r = 10 - 3.5f * v, g = 8 - 3 * v, b = 12 - 4 * v, d, f;
                d = sqrtf((fx - 0.06f * W) * (fx - 0.06f * W) + (fy - 1.08f * H) * (fy - 1.08f * H)) / (0.62f * W); if (d < 1) { f = (1 - d) * (1 - d); r += 15 * f; g += 5 * f; b += 9 * f; }
                d = sqrtf((fx - 0.90f * W) * (fx - 0.90f * W) + (fy + 0.12f * H) * (fy + 0.12f * H)) / (0.60f * W); if (d < 1) { f = (1 - d) * (1 - d); r += 9 * f; g += 4 * f; b += 11 * f; }
                row[xx] = px_f(r, g, b, xx, yy); } }
        return;
    }
    dk_panel(s, L.act); dk_panel(s, L.notes); dk_panel(s, L.server);
    dk_hero(m, G, s);
}

/* ---- the title bar */
static void dk_title(HDC m, void *G) {
    RECT lr = L.logo; int lg = lr.right - lr.left, sp = S(1), tx = lr.right + S(11), h = L.title.bottom - L.title.top, w1 = text_w_sp(m, dk_f_title, L"PSO Phoenix", sp);
    EnterCriticalSection(&g_imgcs);
    if (g_logo) GdipDrawImageRectRectI(G, g_logo, lr.left, lr.top, lg, lg, 0, 0, 128, 128, 2, NULL, NULL, NULL);
    LeaveCriticalSection(&g_imgcs);
    gflush(G);
    text_sp(m, dk_f_title, CR(DK_INK), tx, L.title.top, w1 + S(8), h, L"PSO Phoenix", DT_SINGLELINE | DT_VCENTER, sp);
    text_sp(m, dk_f_title, CR(DK_LBL), tx + w1 + S(7), L.title.top, S(130), h, L"LAUNCHER", DT_SINGLELINE | DT_VCENTER, sp);
}
static void dk_winbtn(void *G, RECT r, int id, int kind) {              /* 0 settings, 1 minimise, 2 close, 3 close (of the Settings card) */
    float hot = av_hot[id], dn = av_dn[id], x = (float)r.left, y = (float)r.top, w = (float)(r.right - r.left), h = (float)(r.bottom - r.top), cx = x + w * 0.5f, cy = y + h * 0.5f;
    if (hot > 0.01f) g_rr(G, x, y, w, h, DK_r, kind == 2 ? AC(hot * (1 - 0.20f * dn), 0xE0364A) : AC((0.085f + 0.05f * dn) * hot, DK_EDGE));
    dk_icon(G, kind == 0 ? DK_I_SET : kind == 1 ? DK_I_MIN : DK_I_CLOSE, cx, cy, 1.0f, AC(0.62f + 0.38f * hot, 0xFFFFFF), SF(1.4f));
    dk_focus(G, x, y, w, h, DK_r, 0, 0, av_foc[id]);
}

/* ---- the play bar */
static void dk_play(HDC m, void *G, Surf *s, const View *v) {
    RECT r = L.play; float hot = v->en ? av_hot[HOT_PLAY] : 0, dn = v->en ? av_dn[HOT_PLAY] : 0;
    float x = (float)r.left, y = (float)r.top + floorf(dk_px() * dn + 0.5f), w = (float)(r.right - r.left), h = (float)(r.bottom - r.top), rad = DK_r, cut = SF(14), cy = y + h * 0.5f;
    int go = v->kind == 0, upd = v->kind == 1; uint32_t ink; void *p = dk_cutp(x, y, w, h, rad, cut, cut); (void)m; (void)s;
    dk_busy_on = dk_run_on = 0; dk_lit_on = (go || upd) && v->en;
    if (go || upd) {                                                     /* one solid colour: amber (near-white when it updates); a little lighter under the mouse, a little darker and one pixel down when pressed */
        uint32_t c = go ? DK_AMBER : 0xF4EEE9, dk = go ? 0x6A3A00 : 0x3A3034; float li = 0.15f * hot * (1 - dn), da = 0.17f * dn;
        uint32_t c0 = rgb_mix(rgb_mix(c, 0xFFFFFF, 0.05f + li), dk, da), c1 = rgb_mix(rgb_mix(rgb_mix(c, dk, 0.07f), 0xFFFFFF, li), dk, da);
        g_fill_v(G, p, y, y + h, AC(1, c0), AC(1, c1));
        ink = DK_DARK;
    } else {                                                             /* quiet: the same slab, dark, with a hairline */
        g_fill(G, p, AC(1, rgb_mix(rgb_mix(0x231E26, 0x302A33, hot), 0x000000, 0.20f * dn)));
        dk_cut_line(G, x, y, w, h, rad, cut, cut, AC(v->en ? 0.22f + 0.26f * hot : 0.10f, DK_EDGE), dk_px());
        ink = v->en ? 0xFFFFFF : v->st == ST_RUNNING ? 0xE6ECE4 : 0xBDB3B6;
    }
    GdipDeletePath(p);
    {   /* the sign and the word, together in the middle (a long word gets smaller letters) */
        float px = SF(31), avail = w - SF(72), tw = dk_type_w(dk_cond, 700, px, v->btn, SF(1.4f)), gx;
        if (tw > avail && tw > 1) { px *= avail / tw; tw = avail; }
        gx = x + (w - (SF(22) + SF(12) + tw)) * 0.5f; if (gx < x + SF(18)) gx = x + SF(18);
        dk_ic_x = gx + SF(11); dk_ic_y = cy; dk_ic_rgb = ink;
        if (v->icon == IC_BUSY) dk_busy_on = 1;
        else if (v->icon == IC_RUNNING) { dk_run_on = 1; g_disc(G, dk_ic_x, cy, SF(5), AC(1, DK_GOOD)); }
        else dk_icon(G, v->icon == IC_PLAY ? DK_I_PLAY : v->icon == IC_INSTALL ? DK_I_DOWN : DK_I_REFRESH, dk_ic_x + (v->icon == IC_PLAY ? SF(0.5f) : 0), cy, 1.55f, AC(1, ink), SF(2.1f));
        dk_type(G, dk_cond, 700, px, v->btn, SF(1.4f), gx + SF(22) + SF(12), cy + SF(0.5f), 0, AC(1, ink), AC(1, ink));
    }
    dk_focus(G, x, y, w, h, rad, cut, cut, av_foc[HOT_PLAY]);
}
/* small buttons: kind 0 = a light outline that fills under the mouse; 1 = red (it deletes) */
static void dk_button(HDC m, void *G, RECT b, const wchar_t *label, int en, int id, int kind) {
    float hot = en ? av_hot[id] : 0, dn = en ? av_dn[id] : 0, x = (float)b.left, y = (float)b.top, w = (float)(b.right - b.left), h = (float)(b.bottom - b.top);
    uint32_t c = kind ? DK_BAD : 0xFFFFFF, tc = !en ? DK_FAINT : rgb_mix(kind ? 0xFF98A2 : DK_INK, kind ? 0x2A050C : 0x141014, hot);
    if (hot > 0.01f) g_rr(G, x, y, w, h, DK_r, AC(hot * (1 - 0.16f * dn), c));
    g_rr_line(G, x, y, w, h, DK_r, AC(en ? 0.34f + 0.30f * hot : 0.11f, c), dk_px());
    gflush(G); dk_caps(m, dk_f_btn, CR(tc), b.left, b.top, b.right - b.left, b.bottom - b.top, label, S(1));
    dk_focus(G, x, y, w, h, DK_r, 0, 0, av_foc[id]);
}
static void dk_action(HDC m, void *G, Surf *s, const View *v) {
    RECT a = L.act; int cy = (a.top + a.bottom) / 2, sx = L.play.right + S(40), right = a.right - S(262) - S(26), lsp = S(1);
    dk_play(m, G, s, v); dk_bar_on = 0;
    if (v->mode == 1) {                                                  /* the download: how far in big numbers, what has come in, how fast, the bar */
        int bx = sx + S(100), bw = right - bx, bh = imax(3, S(4)), by = cy + S(8); if (bw > S(540)) bw = S(540);
        dk_type(G, dk_cond, 700, SF(40), v->pct, SF(0.5f), (float)sx, (float)cy + SF(1), 0, 0xFFFFFFFF, 0xFFFFFFFF);
        if (bw > S(60)) {
            g_rect(G, (float)bx, (float)by, (float)bw, (float)bh, AC(0.10f, DK_EDGE));
            gflush(G);
            text(m, dk_f_small, CR(DK_BODY), bx, cy - S(21), bw, S(18), v->amt, DT_SINGLELINE);
            text(m, dk_f_small, CR(DK_LBL), bx, cy - S(21), bw, S(18), v->sp[0] ? v->sp : (v->st == ST_DOWNLOADING ? L"" : L"Paused"), DT_SINGLELINE | DT_RIGHT);
            SetRect(&dk_bar, bx, by, bx + bw, by + bh); dk_bar_on = 1; }
    } else if (v->mode == 2) {                                           /* before the first install: where the game will go, and a button to choose another place */
        int tx = sx + S(34), tw = L.change.left - S(18) - tx; const wchar_t *lbl = v->loc;
        dk_icon(G, DK_I_FOLDER, (float)sx + SF(11), (float)cy, 1.45f, AC(0.78f, 0xFFFFFF), SF(1.5f)); gflush(G);
        if (text_w_sp(m, dk_f_lbl, lbl, lsp) > tw) lbl = L"INSTALL LOCATION";
        if (text_w_sp(m, dk_f_lbl, lbl, lsp) > tw) lbl = L"LOCATION";
        text_sp(m, dk_f_lbl, CR(DK_LBL), tx, cy - S(21), tw, S(18), lbl, DT_SINGLELINE | DT_END_ELLIPSIS, lsp);
        text(m, dk_f_name, CR(DK_INK), tx, cy - S(3), tw, S(24), g_game, DT_SINGLELINE | DT_PATH_ELLIPSIS);
        dk_button(m, G, L.change, L"CHANGE", v->can_change, HOT_CHANGE, 0);
    } else {                                                             /* last played and play time */
        const wchar_t *lbl[2] = { L"LAST PLAYED", L"PLAY TIME" }, *val[2] = { v->last, v->hours }; int x = sx;
        for (int i = 0; i < 2; i++) { int wl = text_w_sp(m, dk_f_lbl, lbl[i], lsp), wv = text_w(m, dk_f_val, val[i]), wc = imax(wl, wv);
            if (x + wc > right) break;
            if (i) dk_sep(G, (float)(x - S(24)), (float)(cy - S(19)), SF(38));
            gflush(G);
            text_sp(m, dk_f_lbl, CR(DK_LBL), x, cy - S(22), wl + S(8), S(18), lbl[i], DT_SINGLELINE, lsp);
            text(m, dk_f_val, CR(DK_INK), x, cy - S(4), wv + S(8), S(30), val[i], DT_SINGLELINE);
            x += wc + S(48); }
    }
    {   /* the Steam account */
        int ax = a.right - S(262) + S(14), av = S(44), ay = cy - av / 2, tx = ax + av + S(13), tw = a.right - S(20) - tx;
        dk_sep(G, (float)(a.right - S(262) - S(6)), (float)(cy - S(21)), SF(42));
        if (v->steam) {
            void *clip = rrp((float)ax, (float)ay, (float)av, (float)av, DK_r); wchar_t ini[2] = { (wchar_t)towupper(v->name[0]), 0 };
            g_fill(G, clip, 0xFF2A242C);
            if (!g_avatar) { gflush(G); text(m, dk_f_h2, CR(0xB9AEB2), ax, ay, av, av, ini, DT_CENTER | DT_VCENTER | DT_SINGLELINE); }
            GdipSetClipPath(G, clip, 0); avatar_draw(G, ax, ay, av); GdipResetClip(G); GdipDeletePath(clip);
            g_rr_line(G, (float)ax, (float)ay, (float)av, (float)av, DK_r, AC(0.16f, DK_EDGE), dk_px());
            g_disc(G, (float)tx + SF(3.5f), (float)ay + SF(33), SF(3.2f), AC(1, DK_GOOD));
            gflush(G);
            text(m, dk_f_name, CR(DK_INK), tx, ay + S(1), tw, S(22), v->name, DT_SINGLELINE | DT_END_ELLIPSIS);
            text(m, dk_f_small, CR(DK_DIM), tx + S(13), ay + S(24), tw - S(13), S(18), v->acct2, DT_SINGLELINE | DT_END_ELLIPSIS);
        } else {                                                         /* nobody there: an empty head and shoulders */
            g_rr_line(G, (float)ax, (float)ay, (float)av, (float)av, DK_r, AC(0.16f, DK_EDGE), dk_px());
            dk_icon(G, DK_I_USER, (float)ax + (float)av * 0.5f, (float)ay + (float)av * 0.5f, 1.35f, AC(0.50f, 0xFFFFFF), SF(1.5f));
            gflush(G);
            text(m, dk_f_name, CR(DK_DIM), tx, ay + S(1), tw, S(22), L"Steam not found", DT_SINGLELINE | DT_END_ELLIPSIS);
            text(m, dk_f_small, CR(DK_LBL), tx, ay + S(24), tw, S(18), L"Open Steam to see your stats", DT_SINGLELINE | DT_END_ELLIPSIS);
        }
    }
}

/* ---- patch notes and the server card */
static void dk_head(HDC m, void *G, RECT r, const wchar_t *label) {      /* a panel's heading: a short amber bar and small capitals */
    dk_mark(G, (float)(r.left + S(20)), (float)(r.top + S(18)), SF(12)); gflush(G);
    text_sp(m, dk_f_lbl, CR(0xEAE3E0), r.left + S(31), r.top + S(14), S(220), S(20), label, DT_SINGLELINE | DT_VCENTER, S(1));
}
static void dk_tag(HDC m, void *G, int right, int top, const wchar_t *s, uint32_t rgb, int dotted) {      /* a small flat box with a word in it (and a light in front of it), ending at right */
    int sp = S(1), tw = text_w_sp(m, dk_f_lbl, s, sp), lead = dotted ? S(11) : 0, w = tw + S(16) + lead, h = S(20), x = right - w;
    g_rr(G, (float)x, (float)top, (float)w, (float)h, DK_r, AC(0.11f, rgb));
    if (dotted) g_disc(G, (float)x + SF(11), (float)top + (float)h * 0.5f, SF(2.8f), AC(1, rgb));
    gflush(G); text_sp(m, dk_f_lbl, CR(rgb), x + S(8) + lead, top, tw + S(8), h, s, DT_SINGLELINE | DT_VCENTER, sp);
}
static void dk_rule(void *G, RECT r, int y) { g_rect(G, (float)(r.left + S(20)), (float)y, (float)(r.right - r.left - S(40)), dk_px(), AC(0.075f, DK_EDGE)); }      /* a hairline across a panel */
static void dk_note_tick(void *G, int x, int y, int lh) { float q = floorf(SF(4) + 0.5f); g_rect(G, (float)x + floorf(SF(2)), (float)y + floorf(((float)lh - q) * 0.5f + SF(1)), q, q, AC(1, DK_MARK)); }
static void dk_notes(HDC m, void *G, Surf *s, const View *v) {
    RECT n = L.notes, b = L.ntext; int bw = b.right - b.left, bh = b.bottom - b.top;
    dk_head(m, G, n, L"PATCH NOTES");
    if (v->ver) dk_tag(m, G, n.right - S(20), n.top + S(14), v->vtxt, 0xC3B8BA, 0);
    dk_rule(G, n, n.top + S(45));
    if (bh < S(30) || bw < S(80)) return;
    if (v->empty) {                                                      /* nothing to read: say so, or - while the server hasn't answered yet - show where the text will be */
        gflush(G);
        if (v->loading) { static const int wd[4] = { 46, 78, 64, 70 }; for (int i = 0; i < 4 && S(8) + i * S(24) + S(12) < bh; i++) sf_rr(s, (float)b.left, (float)(b.top + S(6) + i * S(24)), (float)bw * (float)wd[i] / 100.0f, i ? SF(9) : SF(13), DK_r, 0xFFFFFF, i ? 0.045f : 0.075f); }
        else { int cy = b.top + bh / 2 - S(8); float cx = (float)(b.left + bw / 2);
            if (bh >= S(118)) dk_icon(G, DK_I_NOTE, cx, (float)cy - SF(30), 1.75f, AC(0.34f, 0xFFFFFF), SF(1.5f)); else cy -= S(16);
            gflush(G);
            text(m, dk_f_name, CR(DK_INK), b.left, cy + S(2), bw, S(22), L"No patch notes yet", DT_CENTER | DT_SINGLELINE);
            text(m, dk_f_small, CR(DK_LBL), b.left, cy + S(25), bw, S(18), L"They show up here with the next update.", DT_CENTER | DT_SINGLELINE | DT_END_ELLIPSIS); }
        return; }
    {   NoteStyle ns = { dk_f_h2, dk_f_body, CR(DK_INK), CR(DK_BODY), S(11), S(6), S(10), S(18), dk_note_tick }; int maxs = notes_box(m, G, &ns, b), pos, len;
        gflush(G); notes_fades(s, b, maxs, S(26));
        if (notes_thumb(maxs, b.top, bh, S(28), &pos, &len)) sf_rr(s, (float)(n.right - S(12)), (float)pos, SF(3), (float)len, SF(1.5f), 0xFFFFFF, 0.13f + 0.30f * av_thumb); }
}
/* a small pitch seen from above, in thin lines; the dots on it (one for every player in a match) are drawn per frame */
static int dk_mp_on; static float dk_mp_x, dk_mp_y, dk_mp_w, dk_mp_h;
static void dk_minipitch(void *G, float x, float y, float w, float h) {
    DWORD c = AC(0.13f, DK_EDGE); float lw = dk_px(), cx = floorf(x + w * 0.5f), cy = y + h * 0.5f, bw = floorf(w * 0.15f), bh = floorf(h * 0.58f), gw = floorf(w * 0.055f), gh = floorf(h * 0.27f);
    g_rr(G, x, y, w, h, DK_r, AC(0.028f, DK_EDGE)); g_rr_line(G, x, y, w, h, DK_r, c, lw);
    g_rect(G, cx, y + lw, lw, h - 2 * lw, c); g_ring(G, cx + lw * 0.5f, cy, h * 0.17f, c, lw); g_disc(G, cx + lw * 0.5f, cy, SF(1.6f), c);
    for (int k = 0; k < 2; k++) {                                        /* the two areas, each with its small box */
        float by = floorf(cy - bh * 0.5f), gy = floorf(cy - gh * 0.5f), bx = k ? x + w - lw - bw : x + lw, gx = k ? x + w - lw - gw : x + lw;
        g_rect(G, bx, by, bw, lw, c); g_rect(G, bx, by + bh - lw, bw, lw, c); g_rect(G, k ? bx : bx + bw - lw, by + lw, lw, bh - 2 * lw, c);
        g_rect(G, gx, gy, gw, lw, c); g_rect(G, gx, gy + gh - lw, gw, lw, c); g_rect(G, k ? gx : gx + gw - lw, gy + lw, lw, gh - 2 * lw, c); }
}
static void dk_server(HDC m, void *G, const View *v) {
    RECT s = L.server; int sw = s.right - s.left, sh = s.bottom - s.top, half = (sw - S(44)) / 2; uint32_t sc = v->conn ? DK_WARN : v->on ? DK_GOOD : DK_BAD;
    static const wchar_t *lbl[2] = { L"LOBBIES OPEN", L"IN MATCHES" };
    dk_head(m, G, s, L"SERVER");
    dk_tag(m, G, s.right - S(20), s.top + S(14), v->srv, sc, 1);
    dk_rule(G, s, s.top + S(45));
    for (int i = 0; i < 2; i++) { int tx = s.left + S(22) + i * half; int known = v->num[i][0] != 0x2014;
        if (i) dk_sep(G, (float)(tx - S(22)), (float)(s.top + S(62)), SF(60));
        if (known) dk_type(G, dk_cond, 700, SF(54), v->num[i], 0, (float)tx, (float)(s.top + S(82)), 0, 0xFFFFFFFF, 0xFFFFFFFF);
        else g_rect(G, (float)tx, (float)(s.top + S(80)), floorf(SF(22)), floorf(SF(4)), AC(0.22f, 0xFFFFFF));      /* (not known yet: a quiet dash) */
        gflush(G); text_sp(m, dk_f_lbl, CR(DK_LBL), tx, s.top + S(109), half - S(18), S(18), lbl[i], DT_SINGLELINE | DT_END_ELLIPSIS, S(1)); }
    if (sh >= S(178)) {                                                  /* where things stand, in a sentence */
        int y0 = s.top + S(142), ok = v->on && v->st != ST_ERROR; uint32_t dc = v->conn || v->st == ST_CHECKING || v->st == ST_WAITING ? DK_WARN : ok ? DK_GOOD : DK_BAD;
        dk_rule(G, s, y0 - S(10));
        g_disc(G, (float)(s.left + S(26)), (float)(y0 + S(9)), SF(3.2f), AC(1, dc)); gflush(G);
        { RECT rc = { s.left + S(38), y0, s.right - S(20), s.bottom - S(12) }; int lh, lines, need, py, ph, pw; TEXTMETRICW tm; SelectObject(m, dk_f_small); GetTextMetricsW(m, &tm); lh = tm.tmHeight;
          need = (text_h(m, dk_f_small, v->status, rc.right - rc.left) + lh - 1) / lh; lines = imax(1, (rc.bottom - rc.top) / lh); if (lines > need) lines = imax(1, need);
          if (lines > 3 && sh >= S(300)) lines = 3;                        /* (a tall card keeps room for the small pitch) */
          rc.bottom = rc.top + lines * lh; SelectObject(m, dk_f_small); SetTextColor(m, CR(DK_DIM)); DrawTextW(m, v->status, -1, &rc, DT_WORDBREAK | DT_EDITCONTROL | DT_END_ELLIPSIS | DT_NOPREFIX);
          py = rc.bottom + S(40); ph = s.bottom - S(22) - py; pw = sw - S(40); dk_mp_on = 0;
          if (ph >= S(70) && v->on) {                                    /* who is on the pitch right now */
              if (ph > pw * 60 / 100) ph = pw * 60 / 100; else if (ph < pw * 34 / 100) pw = ph * 100 / 34;
              dk_rule(G, s, rc.bottom + S(12)); gflush(G);
              text_sp(m, dk_f_lbl, CR(DK_LBL), s.left + S(20), py - S(21), sw - S(40), S(18), L"ON THE PITCH NOW", DT_SINGLELINE | DT_END_ELLIPSIS, S(1));
              dk_mp_x = (float)(s.left + S(20)); dk_mp_y = (float)py; dk_mp_w = (float)pw; dk_mp_h = (float)ph; dk_mp_on = 1;
              dk_minipitch(G, dk_mp_x, dk_mp_y, dk_mp_w, dk_mp_h); } }
    } else dk_mp_on = 0;
}
static void dk_paint(HDC m, void *G, Surf *s, const RECT *clip) {
    View v; view_get(&v);
    if (hits(&L.part[0], clip)) { dk_title(m, G); dk_winbtn(G, L.gear, HOT_GEAR, 0); dk_winbtn(G, L.bmin, HOT_MIN, 1); dk_winbtn(G, L.bclose, HOT_CLOSE, 2); }
    if (hits(&L.part[1], clip) && dk_art_on && dk_hello_on && v.steam && v.name[0]) { wchar_t t[120]; swprintf(t, 120, L"Welcome back, %.40ls.", v.name);
        gflush(G); text(m, dk_f_body, CR(0xD8CFCD), dk_hello_x, dk_hello_y, dk_hello_w, S(20), t, DT_SINGLELINE | DT_END_ELLIPSIS); }
    if (hits(&L.part[2], clip)) dk_action(m, G, s, &v);
    if (hits(&L.part[3], clip)) dk_notes(m, G, s, &v);
    if (hits(&L.part[4], clip)) dk_server(m, G, &v);
}

/* ---- Settings */
static void dk_toggle(void *G, RECT r, float on, int id) {              /* a flat switch with a square knob: amber when it is on */
    float hot = av_hot[id], x = (float)r.left, y = (float)r.top, w = (float)(r.right - r.left), h = (float)(r.bottom - r.top), ks = h - SF(8), kx = x + SF(4) + on * (w - SF(8) - ks);
    g_rr(G, x, y, w, h, SF(4), AC(1, rgb_mix(rgb_mix(0x2A252D, 0x39333B, hot), rgb_mix(DK_AMBER, 0xFFD592, hot), on)));
    g_rr_line(G, x, y, w, h, SF(4), AC(0.10f * (1 - on), DK_EDGE), dk_px());
    g_rr(G, kx, y + SF(4), ks, ks, SF(2.5f), AC(1, rgb_mix(rgb_mix(0x8F878C, 0xB5ADB1, hot), DK_DARK, on)));
    dk_focus(G, x, y, w, h, SF(4), 0, 0, av_foc[id]);
}
static void dk_pick(void *G, RECT r, int i) {                            /* a look in the picker: its small sign; the one in use has an amber frame */
    float sel = av_sel[i], hot = av_hot[HOT_THEME + i], dn = av_dn[HOT_THEME + i], foc = av_foc[HOT_THEME + i], lift = floorf(SF(2) * hot * (1 - dn) + 0.5f);
    float x = (float)r.left, y = (float)r.top - lift, w = (float)(r.right - r.left), rad = SF(5); void *p; RECT q = { r.left, r.top - (int)lift, r.right, r.bottom - (int)lift };
    g_rr(G, x, y + SF(3) + lift, w, w, rad, AC(0.36f, 0x000000));
    p = rrp(x, y, w, w, rad); GdipSetClipPath(G, p, 0); THEMES[i].skin->chip(G, q); GdipResetClip(G); GdipDeletePath(p);
    g_rr_line(G, x, y, w, w, rad, AC(0.18f + 0.24f * hot, 0xFFFFFF), dk_px());
    if (sel > 0.01f) g_rr_line(G, x - SF(3.5f), y - SF(3.5f), w + SF(7), w + SF(7), rad + SF(3.5f), AC(sel, DK_AMBER), SF(2));
    if (foc > 0.01f) g_rr_line(G, x - SF(7), y - SF(7), w + SF(14), w + SF(14), rad + SF(7), AC(0.9f * foc, DK_CREAM), SF(1.6f));
}
static void dk_settings(HDC m, void *G, Surf *s) {
    RECT c = L.set; float x = (float)c.left, y = (float)c.top, w = (float)(c.right - c.left), h = (float)(c.bottom - c.top), rad = SF(8);
    int lx = c.left + S(26), rw = c.right - c.left - S(52), top = c.top + S(62), row = L.srow; View v; view_get(&v);
    gflush(G);
    dk_box_soft(s, x, y + SF(10), w, h, rad, 0, 0, SF(30), 0x000000, 0.60f, 0);
    dk_box(s, x, y, w, h, rad, 0, 0, 0x1C181F, 0x131016, 1); dk_box_line(s, x, y, w, h, rad, 0, 0, dk_px(), DK_EDGE, 0.15f, 0.06f);
    dk_mark(G, (float)lx, (float)(c.top + S(25)), SF(12)); gflush(G);
    text_sp(m, dk_f_lbl, CR(0xEAE3E0), lx + S(11), c.top + S(21), S(200), S(20), L"SETTINGS", DT_SINGLELINE | DT_VCENTER, S(1));
    dk_winbtn(G, L.sclose, HOT_SCLOSE, 3);
    for (int i = 0; i <= 5; i++) g_rect(G, (float)lx, (float)(top + i * row), (float)rw, dk_px(), AC(0.075f, DK_EDGE));
    gflush(G);
    for (int i = 0; i < 2; i++) { int ty = top + i * row, tw = L.tog[i].left - S(20) - lx;
        text(m, dk_f_name, CR(DK_INK), lx, ty + S(14), tw, S(22), SET_T[i], DT_SINGLELINE | DT_END_ELLIPSIS);
        text(m, dk_f_small, CR(DK_DIM), lx, ty + S(37), tw, S(36), SET_S[i], DT_WORDBREAK | DT_END_ELLIPSIS | DT_EDITCONTROL);
        dk_toggle(G, L.tog[i], av_tog[i], i ? HOT_TOG2 : HOT_TOG1); gflush(G); }
    {   int ty = top + 2 * row, tw = L.sw[0].left - S(20) - lx, show = theme_shown(); wchar_t line[96]; swprintf(line, 96, L"%ls  \x2022  %ls", THEMES[show].name, THEMES[show].about);
        text(m, dk_f_name, CR(DK_INK), lx, ty + S(14), tw, S(22), L"Theme", DT_SINGLELINE);
        text(m, dk_f_small, CR(DK_DIM), lx, ty + S(37), tw, S(36), line, DT_WORDBREAK | DT_END_ELLIPSIS | DT_EDITCONTROL);
        for (int i = 0; i < NTHEMES; i++) dk_pick(G, L.sw[i], i); gflush(G); }
    {   int ty = top + 3 * row, tw = L.sfolder.left - S(20) - lx;
        text(m, dk_f_name, CR(DK_INK), lx, ty + S(14), tw, S(22), L"Game folder", DT_SINGLELINE);
        text(m, dk_f_small, CR(DK_DIM), lx, ty + S(37), tw, S(18), g_game, DT_SINGLELINE | DT_PATH_ELLIPSIS);
        dk_button(m, G, L.sfolder, L"OPEN", v.have_dir, HOT_SFOLDER, 0); }
    {   int ty = top + 4 * row, tw = L.sunin.left - S(20) - lx;
        text(m, dk_f_name, CR(DK_INK), lx, ty + S(14), tw, S(22), L"Uninstall the game", DT_SINGLELINE);
        text(m, dk_f_small, CR(DK_DIM), lx, ty + S(37), tw, S(36), v.unin_sub, DT_WORDBREAK | DT_END_ELLIPSIS | DT_EDITCONTROL);
        dk_button(m, G, L.sunin, L"UNINSTALL", v.can_unin, HOT_SUNIN, 1); }
    text(m, dk_f_small, CR(DK_FAINT), lx, c.bottom - S(33), rw, S(18), v.foot, DT_SINGLELINE | DT_END_ELLIPSIS);
}

/* ---- what moves
 * Made once per size, with the picture (dk_fx_build): for every pixel around the sun how much of the turning rays and of the
 * breathing glow it takes and its direction from the sun; and the drifting clouds as small pictures of their own. A frame
 * then only looks things up and adds them. Everything is in the picture's own pixels; the frame adds where the picture is. */
static uint16_t *dk_la; static uint8_t *dk_lr, *dk_lb; static int *dk_ls; static int dk_lx0, dk_lwd, dk_lht;      /* direction, rays' share, glow's share; each row's first and last pixel that takes any */
typedef struct { uint32_t *px; int *sp; int w, h; float y, speed, ph, depth; } DkCloud;      /* its pixels (colour already times its strength), each row's first and last, where it floats, how fast, how near */
#define DK_NCL 5
static DkCloud dk_cl[DK_NCL];
static void dk_mkcloud(DkCloud *c, int w, int h, int seed, float k, float dens, float lit) {
    float *D = malloc(sizeof(float) * (size_t)w * (h + 1)); int ks = imax(1, (int)(2.4f * k + 0.5f));
    free(c->px); free(c->sp); c->px = malloc(sizeof(uint32_t) * (size_t)w * h); c->sp = malloc(sizeof(int) * (size_t)h * 2); c->w = w; c->h = h;
    if (!D || !c->px || !c->sp) { free(D); free(c->px); free(c->sp); c->px = NULL; c->sp = NULL; c->w = c->h = 0; return; }
    for (int y = 0; y < h; y++) for (int x = 0; x < w; x++) { float u = ((float)x + 0.5f) / (float)w, v = ((float)y + 0.5f) / (float)h, eu = 4 * u * (1 - u), ev = 1 - powf(fabsf(2 * v - 1), 1.7f), n;
        eu = powf(eu, 0.75f); n = fbm((float)x / k * 0.0110f + (float)seed * 13.7f, (float)y / k * 0.085f + (float)seed * 7.1f, 4);
        D[(size_t)y * w + x] = smooth01((n * 0.80f + 0.44f * eu * ev - 0.60f) / 0.22f); }
    for (int x = 0; x < w; x++) D[(size_t)h * w + x] = 0;
    for (int y = 0; y < h; y++) { int a0 = w, a1 = 0; float v = ((float)y + 0.5f) / (float)h;
        for (int x = 0; x < w; x++) { float d0 = D[(size_t)y * w + x], d1 = D[(size_t)imin(y + ks, h) * w + x], l = clamp01((d0 - d1) * 1.7f) * lit, al = d0 * dens, r, g, b; int ai;
            r = mixf(58, 104, v); g = mixf(24, 38, v); b = mixf(72, 88, v);
            r += (255 - r) * l; g += (150 - g) * l; b += (96 - b) * l;
            ai = (int)(al * 255.0f + 0.5f); if (ai > 0) { if (x < a0) a0 = x; a1 = x + 1; }
            c->px[(size_t)y * w + x] = ((uint32_t)ai << 24) | ((uint32_t)(r * al + 0.5f) << 16) | ((uint32_t)(g * al + 0.5f) << 8) | (uint32_t)(b * al + 0.5f); }
        c->sp[y * 2] = a0; c->sp[y * 2 + 1] = a1; }
    free(D);
}
static void dk_fx_build(int hw, int hh) {
    float H = (float)hh, sx = dk_sc.sx, sy = dk_sc.sy, sr = dk_sc.sr, R = H * 1.22f, Rb = H * 0.80f;
    int X0 = imax(0, (int)(sx - R)), X1 = imin(hw, (int)(sx + R) + 1), w = X1 - X0, h = hh;
    free(dk_la); free(dk_lr); free(dk_lb); free(dk_ls); dk_la = NULL; dk_lr = dk_lb = NULL; dk_ls = NULL; dk_lwd = dk_lht = 0;
    if (w > 0 && h > 0) { dk_la = malloc(sizeof(uint16_t) * (size_t)w * h); dk_lr = malloc((size_t)w * h); dk_lb = malloc((size_t)w * h); dk_ls = malloc(sizeof(int) * (size_t)h * 2); }
    if (dk_la && dk_lr && dk_lb && dk_ls) { dk_lx0 = X0; dk_lwd = w; dk_lht = h;
        for (int j = 0; j < h; j++) { int a0 = w, a1 = 0; float py = (float)j + 0.5f, dy = py - sy; const uint8_t *mk = dk_sky + (size_t)j * hw + X0;
            for (int i = 0; i < w; i++) { float px = (float)(X0 + i) + 0.5f, dx = px - sx, d, o = (float)mk[i]; size_t k = (size_t)j * w + i; int rv = 0, bv = 0;
                dk_la[k] = 0;
                if (o > 0) {
                    if (j >= dk_sc.pit) bv = (int)(o * 0.62f);
                    else if (j < dk_sc.skyb && (d = sqrtf(dx * dx + dy * dy)) < R) { float f = 1 - d / R, g;
                        rv = (int)(f * sqrtf(f) * smooth01((d - sr * 1.15f) / (sr * 1.9f)) * o + 0.5f);
                        if (d < Rb) { g = 1 - d / Rb; bv = (int)(g * g * o + 0.5f); } }
                    if (rv | bv) { dk_la[k] = (uint16_t)((int)((atan2f(dy, dx) + 3.14159265f) * (2048.0f / 6.2831853f)) & 2047); if (i < a0) a0 = i; a1 = i + 1; } }
                dk_lr[k] = (uint8_t)rv; dk_lb[k] = (uint8_t)bv; }
            dk_ls[j * 2] = a0; dk_ls[j * 2 + 1] = a1; } }
    else { free(dk_la); free(dk_lr); free(dk_lb); free(dk_ls); dk_la = NULL; dk_lr = dk_lb = NULL; dk_ls = NULL; }
    {   /* the clouds: their size goes with the picture's */
        static const struct { int w, h, seed; float yf, speed, depth, dens, lit; } def[DK_NCL] = {
            { 380, 34, 3, 0.02f, 10.5f, 1.00f, 0.80f, 0.60f }, { 280, 24, 11, 0.34f, 7.0f, 0.66f, 0.74f, 0.80f }, { 240, 19, 23, 0.62f, 5.4f, 0.52f, 0.70f, 0.95f },
            { 200, 13, 31, 0.84f, 3.6f, 0.32f, 0.62f, 1.00f }, { 320, 12, 57, 0.0f, 4.6f, 0.44f, 0.66f, 1.00f } };
        float k = H / 250.0f, skyh = H * 0.335f; if (k < 0.6f) k = 0.6f; if (k > 1.8f) k = 1.8f;
        for (int i = 0; i < DK_NCL; i++) { DkCloud *c = &dk_cl[i]; int cw = (int)((float)def[i].w * k), chh = (int)((float)def[i].h * k); float room = skyh - (float)chh;
            dk_mkcloud(c, cw, chh, def[i].seed, k, def[i].dens, def[i].lit);
            c->y = i == DK_NCL - 1 ? sy - sr * 0.42f - (float)chh * 0.5f : H * 0.012f + def[i].yf * (room > 0 ? room : 0);      /* (the last one, a thin streak, crosses the sun) */
            c->speed = def[i].speed * k; c->depth = def[i].depth; c->ph = sc_hash(def[i].seed, 77); } }
}
static inline uint32_t dk_hash8(int x, int y) { uint32_t n = (uint32_t)x * 0x9E3779B1u + (uint32_t)y * 0x85EBCA77u; n ^= n >> 15; n *= 0x2C1B3C6Du; return n >> 24; }
static void dk_fx_light(Surf *s, int ox, int oy, float fade, float t, float mxs) {      /* the rays turn, the glow breathes */
    static uint16_t lut[2048]; float p1 = t * 0.0200f + mxs * 0.050f, p2 = t * 0.0125f - mxs * 0.030f, p3 = t * 0.0070f, A = 25.0f * 256.0f * fade; int kb, Y0, Y1;
    if (!dk_la || fade <= 0.004f) return;
    for (int i = 0; i < 2048; i++) { float th = (float)i * (6.2831853f / 2048.0f), v = 0.50f * sinf(7.0f * (th + p1)) + 0.34f * sinf(11.0f * (th - p2) + 1.7f) + 0.26f * sinf(18.0f * (th + p3) + 4.1f);
        v = v - 0.10f; v = v < 0 ? 0 : v * v; lut[i] = (uint16_t)(A * (v > 1 ? 1 : v)); }
    kb = (int)(17.0f * 256.0f * fade * (0.5f + 0.5f * sinf(t * (6.2831853f / 7.0f))));
    Y0 = imax(s->y0, oy); Y1 = imin(s->y1, oy + dk_lht);
    for (int yy = Y0; yy < Y1; yy++) { int j = yy - oy, a0 = imax(dk_ls[j * 2], s->x0 - ox - dk_lx0), a1 = imin(dk_ls[j * 2 + 1], s->x1 - ox - dk_lx0); size_t o = (size_t)j * dk_lwd;
        const uint16_t *la = dk_la + o; const uint8_t *lr = dk_lr + o, *lb = dk_lb + o; uint32_t *q = s->px + (size_t)yy * s->W + ox + dk_lx0;
        for (int i = a0; i < a1; i++) { int lv = ((int)lr[i] * (int)lut[la[i]] + (int)lb[i] * kb) >> 8, dz, r, g, b; uint32_t c;
            if (lv < 20) continue;
            dz = (int)dk_hash8(dk_lx0 + i, j); r = (lv + dz) >> 8; g = (((lv * 182) >> 8) + dz) >> 8; b = (((lv * 116) >> 8) + (dz ^ 0x5A)) >> 8;
            if (!(r | g)) continue;
            c = q[i]; r += (int)((c >> 16) & 255); g += (int)((c >> 8) & 255); b += (int)(c & 255); if (r > 255) r = 255; if (g > 255) g = 255; if (b > 255) b = 255;
            q[i] = 0xFF000000u | ((uint32_t)r << 16) | ((uint32_t)g << 8) | (uint32_t)b; } }
}
static void dk_fx_clouds(Surf *s, int ox, int oy, float fade, float t, float mxs) {      /* they pass behind the masts and the roof, and melt away before they reach the headline */
    int hw = dk_art_w, kf = (int)(fade * 256.0f + 0.5f);
    if (kf <= 0) return;
    for (int ci = DK_NCL - 1; ci >= 0; ci--) { const DkCloud *c = &dk_cl[ci]; float span, xf, fr; int xi, f1, y0;
        if (!c->px || c->w < 2) continue;
        span = (float)(hw + c->w); xf = (float)hw - fmodf(t * c->speed + c->ph * span, span) - mxs * c->depth * SF(6);
        xi = (int)floorf(xf); fr = xf - (float)xi; f1 = (int)(fr * 256.0f); y0 = (int)c->y;
        for (int j = 0; j < c->h; j++) { int ly = y0 + j, yy = oy + ly, a0 = c->sp[j * 2], a1 = c->sp[j * 2 + 1] + 1, X0, X1; const uint32_t *src = c->px + (size_t)j * c->w; const uint8_t *mk; uint32_t *row;
            if (ly < 0 || ly >= dk_sc.skyb || yy < s->y0 || yy >= s->y1 || a0 >= a1 - 1) continue;
            X0 = imax(imax(xi + a0, 0), s->x0 - ox); X1 = imin(imin(xi + a1, hw), s->x1 - ox); mk = dk_sky + (size_t)ly * hw; row = s->px + (size_t)yy * s->W + ox;
            for (int lx = X0; lx < X1; lx++) { int i = lx - xi, km = ((int)mk[lx] * kf) >> 8; uint32_t p1, p0, rb, ag, d, ia;
                if (km <= 0) continue;
                p1 = i < c->w ? src[i] : 0; p0 = i > 0 ? src[i - 1] : 0; if (!(p0 | p1)) continue;
                rb = (((p1 & 0xFF00FFu) * (uint32_t)(256 - f1) + (p0 & 0xFF00FFu) * (uint32_t)f1) >> 8) & 0xFF00FFu; ag = ((((p1 >> 8) & 0xFF00FFu) * (uint32_t)(256 - f1) + ((p0 >> 8) & 0xFF00FFu) * (uint32_t)f1) >> 8) & 0xFF00FFu;
                if (km < 255) { rb = ((rb * (uint32_t)km) >> 8) & 0xFF00FFu; ag = ((ag * (uint32_t)km) >> 8) & 0xFF00FFu; }
                ia = 256 - ((ag >> 16) + (ag >> 23)); d = row[lx];
                row[lx] = 0xFF000000u | (((((d & 0xFF00FFu) * ia) >> 8) & 0xFF00FFu) + rb) | ((((((d >> 8) & 0xFFu) * ia) >> 8) + (ag & 0xFFu)) << 8); } } }
}
static float dk_open(float lx, float ly) {                               /* how open the sky is at a place of the picture: 0 .. 1 */
    int x = (int)lx, y = (int)ly; if (!dk_sky || x < 0 || y < 0 || x >= dk_art_w || y >= dk_sc.skyb) return 0;
    return (float)dk_sky[(size_t)y * dk_art_w + x] * (1.0f / 255.0f);
}
static void dk_bird(Surf *s, float x, float y, float sz, float flap, float a) {      /* two wings from one point */
    float ty = y - sz * (0.10f + 0.62f * flap), my = y - sz * (0.34f + 0.16f * flap), lw = fmaxf(sz * 0.26f, 1.0f);
    sf_line(s, x, y, x - sz * 0.55f, my, lw, 0x1E0C26, a); sf_line(s, x - sz * 0.55f, my, x - sz * 1.08f, ty, lw * 0.85f, 0x1E0C26, a);
    sf_line(s, x, y, x + sz * 0.55f, my, lw, 0x1E0C26, a); sf_line(s, x + sz * 0.55f, my, x + sz * 1.08f, ty, lw * 0.85f, 0x1E0C26, a);
}
static void dk_fx(HDC m, Surf *s, float fade) {
    static float mxs; static double mt = -1, sw_t0 = -100; static int sw_prev;
    double now = now_s(); void *G = NULL; float t = (float)g_amb_t; RECT hr = L.hero;
    if (!s->px) return;
    {   /* the mouse, followed slowly: -1 .. 1 across the window (it moves the light a little) */
        float want = g_mouse_in && L.W > 0 ? clamp01((float)g_mouse.x / (float)L.W) * 2.0f - 1.0f : 0.0f; double dt = mt < 0 ? 0 : now - mt; mt = now;
        if (!g_motion) mxs = 0; else if (dt > 0 && dt < 0.25) mxs += (want - mxs) * (1.0f - expf(-(float)dt / 0.55f)); else if (dt >= 0.25 || dt < 0) mxs = want; }
    if (fade > 0.004f && dk_art_on && dk_art && dk_sky && dk_art_w == hr.right - hr.left && dk_art_h == hr.bottom - hr.top) {
        Surf h = *s; int ox = hr.left, oy = hr.top; float W = (float)dk_art_w, H = (float)dk_art_h, sx = dk_sc.sx, sy = dk_sc.sy;
        h.x0 = imax(s->x0, hr.left + 1); h.x1 = imin(s->x1, hr.right - 1); h.y0 = imax(s->y0, hr.top + 1); h.y1 = imin(s->y1, hr.bottom - 1);
        dk_fx_light(&h, ox, oy, fade, t, mxs);
        dk_fx_clouds(&h, ox, oy, fade, t, mxs);
        for (int i = 0; i < 3; i++) { float br = 0.5f + 0.5f * sinf(t * 0.55f + (float)i * 2.1f); sf_glow(&h, (float)ox + dk_sc.lx[i], (float)oy + dk_sc.ly[i], dk_sc.lr[i] * (0.90f + 0.20f * br), 0xFFD2A0, (0.035f + 0.075f * br) * fade * dk_sc.lk[i]); }      /* the lamps shimmer */
        {   /* dust in the light near the sun: it rises slowly, sways, comes and goes */
            float rx = H * 0.95f, ry = H * 0.30f;
            for (int i = 0; i < 16; i++) { float h1 = sc_hash(i, 601), h2 = sc_hash(i, 613), h3 = sc_hash(i, 617), spd = 0.5f + 0.9f * h3, u = t * 0.030f * spd + h2, ph, x, y, o, al; u -= floorf(u);
                ph = sinf(3.14159265f * u); x = sx + (h1 * 2 - 1) * rx + SF(9) * sinf(t * 0.19f * spd + h2 * 6.283f) + mxs * (0.4f + h3) * SF(8); y = sy + ry * 0.30f - (h2 * 0.35f + u * 0.9f) * ry;
                o = dk_open(x, y); al = ph * ph * (0.55f + 0.45f * sinf(t * 0.9f * spd + h1 * 6.283f)) * o * fade; if (al < 0.02f) continue;
                sf_glow(&h, (float)ox + x, (float)oy + y, SF(2.2f) + SF(2.8f) * h3, 0xFFD8A0, 0.42f * al); } }
        if (g_motion) {                                                  /* now and then a few birds, far away, flying off into the evening */
            const double cyc = 23.0, life = 15.0; int k = (int)(g_amb_t / cyc); float ph = (float)((g_amb_t - (double)k * cyc) / life), left = dk_sc.tx1 + W * 0.05f, bot = H * 0.30f;
            if (ph < 1.0f && sc_hash(k, 701) < 0.74f && W - left > SF(240)) {
                float x0 = W + SF(30), x1 = left + SF(40), y0 = H * 0.06f + sc_hash(k, 703) * bot * 0.55f, y1 = y0 - H * 0.03f + sc_hash(k, 709) * H * 0.07f;
                float bx = mixf(x0, x1, ph), by = mixf(y0, y1, ph) + SF(4) * sinf(ph * 9.0f), sz = fmaxf(H * 0.019f, SF(3.2f)) * (1 - 0.50f * ph), al = 0.80f * smooth01((1 - ph) / 0.28f) * fade; int n = 4 + (int)(sc_hash(k, 711) * 3.0f);
                for (int i = 0; i < n; i++) { int rowi = (i + 1) / 2; float sd = (i & 1) ? 1.0f : -1.0f, bxo = (float)rowi * 2.7f * sz + sc_hash(k * 8 + i, 721) * sz, byo = sd * (float)rowi * 1.5f * sz + (sc_hash(k * 8 + i, 723) - 0.5f) * sz, fl, px = bx + bxo, py = by + byo, o;
                    fl = sinf(t * (5.0f + 1.4f * sc_hash(k * 8 + i, 727)) + (float)i * 1.9f); fl = fl * (0.55f + 0.45f * sinf(t * 0.5f + (float)i));      /* (they beat their wings, and glide in between) */
                    o = dk_open(px, py) * dk_open(px - sz, py) * dk_open(px + sz, py); if (o > 0.02f) dk_bird(&h, (float)ox + px, (float)oy + py, sz, fl, al * o); } } }
    }
    if (dk_mp_on && fade > 0.004f) {                                     /* one dot for every player in a match, amber against white, never quite still */
        static const float ux[11] = { 0.44f, 0.31f, 0.19f, 0.06f, 0.42f, 0.33f, 0.17f, 0.30f, 0.36f, 0.20f, 0.21f }, uy[11] = { 0.38f, 0.56f, 0.40f, 0.50f, 0.66f, 0.30f, 0.64f, 0.84f, 0.12f, 0.16f, 0.86f };
        float n = av_num[1] < 0 ? 0 : av_num[1]; if (n > 22) n = 22;
        for (int i = 0; i < 22; i++) { float al = clamp01(n - (float)i) * fade, h1 = sc_hash(i, 41), h2 = sc_hash(i, 77), x, y; int away = i & 1, k = i >> 1; if (al <= 0.01f) break;
            x = dk_mp_x + dk_mp_w * (away ? 1.0f - ux[k] : ux[k]) + SF(3.0f) * sinf(t * (0.35f + 0.40f * h1) + h2 * 6.28f);
            y = dk_mp_y + dk_mp_h * (away ? 1.0f - uy[k] : uy[k]) + SF(2.4f) * sinf(t * (0.30f + 0.40f * h2) + h1 * 6.28f);
            sf_disc(s, x, y, SF(2.7f), 0, away ? 0xF4F0EE : DK_AMBER, al); }
    }
    if (!g_fx_dyn) return;
    if (g_motion) {                                                      /* the mouse arrives on the main button: a warm light sweeps across it, once */
        int hotnow = dk_lit_on && g_hot == HOT_PLAY && !g_settings; float ph;
        if (hotnow && !sw_prev) sw_t0 = now; sw_prev = hotnow; ph = (float)((now - sw_t0) / 0.62);
        if (ph > 0 && ph < 1 && dk_lit_on) { RECT r = L.play; float x = (float)r.left, y = (float)r.top + floorf(dk_px() * av_dn[HOT_PLAY] + 0.5f), w = (float)(r.right - r.left), h = (float)(r.bottom - r.top), hw = w * 0.5f, hh = h * 0.5f, c = x - w * 0.25f + w * 1.5f * ease_io(ph), bwid = SF(26), en = sinf(3.14159265f * ph); en = sqrtf(en) * 0.42f;
            for (int yy = imax(s->y0, (int)y); yy < imin(s->y1, (int)(y + h) + 1); yy++) { uint32_t *row = s->px + (size_t)yy * s->W; float py = (float)yy + 0.5f;
                for (int xx = imax(s->x0, (int)(c - bwid * 2.6f - hh)); xx < imin(s->x1, (int)(c + bwid * 2.6f + hh) + 1); xx++) { float pxx = (float)xx + 0.5f, cov, d, k; if (pxx < x || pxx > x + w) continue;
                    cov = 0.5f - dk_sd(pxx, py, x + hw, y + hh, hw, hh, DK_r, SF(14), SF(14)); if (cov <= 0) continue; if (cov > 1) cov = 1;
                    d = (pxx - c + (py - (y + hh)) * 1.0f) / bwid; k = expf(-d * d) * en * cov; if (k > 0.004f) px_over(row + xx, 0xFFFFFF, k); } } } }
    if (dk_bar_on && av_prog > 0.0005f) {                                /* the bar: amber from the left; while it comes in, a light runs along it */
        float bx = (float)dk_bar.left, bw = (float)(dk_bar.right - dk_bar.left), fw = bw * av_prog, hx; int live = g_motion && g_state == ST_DOWNLOADING;
        float lp = live ? bx - SF(60) + (fw + SF(120)) * (float)fmod(now * 0.55, 1.0) : -1.0e6f;
        if (fw < SF(3)) fw = SF(3); hx = bx + fw;
        for (int yy = imax(s->y0, dk_bar.top); yy < imin(s->y1, dk_bar.bottom); yy++) { uint32_t *row = s->px + (size_t)yy * s->W;
            for (int xx = imax(s->x0, dk_bar.left); xx < imin(s->x1, (int)hx + 1); xx++) { float cov = clamp01(hx - (float)xx), d = ((float)xx + 0.5f - lp) / SF(30);
                px_over(row + xx, live && d > -3 && d < 3 ? rgb_mix(DK_AMBER, 0xFFFFFF, 0.55f * expf(-d * d)) : DK_AMBER, cov); } }
    }
    if (dk_busy_on && spinning()) {                                      /* busy: short strokes in a ring that light up one after the other */
        float ph0 = g_spin / 360.0f; if (!G) G = graphics_on(m);
        for (int i = 0; i < 10; i++) { float an = (float)i * 0.62831853f - 1.5707963f, ph = ph0 - (float)i / 10.0f, al, ca = cosf(an), sa = sinf(an); ph -= floorf(ph);
            al = 0.20f + 0.80f * fmaxf(powf(1.0f - ph, 2.2f), smooth01((ph - 0.90f) / 0.10f));
            g_seg(G, dk_ic_x + ca * SF(5.2f), dk_ic_y + sa * SF(5.2f), dk_ic_x + ca * SF(9.4f), dk_ic_y + sa * SF(9.4f), AC(al, dk_ic_rgb), SF(2.0f), 1); } }
    else if (dk_busy_on) { if (!G) G = graphics_on(m); dk_icon(G, DK_I_REFRESH, dk_ic_x, dk_ic_y, 1.55f, AC(1, dk_ic_rgb), SF(2.1f)); }
    if (G) { gflush(G); GdipDeleteGraphics(G); }
}
/* this look as a small sign: the evening sky over a dark stand and its mast, the sun low behind it */
static void dk_chip(void *G, RECT r) {
    if (look_pic(G, r, T_DUSK)) return;      /* build 39: a piece of this look's own picture; below, the sign of the builds before, if the picture is not there */
    float x = (float)r.left, y = (float)r.top, w = (float)(r.right - r.left), h = (float)(r.bottom - r.top), u = w / 28.0f; void *p = rrp(x, y, w, h, 0), *b; GpPointF a = { 0, y - 1 }, z = { 0, y + h * 0.80f };
    GdipCreateLineBrush(&a, &z, 0xFF2B1247, 0xFFFF9A50, 0, &b);
    { static const float pos[4] = { 0.0f, 0.42f, 0.74f, 1.0f }; static const DWORD col[4] = { 0xFF22103C, 0xFF7A2462, 0xFFE8623E, 0xFFFFB259 }; GdipSetLinePresetBlend(b, col, pos, 4); }
    GdipFillPath(G, b, p); GdipDeleteBrush(b); GdipDeletePath(p);
    g_disc(G, x + 17.5f * u, y + 16.0f * u, 7.4f * u, AC(0.30f, 0xFFD08A)); g_disc(G, x + 17.5f * u, y + 16.0f * u, 4.4f * u, 0xFFFFF0C8);
    { GpPointF q[4] = { { x, y + 17.0f * u }, { x + w, y + 20.0f * u }, { x + w, y + h }, { x, y + h } }; g_poly(G, q, 4, 0xFF120818); }
    g_rect(G, x + 5.6f * u, y + 7.0f * u, 1.3f * u, 11.0f * u, 0xFF120818); g_rect(G, x + 3.4f * u, y + 5.4f * u, 5.7f * u, 2.6f * u, 0xFF120818);
}
static const Skin SK_DUSK = { dk_fonts, dk_layout, dk_backdrop, dk_paint, dk_settings, dk_fx, dk_chip, 60.0f, 0 };
