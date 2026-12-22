/* th_abyss.h - build 35, the look "Abyss": a football pitch at the bottom of the sea.
 * The arrangement is Floodlight's, the one players know: title bar, picture panel, play bar, patch notes beside the server
 * card - solid panels, tall narrow capitals. The picture is this look's own: a sunken ground seen from the centre circle,
 * the goal and the stand behind it fading into blue haze, the white lines glowing faintly, and the light of the day
 * falling through the water in slow shafts that sway, with the net of light the waves throw moving over the grass and
 * small things drifting upward at three depths. Around it the interface is kept plain, as drawn by hand: flat dark panels
 * with one hairline and a soft shadow, one small radius, white letters and numbers, and one colour (aqua) that is used
 * only for the main button, for what is switched on or chosen, and for the short line under the headline. Only the main
 * button has a shape of its own: one corner cut off. */
enum { AB_INK = 0xEEF3F6, AB_DIM = 0xA4B1BB, AB_LBL = 0x82909B, AB_FAINT = 0x56626C, AB_BODY = 0xC3CDD5,      /* text; second lines; small labels; what is switched off; the notes */
       AB_CYAN = 0x3AD6D2, AB_MARK = 0x2E9BA2, AB_NAVY = 0x04222E, AB_RIM = 0xDCE9F2,                         /* the one colour; the same, quiet (the bars in front of headings); words on it; hairlines */
       AB_GOOD = 0x5FF0B0, AB_WARN = 0xFFD27A, AB_BAD = 0xFF6B7F };
#define AB_RAD SF(8)                                                     /* the one radius of panels */
#define AB_PCUT SF(16)                                                   /* the main button's cut corner */
#define AB_R2 0.70710678f
static HFONT ab_f_lbl, ab_f_val, ab_f_body, ab_f_small, ab_f_h2, ab_f_title, ab_f_name, ab_f_btn;
static const wchar_t *ab_cond = L"Bahnschrift Condensed", *ab_semi = L"Bahnschrift SemiCondensed";
static void ab_fonts(void) {
    static int looked; HFONT *all[] = { &ab_f_lbl, &ab_f_val, &ab_f_body, &ab_f_small, &ab_f_h2, &ab_f_title, &ab_f_name, &ab_f_btn };
    if (!looked) { looked = 1; ab_cond = font_pick(L"Bahnschrift Condensed", L"Arial Narrow", f_disp(1)); ab_semi = font_pick(L"Bahnschrift SemiCondensed", L"Bahnschrift", F_BODY); }
    for (unsigned i = 0; i < sizeof all / sizeof *all; i++) if (*all[i]) DeleteObject(*all[i]);
    ab_f_lbl = mkfont(11, g_fonts_ok ? 500 : 700, f_disp(0)); ab_f_title = mkfont(12, 700, f_disp(1)); ab_f_h2 = mkfont(17, 700, f_disp(1)); ab_f_btn = mkfont(12, 700, f_disp(1));
    ab_f_val = mkfont(21, 600, ab_semi); ab_f_body = mkfont(14, 400, F_BODY); ab_f_small = mkfont(12, 400, F_BODY); ab_f_name = mkfont(15, 600, F_BODY);
}
static void ab_layout(void) {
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

/* ---- the shape: a box with round corners whose top right corner is cut off */
static float ab_px(void) { float l = floorf(DP + 0.25f); return l < 1 ? 1 : l; }      /* a hairline on this screen */
static inline float ab_sd(float px, float py, float cx, float cy, float hw, float hh, float r, float cut) {      /* how far outside it a point is (negative = inside) */
    float d = sd_rr(px, py, cx, cy, hw, hh, r), c = ((px - cx) - (py - cy) - hw - hh + cut) * AB_R2;
    return d > c ? d : c;
}
static void *ab_cutp(float x, float y, float w, float h, float r, float cut) {      /* its outline, for GDI+ */
    void *p; float d = 2 * r; GdipCreatePath(0, &p);
    if (cut > h) cut = h; if (cut > w) cut = w;
    if (r >= 0.5f) GdipAddPathArc(p, x, y, d, d, 180, 90); else GdipAddPathLine(p, x, y + h * 0.5f, x, y);
    GdipAddPathLine(p, x + w - cut, y, x + w, y + cut);
    if (r >= 0.5f) { GdipAddPathArc(p, x + w - d, y + h - d, d, d, 0, 90); GdipAddPathArc(p, x, y + h - d, d, d, 90, 90); }
    else GdipAddPathLine(p, x + w, y + h, x, y + h);
    GdipClosePathFigure(p); return p;
}
/* filled, its colour going from c0 at the top to c1 at the bottom (no bands: every pixel gets half a step of grain) */
static void ab_box(Surf *s, float x, float y, float w, float h, float r, float cut, uint32_t c0, uint32_t c1, float a) {
    if (w <= 0 || h <= 0 || a <= 0) return;
    float hw = w * 0.5f, hh = h * 0.5f, cx = x + hw, cy = y + hh, top; if (r > hw) r = hw; if (r > hh) r = hh; top = r > cut ? r : cut;
    int X0 = imax(s->x0, (int)floorf(x - 1)), X1 = imin(s->x1, (int)ceilf(x + w + 1)), Y0 = imax(s->y0, (int)floorf(y - 1)), Y1 = imin(s->y1, (int)ceilf(y + h + 1));
    float r0 = (float)((c0 >> 16) & 255), g0 = (float)((c0 >> 8) & 255), b0 = (float)(c0 & 255), r1 = (float)((c1 >> 16) & 255), g1 = (float)((c1 >> 8) & 255), b1 = (float)(c1 & 255);
    for (int yy = Y0; yy < Y1; yy++) { uint32_t *row = s->px + (size_t)yy * s->W; float py = (float)yy + 0.5f, tv = clamp01((py - y) / h), cr = mixf(r0, r1, tv), cg = mixf(g0, g1, tv), cb = mixf(b0, b1, tv); int inner = py > y + top + 1 && py < y + h - r - 1;
        for (int xx = X0; xx < X1; xx++) { float pxx = (float)xx + 0.5f, cov = 1; uint32_t o;
            if (!(inner && pxx > x + 1 && pxx < x + w - 1)) { cov = 0.5f - ab_sd(pxx, py, cx, cy, hw, hh, r, cut); if (cov <= 0) continue; if (cov > 1) cov = 1; }
            o = px_f(cr, cg, cb, xx, yy); if (cov * a >= 1) row[xx] = o; else px_over(row + xx, o & 0xFFFFFF, a * cov); } }
}
/* its edge, lw wide, lying just inside it: strength a0 at the top going to a1 at the bottom; the cut itself in its own colour */
static void ab_box_line(Surf *s, float x, float y, float w, float h, float r, float cut, float lw, uint32_t rgb, float a0, float a1, uint32_t crgb, float ca) {
    if (w <= 0 || h <= 0) return;
    float hw = w * 0.5f, hh = h * 0.5f, cx = x + hw, cy = y + hh, top; if (r > hw) r = hw; if (r > hh) r = hh; top = r > cut ? r : cut;
    int X0 = imax(s->x0, (int)floorf(x - 1)), X1 = imin(s->x1, (int)ceilf(x + w + 1)), Y0 = imax(s->y0, (int)floorf(y - 1)), Y1 = imin(s->y1, (int)ceilf(y + h + 1));
    for (int yy = Y0; yy < Y1; yy++) { uint32_t *row = s->px + (size_t)yy * s->W; float py = (float)yy + 0.5f, av = mixf(a0, a1, clamp01((py - y) / h));
        int inner = py > y + lw + top + 1 && py < y + h - lw - r - 1;
        for (int xx = X0; xx < X1; xx++) { float pxx = (float)xx + 0.5f, d, c, cov;
            if (inner && pxx > x + lw + 1 && pxx < x + w - lw - 1) { xx = (int)(x + w - lw - 2); continue; }      /* (the middle of a row is empty: jump across) */
            d = sd_rr(pxx, py, cx, cy, hw, hh, r); c = ((pxx - cx) - (py - cy) - hw - hh + cut) * AB_R2;
            if (c > d) { cov = clamp01(0.5f - c) * clamp01(0.5f + c + lw); if (cov > 0) px_over(row + xx, ca > 0 ? crgb : rgb, (ca > 0 ? ca : av) * cov); }
            else { cov = clamp01(0.5f - d) * clamp01(0.5f + d + lw); if (cov > 0) px_over(row + xx, rgb, av * cov); } } }
}
/* a soft shadow (or, lit = 1, a soft coloured light) around it; nothing is written well inside it */
static void ab_box_soft(Surf *s, float x, float y, float w, float h, float r, float cut, float blur, uint32_t rgb, float a, int lit) {
    if (w <= 0 || h <= 0 || blur <= 0 || a <= 0) return;
    float hw = w * 0.5f, hh = h * 0.5f, cx = x + hw, cy = y + hh, top; if (r > hw) r = hw; if (r > hh) r = hh; top = r > cut ? r : cut;
    int X0 = imax(s->x0, (int)floorf(x - blur - 1)), X1 = imin(s->x1, (int)ceilf(x + w + blur + 1)), Y0 = imax(s->y0, (int)floorf(y - blur - 1)), Y1 = imin(s->y1, (int)ceilf(y + h + blur + 1));
    for (int yy = Y0; yy < Y1; yy++) { uint32_t *row = s->px + (size_t)yy * s->W; float py = (float)yy + 0.5f; int inner = py > y + top + 2 && py < y + h - r - 2;
        for (int xx = X0; xx < X1; xx++) { float pxx = (float)xx + 0.5f, d, f;
            if (inner && pxx > x + 2 && pxx < x + w - 2) { xx = (int)(x + w - 3); continue; }
            d = ab_sd(pxx, py, cx, cy, hw, hh, r, cut);
            if (d <= 0) f = 1; else { if (d >= blur) continue; f = 1 - d / blur; f = f * f; }
            if (lit) px_light(row + xx, rgb, a * f); else px_over(row + xx, rgb, a * f); } }
}
static void ab_mark(void *G, float x, float y, float w, float h) { g_rect(G, floorf(x), floorf(y), floorf(w + 0.5f), floorf(h + 0.5f), AC(1, AB_MARK)); }      /* the one plain sign: a short flat bar in front of a heading */
static void ab_hfade(void *G, float x, float y, float w, float h, DWORD left, DWORD right) {
    void *b; GpPointF a = { x - 0.5f, 0 }, z = { x + w + 0.5f, 0 }; if (w <= 0 || h <= 0) return;
    GdipCreateLineBrush(&a, &z, left, right, 3, &b); GdipFillRectangle(G, b, x, y, w, h); GdipDeleteBrush(b);
}
static void ab_sep(void *G, float x, float y, float h) { g_rect(G, floorf(x), floorf(y), ab_px(), floorf(h), AC(0.10f, AB_RIM)); }      /* between two things: an upright hairline */
static void ab_focus(void *G, float x, float y, float w, float h, float rad, float cut, float a) {      /* where the keyboard is */
    if (a > 0.01f) { float o = SF(3.5f); void *p = cut > 0 ? ab_cutp(x - o + SF(1), y - o + SF(1), w + 2 * o - SF(2), h + 2 * o - SF(2), rad + o - SF(1), cut + (o - SF(1)) * 0.586f) : rrp(x - o + SF(1), y - o + SF(1), w + 2 * o - SF(2), h + 2 * o - SF(2), rad + o - SF(1));
        g_line_path(G, p, AC(0.92f * a, 0xFFFFFF), SF(2)); GdipDeletePath(p); }
}
static void ab_panel(Surf *s, RECT r) {                                  /* a flat dark surface: one hairline, a soft shadow */
    float x = (float)r.left, y = (float)r.top, w = (float)(r.right - r.left), h = (float)(r.bottom - r.top);
    ab_box_soft(s, x, y + SF(3), w, h, AB_RAD, 0, SF(12), 0x000204, 0.5f, 0);
    ab_box(s, x, y, w, h, AB_RAD, 0, 0x0E151B, 0x090E13, 1);
    ab_box_line(s, x, y, w, h, AB_RAD, 0, ab_px(), AB_RIM, 0.11f, 0.04f, 0, 0);
}
/* ---- thin signs: one family of round-ended lines, drawn for a box of 16 design pixels (k makes them bigger) */
enum { AB_I_GEAR, AB_I_MIN, AB_I_CLOSE, AB_I_PLAY, AB_I_DOWN, AB_I_REFRESH, AB_I_FOLDER, AB_I_USER, AB_I_NOTE };
static void *ab_pen(DWORD argb, float lw) { void *pen; GdipCreatePen1(argb, lw, 2, &pen); GdipSetPenStartCap(pen, 2); GdipSetPenEndCap(pen, 2); GdipSetPenLineJoin(pen, 2); return pen; }
static void ab_icon(void *G, int kind, float cx, float cy, float k, DWORD c, float lw) {
    float u = DP * k; void *pen = ab_pen(c, lw), *p;
    switch (kind) {
    case AB_I_MIN: GdipDrawLine(G, pen, cx - 4.8f * u, cy + 0.5f * u, cx + 4.8f * u, cy + 0.5f * u); break;
    case AB_I_CLOSE: GdipDrawLine(G, pen, cx - 4.4f * u, cy - 4.4f * u, cx + 4.4f * u, cy + 4.4f * u); GdipDrawLine(G, pen, cx - 4.4f * u, cy + 4.4f * u, cx + 4.4f * u, cy - 4.4f * u); break;
    case AB_I_GEAR: { GpPointF pt[24]; const float ri = 4.7f * u, ro = 6.9f * u, wr = 0.37f, wt = 0.215f;      /* a wheel with six teeth, a hole in its middle */
        for (int i = 0; i < 6; i++) { float a = (float)i * 1.0471976f + 0.5236f, an[4] = { a - wr, a - wt, a + wt, a + wr };
            for (int j = 0; j < 4; j++) { float rr = j == 1 || j == 2 ? ro : ri; pt[i * 4 + j].X = cx + rr * cosf(an[j]); pt[i * 4 + j].Y = cy + rr * sinf(an[j]); } }
        GdipCreatePath(0, &p); GdipAddPathPolygon(p, pt, 24); GdipDrawPath(G, pen, p); GdipDeletePath(p);
        GdipDrawEllipse(G, pen, cx - 2.1f * u, cy - 2.1f * u, 4.2f * u, 4.2f * u); } break;
    case AB_I_PLAY: { GpPointF pt[3] = { { cx - 5.0f * u, cy - 7.6f * u }, { cx - 5.0f * u, cy + 7.6f * u }, { cx + 8.2f * u, cy } }; void *b;      /* (the one solid sign: it is the main thing) */
        GdipCreatePath(0, &p); GdipAddPathPolygon(p, pt, 3); GdipCreateSolidFill(c, &b); GdipFillPath(G, b, p); GdipDeleteBrush(b); GdipDrawPath(G, pen, p); GdipDeletePath(p); } break;
    case AB_I_DOWN: GdipDrawLine(G, pen, cx, cy - 8.0f * u, cx, cy + 3.0f * u); GdipDrawLine(G, pen, cx - 5.2f * u, cy - 2.2f * u, cx, cy + 3.0f * u); GdipDrawLine(G, pen, cx + 5.2f * u, cy - 2.2f * u, cx, cy + 3.0f * u);
        GdipDrawLine(G, pen, cx - 7.4f * u, cy + 8.0f * u, cx + 7.4f * u, cy + 8.0f * u); break;
    case AB_I_REFRESH: { float r = 7.4f * u, a = 320.0f * 3.14159265f / 180.0f, ex = cx + r * cosf(a), ey = cy + r * sinf(a), tx = sinf(a), ty = -cosf(a), q = 0.70f, hl = 4.6f * u;      /* most of a circle, an arrow's head where it ends */
        GdipDrawArc(G, pen, cx - r, cy - r, 2 * r, 2 * r, 20.0f, 300.0f);
        GdipDrawLine(G, pen, ex, ey, ex + (tx * cosf(q) - ty * sinf(q)) * hl, ey + (tx * sinf(q) + ty * cosf(q)) * hl);
        GdipDrawLine(G, pen, ex, ey, ex + (tx * cosf(-q) - ty * sinf(-q)) * hl, ey + (tx * sinf(-q) + ty * cosf(-q)) * hl); } break;
    case AB_I_FOLDER: { GpPointF pt[6] = { { cx - 11.0f * u, cy - 7.6f * u }, { cx - 4.0f * u, cy - 7.6f * u }, { cx - 1.4f * u, cy - 4.2f * u }, { cx + 11.0f * u, cy - 4.2f * u }, { cx + 11.0f * u, cy + 8.0f * u }, { cx - 11.0f * u, cy + 8.0f * u } };
        GdipCreatePath(0, &p); GdipAddPathPolygon(p, pt, 6); GdipDrawPath(G, pen, p); GdipDeletePath(p); } break;
    case AB_I_USER: GdipDrawEllipse(G, pen, cx - 5.5f * u, cy - 10.5f * u, 11.0f * u, 11.0f * u); GdipDrawArc(G, pen, cx - 11.0f * u, cy + 4.0f * u, 22.0f * u, 22.0f * u, 205.0f, 130.0f); break;
    case AB_I_NOTE: { void *q = ab_cutp(cx - 12.0f * u, cy - 15.0f * u, 24.0f * u, 30.0f * u, 2.0f * u, 8.0f * u); GdipDrawPath(G, pen, q); GdipDeletePath(q); }
        for (int i = 0; i < 3; i++) GdipDrawLine(G, pen, cx - 6.0f * u, cy - 5.0f * u + 6.5f * u * (float)i, cx + (i == 2 ? 1.0f : 6.0f) * u, cy - 5.0f * u + 6.5f * u * (float)i); break;
    }
    GdipDeletePen(pen);
}

/* ---- the net of light the waves throw (caustics): two patterns that repeat without a seam, each kept sharp and at two
   softer strengths for far away. Made once. Per frame they are only moved across each other and looked up. */
static uint8_t ab_ca[2][3][128 * 128]; static int ab_ca_ok, ab_ca_mean;
static void ab_ca_blur(const float *src, float *dst, float *tmp, int r) {
    float k = 1.0f / (float)(2 * r + 1);
    for (int y = 0; y < 128; y++) for (int x = 0; x < 128; x++) { float sum = 0; for (int i = -r; i <= r; i++) sum += src[y * 128 + ((x + i) & 127)]; tmp[y * 128 + x] = sum * k; }
    for (int y = 0; y < 128; y++) for (int x = 0; x < 128; x++) { float sum = 0; for (int i = -r; i <= r; i++) sum += tmp[((y + i) & 127) * 128 + x]; dst[y * 128 + x] = sum * k; }
}
static void ab_ca_make(void) {
    float *f, *g, *t; double mean = 0; if (ab_ca_ok) return;
    f = malloc(sizeof(float) * 128 * 128 * 3); if (!f) return; g = f + 128 * 128; t = g + 128 * 128; ab_ca_ok = 1;
    for (int k = 0; k < 2; k++) { float tm = k ? 41.7f : 23.0f;
        for (int y = 0; y < 128; y++) for (int x = 0; x < 128; x++) { float px = (float)x * (6.2831853f / 128.0f) - 250.0f, py = (float)y * (6.2831853f / 128.0f) - 250.0f, ix = px, iy = py, c = 1.0f;
            for (int n = 0; n < 5; n++) { float tt = tm * (1.0f - 3.5f / (float)(n + 1)), nx = px + cosf(tt - ix) + sinf(tt + iy), ny = py + sinf(tt - iy) + cosf(tt + ix), sn, cs, den; ix = nx; iy = ny;
                sn = sinf(ix + tt); cs = cosf(iy + tt); den = sqrtf(sn * sn + cs * cs); if (den > 1e-6f) c += fabsf(sn * cs) / (1.235f * den); }
            c /= 5.0f; c = 1.17f - powf(c, 1.4f); c = fabsf(c); c = c * c; c = c * c; f[y * 128 + x] = c * c; }
        for (int lv = 0; lv < 3; lv++) { const float *src = f;
            if (lv) { ab_ca_blur(f, g, t, lv == 1 ? 2 : 5); ab_ca_blur(g, g, t, lv == 1 ? 2 : 5); src = g; }
            for (int i = 0; i < 128 * 128; i++) { int v = (int)(src[i] * (lv == 2 ? 300.0f : lv ? 270.0f : 235.0f)); ab_ca[k][lv][i] = (uint8_t)(v > 255 ? 255 : v); if (!lv) mean += v > 255 ? 255 : v; } } }
    ab_ca_mean = (int)(mean / (2.0 * 128 * 128) * 0.62);
    free(f);
}
static inline int ab_tex(const uint8_t *t, uint32_t x, uint32_t y) {     /* a pattern at a place (x, y in 65536ths of its points; it repeats) */
    int x0 = (int)((x >> 16) & 127), y0 = (int)((y >> 16) & 127), x1 = (x0 + 1) & 127, y1 = (y0 + 1) & 127, fx = (int)((x >> 8) & 255), fy = (int)((y >> 8) & 255);
    int a = t[y0 * 128 + x0] * (256 - fx) + t[y0 * 128 + x1] * fx, b = t[y1 * 128 + x0] * (256 - fx) + t[y1 * 128 + x1] * fx;
    return (a * (256 - fy) + b * fy) >> 16;
}

/* ---- the picture: the sunken ground, worked out pixel by pixel.
   The eye is 3.4 m above the grass behind the centre circle and looks at the goal 26 m away; a point on the grass X m to the
   side and Z m ahead is seen at (X * 1.5 / Z, 0.36 + 5.1 / Z) of the picture's height, measured from the picture's middle
   line (ab_sc.cx) and its top. */
#define AB_VH 0.36f
#define AB_FF 1.5f
#define AB_KK 5.1f
static int ab_art_on, ab_hello_on; static int ab_hello_x, ab_hello_y, ab_hello_w;
static struct { RECT hr; float W, H, cx, tx1, ty0, ty1, rad, cut; } ab_sc;      /* its box; where its middle line is; where the headline ends and stands; its corners */
static float ab_dark(float px, float py) {                               /* how much of the picture's light is left at a place: the left steps back behind the headline, the edges go dark */
    float W = ab_sc.W, H = ab_sc.H, u = (px - (float)ab_sc.hr.left) / W, v = (py - (float)ab_sc.hr.top) / H;
    float dk = 0.17f + 0.83f * smooth01((u - 0.15f) / 0.42f), ev = (v - 0.5f) * 2.0f, vg = 1.0f - 0.24f * ev * ev * ev * ev - 0.34f * smooth01((u - 0.84f) / 0.16f);
    float hx = 1.0f - smooth01((px - ab_sc.tx1 - 0.012f * W) / (0.20f * W)), hy = fmaxf(fmaxf(ab_sc.ty0 - py, py - ab_sc.ty1), 0.0f);
    dk *= 1.0f - 0.78f * hx * (1.0f - smooth01(hy / (0.16f * H)));
    return dk * vg;
}
static inline float ab_dseg(float px, float py, float ax, float ay, float bx, float by) {      /* how far a point is from a stroke */
    float vx = bx - ax, vy = by - ay, vv = vx * vx + vy * vy, t = vv > 1e-6f ? clamp01(((px - ax) * vx + (py - ay) * vy) / vv) : 0, dx = px - (ax + vx * t), dy = py - (ay + vy * t);
    return sqrtf(dx * dx + dy * dy);
}
static void ab_seabed(Surf *s, RECT hr) {
    int hw = hr.right - hr.left, hh = hr.bottom - hr.top; float W = (float)hw, H = (float)hh, rad = ab_sc.rad, cut = ab_sc.cut, rcx = (float)hr.left + W * 0.5f, rcy = (float)hr.top + H * 0.5f, cxl = ab_sc.cx - (float)hr.left;
    const float hc = AB_KK / AB_FF, gZ = 26.0f, gX = 4.0f, gHt = 2.6f, gZ1 = 28.0f, gH1 = 2.0f, vsb = AB_VH + AB_KK / 33.0f, vtop = 0.125f, sthw = 1.05f, mast = 1.17f;
    float gx0 = AB_FF * gX / gZ * H, yt0 = (AB_VH + AB_FF * (hc - gHt) / gZ) * H, yb0 = (AB_VH + AB_KK / gZ) * H, gx1 = AB_FF * gX / gZ1 * H, yt1 = (AB_VH + AB_FF * (hc - gH1) / gZ1) * H, yb1 = (AB_VH + AB_KK / gZ1) * H;
    float gth = fmaxf(SF(0.85f), 0.075f * AB_FF / gZ * H), gglow = 0.030f * H, ncell = fmaxf(3.0f, 0.0134f * H), tH, lyH, *col, *rw;
    if (hw < 8 || hh < 8) return;
    col = malloc(sizeof(float) * (size_t)hw); rw = malloc(sizeof(float) * (size_t)hh * 6); if (!col || !rw) { free(col); free(rw); return; }
    for (int x = 0; x < hw; x++) { float e = ((float)x + 0.5f - cxl) / H / 1.15f; col[x] = expf(-e * e); }
    tH = smooth01(AB_VH / 0.46f); lyH = expf(-(AB_VH + 0.08f) * (AB_VH + 0.08f) / (0.26f * 0.26f));
    for (int y = 0; y < hh; y++) { float v = ((float)y + 0.5f) / H, pv = v - AB_VH, *q = rw + y * 6;
        q[0] = smooth01(v / 0.46f); q[1] = expf(-(v + 0.08f) * (v + 0.08f) / (0.26f * 0.26f)); q[2] = q[3] = q[4] = q[5] = 0;
        if (pv > 0.003f) { float Z = AB_KK / pv, sw = Z / 2.6f + 0.25f, fs = sw - floorf(sw), edge = fs < 0.5f ? fs : 1 - fs, aa = Z * Z / (AB_KK * H) / 2.6f * 0.75f, mm = edge < aa ? 0.5f + 0.5f * edge / aa : 1.0f, st = ((int)floorf(sw) & 1) ? mm : 1 - mm, e2 = (Z - 16.0f) / 13.0f;
            st = mixf(st, 0.5f, smooth01((aa - 0.22f) / 0.28f));           /* (far away the mown stripes run together) */
            q[2] = Z; q[3] = clamp01(1.0f - expf(-(Z - 6.0f) / 24.0f)); q[4] = st; q[5] = expf(-e2 * e2); } }
    for (int yy = imax(hr.top, s->y0); yy < imin(hr.bottom, s->y1); yy++) { int y = yy - hr.top; float py = (float)y + 0.5f, v = py / H, pv = v - AB_VH; const float *q = rw + y * 6; uint32_t *row = s->px + (size_t)yy * s->W;
        for (int xx = imax(hr.left, s->x0); xx < imin(hr.right, s->x1); xx++) { int x = xx - hr.left; float px = (float)x + 0.5f, lx = px - cxl, ax = lx / H, aax = fabsf(ax), r, g, b, wr, wg, wb, cov = 1, lens;
            if (x < (int)cut + 2 || x >= hw - (int)cut - 2 || y < (int)cut + 2 || y >= hh - (int)rad - 2) { cov = 0.5f - ab_sd((float)xx + 0.5f, (float)yy + 0.5f, rcx, rcy, W * 0.5f, H * 0.5f, rad, cut); if (cov <= 0) continue; if (cov > 1) cov = 1; }
            lens = q[1] * col[x]; wr = 13 - 9 * q[0] + 30 * lens; wg = 86 - 44 * q[0] + 92 * lens; wb = 112 - 48 * q[0] + 92 * lens;      /* the water at this height: light teal under the surface, deep blue further down */
            r = wr; g = wg; b = wb;
            if (pv > 0.003f) {                                           /* the ground */
                float Z = q[2], X = ax * Z / AB_FF, aX = fabsf(X), fog = q[3], e1 = X / 10.0f, pool = q[5] / ((1.0f + 0.6f * e1 * e1) * (1.0f + 0.6f * e1 * e1)), hzr = 13 - 9 * tH + 30 * lyH * col[x], hzg = 86 - 44 * tH + 92 * lyH * col[x], hzb = 112 - 48 * tH + 92 * lyH * col[x];
                float lightk = (0.30f + 1.0f * pool) * (aX > 13.0f || Z > 26.0f ? 0.80f : 1.0f), nz = sc_hash(xx / 2, yy) * 2.0f - 1.0f, st = q[4], ln = 0, gl = 0, pxm = AB_FF * H / Z;      /* pxm: pixels for a metre across, here */
                if (aX > 15.5f) lightk *= 0.45f;
                r = (6.0f + 4.0f * st) * lightk + nz * 0.7f; g = (47.0f + 25.0f * st) * lightk + nz * 1.4f; b = (46.0f + 17.0f * st) * lightk + nz;
                {   /* the lines, as wide as paint on grass at that distance, with a breath of light around them */
                    static const float zl[4][2] = { { 26.0f, 13.0f }, { 13.0f, 13.0f }, { 19.5f, 8.0f }, { 23.2f, 4.0f } }, xl[3][2] = { { 13.0f, 0.0f }, { 8.0f, 19.5f }, { 4.0f, 23.2f } };
                    const float gw = 0.012f * H; float d, tk;
                    for (int i = 0; i < 4; i++) if (aX <= zl[i][1] + 0.06f) { d = fabsf(py - (AB_VH + AB_KK / zl[i][0]) * H); tk = fmaxf(0.55f, 0.06f * AB_KK / (zl[i][0] * zl[i][0]) * H);
                        if (d < tk + 0.5f) ln = fmaxf(ln, clamp01(tk + 0.5f - d)); if (d < tk + 4 * gw) gl = fmaxf(gl, expf(-fmaxf(d - tk, 0) / gw)); }
                    for (int i = 0; i < 3; i++) if (Z <= 26.0f && Z >= xl[i][1]) { float sl = xl[i][0] * AB_FF / AB_KK, pf = 1.0f / sqrtf(1.0f + sl * sl); d = fabsf(aX - xl[i][0]) * pxm * pf; tk = fmaxf(0.55f, 0.06f * pxm * pf);
                        if (d < tk + 0.5f) ln = fmaxf(ln, clamp01(tk + 0.5f - d)); if (d < tk + 4 * gw) gl = fmaxf(gl, expf(-fmaxf(d - tk, 0) / gw)); }
                    for (int i = 0; i < 2; i++) { float R = i ? 3.6f : 4.5f, Zc = i ? 20.8f : 13.0f, ca = X / R, cb = (Z - Zc) / R, qd = sqrtf(ca * ca + cb * cb);      /* the centre circle; the arc in front of the box */
                        if (i && Z > 19.5f) continue;
                        if (qd > 0.45f && qd < 1.7f) { float gx = ca / (R * qd) * Z / (AB_FF * H), gy = (ca / (R * qd) * X / Z + cb / (R * qd)) * Z * Z / (AB_KK * H), gg = sqrtf(gx * gx + gy * gy);
                            if (gg > 1e-7f) { d = fabsf(qd - 1.0f) / gg; tk = fmaxf(0.55f, 0.06f / R / gg); if (d < tk + 0.5f) ln = fmaxf(ln, clamp01(tk + 0.5f - d)); if (d < tk + 4 * gw) gl = fmaxf(gl, expf(-fmaxf(d - tk, 0) / gw)); } }
                        { float sd2 = sqrtf(X * X + (Z - Zc) * (Z - Zc) * 0.16f) * pxm - fmaxf(0.9f, 0.13f * pxm); if (sd2 < 0.5f) ln = fmaxf(ln, clamp01(0.5f - sd2)); } }      /* (and the spot in its middle) */
                    if (ln > 0 || gl > 0) { float lk = ln * (0.40f + 0.50f * pool) * (1.0f - 0.35f * fog), gk = gl * 0.20f * (0.35f + 0.65f * pool);
                        r += 40 * gk; g += 150 * gk; b += 160 * gk; r += (205 - r) * lk; g += (246 - g) * lk; b += (250 - b) * lk; } }
                r += (hzr - r) * fog; g += (hzg - g) * fog; b += (hzb - b) * fog;      /* (far away everything goes over into the water's colour) */
                if (aax >= AB_FF * 15.5f / 33.0f) {                           /* the low wall along the side of the ground */
                    float pvg = AB_KK * aax / (AB_FF * 15.5f), kt = (pv - pvg * 0.706f) * H;
                    if (pv < pvg && kt > -0.5f) { float Zb = AB_FF * 15.5f / aax, fb = clamp01(1.0f - expf(-(Zb - 6.0f) / 24.0f)), k2 = clamp01(kt + 0.5f), br = 3 + (hzr - 3) * fb * 0.8f, bg = 19 + (hzg - 19) * fb * 0.8f, bb = 28 + (hzb - 28) * fb * 0.8f;
                        if (kt < 1.6f) { br += 14 * (1 - fb); bg += 46 * (1 - fb); bb += 52 * (1 - fb); }
                        r += (br - r) * k2; g += (bg - g) * k2; b += (bb - b) * k2; } }
            }
            if (v < vsb && v > vtop - 1.0f / H && aax < sthw + 1.0f / H) {      /* the stand behind the goal: its wall, the rows of seats, the roof - all but gone in the haze */
                float k2 = clamp01((v - vtop) * H + 0.5f) * smooth01((sthw - aax) / 0.16f), sh = 0.56f, tt;
                if (v > 0.446f) sh = (v - 0.446f) * H < 1.5f ? 0.74f : 0.50f;
                else if (v > 0.205f) { tt = (0.446f - v) / 0.0175f; tt -= floorf(tt); sh = 0.60f + 0.09f * smooth01((0.5f - fabsf(tt - 0.5f)) * 4.0f); { float ai = aax / 0.21f + 0.5f; ai -= floorf(ai); if (ai < 0.07f) sh = 0.55f; } }
                else sh = (v - vtop) * H < 1.6f ? 0.70f : 0.47f;
                sh += (1.0f - sh) * (0.40f + 0.22f * smooth01((aax - 0.30f) / 0.60f));      /* (the water in between takes most of it away, more so to the sides) */
                r += (wr * sh - r) * k2; g += (wg * sh + 1 - g) * k2; b += (wb * sh + 2 - b) * k2; }
            {   /* the two masts beside it, their lamps long dark */
                float dm = fabsf(aax - mast);
                if (dm < 0.07f && v < vsb) { float k2 = 0;
                    if (v > 0.075f) k2 = clamp01((0.0065f - dm) * H + 0.5f); else if (v > 0.016f) k2 = clamp01((0.056f - dm) * H + 0.5f) * clamp01((v - 0.016f) * H + 0.5f);
                    if (k2 > 0) { float sh = 0.64f; if (v < 0.075f) { float lx2 = dm / 0.0187f, ly2 = (v - 0.016f) / 0.0197f, fx = lx2 - floorf(lx2) - 0.5f, fy = ly2 - floorf(ly2) - 0.5f; if (fx * fx + fy * fy < 0.10f) sh = 0.78f; }
                        r += (wr * sh - r) * k2; g += (wg * sh - g) * k2; b += (wb * sh - b) * k2; } } }
            if (fabsf(lx) < gx0 + gth + 4 * gglow && py > yt0 - gth - 4 * gglow && py < yb0 + gth + 2 * gglow) {      /* the goal */
                float alx = fabsf(lx), d, db, k2;
                if (alx < gx0 && py > yt0 && py < yb0) {                  /* (its net) */
                    float nx = lx / ncell, ny = py / ncell, dx = fabsf(nx - floorf(nx + 0.5f)) * ncell, dy = fabsf(ny - floorf(ny + 0.5f)) * ncell, nk = fmaxf(clamp01(0.95f - dx), clamp01(0.95f - dy)) * 0.17f + 0.035f;
                    r += (150 - r) * nk; g += (226 - g) * nk; b += (240 - b) * nk; }
                db = fminf(fminf(sqrtf((alx - gx1) * (alx - gx1) + fmaxf(fmaxf(yt1 - py, py - yb1), 0) * fmaxf(fmaxf(yt1 - py, py - yb1), 0)), alx < gx1 ? fabsf(py - yt1) : 1e9f), fminf(ab_dseg(alx, py, gx0, yt0, gx1, yt1), ab_dseg(alx, py, gx0, yb0, gx1, yb1)));
                k2 = clamp01(1.0f - db) * 0.42f; r += (150 - r) * k2; g += (222 - g) * k2; b += (236 - b) * k2;
                d = fminf(sqrtf((alx - gx0) * (alx - gx0) + fmaxf(fmaxf(yt0 - py, py - yb0), 0) * fmaxf(fmaxf(yt0 - py, py - yb0), 0)), sqrtf(fmaxf(alx - gx0, 0) * fmaxf(alx - gx0, 0) + (py - yt0) * (py - yt0)));
                k2 = expf(-fmaxf(d - gth, 0) / gglow) * 0.30f; r += 50 * k2; g += 170 * k2; b += 190 * k2;
                k2 = clamp01(gth + 0.5f - d); r += (226 - r) * k2; g += (250 - g) * k2; b += (255 - b) * k2; }
            {   /* the light of the day, standing in the water above the goal; then the picture steps back where the headline is */
                float e = ax / (0.40f * (v + 1.25f)), beam = 1.0f / (1.0f + e * e), dkm = ab_dark((float)xx + 0.5f, (float)yy + 0.5f), u = px / W, lw2 = (1 - smooth01(u / 0.50f)) * v * v * 0.085f;
                beam = beam * beam * 0.072f * (1.0f - 0.55f * v); r += 150 * beam; g += 236 * beam; b += 255 * beam;
                r *= dkm; g *= dkm; b *= dkm; r += 6 * lw2; g += 96 * lw2; b += 120 * lw2; }
            { uint32_t o = px_f(r, g, b, xx, yy); if (cov >= 1) row[xx] = o; else px_over(row + xx, o & 0xFFFFFF, cov); } } }
    free(col); free(rw);
}

/* ---- what the moving light needs to know about the picture, worked out once per size: for every q-th pixel the angle it
   lies at under the sun, how much of a shaft's light is seen there, and - on the grass - which place of the ground it shows
   (where the net of light is looked up) and how strong the net is there */
static uint16_t *ab_th, *ab_buf, *ab_xi; static uint8_t *ab_fl, *ab_cm, *ab_xw, *ab_lev, ab_noise[4096]; static uint32_t *ab_g1, *ab_g2; static int *ab_span, *ab_rowv;
static int ab_lw, ab_lh, ab_q, ab_fw, ab_fh; static float ab_tmax;
static uint8_t *ab_sh; static int ab_shw, ab_shh;                        /* the shape of something big, far away */
static void ab_light_make(void) {
    RECT hr = ab_sc.hr; int W = hr.right - hr.left, H = hr.bottom - hr.top, q = imax(2, (int)(3.0f * DP + 0.5f)), lw = (W + q - 1) / q + 2, lh = (H + q - 1) / q + 2; size_t n = (size_t)lw * lh;
    float fW = ab_sc.W, fH = ab_sc.H, cxl = ab_sc.cx - (float)hr.left, ay = -1.25f * fH, rcx = (float)hr.left + fW * 0.5f, rcy = (float)hr.top + fH * 0.5f, inset = ab_px() + 0.5f;
    const float vsb = AB_VH + AB_KK / 33.0f;
    ab_ca_make();
    free(ab_th); free(ab_buf); free(ab_xi); free(ab_fl); free(ab_cm); free(ab_xw); free(ab_lev); free(ab_g1); free(ab_g2); free(ab_span); free(ab_rowv); free(ab_sh);
    ab_th = malloc(sizeof(uint16_t) * n); ab_buf = malloc(sizeof(uint16_t) * (n + lw)); ab_xi = malloc(sizeof(uint16_t) * (size_t)W); ab_fl = malloc(n); ab_cm = malloc(n); ab_xw = malloc((size_t)W); ab_lev = malloc((size_t)lh);
    ab_g1 = malloc(sizeof(uint32_t) * n * 2); ab_g2 = malloc(sizeof(uint32_t) * n * 2); ab_span = malloc(sizeof(int) * (size_t)H * 2); ab_rowv = malloc(sizeof(int) * (size_t)lw); ab_sh = NULL;
    ab_fw = ab_fh = 0;
    if (!ab_th || !ab_buf || !ab_xi || !ab_fl || !ab_cm || !ab_xw || !ab_lev || !ab_g1 || !ab_g2 || !ab_span || !ab_rowv) return;
    if (!ab_noise[1] && !ab_noise[2] && !ab_noise[3]) for (int i = 0; i < 4096; i++) ab_noise[i] = (uint8_t)(sc_hash(i & 63, (i >> 6) + 977) * 64.0f);
    ab_tmax = atan2f(fmaxf(cxl, fW - cxl), -ay) * 1.02f;
    for (int j = 0; j < lh; j++) { float y = ((float)j + 0.5f) * (float)q, v = y / fH, pv = v - AB_VH, Z = pv > 0.012f ? AB_KK / pv : 0, fz = Z * Z * (float)q / (AB_KK * fH), lv = Z > 0 ? log2f(fmaxf(fz, 0.01f) / 0.15f) / 1.5f : 3.0f;
        ab_lev[j] = (uint8_t)(clamp01(lv / 3.0f) * 192.0f);
        for (int i = 0; i < lw; i++) { float x = ((float)i + 0.5f) * (float)q, th = atan2f(x - cxl, y - ay), ax = (x - cxl) / fH, aax = fabsf(ax), dk, f, amp = 0; size_t o = (size_t)j * lw + i;
            ab_th[o] = (uint16_t)(clamp01(th / ab_tmax * 0.5f + 0.5f) * 1023.0f + 0.5f);
            dk = ab_dark((float)hr.left + fminf(x, fW - 1), (float)hr.top + fminf(y, fH - 1));
            f = (0.26f + 0.74f * (1.0f - smooth01(v / 1.0f))) * smooth01(v / 0.12f + 0.45f);
            if (v < vsb && v > 0.125f && aax < 1.05f) f *= 0.80f;             /* (a little less of it in front of the dark stand) */
            ab_fl[o] = (uint8_t)(clamp01(f * dk) * 255.0f + 0.5f);
            ab_g1[o * 2] = ab_g1[o * 2 + 1] = ab_g2[o * 2] = ab_g2[o * 2 + 1] = 0;
            if (Z > 0 && Z < 33.0f) { float X = ax * Z / AB_FF, fog = clamp01(1.0f - expf(-(Z - 6.0f) / 24.0f)), e1 = X / 11.0f, e2 = (Z - 16.0f) / 14.0f, pool = expf(-(e1 * e1 + e2 * e2)), X2 = (X * 0.829f - Z * 0.559f) * 0.83f, Z2 = (X * 0.559f + Z * 0.829f) * 0.83f;
                amp = (1.0f - 0.70f * fog) * (0.40f + 0.60f * pool) * dk;
                if (aax >= AB_FF * 15.5f / 33.0f && pv < AB_KK * aax / (AB_FF * 15.5f) + 1.5f / fH) amp = 0;      /* (not on the side wall, nor behind it) */
                ab_g1[o * 2] = (uint32_t)(int32_t)(X * 16.0f * 65536.0f); ab_g1[o * 2 + 1] = (uint32_t)(int32_t)(Z * 16.0f * 65536.0f);
                ab_g2[o * 2] = (uint32_t)(int32_t)(X2 * 16.0f * 65536.0f); ab_g2[o * 2 + 1] = (uint32_t)(int32_t)(Z2 * 16.0f * 65536.0f); }
            ab_cm[o] = (uint8_t)(clamp01(amp) * 255.0f + 0.5f); } }
    for (int x = 0; x < W; x++) { float u = ((float)x + 0.5f) / (float)q - 0.5f; int i0; if (u < 0) u = 0; i0 = (int)u; if (i0 > lw - 2) i0 = lw - 2; ab_xi[x] = (uint16_t)i0; ab_xw[x] = (uint8_t)imin(255, (int)((u - (float)i0) * 256.0f)); }
    for (int y = 0; y < H; y++) { int a = 0, b = W; float py = (float)(hr.top + y) + 0.5f;      /* which pixels of a row lie inside the frame */
        if (y < (int)ab_sc.cut + 3 || y >= H - (int)ab_sc.rad - 3) { while (a < W && ab_sd((float)(hr.left + a) + 0.5f, py, rcx, rcy, fW * 0.5f, fH * 0.5f, ab_sc.rad, ab_sc.cut) > -inset) a++; while (b > a && ab_sd((float)(hr.left + b - 1) + 0.5f, py, rcx, rcy, fW * 0.5f, fH * 0.5f, ab_sc.rad, ab_sc.cut) > -inset) b--; }
        else { a = (int)ceilf(inset); b = W - (int)ceilf(inset); }
        ab_span[y * 2] = a; ab_span[y * 2 + 1] = b; }
    {   /* far away, now and then, something big passes: its shape, soft */
        int sw = (int)(fH * 0.62f), sh2 = (int)(fH * 0.20f); if (sw < 24) sw = 24; if (sh2 < 8) sh2 = 8;
        ab_sh = malloc((size_t)sw * sh2); ab_shw = sw; ab_shh = sh2;
        if (ab_sh) for (int y = 0; y < sh2; y++) for (int x = 0; x < sw; x++) { float u = ((float)x + 0.5f) / (float)sw, w2 = (((float)y + 0.5f) / (float)sh2 - 0.5f) * ((float)sh2 / (float)sw), soft = 2.2f / (float)sw + 0.012f, a = 0, yc, hf;
            yc = 0.012f * sinf(u * 3.4f + 0.6f);                              /* (a whale, its head to the left: a long body, a fin under it, the fluke) */
            hf = u < 0.06f ? 0 : u < 0.30f ? 0.070f * sqrtf((u - 0.06f) / 0.24f) : u < 0.84f ? 0.070f * (1.0f - 0.80f * ((u - 0.30f) / 0.54f) * ((u - 0.30f) / 0.54f)) + 0.0f : 0.014f;
            if (u >= 0.06f && u <= 0.90f) a = fmaxf(a, smooth01((hf - fabsf(w2 - yc)) / soft + 0.5f));
            if (u > 0.84f) { float fu = (u - 0.84f) / 0.13f, fh2 = 0.014f + 0.085f * smooth01(fu) * (1.0f - 0.55f * smooth01((fu - 0.55f) / 0.45f)); a = fmaxf(a, smooth01((fh2 - fabsf(w2 - yc)) / soft + 0.5f) * smooth01((0.985f - u) / 0.02f) * (fu > 0.6f ? smooth01((fabsf(w2 - yc) - 0.02f * (fu - 0.6f) / 0.4f) / soft + 0.5f) : 1.0f)); }
            { float fx = (u - 0.36f) / 0.10f, fy = (w2 - yc - 0.055f) / 0.050f; if (fx > -1 && fx < 1 && fy > -0.6f) a = fmaxf(a, smooth01(((1.0f - fabsf(fx)) * 0.9f - fy) * 0.050f / soft * 0.5f + 0.5f) * smooth01((1.0f - fabsf(fx)) * 6.0f)); }
            ab_sh[y * sw + x] = (uint8_t)(clamp01(a) * 255.0f + 0.5f); } }
    ab_lw = lw; ab_lh = lh; ab_q = q; ab_fw = W; ab_fh = H;
}

static void ab_hero(HDC m, void *G, Surf *s) {
    RECT hr = L.hero; int hw = hr.right - hr.left, hh = hr.bottom - hr.top; float rad = AB_RAD, x = (float)hr.left, y = (float)hr.top; const uint32_t *ban = banner_px(hw, hh);
    ab_art_on = !ban; ab_hello_on = 0;
    ab_box_soft(s, x, y + SF(3), (float)hw, (float)hh, rad, 0, SF(12), 0x000204, 0.5f, 0);
    if (ban) {                                                           /* the server's own picture, as it is */
        for (int yy = imax(hr.top, s->y0); yy < imin(hr.bottom, s->y1); yy++) for (int xx = imax(hr.left, s->x0); xx < imin(hr.right, s->x1); xx++) {
            float cov = 0.5f - sd_rr((float)xx + 0.5f, (float)yy + 0.5f, x + (float)hw * 0.5f, y + (float)hh * 0.5f, (float)hw * 0.5f, (float)hh * 0.5f, rad);
            if (cov > 0) px_over(s->px + (size_t)yy * s->W + xx, ban[(size_t)(yy - hr.top) * hw + (xx - hr.left)] & 0xFFFFFF, cov > 1 ? 1 : cov); }
    } else {
        {   /* the headline: a small line above it, the name of the game in plain white, a short aqua line under it */
            float px = fminf((float)hh * 0.300f, (float)hw * 0.066f), cap = px * 0.70f, x0 = (float)(hr.left + S(36)), trk = SF(1.4f), tw = type_width(ab_cond, 700, 0, px, L"PRO SOCCER ONLINE", trk);
            float total = SF(14) + SF(13) + cap + SF(17) + SF(4), top; int hello = (float)hh >= total + SF(34) + SF(40);
            if (hello) total += SF(13) + SF(20);
            top = y + ((float)hh - total) * 0.5f;
            ab_sc.hr = hr; ab_sc.W = (float)hw; ab_sc.H = (float)hh; ab_sc.rad = rad; ab_sc.cut = 0; ab_sc.tx1 = x0 + tw; ab_sc.ty0 = top + SF(27); ab_sc.ty1 = top + SF(27) + cap;
            { float c = 0.635f * (float)hw, c2 = (x0 - x) + tw + 0.10f * (float)hw + 0.26f * (float)hh; if (c < c2) c = c2; if (c > 0.74f * (float)hw) c = 0.74f * (float)hw; ab_sc.cx = x + floorf(c) + 0.5f; }
            ab_seabed(s, hr); ab_light_make();
            gflush(G); text_sp(m, ab_f_lbl, CR(0xB7C7D0), (int)x0, (int)top - S(3), S(300), S(20), L"COMMUNITY SERVER", DT_SINGLELINE | DT_VCENTER, S(1));
            { float cy = top + SF(27) + cap * 0.5f;
              type_line(G, ab_cond, 700, 0, px, L"PRO SOCCER ONLINE", trk, x0, cy + SF(3), 0, AC(0.55f, 0x00070C), AC(0.55f, 0x00070C));
              type_line(G, ab_cond, 700, 0, px, L"PRO SOCCER ONLINE", trk, x0, cy, 0, 0xFFFFFFFF, 0xFFFFFFFF); }
            { float by = floorf(top + SF(27) + cap + SF(17));
              g_rect(G, floorf(x0), by, SF(56), floorf(SF(3) + 0.5f), AC(1, AB_CYAN));
              ab_hello_on = hello; ab_hello_x = (int)x0; ab_hello_y = (int)(by + SF(4) + SF(13)); ab_hello_w = hw / 2 - S(40); }
        }
    }
    gflush(G);
    ab_box_line(s, x, y, (float)hw, (float)hh, rad, 0, ab_px(), AB_RIM, 0.16f, 0.05f, 0, 0);
}
static void ab_backdrop(HDC m, void *G, Surf *s, int phase) {
    if (!phase) {                                                        /* the wall: near-black blue, a breath of light from above the middle, of deep teal from the lower left */
        float W = (float)s->W, H = (float)s->H;
        for (int yy = s->y0; yy < s->y1; yy++) { uint32_t *row = s->px + (size_t)yy * s->W; float v = ((float)yy + 0.5f) / H;
            for (int xx = s->x0; xx < s->x1; xx++) { float fx = (float)xx + 0.5f, fy = (float)yy + 0.5f, r = 2.5f - 1.2f * v, g = 9 - 4.0f * v, b = 14 - 5.5f * v, d, f;
                d = sqrtf((fx - 0.58f * W) * (fx - 0.58f * W) * 0.36f + (fy + 0.16f * H) * (fy + 0.16f * H)) / (0.62f * H); if (d < 1) { f = (1 - d) * (1 - d); r += 4 * f; g += 30 * f; b += 38 * f; }
                d = sqrtf((fx - 0.04f * W) * (fx - 0.04f * W) + (fy - 1.10f * H) * (fy - 1.10f * H)) / (0.58f * W); if (d < 1) { f = (1 - d) * (1 - d); r += 0; g += 13 * f; b += 17 * f; }
                row[xx] = px_f(r, g, b, xx, yy); } }
        return;
    }
    ab_panel(s, L.act); ab_panel(s, L.notes); ab_panel(s, L.server);
    ab_hero(m, G, s);
}

/* ---- the title bar */
static void ab_title(HDC m, void *G) {
    RECT lr = L.logo; int lg = lr.right - lr.left, sp = S(1), tx = lr.right + S(11), h = L.title.bottom - L.title.top, w1 = text_w_sp(m, ab_f_title, L"PSO Phoenix", sp);
    EnterCriticalSection(&g_imgcs);
    if (g_logo) GdipDrawImageRectRectI(G, g_logo, lr.left, lr.top, lg, lg, 0, 0, 128, 128, 2, NULL, NULL, NULL);
    LeaveCriticalSection(&g_imgcs);
    gflush(G);
    text_sp(m, ab_f_title, CR(0xFFFFFF), tx, L.title.top, w1 + S(8), h, L"PSO Phoenix", DT_SINGLELINE | DT_VCENTER, sp);
    text_sp(m, ab_f_title, CR(AB_LBL), tx + w1 + S(7), L.title.top, S(130), h, L"LAUNCHER", DT_SINGLELINE | DT_VCENTER, sp);
}
static void ab_winbtn(void *G, RECT r, int id, int kind) {              /* 0 settings, 1 minimise, 2 close, 3 close (of the card) */
    float hot = av_hot[id], dn = av_dn[id], x = (float)r.left, y = (float)r.top, w = (float)(r.right - r.left), h = (float)(r.bottom - r.top), cx = x + w * 0.5f, cy = y + h * 0.5f;
    if (hot > 0.01f) g_rr(G, x, y, w, h, SF(5), kind == 2 ? AC(hot * (1 - 0.22f * dn), 0xE5343F) : AC((0.085f + 0.06f * dn) * hot, 0xFFFFFF));
    ab_icon(G, kind == 0 ? AB_I_GEAR : kind == 1 ? AB_I_MIN : AB_I_CLOSE, cx, cy, 1.0f, AC(0.62f + 0.38f * hot, 0xFFFFFF), SF(1.4f));
    ab_focus(G, x, y, w, h, SF(5), 0, av_foc[id]);
}

/* ---- the play bar */
static int ab_busy_on, ab_run_on, ab_bar_on; static float ab_ic_x, ab_ic_y; static DWORD ab_ic_col; static RECT ab_bar;      /* what the per-frame part needs to know */
/* the main button: one flat colour (a breath darker towards the bottom), a dark word on it. A little lighter under the
   mouse, a little darker and one pixel down when pressed. Its top right corner is cut off - the look's one own shape. */
static void ab_play(HDC m, void *G, Surf *s, const View *v) {
    RECT r = L.play; float hot = v->en ? av_hot[HOT_PLAY] : 0, dn = v->en ? av_dn[HOT_PLAY] : 0;
    float x = (float)r.left, y = (float)r.top + SF(1) * dn, w = (float)(r.right - r.left), h = (float)(r.bottom - r.top), rad = SF(6), cut = AB_PCUT;
    int go = v->kind == 0, upd = v->kind == 1; uint32_t ink; void *p = ab_cutp(x, y, w, h, rad, cut); (void)m; (void)s;
    ab_busy_on = ab_run_on = 0;
    if (go || upd) {
        uint32_t c0 = go ? rgb_mix(0x37D2CF, 0x5ADEDB, hot) : rgb_mix(0xF1F5F7, 0xFFFFFF, hot), c1 = go ? rgb_mix(0x2DC5C6, 0x4CD5D4, hot) : rgb_mix(0xDCE4E9, 0xECF1F4, hot);
        c0 = rgb_mix(c0, 0x04151A, 0.13f * dn); c1 = rgb_mix(c1, 0x04151A, 0.13f * dn);
        g_fill_v(G, p, y, y + h, AC(1, c0), AC(1, c1));
        ink = go ? AB_NAVY : 0x0A1015;
    } else {
        void *e = ab_cutp(x + ab_px() * 0.5f, y + ab_px() * 0.5f, w - ab_px(), h - ab_px(), rad, cut);
        g_fill_v(G, p, y, y + h, AC(1, rgb_mix(0x171F27, 0x212C36, hot)), AC(1, rgb_mix(0x11181F, 0x19222B, hot)));
        g_line_path(G, e, AC(v->en ? 0.22f + 0.28f * hot : 0.09f, 0xFFFFFF), ab_px()); GdipDeletePath(e);
        if (dn > 0.01f) g_fill(G, p, AC(0.20f * dn, 0x000000));
        ink = v->en ? 0xFFFFFF : v->st == ST_RUNNING ? 0xE2ECE8 : 0xAFBAC3;
    }
    GdipDeletePath(p);
    {   /* the sign and the word, together in the middle (a long word gets smaller letters) */
        float px = SF(31), avail = w - SF(66), tw = type_width(ab_cond, 700, 0, px, v->btn, SF(1.3f)), gx, cy = y + h * 0.5f;
        if (tw > avail && tw > 1) { px *= avail / tw; tw = avail; }
        gx = x + (w - SF(2) - (SF(22) + SF(13) + tw)) * 0.5f; if (gx < x + SF(14)) gx = x + SF(14);
        ab_ic_x = gx + SF(11); ab_ic_y = cy; ab_ic_col = AC(1, ink);
        if (v->icon == IC_BUSY) ab_busy_on = 1;
        else if (v->icon == IC_RUNNING) { ab_run_on = 1; g_disc(G, ab_ic_x, ab_ic_y, SF(4.6f), AC(1, AB_GOOD)); }
        else ab_icon(G, v->icon == IC_PLAY ? AB_I_PLAY : v->icon == IC_INSTALL ? AB_I_DOWN : AB_I_REFRESH, ab_ic_x, ab_ic_y, 1.0f, AC(1, ink), v->icon == IC_PLAY ? SF(2) : SF(2.2f));
        type_line(G, ab_cond, 700, 0, px, v->btn, SF(1.3f), gx + SF(22) + SF(13), cy + SF(0.5f), 0, AC(1, ink), AC(1, ink));
    }
    ab_focus(G, x, y, w, h, rad, cut, av_foc[HOT_PLAY]);
}
/* small buttons: kind 0 = a white outline that fills under the mouse; 1 = red (it deletes) */
static void ab_button(HDC m, void *G, RECT b, const wchar_t *label, int en, int id, int kind) {
    float hot = en ? av_hot[id] : 0, dn = en ? av_dn[id] : 0, x = (float)b.left, y = (float)b.top, w = (float)(b.right - b.left), h = (float)(b.bottom - b.top);
    uint32_t c = kind ? 0xE8404F : 0xFFFFFF, tc = !en ? AB_FAINT : rgb_mix(kind ? 0xFF8A98 : 0xFFFFFF, kind ? 0xFFFFFF : 0x0A1015, hot); void *p = rrp(x + SF(0.6f), y + SF(0.6f), w - SF(1.2f), h - SF(1.2f), SF(4));
    if (hot > 0.01f) g_fill(G, p, AC(hot * (1 - 0.16f * dn), c));
    g_line_path(G, p, AC(en ? 0.34f + 0.34f * hot : 0.10f, kind && en ? AB_BAD : c), SF(1.2f)); GdipDeletePath(p);
    gflush(G); { int tw = text_w_sp(m, ab_f_btn, label, S(1)); text_sp(m, ab_f_btn, CR(tc), b.left + (b.right - b.left - tw + 1) / 2, b.top - S(1), tw + S(4), b.bottom - b.top, label, DT_VCENTER | DT_SINGLELINE, S(1)); }      /* (in the middle by its own width: spread letters are not centred by the system) */
    ab_focus(G, x, y, w, h, SF(4), 0, av_foc[id]);
}
static void ab_action(HDC m, void *G, Surf *s, const View *v) {
    RECT a = L.act; int cy = (a.top + a.bottom) / 2, sx = L.play.right + S(40), right = a.right - S(262) - S(26);
    ab_play(m, G, s, v); ab_bar_on = 0;
    if (v->mode == 1) {                                                  /* the download: how far in big numbers, what has come in, how fast, the bar */
        int bx = sx + S(96), bw = right - bx, by = cy + S(6), bh = S(4); if (bw > S(540)) bw = S(540);
        type_line(G, ab_cond, 700, 0, SF(40), v->pct, SF(0.5f), (float)sx, (float)cy + SF(1), 0, 0xFFFFFFFF, 0xFFFFFFFF);
        if (bw > S(60)) {
            g_rr(G, (float)bx, (float)by, (float)bw, (float)bh, (float)bh * 0.5f, AC(0.11f, 0xFFFFFF));
            gflush(G);
            text(m, ab_f_small, CR(0xD6DEE4), bx, cy - S(22), bw, S(18), v->amt, DT_SINGLELINE);
            text(m, ab_f_small, CR(AB_DIM), bx, cy - S(22), bw, S(18), v->sp[0] ? v->sp : (v->st == ST_DOWNLOADING ? L"" : L"Paused"), DT_SINGLELINE | DT_RIGHT);
            SetRect(&ab_bar, bx, by, bx + bw, by + bh); ab_bar_on = 1; }
    } else if (v->mode == 2) {                                           /* before the first install: where the game will go, and a button to choose another place */
        int tx = sx + S(40), tw = L.change.left - S(18) - tx; wchar_t lbl[100]; double fg = v->free_gb;
        ab_icon(G, AB_I_FOLDER, (float)sx + SF(13), (float)cy + SF(1), 1.0f, AC(0.72f, 0xFFFFFF), SF(1.5f)); gflush(G);
        if (fg >= 0) swprintf(lbl, 100, L"Install location  \x2022  %.0f GB free", fg); else wcscpy(lbl, L"Install location");
        if (text_w(m, ab_f_small, lbl) > tw) wcscpy(lbl, L"Install location");
        text(m, ab_f_small, CR(AB_LBL), tx, cy - S(22), tw, S(18), lbl, DT_SINGLELINE | DT_END_ELLIPSIS);
        text(m, ab_f_name, CR(0xFFFFFF), tx, cy - S(3), tw, S(24), g_game, DT_SINGLELINE | DT_PATH_ELLIPSIS);
        ab_button(m, G, L.change, L"CHANGE", v->can_change, HOT_CHANGE, 0);
    } else {                                                             /* last played and play time: a quiet word, the value under it */
        const wchar_t *lbl[2] = { L"Last played", L"Play time" }, *val[2] = { v->last, v->hours }; int x = sx;
        for (int i = 0; i < 2; i++) { int wl = text_w(m, ab_f_small, lbl[i]), wv = text_w(m, ab_f_val, val[i]), wc = imax(wl, wv);
            if (x + wc > right) break;
            if (i) ab_sep(G, (float)(x - S(24)), (float)(cy - S(19)), SF(38));
            gflush(G);
            text(m, ab_f_small, CR(AB_LBL), x, cy - S(23), wl + S(8), S(18), lbl[i], DT_SINGLELINE);
            text(m, ab_f_val, CR(0xFFFFFF), x, cy - S(5), wv + S(8), S(30), val[i], DT_SINGLELINE);
            x += wc + S(48); }
    }
    {   /* the Steam account */
        int ax = a.right - S(262) + S(14), av = S(44), ay = cy - av / 2, tx = ax + av + S(13), tw = a.right - S(16) - tx;
        ab_sep(G, (float)(a.right - S(262) - S(8)), (float)(cy - S(21)), SF(42));
        if (v->steam) {
            void *clip = rrp((float)ax, (float)ay, (float)av, (float)av, SF(5)); wchar_t ini[2] = { (wchar_t)towupper(v->name[0]), 0 };
            g_fill_v(G, clip, (float)ay, (float)(ay + av), 0xFF1D2730, 0xFF141B22);
            if (!g_avatar) { gflush(G); text(m, ab_f_h2, CR(0x93A0AA), ax, ay, av, av, ini, DT_CENTER | DT_VCENTER | DT_SINGLELINE); }
            GdipSetClipPath(G, clip, 0); avatar_draw(G, ax, ay, av); GdipResetClip(G); GdipDeletePath(clip);
            g_rr_line(G, (float)ax - SF(1), (float)ay - SF(1), (float)av + SF(2), (float)av + SF(2), SF(6), AC(0.18f, 0xFFFFFF), ab_px());
            g_disc(G, (float)tx + SF(3.5f), (float)ay + SF(33), SF(3.2f), AC(1, AB_GOOD));
            gflush(G);
            text(m, ab_f_name, CR(0xFFFFFF), tx, ay + S(1), tw, S(22), v->name, DT_SINGLELINE | DT_END_ELLIPSIS);
            text(m, ab_f_small, CR(AB_DIM), tx + S(13), ay + S(24), tw - S(13), S(18), v->acct2, DT_SINGLELINE | DT_END_ELLIPSIS);
        } else {
            g_rr_line(G, (float)ax, (float)ay, (float)av, (float)av, SF(5), AC(0.14f, 0xFFFFFF), ab_px());      /* nobody there: an empty head and shoulders */
            ab_icon(G, AB_I_USER, (float)ax + (float)av * 0.5f, (float)cy + SF(1), 0.5f, AC(0.42f, 0xFFFFFF), SF(1.5f));
            gflush(G);
            text(m, ab_f_name, CR(AB_DIM), tx, ay + S(1), tw, S(22), L"Steam not found", DT_SINGLELINE | DT_END_ELLIPSIS);
            text(m, ab_f_small, CR(AB_LBL), tx, ay + S(24), tw, S(18), L"Open Steam to see your stats", DT_SINGLELINE | DT_END_ELLIPSIS);
        }
    }
}
/* ---- patch notes and the server card */
static void ab_head(HDC m, void *G, RECT r, const wchar_t *label) {      /* a panel's heading: a short flat bar and capitals */
    ab_mark(G, (float)(r.left + S(20)), (float)(r.top + S(18)), SF(3), SF(12)); gflush(G);
    text_sp(m, ab_f_lbl, CR(0xE1E8ED), r.left + S(31), r.top + S(14), S(220), S(20), label, DT_SINGLELINE | DT_VCENTER, S(1));
}
static void ab_tag(HDC m, void *G, int right, int top, const wchar_t *s, uint32_t rgb, int dotted) {      /* a small flat box with a word in it (and, for the server's state, a dot), ending at right */
    int sp = S(1), tw = text_w_sp(m, ab_f_lbl, s, sp), lead = dotted ? S(11) : 0, w = tw + S(18) + lead, h = S(22), x = right - w;
    g_rr(G, (float)x, (float)top, (float)w, (float)h, SF(3), AC(dotted ? 0.10f : 0.07f, dotted ? rgb : 0xFFFFFF));
    if (dotted) g_disc(G, (float)x + SF(12), (float)top + (float)h * 0.5f, SF(3), AC(1, rgb));
    gflush(G); text_sp(m, ab_f_lbl, CR(rgb), x + S(9) + lead, top, tw + S(8), h, s, DT_SINGLELINE | DT_VCENTER, sp);
}
static void ab_note_tick(void *G, int x, int y, int lh) { g_rect(G, (float)(x + S(1)), (float)(y + lh / 2 - S(2)), floorf(SF(4) + 0.5f), floorf(SF(4) + 0.5f), AC(1, AB_MARK)); }      /* in front of a point: a small square */
static void ab_notes(HDC m, void *G, Surf *s, const View *v) {
    RECT n = L.notes, b = L.ntext; int bw = b.right - b.left, bh = b.bottom - b.top;
    ab_head(m, G, n, L"PATCH NOTES");
    if (v->ver) ab_tag(m, G, n.right - S(18), n.top + S(13), v->vtxt, 0xB3BEC7, 0);
    g_rect(G, (float)(n.left + S(20)), (float)(n.top + S(44)), (float)(n.right - n.left - S(40)), ab_px(), AC(0.07f, AB_RIM));
    if (bh < S(30) || bw < S(80)) return;
    if (v->empty) {                                                      /* nothing to read: say so, or - while the server hasn't answered yet - show where the text will be */
        gflush(G);
        if (v->loading) { static const int wd[4] = { 46, 78, 64, 70 }; for (int i = 0; i < 4 && S(8) + i * S(24) + S(12) < bh; i++) sf_rr(s, (float)b.left, (float)(b.top + S(6) + i * S(24)), (float)bw * (float)wd[i] / 100.0f, i ? SF(9) : SF(13), SF(3), 0xFFFFFF, i ? 0.045f : 0.075f); }
        else { int cy = b.top + bh / 2 - S(8); float cx = (float)(b.left + bw / 2);
            ab_icon(G, AB_I_NOTE, cx, (float)cy - SF(30), 0.5f, AC(0.30f, 0xFFFFFF), SF(1.5f));
            gflush(G);
            text(m, ab_f_name, CR(0xDCE3E8), b.left, cy + S(2), bw, S(22), L"No patch notes yet", DT_CENTER | DT_SINGLELINE);
            text(m, ab_f_small, CR(AB_LBL), b.left, cy + S(25), bw, S(18), L"They show up here with the next update.", DT_CENTER | DT_SINGLELINE | DT_END_ELLIPSIS); }
        return; }
    {   NoteStyle ns = { ab_f_h2, ab_f_body, CR(0xFFFFFF), CR(AB_BODY), S(12), S(6), S(10), S(16), ab_note_tick }; int maxs = notes_box(m, G, &ns, b), pos, len;
        gflush(G); notes_fades(s, b, maxs, S(26));
        if (notes_thumb(maxs, b.top, bh, S(28), &pos, &len)) sf_rr(s, (float)(n.right - S(12)), (float)pos, SF(3), (float)len, SF(1.5f), 0xFFFFFF, 0.13f + 0.30f * av_thumb); }
}
/* a small pitch seen from above, in thin lines; the dots on it (one for every player in a match) are drawn per frame */
static int ab_mp_on; static float ab_mp_x, ab_mp_y, ab_mp_w, ab_mp_h;
static void ab_minipitch(void *G, float x, float y, float w, float h) {
    DWORD c = AC(0.125f, 0xFFFFFF); float lw = ab_px(), cx = floorf(x + w * 0.5f), cy = y + h * 0.5f, bw = floorf(w * 0.15f), bh = floorf(h * 0.58f), gw = floorf(w * 0.055f), gh = floorf(h * 0.27f);
    g_rr(G, x, y, w, h, SF(4), AC(0.028f, 0xFFFFFF)); g_rr_line(G, x, y, w, h, SF(4), c, lw);
    g_rect(G, cx, y + lw, lw, h - 2 * lw, c); g_ring(G, cx + lw * 0.5f, cy, h * 0.17f, c, lw); g_disc(G, cx + lw * 0.5f, cy, SF(1.6f), c);
    for (int k = 0; k < 2; k++) {                                        /* the two areas, each with its small box */
        float by = floorf(cy - bh * 0.5f), gy = floorf(cy - gh * 0.5f), bx = k ? x + w - lw - bw : x + lw, gx = k ? x + w - lw - gw : x + lw;
        g_rect(G, bx, by, bw, lw, c); g_rect(G, bx, by + bh - lw, bw, lw, c); g_rect(G, k ? bx : bx + bw - lw, by + lw, lw, bh - 2 * lw, c);
        g_rect(G, gx, gy, gw, lw, c); g_rect(G, gx, gy + gh - lw, gw, lw, c); g_rect(G, k ? gx : gx + gw - lw, gy + lw, lw, gh - 2 * lw, c); }
}
static void ab_server(HDC m, void *G, const View *v) {
    RECT s = L.server; int sw = s.right - s.left, sh = s.bottom - s.top, half = (sw - S(44)) / 2; uint32_t sc = v->conn ? AB_WARN : v->on ? AB_GOOD : AB_BAD;
    static const wchar_t *lbl[2] = { L"Lobbies open", L"In matches" };
    ab_head(m, G, s, L"SERVER");
    ab_tag(m, G, s.right - S(18), s.top + S(13), v->srv, sc, 1);
    g_rect(G, (float)(s.left + S(20)), (float)(s.top + S(44)), (float)(sw - S(40)), ab_px(), AC(0.07f, AB_RIM));
    for (int i = 0; i < 2; i++) { int tx = s.left + S(22) + i * half; int known = v->num[i][0] != 0x2014;
        if (i) ab_sep(G, (float)(tx - S(22)), (float)(s.top + S(60)), SF(62));
        if (known) type_line(G, ab_cond, 700, 0, SF(54), v->num[i], 0, (float)tx, (float)(s.top + S(81)), 0, 0xFFFFFFFF, 0xFFFFFFFF);
        else g_rect(G, (float)tx, (float)(s.top + S(78)), SF(24), SF(5), AC(0.20f, 0xFFFFFF));      /* (not known yet: a quiet dash) */
        gflush(G); text(m, ab_f_small, CR(AB_LBL), tx, s.top + S(107), half - S(18), S(18), lbl[i], DT_SINGLELINE | DT_END_ELLIPSIS); }
    if (sh >= S(178)) {                                                  /* where things stand, in a sentence */
        int y0 = s.top + S(140), ok = v->on && v->st != ST_ERROR; uint32_t dc = v->conn || v->st == ST_CHECKING || v->st == ST_WAITING ? AB_WARN : ok ? AB_GOOD : AB_BAD;
        g_rect(G, (float)(s.left + S(20)), (float)(y0 - S(9)), (float)(sw - S(40)), ab_px(), AC(0.07f, AB_RIM));
        g_disc(G, (float)(s.left + S(26)), (float)(y0 + S(9)), SF(3.2f), AC(1, dc)); gflush(G);
        { RECT rc = { s.left + S(38), y0, s.right - S(20), s.bottom - S(12) }; int lh, lines, need, py, ph, pw; TEXTMETRICW tm; SelectObject(m, ab_f_small); GetTextMetricsW(m, &tm); lh = tm.tmHeight;
          need = (text_h(m, ab_f_small, v->status, rc.right - rc.left) + lh - 1) / lh; lines = imax(1, (rc.bottom - rc.top) / lh); if (lines > need) lines = imax(1, need);
          if (lines > 3 && sh >= S(300)) lines = 3;                        /* (a tall card keeps room for the small pitch) */
          rc.bottom = rc.top + lines * lh; SelectObject(m, ab_f_small); SetTextColor(m, CR(0xBCC6CE)); DrawTextW(m, v->status, -1, &rc, DT_WORDBREAK | DT_EDITCONTROL | DT_END_ELLIPSIS | DT_NOPREFIX);
          py = rc.bottom + S(40); ph = s.bottom - S(20) - py; pw = sw - S(40); ab_mp_on = 0;
          if (ph >= S(70) && v->on) {                                    /* who is on the pitch right now */
              if (ph > pw * 60 / 100) ph = pw * 60 / 100; else if (ph < pw * 34 / 100) pw = ph * 100 / 34;
              g_rect(G, (float)(s.left + S(20)), (float)(rc.bottom + S(12)), (float)(sw - S(40)), ab_px(), AC(0.07f, AB_RIM)); gflush(G);
              text(m, ab_f_small, CR(AB_LBL), s.left + S(20), py - S(22), sw - S(40), S(18), L"On the pitch now", DT_SINGLELINE | DT_END_ELLIPSIS);
              ab_mp_x = (float)(s.left + S(20)); ab_mp_y = (float)py; ab_mp_w = (float)pw; ab_mp_h = (float)ph; ab_mp_on = 1;
              ab_minipitch(G, ab_mp_x, ab_mp_y, ab_mp_w, ab_mp_h); } }
    } else ab_mp_on = 0;
}
static void ab_paint(HDC m, void *G, Surf *s, const RECT *clip) {
    View v; view_get(&v);
    if (hits(&L.part[0], clip)) { ab_title(m, G); ab_winbtn(G, L.gear, HOT_GEAR, 0); ab_winbtn(G, L.bmin, HOT_MIN, 1); ab_winbtn(G, L.bclose, HOT_CLOSE, 2); }
    if (hits(&L.part[1], clip) && ab_art_on && ab_hello_on && v.steam && v.name[0]) { wchar_t t[120]; swprintf(t, 120, L"Welcome back, %.40ls.", v.name);
        gflush(G); text(m, ab_f_body, CR(0xC5D2DA), ab_hello_x, ab_hello_y, ab_hello_w, S(20), t, DT_SINGLELINE | DT_END_ELLIPSIS); }
    if (hits(&L.part[2], clip)) ab_action(m, G, s, &v);
    if (hits(&L.part[3], clip)) ab_notes(m, G, s, &v);
    if (hits(&L.part[4], clip)) ab_server(m, G, &v);
}

/* ---- Settings */
static void ab_toggle(void *G, RECT r, float on, int id) {              /* a flat switch with a square knob; aqua when it is on */
    float hot = av_hot[id], x = (float)r.left, y = (float)r.top, w = (float)(r.right - r.left), h = (float)(r.bottom - r.top), ks = h - SF(8), kx = x + SF(4) + on * (w - SF(8) - ks);
    g_rr(G, x, y, w, h, SF(5), AC(1, rgb_mix(rgb_mix(0x212B34, 0x2D3943, hot), rgb_mix(0x2CC6C6, 0x45D4D2, hot), on)));
    g_rr_line(G, x, y, w, h, SF(5), AC(0.10f * (1 - on), 0xFFFFFF), ab_px());
    g_rr(G, kx, y + SF(5), ks, ks, SF(3), AC(0.22f, 0x000000)); g_rr(G, kx, y + SF(4), ks, ks, SF(3), AC(1, rgb_mix(0x8A96A0, 0xFFFFFF, on)));
    ab_focus(G, x, y, w, h, SF(5), 0, av_foc[id]);
}
static void ab_pick(void *G, RECT r, int i) {                            /* a look in the picker: its small sign; the one in use has an aqua frame */
    float sel = av_sel[i], hot = av_hot[HOT_THEME + i], dn = av_dn[HOT_THEME + i], foc = av_foc[HOT_THEME + i], lift = floorf(SF(2) * hot * (1 - dn) + 0.5f);
    float x = (float)r.left, y = (float)r.top - lift, w = (float)(r.right - r.left); void *p; RECT q = { r.left, r.top - (int)lift, r.right, r.bottom - (int)lift };
    g_rr(G, x, y + SF(3) + lift, w, w, SF(6), AC(0.40f, 0x000000));
    p = rrp(x, y, w, w, SF(6)); GdipSetClipPath(G, p, 0); THEMES[i].skin->chip(G, q); GdipResetClip(G); GdipDeletePath(p);
    g_rr_line(G, x, y, w, w, SF(6), AC(0.20f + 0.25f * hot, 0xFFFFFF), ab_px());
    if (sel > 0.01f) g_rr_line(G, x - SF(3.5f), y - SF(3.5f), w + SF(7), w + SF(7), SF(9), AC(sel, AB_CYAN), SF(2));
    if (foc > 0.01f) g_rr_line(G, x - SF(7), y - SF(7), w + SF(14), w + SF(14), SF(12), AC(0.9f * foc, 0xFFFFFF), SF(1.6f));
}
static void ab_settings(HDC m, void *G, Surf *s) {
    RECT c = L.set; float x = (float)c.left, y = (float)c.top, w = (float)(c.right - c.left), h = (float)(c.bottom - c.top), rad = AB_RAD + SF(2);
    int lx = c.left + S(24), rw = c.right - c.left - S(48), top = c.top + S(60), row = L.srow; View v; view_get(&v);
    gflush(G);
    ab_box_soft(s, x, y + SF(10), w, h, rad, 0, SF(30), 0x000204, 0.62f, 0);
    ab_box(s, x, y, w, h, rad, 0, 0x10171E, 0x0A0F14, 1); ab_box_line(s, x, y, w, h, rad, 0, ab_px(), AB_RIM, 0.15f, 0.06f, 0, 0);
    ab_mark(G, (float)lx, (float)(c.top + S(24)), SF(3), SF(12)); gflush(G);
    text_sp(m, ab_f_lbl, CR(0xE1E8ED), lx + S(11), c.top + S(20), S(200), S(20), L"SETTINGS", DT_SINGLELINE | DT_VCENTER, S(1));
    ab_winbtn(G, L.sclose, HOT_SCLOSE, 3);
    for (int i = 0; i <= 5; i++) g_rect(G, (float)lx, (float)(top + i * row), (float)rw, ab_px(), AC(0.07f, AB_RIM));
    gflush(G);
    for (int i = 0; i < 2; i++) { int ty = top + i * row, tw = L.tog[i].left - S(20) - lx;
        text(m, ab_f_name, CR(0xFFFFFF), lx, ty + S(14), tw, S(22), SET_T[i], DT_SINGLELINE | DT_END_ELLIPSIS);
        text(m, ab_f_small, CR(AB_DIM), lx, ty + S(37), tw, S(32), SET_S[i], DT_WORDBREAK | DT_END_ELLIPSIS | DT_EDITCONTROL);
        ab_toggle(G, L.tog[i], av_tog[i], i ? HOT_TOG2 : HOT_TOG1); gflush(G); }
    {   int ty = top + 2 * row, tw = L.sw[0].left - S(20) - lx, show = theme_shown(); wchar_t line[96]; swprintf(line, 96, L"%ls  \x2022  %ls", THEMES[show].name, THEMES[show].about);
        text(m, ab_f_name, CR(0xFFFFFF), lx, ty + S(14), tw, S(22), L"Theme", DT_SINGLELINE);
        text(m, ab_f_small, CR(AB_DIM), lx, ty + S(37), tw, S(32), line, DT_WORDBREAK | DT_END_ELLIPSIS | DT_EDITCONTROL);
        for (int i = 0; i < NTHEMES; i++) ab_pick(G, L.sw[i], i); gflush(G); }
    {   int ty = top + 3 * row, tw = L.sfolder.left - S(20) - lx;
        text(m, ab_f_name, CR(0xFFFFFF), lx, ty + S(14), tw, S(22), L"Game folder", DT_SINGLELINE);
        text(m, ab_f_small, CR(AB_DIM), lx, ty + S(37), tw, S(18), g_game, DT_SINGLELINE | DT_PATH_ELLIPSIS);
        ab_button(m, G, L.sfolder, L"OPEN", v.have_dir, HOT_SFOLDER, 0); }
    {   int ty = top + 4 * row, tw = L.sunin.left - S(20) - lx;
        text(m, ab_f_name, CR(0xFFFFFF), lx, ty + S(14), tw, S(22), L"Uninstall the game", DT_SINGLELINE);
        text(m, ab_f_small, CR(AB_DIM), lx, ty + S(37), tw, S(32), v.unin_sub, DT_WORDBREAK | DT_END_ELLIPSIS | DT_EDITCONTROL);
        ab_button(m, G, L.sunin, L"UNINSTALL", v.can_unin, HOT_SUNIN, 1); }
    text(m, ab_f_small, CR(0x77858F), lx, c.bottom - S(33), rw, S(18), v.foot, DT_SINGLELINE | DT_END_ELLIPSIS);
}
/* ---- per frame: the shafts of light sway and breathe, the net of light moves over the grass, small things drift up at
   three depths, now and then something big passes far away; the mouse moves the light a little. And: the busy sign, the
   light running along the bar of a download, one ripple when the main button is pressed. All of it by the clock, at parts
   of a pixel; with Animations off the clock stands still. */
#define AB_NSH 9
static void ab_light(Surf *s, float fade, double td, float mx) {
    static const float th0[AB_NSH] = { -0.86f, -0.60f, -0.41f, -0.20f, -0.05f, 0.12f, 0.30f, 0.52f, 0.78f }, sg[AB_NSH] = { 0.100f, 0.040f, 0.075f, 0.034f, 0.085f, 0.032f, 0.070f, 0.042f, 0.105f }, bs[AB_NSH] = { 0.42f, 0.80f, 0.58f, 0.95f, 0.62f, 1.00f, 0.60f, 0.80f, 0.42f };
    static const float w1[AB_NSH] = { 0.31f, 0.43f, 0.27f, 0.37f, 0.23f, 0.41f, 0.29f, 0.35f, 0.25f }, w2[AB_NSH] = { 0.19f, 0.26f, 0.15f, 0.22f, 0.17f, 0.24f, 0.13f, 0.21f, 0.16f };
    RECT hr = ab_sc.hr; int lw = ab_lw, lh = ab_lh, q = ab_q, W = hr.right - hr.left, H = hr.bottom - hr.top, Y0, Y1, *rowv = ab_rowv; uint16_t lut[1024]; uint8_t lr[256], lg[256]; float th[AB_NSH], wt[AB_NSH], t = (float)td;
    uint32_t o1x, o1z, o2x, o2z; int kf = (int)(fade * 256.0f + 0.5f), mean = ab_ca_mean;
    if (!ab_fw || ab_fw != W || ab_fh != H || fade <= 0.004f) return;
    for (int i = 0; i < AB_NSH; i++) { float fi = (float)i;
        th[i] = (th0[i] + 0.050f * sinf(t * w2[i] + fi * 2.1f) + 0.022f * sinf(t * w2[i] * 2.7f + fi * 0.7f) - mx * 0.035f) * (ab_tmax / 1.16f);
        wt[i] = bs[i] * (0.62f + 0.38f * sinf(t * w1[i] + fi * 1.3f)) * fade * 62.0f * 64.0f; }
    for (int k = 0; k < 1024; k++) { float a = ((float)k / 1023.0f * 2.0f - 1.0f) * ab_tmax, v = 0;
        for (int i = 0; i < AB_NSH; i++) { float u = (a - th[i]) / (sg[i] * 2.4f * ab_tmax / 1.16f); if (u > -1 && u < 1) { float g = 1 - u * u; g = g * g; v += wt[i] * (0.58f * g * g * g * g + 0.42f * g); } }
        lut[k] = (uint16_t)(v > 60000.0f ? 60000.0f : v); }
    o1x = (uint32_t)(int32_t)(fmod(td * 0.26, 8.0) * 16.0 * 65536.0); o1z = (uint32_t)(int32_t)(fmod(td * 0.17, 8.0) * 16.0 * 65536.0);
    o2x = (uint32_t)(int32_t)(fmod(td * 0.21 + mx * 0.6, 8.0) * 16.0 * 65536.0); o2z = (uint32_t)(int32_t)(fmod(td * 0.24, 8.0) * 16.0 * 65536.0);
    for (int j = 0; j < lh; j++) { int lv = ab_lev[j], l0 = lv >> 6, lf = lv & 63; const uint8_t *A0 = ab_ca[0][l0 > 2 ? 2 : l0], *B0 = ab_ca[1][l0 > 2 ? 2 : l0], *A1 = l0 < 2 ? ab_ca[0][l0 + 1] : NULL, *B1 = l0 < 2 ? ab_ca[1][l0 + 1] : NULL;
        size_t o = (size_t)j * lw;
        for (int i = 0; i < lw; i++, o++) { int ray = (lut[ab_th[o]] * ab_fl[o]) >> 8, cm = ab_cm[o];
            if (cm) { int c, a, b;
                if (l0 >= 3) c = mean;
                else { uint32_t x1 = ab_g1[o * 2] + o1x, z1 = ab_g1[o * 2 + 1] - o1z, x2 = ab_g2[o * 2] - o2x, z2 = ab_g2[o * 2 + 1] - o2z;
                    a = ab_tex(A0, x1, z1); b = ab_tex(B0, x2, z2); c = a < b ? a : b;
                    if (lf) { int c1 = mean; if (A1) { a = ab_tex(A1, x1, z1); b = ab_tex(B1, x2, z2); c1 = a < b ? a : b; } c += ((c1 - c) * lf) >> 6; } }
                ray += (((c * cm * 66) >> 8) * (kf * (120 + imin(ray >> 4, 200)) >> 8)) >> 8; }
            ab_buf[o] = (uint16_t)(ray > 65535 ? 65535 : ray); } }
    memset(ab_buf + (size_t)lw * lh, 0, sizeof(uint16_t) * (size_t)lw);
    for (int a = 0; a < 256; a++) { lr[a] = (uint8_t)(a * 140 / 255); lg[a] = (uint8_t)(a * 238 / 255); }
    Y0 = imax(s->y0, hr.top); Y1 = imin(s->y1, hr.bottom);
    for (int yy = Y0; yy < Y1; yy++) { int ly = yy - hr.top, j0, fy, X0 = imax(s->x0, hr.left + ab_span[ly * 2]), X1 = imin(s->x1, hr.left + ab_span[ly * 2 + 1]), ia, ib; float v = ((float)ly + 0.5f) / (float)q - 0.5f; const uint16_t *r0, *r1; uint32_t *row = s->px + (size_t)yy * s->W; const uint8_t *nz = ab_noise + ((yy & 63) << 6);
        if (X1 <= X0) continue;
        if (v < 0) v = 0; j0 = (int)v; if (j0 > lh - 1) j0 = lh - 1; fy = (int)((v - (float)j0) * 256.0f); r0 = ab_buf + (size_t)j0 * lw; r1 = r0 + lw;
        ia = ab_xi[X0 - hr.left]; ib = imin(lw - 1, ab_xi[X1 - 1 - hr.left] + 1);
        for (int i = ia; i <= ib; i++) rowv[i] = (r0[i] * (256 - fy) + r1[i] * fy) >> 8;
        for (int xx = X0; xx < X1; xx++) { int lx = xx - hr.left, i0 = ab_xi[lx], wx = ab_xw[lx], a = (rowv[i0] * (256 - wx) + rowv[i0 + 1] * wx + (nz[xx & 63] << 8)) >> 14; uint32_t c; int r, g, b;
            if (a <= 0) continue; if (a > 255) a = 255;
            c = row[xx]; r = (int)((c >> 16) & 255) + lr[a]; g = (int)((c >> 8) & 255) + lg[a]; b = (int)(c & 255) + a;
            if (r > 255) r = 255; if (g > 255) g = 255; if (b > 255) b = 255;
            row[xx] = 0xFF000000u | ((uint32_t)r << 16) | ((uint32_t)g << 8) | (uint32_t)b; } }
}
/* a small soft light with its place exact to a fraction of a pixel (so that it can drift without stepping), added */
static void ab_dot(Surf *s, float cx, float cy, float r, float soft, uint32_t rgb, float a) {
    float R = r + soft, cr, cg, cb; int X0, X1, Y0, Y1;
    if (a <= 0.004f) return;
    X0 = imax(s->x0, (int)floorf(cx - R)); X1 = imin(s->x1, (int)ceilf(cx + R) + 1); Y0 = imax(s->y0, (int)floorf(cy - R)); Y1 = imin(s->y1, (int)ceilf(cy + R) + 1);
    cr = (float)((rgb >> 16) & 255) * a; cg = (float)((rgb >> 8) & 255) * a; cb = (float)(rgb & 255) * a;
    for (int yy = Y0; yy < Y1; yy++) { uint32_t *row = s->px + (size_t)yy * s->W; float dy = (float)yy + 0.5f - cy;
        for (int xx = X0; xx < X1; xx++) { float dx = (float)xx + 0.5f - cx, d = sqrtf(dx * dx + dy * dy), f; if (d >= R) continue;
            f = d <= r - 0.5f ? 1 : (R - d) / (soft + 0.5f); if (f > 1) f = 1; f = f * f * (3 - 2 * f);
            px_plus(row + xx, (int)(cr * f + 0.5f), (int)(cg * f + 0.5f), (int)(cb * f + 0.5f)); } }
}
static void ab_fx(HDC m, Surf *s, float fade) {
    static float mxs, mys; static double last = -1; static int had;
    double now = now_s(); void *G = NULL; float t = (float)g_amb_t;
    if (!s->px) return;
    {   /* the mouse, as the water follows it: slowly, and back to rest when it leaves */
        float tx = 0, ty = 0, dt = (float)(now - last); last = now;
        if (g_motion && g_mouse_in && g_mouse.x > -9000) { tx = clamp01((float)g_mouse.x / (float)s->W) * 2 - 1; ty = clamp01((float)g_mouse.y / (float)s->H) * 2 - 1; }
        if (!had || dt <= 0 || dt > 0.5f) { mxs = tx; mys = ty; had = 1; } else { float k = 1.0f - expf(-dt / 0.55f); mxs += (tx - mxs) * k; mys += (ty - mys) * k; }
    }
    if (fade > 0.004f && ab_art_on && ab_fw) {
        Surf h = *s; RECT hr = ab_sc.hr; float W = ab_sc.W, H = ab_sc.H, rcx = (float)hr.left + W * 0.5f, rcy = (float)hr.top + H * 0.5f;
        h.x0 = imax(s->x0, hr.left + 1); h.x1 = imin(s->x1, hr.right - 1); h.y0 = imax(s->y0, hr.top + 1); h.y1 = imin(s->y1, hr.bottom - 1);
        if (ab_sh && h.x1 > h.x0 && h.y1 > h.y0) {                           /* far away, every three quarters of a minute, something big glides past and is gone in the haze */
            double per = 46.0, ph = fmod(g_amb_t + 31.0, per) / 21.0;
            if (ph < 1.0) { float p = (float)ph, env = smooth01(p / 0.22f) * smooth01((1.0f - p) / 0.30f) * fade * 0.34f, fx0 = (float)hr.right - W * 0.02f - (W * 0.34f + (float)ab_shw) * p - mxs * SF(3), fy0 = (float)hr.top + H * (0.150f + 0.035f * p) + H * 0.012f * sinf(p * 9.0f);
                int ix = (int)floorf(fx0), iy = (int)floorf(fy0), wx = (int)((fx0 - (float)ix) * 256.0f), wy = (int)((fy0 - (float)iy) * 256.0f), sw = ab_shw, sh2 = ab_shh;
                for (int yy = imax(h.y0, iy); yy < imin(h.y1, iy + sh2 + 1); yy++) { int sy = yy - iy; uint32_t *row = h.px + (size_t)yy * h.W; const uint8_t *p1 = sy < sh2 ? ab_sh + (size_t)sy * sw : NULL, *p0 = sy > 0 ? ab_sh + (size_t)(sy - 1) * sw : NULL; int ly = yy - hr.top, xa = imax(imax(h.x0, ix), hr.left + ab_span[ly * 2]), xb = imin(imin(h.x1, ix + sw + 1), hr.left + ab_span[ly * 2 + 1]);
                    for (int xx = xa; xx < xb; xx++) { int sx = xx - ix, a00 = p0 && sx > 0 ? p0[sx - 1] : 0, a10 = p0 && sx < sw ? p0[sx] : 0, a01 = p1 && sx > 0 ? p1[sx - 1] : 0, a11 = p1 && sx < sw ? p1[sx] : 0;
                        int a = ((a00 * wx + a10 * (256 - wx)) * wy + (a01 * wx + a11 * (256 - wx)) * (256 - wy)) >> 16;
                        if (a > 2) px_over(row + xx, 0x031C29, (float)a * (1.0f / 255.0f) * env * ab_dark((float)xx + 0.5f, (float)yy + 0.5f)); } } }
        }
        ab_light(s, fade, g_amb_t, mxs);
        {   /* what drifts: specks at three depths, rising slowly, swaying; the nearer the bigger, softer and faster. A few glow */
            static const float rr[3] = { 0.55f, 1.0f, 2.1f }, sf[3] = { 0.9f, 1.3f, 3.2f }, al[3] = { 0.40f, 0.46f, 0.22f }, sp[3] = { 4.0f, 7.5f, 13.0f }, par[3] = { 2.5f, 6.0f, 12.0f };
            int n = (int)(W * H / (SF(64) * SF(64))); float span = H + SF(30); if (n < 30) n = 30; if (n > 110) n = 110;
            for (int i = 0; i < n; i++) { float h1 = sc_hash(i, 201), h2 = sc_hash(i, 211), h3 = sc_hash(i, 223), h4 = sc_hash(i, 227), h5 = sc_hash(i, 233); int d = h3 < 0.50f ? 0 : h3 < 0.83f ? 1 : 2, lit = (i % 6) == 3;
                float ph = h2 + t * SF(sp[d]) * (0.75f + 0.5f * h4) / span, y, x, a, k, R = SF(rr[d]) + SF(sf[d]) + SF(5); uint32_t rgb = 0xBFF6FF;
                ph -= floorf(ph); y = (float)hr.bottom + SF(15) - ph * span - mys * SF(par[d]) * 0.5f;
                x = (float)hr.left + h1 * W + SF(5 + 9 * h5) * sinf(t * (0.50f + 0.45f * h4) + h5 * 6.283f) - mxs * SF(par[d]);
                if (x < (float)hr.left + R || x > (float)hr.right - R || y < (float)hr.top + R || y > (float)hr.bottom - R) continue;
                k = smooth01((-ab_sd(x, y, rcx, rcy, W * 0.5f, H * 0.5f, ab_sc.rad, ab_sc.cut) - R) / SF(10)) * fminf(1.0f, ab_dark(x, y) * 1.25f); if (k <= 0.01f) continue;
                a = al[d] * (0.70f + 0.30f * sinf(t * (0.9f + h1) + h2 * 6.283f)) * k * fade;
                if (lit) { float pu = 0.5f + 0.5f * sinf(t * (0.55f + 0.5f * h5) + h1 * 6.283f); rgb = (i % 12) == 3 ? 0x5CFFD6 : 0x6FC8FF;
                    ab_dot(&h, x, y, SF(rr[d]) * 1.2f, SF(sf[d]) * 2.4f + SF(4), rgb, a * (0.26f + 0.50f * pu)); a *= 1.3f; rgb = rgb_mix(rgb, 0xFFFFFF, 0.55f); }
                ab_dot(&h, x, y, SF(rr[d]), SF(sf[d]), rgb, a); }
        }
    }
    if (ab_mp_on && fade > 0.004f) {                                     /* one dot for every player in a match, aqua against white, never quite still */
        static const float ux[11] = { 0.44f, 0.31f, 0.19f, 0.06f, 0.42f, 0.33f, 0.17f, 0.30f, 0.36f, 0.20f, 0.21f }, uy[11] = { 0.38f, 0.56f, 0.40f, 0.50f, 0.66f, 0.30f, 0.64f, 0.84f, 0.12f, 0.16f, 0.86f };
        float n = av_num[1] < 0 ? 0 : av_num[1]; if (n > 22) n = 22;
        for (int i = 0; i < 22; i++) { float a = clamp01(n - (float)i) * fade, h1 = sc_hash(i, 41), h2 = sc_hash(i, 77), x, y; int away = i & 1, k = i >> 1; if (a <= 0.01f) break;
            x = ab_mp_x + ab_mp_w * (away ? 1.0f - ux[k] : ux[k]) + SF(3.0f) * sinf(t * (0.35f + 0.40f * h1) + h2 * 6.28f);
            y = ab_mp_y + ab_mp_h * (away ? 1.0f - uy[k] : uy[k]) + SF(2.4f) * sinf(t * (0.30f + 0.40f * h2) + h1 * 6.28f);
            sf_disc(s, x, y, SF(2.7f), 0, away ? 0xF2F5F7 : AB_CYAN, a); }
    }
    if (!g_fx_dyn) return;
    if (ab_bar_on && av_prog > 0.0005f) {                                /* the bar: aqua from the left, and while it grows a light running along it */
        float bx = (float)ab_bar.left, by = (float)ab_bar.top, bw = (float)(ab_bar.right - ab_bar.left), bh = (float)(ab_bar.bottom - ab_bar.top), fw = bw * av_prog; void *p;
        if (fw < bh) fw = bh;
        G = graphics_on(m);
        p = rrp(bx, by, fw, bh, bh * 0.5f); g_fill(G, p, AC(1, AB_CYAN));
        if (g_motion && g_state == ST_DOWNLOADING) { float ph = (float)fmod(now * 0.45, 1.0), sx = bx - SF(70) + (fw + SF(140)) * ph;
            GdipSetClipPath(G, p, 0); ab_hfade(G, sx - SF(34), by, SF(34), bh, AC(0, 0xFFFFFF), AC(0.60f, 0xFFFFFF)); ab_hfade(G, sx, by, SF(34), bh, AC(0.60f, 0xFFFFFF), AC(0, 0xFFFFFF)); GdipResetClip(G); }
        GdipDeletePath(p); gflush(G);
    }
    if (ab_busy_on && spinning()) { if (!G) G = graphics_on(m);
        g_ring(G, ab_ic_x, ab_ic_y, SF(8), (ab_ic_col & 0xFFFFFF) | 0x38000000, SF(2.2f)); g_arc(G, ab_ic_x, ab_ic_y, SF(8), g_spin, 105, ab_ic_col, SF(2.2f), 1); }
    else if (ab_busy_on) { if (!G) G = graphics_on(m); ab_icon(G, AB_I_REFRESH, ab_ic_x, ab_ic_y, 1.0f, ab_ic_col, SF(2.2f)); }
    if (ab_run_on && g_motion) { float ph = (float)fmod(now, 2.4) / 2.4f; if (!G) G = graphics_on(m);
        g_ring(G, ab_ic_x, ab_ic_y, SF(5) + SF(11) * ease_out(ph), AC(0.55f * (1 - ph) * (1 - ph), AB_GOOD), SF(1.5f)); }
    if (g_motion && now - g_pulse_t0 >= 0 && now - g_pulse_t0 < 0.60) {  /* pressed: one ripple leaves the button */
        float ph = (float)((now - g_pulse_t0) / 0.60), e = ease_out(ph), o = SF(2) + SF(15) * e; RECT r = L.play; void *p; if (!G) G = graphics_on(m);
        p = ab_cutp((float)r.left - o, (float)r.top - o, (float)(r.right - r.left) + 2 * o, (float)(r.bottom - r.top) + 2 * o, SF(6) + o, AB_PCUT + o * 0.586f);
        g_line_path(G, p, AC(0.50f * (1 - ph) * (1 - ph), AB_CYAN), SF(1.6f)); GdipDeletePath(p); }
    if (G) { gflush(G); GdipDeleteGraphics(G); }
}
/* this look as a small sign: deep water, two shafts of light from above, the centre circle on the sea floor */
static void ab_chip(void *G, RECT r) {
    if (look_pic(G, r, T_ABYSS)) return;      /* build 39: a piece of this look's own picture; below, the sign of the builds before, if the picture is not there */
    float x = (float)r.left, y = (float)r.top, w = (float)(r.right - r.left), h = (float)(r.bottom - r.top), u = w / 28.0f; void *p = rrp(x, y, w, h, 0), *b;
    g_fill_v(G, p, y, y + h, 0xFF11708F, 0xFF021019); GdipDeletePath(p);
    for (int k = 0; k < 2; k++) { GpPointF a = { 0, y - 1 }, z = { 0, y + (k ? 22.0f : 26.0f) * u };
        GpPointF q0[4] = { { x + 6.0f * u, y - u }, { x + 12.0f * u, y - u }, { x + 9.5f * u, y + 26.0f * u }, { x - 1.0f * u, y + 26.0f * u } }, q1[4] = { { x + 15.5f * u, y - u }, { x + 19.0f * u, y - u }, { x + 23.5f * u, y + 22.0f * u }, { x + 17.5f * u, y + 22.0f * u } };
        GdipCreateLineBrush(&a, &z, AC(k ? 0.34f : 0.46f, 0xA8F4FF), AC(0, 0xA8F4FF), 0, &b); GdipFillPolygon(G, b, k ? q1 : q0, 4, 0); GdipDeleteBrush(b); }
    { void *pen; GdipCreatePen1(AC(0.85f, 0xD9FBFF), 1.3f * u, 2, &pen); GdipDrawArc(G, pen, x + 4.0f * u, y + 19.5f * u, 20.0f * u, 9.0f * u, 180.0f, 180.0f); GdipDrawLine(G, pen, x, y + 24.0f * u, x + w, y + 24.0f * u); GdipDeletePen(pen); }
    g_disc(G, x + 21.0f * u, y + 9.0f * u, 0.9f * u, AC(0.95f, 0xD9FBFF)); g_disc(G, x + 6.5f * u, y + 14.0f * u, 0.7f * u, AC(0.80f, 0x5CFFD6));
}
static const Skin SK_ABYSS = { ab_fonts, ab_layout, ab_backdrop, ab_paint, ab_settings, ab_fx, ab_chip, 60.0f, 0 };
