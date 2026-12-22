/* th_aurora.h - build 35, the look "Aurora": northern lights on frosted glass.
 * The window is the polar night itself: a sky that gets lighter towards the horizon, stars, two curtains of northern light
 * that sweep across it (and a third, far away, low over the mountains), a snowy ridge along the bottom. Nothing stands in
 * a title bar: the name sits on the open sky at the top left, the three window buttons are small round pieces of glass at
 * the top right. On the left, on the sky, the headline in thin light letters, what the launcher is doing, the main button
 * (a capsule that glows like the lights) and under it the numbers; at the bottom the Steam account in a capsule of glass.
 * On the right two cards of frosted glass - the server, the patch notes - through which the lights shine softly.
 * Everything is round and thin: capsules for buttons, hairlines, icons drawn with one thin round-ended line. */
enum { AU_INK = 0xF2F8FF, AU_DIM = 0xA9BBD0, AU_DIM2 = 0xB9C9DB, AU_FAINT = 0x7387A0, AU_BODY = 0xD6E2EF, AU_SOFT = 0xDCE8F5,      /* text; second lines (on the sky, on glass); small labels on the sky; notes; quiet signs */
       AU_MINT = 0x7CFFCB, AU_CYAN = 0x4FD8FF, AU_NAVY = 0x06202A, AU_GOOD = 0x6CF0A8, AU_WARN = 0xFFD166, AU_BAD = 0xFF6B7A };
#define AU_DW 300                                                        /* the weight of the big light letters */
static HFONT au_f_caps, au_f_body, au_f_small, au_f_val, au_f_name, au_f_row, au_f_h, au_f_nt, au_f_btn;
static const wchar_t *au_disp = L"Segoe UI Light"; static float au_head_k = 7.7f;      /* the headline's width for one pixel of letter size */
static void au_fonts(void) {
    static int looked; HFONT *all[] = { &au_f_caps, &au_f_body, &au_f_small, &au_f_val, &au_f_name, &au_f_row, &au_f_h, &au_f_nt, &au_f_btn };
    if (!looked) { looked = 1; au_disp = font_pick(L"Segoe UI Variable Display", L"Segoe UI Light", F_BODY); }
    for (unsigned i = 0; i < sizeof all / sizeof *all; i++) if (*all[i]) DeleteObject(*all[i]);
    au_f_caps = mkfont(11, 600, F_BODY); au_f_body = mkfont(14, 400, F_BODY); au_f_small = mkfont(12, 400, F_BODY); au_f_val = mkfont(17, 350, F_BODY);
    au_f_name = mkfont(14, 600, F_BODY); au_f_row = mkfont(15, 400, F_BODY); au_f_h = mkfont(17, 350, F_BODY); au_f_nt = mkfont(19, 350, F_BODY); au_f_btn = mkfont(13, 600, F_BODY);
    au_head_k = type_width(au_disp, AU_DW, 0, 200.0f, L"Pro Soccer Online", 0) / 200.0f; if (au_head_k < 3.0f) au_head_k = 7.7f;
}

/* ---- the boxes. What the shared Layout has no name for is kept here */
static struct { int lw, ky, hy, hh, sy, slh, uy, uh, nsky; float hp; RECT steam, sky[2]; } au_g;      /* the left column's width; where the small line, the headline (its height), the sentence (its line distance) and the row under the button begin; the open sky; the headline's size; the Steam capsule */
static void au_layout(void) {
    int W = L.W, H = L.H, M = S(28), tight = H < S(620), lw, rw, rx;
    L.M = M; L.tb = S(56); L.ipad = S(32);
    lw = W * 40 / 100 - M; if (lw < S(320)) lw = S(320); if (lw > S(500)) lw = S(500);
    rw = W - 2 * M - lw - S(32); if (rw > S(680)) rw = S(680); rx = W - M - rw; au_g.lw = lw;
    SetRect(&L.title, M, S(17), M + S(214), S(47)); SetRect(&L.logo, M, S(21), M + S(22), S(43));
    { int d = S(30), y = S(17), x = W - M, g = S(8); SetRect(&L.bclose, x - d, y, x, y + d); SetRect(&L.bmin, x - 2 * d - g, y, x - d - g, y + d); SetRect(&L.gear, x - 3 * d - 2 * g, y, x - 2 * d - 2 * g, y + d); }
    SetRect(&L.server, rx, S(64), W - M, S(64) + S(148));
    SetRect(&L.notes, rx, L.server.bottom + S(16), W - M, H - M);
    SetRect(&L.ntext, L.notes.left + S(24), L.notes.top + S(62), L.notes.right - S(28), L.notes.bottom - S(22));
    SetRect(&au_g.steam, M, H - M - S(56), M + imin(lw, S(264)), H - M);
    {   /* the left column, from its small line down to the row under the button: a little below the middle, and never into the Steam capsule */
        float hp = SF(46) + (float)(W - S(1040)) * 0.0205f; int g1 = S(tight ? 14 : 18), g2 = S(tight ? 16 : 20), g3 = S(tight ? 18 : 22), g4 = S(tight ? 18 : 24), ph = S(tight ? 56 : 58), slh = S(tight ? 21 : 22), kh = S(14), uh = S(56), hh, blk, bt, lim, py;
        if (hp < SF(46)) hp = SF(46); if (hp > SF(64)) hp = SF(64); if (tight && hp > SF(42)) hp = SF(42);
        if (hp * au_head_k > (float)lw) hp = (float)lw / au_head_k;
        hh = (int)(hp * 0.74f + 0.5f); blk = kh + g1 + hh + g2 + 3 * slh + g3 + ph + g4 + uh; bt = (int)((float)H * 0.56f) - blk / 2; lim = au_g.steam.top - S(16) - blk;
        if (bt > lim) bt = lim; if (bt < S(96)) bt = S(96);
        au_g.hp = hp; au_g.ky = bt; au_g.hy = bt + kh + g1; au_g.hh = hh; au_g.sy = au_g.hy + hh + g2; au_g.slh = slh;
        py = au_g.sy + 3 * slh + g3; SetRect(&L.play, M, py, M + S(236), py + ph); au_g.uy = py + ph + g4; au_g.uh = uh;
        SetRect(&L.hero, M, bt, M + lw, au_g.sy + 3 * slh); SetRect(&L.act, M, py, M + lw, au_g.uy + uh);
        { int cw = S(88), tw = imin(lw - cw - S(16), S(284)); SetRect(&L.change, M + tw + S(16), au_g.uy + S(5), M + tw + S(16) + cw, au_g.uy + S(5) + S(32)); }
        L.nparts = 7;
        SetRect(&L.part[0], 0, S(8), M + S(226), S(54));
        SetRect(&L.part[1], 0, bt - S(10), M + lw + S(6), py - g3 + S(2));
        SetRect(&L.part[2], 0, py - g3 + S(2), M + lw + S(6), au_g.uy + uh + S(8));
        SetRect(&L.part[3], 0, imax(au_g.steam.top - S(12), au_g.uy + uh + S(8)), au_g.steam.right + S(26), H);
        SetRect(&L.part[4], L.gear.left - S(10), S(8), W, S(56));
        SetRect(&L.part[5], rx - S(24), S(56), W, L.server.bottom + S(8));
        SetRect(&L.part[6], rx - S(24), L.server.bottom + S(8), W, H);
        L.dlmask = (1u << 1) | (1u << 2);
        {   /* where nothing lies on the sky (the lights that travel along the curtains stay there) */
            int xt = M + lw + S(16), xr = rx - S(26); au_g.nsky = 0;
            SetRect(&au_g.sky[au_g.nsky++], 0, S(44), imin(xt, xr), bt - S(12));
            if (xr > xt) SetRect(&au_g.sky[au_g.nsky++], xt, S(44), xr, H); }
    }
    {   int top = set_card(S(560), S(62), S(74), S(46)), row = L.srow, x = L.set.left, y = L.set.top, cw = L.set.right - L.set.left, r1 = x + cw - S(26);
        SetRect(&L.sclose, x + cw - S(18) - S(30), y + S(16), x + cw - S(18), y + S(46));
        for (int i = 0; i < 2; i++) SetRect(&L.tog[i], r1 - S(46), top + i * row + S(24), r1, top + i * row + S(50));
        { int d = S(30), g2 = S(10), x0 = r1 - (NTHEMES * d + (NTHEMES - 1) * g2), sy = top + 2 * row + S(22); for (int i = 0; i < NTHEMES; i++) SetRect(&L.sw[i], x0 + i * (d + g2), sy, x0 + i * (d + g2) + d, sy + d); }
        SetRect(&L.sfolder, r1 - S(100), top + 3 * row + S(21), r1, top + 3 * row + S(53));
        SetRect(&L.sunin, r1 - S(100), top + 4 * row + S(21), r1, top + 4 * row + S(53)); }
}

/* ---- small things */
static float au_px(void) { float l = floorf(DP + 0.25f); return l < 1 ? 1 : l; }      /* a hairline on this screen */
static int au_q(void) { int q = (int)(4.0f * DP + 0.5f); return q < 2 ? 2 : q; }      /* how much smaller the soft pictures behind glass are kept */
static void *au_pen(DWORD argb, float lw) { void *pen; GdipCreatePen1(argb, lw, 2, &pen); GdipSetPenStartCap(pen, 2); GdipSetPenEndCap(pen, 2); GdipSetPenLineJoin(pen, 2); return pen; }
static void au_vfade(void *G, float x, float y, float w, float h, DWORD top, DWORD bot) {      /* a box whose colour goes from top to bottom */
    void *b; GpPointF a = { 0, y - 0.5f }, z = { 0, y + h + 0.5f }; if (w <= 0 || h <= 0) return;
    GdipCreateLineBrush(&a, &z, top, bot, 3, &b); GdipFillRectangle(G, b, x, y, w, h); GdipDeleteBrush(b);
}
static void au_hfade(void *G, float x, float y, float w, float h, DWORD left, DWORD right) {
    void *b; GpPointF a = { x - 0.5f, 0 }, z = { x + w + 0.5f, 0 }; if (w <= 0 || h <= 0) return;
    GdipCreateLineBrush(&a, &z, left, right, 3, &b); GdipFillRectangle(G, b, x, y, w, h); GdipDeleteBrush(b);
}
static void au_focus(void *G, float x, float y, float w, float h, float rad, float a) {      /* where the keyboard is: a white ring, a little away from the thing */
    if (a > 0.01f) g_rr_line(G, x - SF(5), y - SF(5), w + SF(10), h + SF(10), rad + SF(5), AC(0.95f * a, 0xFFFFFF), SF(2));
}
/* a paragraph with this look's own distance between lines: at most maxl lines, w wide; what doesn't fit ends in an ellipsis */
static int au_para(HDC m, HFONT f, COLORREF c, int x, int y, int w, int lead, int maxl, const wchar_t *s) {
    int n = (int)wcslen(s), i = 0, line = 0; SelectObject(m, f); SetTextColor(m, c);
    while (line < maxl) { int fit = 0, k; SIZE sz;
        while (i < n && s[i] == L' ') i++;
        if (i >= n) break;
        GetTextExtentExPointW(m, s + i, n - i, w, &fit, NULL, &sz); if (fit < 1) fit = 1; { int q = 0; while (q < fit && s[i + q] != L'\n') q++; if (q < fit) { TextOutW(m, x, y + line * lead, s + i, q); i += q + 1; line++; continue; } }      /* (build 44: a line break in the text) */
        if (i + fit < n) {                                               /* more follows: end the line after a whole word - or, on the last line allowed, with an ellipsis */
            if (line == maxl - 1) { RECT r = { x, y + line * lead, x + w, y + (line + 1) * lead + S(6) }; DrawTextW(m, s + i, -1, &r, DT_SINGLELINE | DT_END_ELLIPSIS | DT_NOPREFIX); return line + 1; }
            k = fit; while (k > 0 && s[i + k] != L' ') k--; if (k > 0) fit = k; }
        TextOutW(m, x, y + line * lead, s + i, fit); i += fit; line++; }
    return line;
}

/* ---- thin line icons: one round-ended line, drawn for a box of 16 design pixels (k makes them bigger) */
enum { AU_I_GEAR, AU_I_MIN, AU_I_CLOSE, AU_I_PLAY, AU_I_DOWN, AU_I_REFRESH, AU_I_FOLDER, AU_I_USER, AU_I_NOTE };
static void au_icon(void *G, int kind, float cx, float cy, float k, DWORD c, float lw) {
    float u = DP * k; void *pen = au_pen(c, lw), *p;
    switch (kind) {
    case AU_I_MIN: GdipDrawLine(G, pen, cx - 4.6f * u, cy, cx + 4.6f * u, cy); break;
    case AU_I_CLOSE: GdipDrawLine(G, pen, cx - 4.1f * u, cy - 4.1f * u, cx + 4.1f * u, cy + 4.1f * u); GdipDrawLine(G, pen, cx - 4.1f * u, cy + 4.1f * u, cx + 4.1f * u, cy - 4.1f * u); break;
    case AU_I_GEAR: { GpPointF pt[32]; const float ri = 4.9f * u, ro = 6.9f * u, wr = 0.2705f, wt = 0.1571f;      /* a wheel with eight teeth, a hole in its middle */
        for (int i = 0; i < 8; i++) { float a = (float)i * 0.7853982f, an[4] = { a - wr, a - wt, a + wt, a + wr };
            for (int j = 0; j < 4; j++) { float rr = j == 1 || j == 2 ? ro : ri; pt[i * 4 + j].X = cx + rr * cosf(an[j]); pt[i * 4 + j].Y = cy + rr * sinf(an[j]); } }
        GdipCreatePath(0, &p); GdipAddPathPolygon(p, pt, 32); GdipDrawPath(G, pen, p); GdipDeletePath(p);
        GdipDrawEllipse(G, pen, cx - 2.3f * u, cy - 2.3f * u, 4.6f * u, 4.6f * u); } break;
    case AU_I_PLAY: { GpPointF pt[3] = { { cx - 3.1f * u, cy - 5.1f * u }, { cx - 3.1f * u, cy + 5.1f * u }, { cx + 5.7f * u, cy } };
        GdipCreatePath(0, &p); GdipAddPathPolygon(p, pt, 3); GdipDrawPath(G, pen, p); GdipDeletePath(p); } break;
    case AU_I_DOWN: GdipDrawLine(G, pen, cx, cy - 6.2f * u, cx, cy + 2.6f * u); GdipDrawLine(G, pen, cx - 4.0f * u, cy - 1.4f * u, cx, cy + 2.6f * u); GdipDrawLine(G, pen, cx + 4.0f * u, cy - 1.4f * u, cx, cy + 2.6f * u);
        GdipDrawLine(G, pen, cx - 5.6f * u, cy + 6.2f * u, cx + 5.6f * u, cy + 6.2f * u); break;
    case AU_I_REFRESH: { float r = 5.6f * u, a = 320.0f * 3.14159265f / 180.0f, ex = cx + r * cosf(a), ey = cy + r * sinf(a), tx = sinf(a), ty = -cosf(a), q = 0.70f, hl = 3.7f * u;      /* most of a circle, an arrow's head where it ends */
        GdipDrawArc(G, pen, cx - r, cy - r, 2 * r, 2 * r, 20.0f, 300.0f);
        GdipDrawLine(G, pen, ex, ey, ex + (tx * cosf(q) - ty * sinf(q)) * hl, ey + (tx * sinf(q) + ty * cosf(q)) * hl);
        GdipDrawLine(G, pen, ex, ey, ex + (tx * cosf(-q) - ty * sinf(-q)) * hl, ey + (tx * sinf(-q) + ty * cosf(-q)) * hl); } break;
    case AU_I_FOLDER: { GpPointF pt[6] = { { cx - 6.4f * u, cy - 4.6f * u }, { cx - 2.4f * u, cy - 4.6f * u }, { cx - 0.8f * u, cy - 2.5f * u }, { cx + 6.4f * u, cy - 2.5f * u }, { cx + 6.4f * u, cy + 4.9f * u }, { cx - 6.4f * u, cy + 4.9f * u } };
        GdipCreatePath(0, &p); GdipAddPathPolygon(p, pt, 6); GdipDrawPath(G, pen, p); GdipDeletePath(p); } break;
    case AU_I_USER: GdipDrawEllipse(G, pen, cx - 2.9f * u, cy - 5.9f * u, 5.8f * u, 5.8f * u); GdipDrawArc(G, pen, cx - 6.3f * u, cy + 1.6f * u, 12.6f * u, 12.6f * u, 204.0f, 132.0f); break;
    case AU_I_NOTE: p = rrp(cx - 5.4f * u, cy - 7.0f * u, 10.8f * u, 14.0f * u, 1.8f * u); GdipDrawPath(G, pen, p); GdipDeletePath(p);
        for (int i = 0; i < 3; i++) GdipDrawLine(G, pen, cx - 2.5f * u, cy - 3.0f * u + 3.0f * u * (float)i, cx + (i == 2 ? 0.4f : 2.5f) * u, cy - 3.0f * u + 3.0f * u * (float)i); break;
    }
    GdipDeletePen(pen);
}

/* ---- glass
 * What lies behind a piece of glass is kept as a small soft picture (made much smaller, three passes of a box over it:
 * as good as a lens out of focus). The glass shows that picture, a little dimmed where it is bright so that words stay
 * readable, with a breath of white over it (more at the top) and fine grain. */
static void au_blur3(float *b, float *t, int w, int h, int r) {
    float k = 1.0f / (float)((2 * r + 1) * (2 * r + 1));
    for (int pass = 0; pass < 3; pass++) {
        for (int y = 0; y < h; y++) { const float *src = b + (size_t)y * w * 3; float *dst = t + (size_t)y * w * 3;
            for (int c = 0; c < 3; c++) { float sum = 0; for (int i = -r; i <= r; i++) sum += src[(size_t)imin(imax(i, 0), w - 1) * 3 + c];
                for (int x = 0; x < w; x++) { dst[(size_t)x * 3 + c] = sum; sum += src[(size_t)imin(x + r + 1, w - 1) * 3 + c] - src[(size_t)imax(x - r, 0) * 3 + c]; } } }
        for (int x = 0; x < w; x++) for (int c = 0; c < 3; c++) { float sum = 0; for (int i = -r; i <= r; i++) sum += t[((size_t)imin(imax(i, 0), h - 1) * w + x) * 3 + c];
            for (int y = 0; y < h; y++) { b[((size_t)y * w + x) * 3 + c] = sum * k; sum += t[((size_t)imin(y + r + 1, h - 1) * w + x) * 3 + c] - t[((size_t)imax(y - r, 0) * w + x) * 3 + c]; } } }
}
/* the part X0 .. X1, Y0 .. Y1 of a picture, q times smaller and soft; ten bits a colour (so slow gradients keep their steps fine) */
static uint32_t *au_soft(const uint32_t *px, int W, int X0, int Y0, int X1, int Y1, int q, int r, int *bw, int *bh) {
    int w = (X1 - X0 + q - 1) / q, h = (Y1 - Y0 + q - 1) / q; float *b, *t; uint32_t *o; *bw = *bh = 0;
    if (!px || w < 1 || h < 1) return NULL;
    b = malloc(sizeof(float) * (size_t)w * h * 3); t = malloc(sizeof(float) * (size_t)w * h * 3); o = malloc(sizeof(uint32_t) * (size_t)w * h);
    if (!b || !t || !o) { free(b); free(t); free(o); return NULL; }
    for (int j = 0; j < h; j++) for (int i = 0; i < w; i++) { int xa = X0 + i * q, xb = imin(xa + q, X1), ya = Y0 + j * q, yb = imin(ya + q, Y1), n = (xb - xa) * (yb - ya); unsigned sr = 0, sg = 0, sb = 0; float *d = b + ((size_t)j * w + i) * 3, kk = n > 0 ? 1.0f / (float)n : 0;
        for (int y = ya; y < yb; y++) { const uint32_t *p = px + (size_t)y * W + xa; for (int x = xa; x < xb; x++, p++) { uint32_t c = *p; sr += (c >> 16) & 255; sg += (c >> 8) & 255; sb += c & 255; } }
        d[0] = (float)sr * kk; d[1] = (float)sg * kk; d[2] = (float)sb * kk; }
    au_blur3(b, t, w, h, r);
    for (size_t i = 0, n = (size_t)w * h; i < n; i++) { int cr = (int)(b[i * 3] * 4.0f + 0.5f), cg = (int)(b[i * 3 + 1] * 4.0f + 0.5f), cb = (int)(b[i * 3 + 2] * 4.0f + 0.5f);
        if (cr > 1023) cr = 1023; if (cg > 1023) cg = 1023; if (cb > 1023) cb = 1023; o[i] = ((uint32_t)cr << 20) | ((uint32_t)cg << 10) | (uint32_t)cb; }
    free(b); free(t); *bw = w; *bh = h; return o;
}
/* glass in a box with round corners. src: the soft small picture of what lies behind (its first pixel covers the window's ox, oy);
   t0 .. t1: the white over it, top to bottom; keep: how much of the light behind comes through */
static void au_glass_from(Surf *s, const uint32_t *src, int bw, int bh, int q, int ox, int oy, float x, float y, float w, float h, float r, float t0, float t1, float keep) {
    float hw = w * 0.5f, hh = h * 0.5f, cx = x + hw, cy = y + hh, iq = 1.0f / (float)q; int X0, X1, Y0, Y1, kk = (int)(keep * 256.0f + 0.5f);
    if (w <= 0 || h <= 0) return;
    if (r > hw) r = hw; if (r > hh) r = hh;
    if (!src || bw < 1 || bh < 1) { sf_rr_g(s, x, y, w, h, r, 0x1D2D41, 0x162537, 1, 1, 0); return; }
    X0 = imax(s->x0, (int)floorf(x)); X1 = imin(s->x1, (int)ceilf(x + w)); Y0 = imax(s->y0, (int)floorf(y)); Y1 = imin(s->y1, (int)ceilf(y + h));
    for (int yy = Y0; yy < Y1; yy++) { uint32_t *row = s->px + (size_t)yy * s->W; float py = (float)yy + 0.5f, v = (py - (float)oy) * iq - 0.5f; int inner = py > y + r + 1 && py < y + h - r - 1, y0, fy, tk = (int)(mixf(t0, t1, clamp01((py - y) / h)) * 256.0f + 0.5f);
        const uint32_t *r0, *r1;
        if (v < 0) v = 0; if (v > (float)(bh - 1)) v = (float)(bh - 1); y0 = (int)v; fy = (int)((v - (float)y0) * 256.0f); r0 = src + (size_t)y0 * bw; r1 = src + (size_t)imin(y0 + 1, bh - 1) * bw;
        for (int xx = X0; xx < X1; xx++) { float pxx = (float)xx + 0.5f, cov = 1, u; int x0, x1, fx, o[3], n; uint32_t a, b, c, d, out;
            if (!(inner && pxx > x + 1 && pxx < x + w - 1)) { cov = 0.5f - sd_rr(pxx, py, cx, cy, hw, hh, r); if (cov <= 0) continue; if (cov > 1) cov = 1; }
            u = (pxx - (float)ox) * iq - 0.5f; if (u < 0) u = 0; if (u > (float)(bw - 1)) u = (float)(bw - 1); x0 = (int)u; fx = (int)((u - (float)x0) * 256.0f); x1 = imin(x0 + 1, bw - 1);
            a = r0[x0]; b = r0[x1]; c = r1[x0]; d = r1[x1]; n = (int)(sc_hash(xx + 13, yy + 57) * 12.0f) - 6;      /* grain: a level and a half either way */
            for (int i = 0; i < 3; i++) { int sh = 20 - 10 * i, ta = (int)((a >> sh) & 1023) * (256 - fx) + (int)((b >> sh) & 1023) * fx, tb = (int)((c >> sh) & 1023) * (256 - fx) + (int)((d >> sh) & 1023) * fx, val = (ta * (256 - fy) + tb * fy) >> 16;
                val = (val * kk) >> 8; if (val > 300) val = 300 + (((val - 300) * 150) >> 8);      /* (what is bright behind the glass is held back) */
                val += ((1023 - val) * tk) >> 8; val = (val + n + 2) >> 2; o[i] = val < 0 ? 0 : val > 255 ? 255 : val; }
            out = ((uint32_t)o[0] << 16) | ((uint32_t)o[1] << 8) | (uint32_t)o[2];
            if (cov >= 1) row[xx] = 0xFF000000u | out; else px_over(row + xx, out, cov); } }
}
static uint32_t *au_bl; static int au_bw, au_bh, au_bq;                  /* the wall, small and soft: what the glass on the sky shows */
static void au_glass(Surf *s, float x, float y, float w, float h, float r, float t0, float t1) { au_glass_from(s, au_bl, au_bw, au_bh, au_bq, 0, 0, x, y, w, h, r, t0, t1, 0.86f); }
/* the shadow a piece of glass throws: soft, a little below it - and only around it, never seen through it */
static void au_shadow(Surf *s, float x, float y, float w, float h, float r, float blur, float dy, float a) {
    float hw = w * 0.5f, hh = h * 0.5f, cx = x + hw, cy = y + hh, in = blur * 0.25f; int X0, X1, Y0, Y1;
    if (w <= 0 || h <= 0 || blur <= 0) return;
    if (r > hw) r = hw; if (r > hh) r = hh;
    X0 = imax(s->x0, (int)floorf(x - blur)); X1 = imin(s->x1, (int)ceilf(x + w + blur)); Y0 = imax(s->y0, (int)floorf(y + dy - blur)); Y1 = imin(s->y1, (int)ceilf(y + h + dy + blur));
    for (int yy = Y0; yy < Y1; yy++) { uint32_t *row = s->px + (size_t)yy * s->W; float py = (float)yy + 0.5f; int in_y = py > y && py < y + h, mid = py > y + r && py < y + h - r;
        for (int xx = X0; xx < X1; xx++) { float pxx = (float)xx + 0.5f, d, f;
            if (in_y && pxx > x + (mid ? 1 : r) && pxx < x + w - (mid ? 1 : r)) { xx = (int)(x + w - (mid ? 1 : r)) - 1; continue; }      /* (under the glass: across) */
            if (in_y && !mid && sd_rr(pxx, py, cx, cy, hw, hh, r) < -1.0f) continue;
            d = sd_rr(pxx, py, cx, cy + dy, hw - in, hh - in, r > in ? r - in : 0); if (d >= blur) continue;
            f = d <= 0 ? 1 : 1 - d / blur; px_over(row + xx, 0x02060C, a * f * f); } }
}

/* ---- the wall: the polar night */
typedef struct { float t, k; uint32_t rgb; } AuStop;                     /* up a curtain (0 = its foot, 1 = the tips of its rays): how bright, what colour */
typedef struct { float px[5], py[5]; int np, seed, tab; float wave, wfreq, H0, bright, shear, soft, in0, in1; } AuCurt;
typedef struct { float x, y, r, ph, sp; uint32_t rgb; } AuStar;
static float au_ramp[3][66][3]; static int au_ramp_ok;
static uint32_t *au_aur; static int au_aw, au_ah;                        /* the northern lights' own share of every pixel of the wall (the lights that travel along them make it stronger) */
static float *au_ft, au_hmax; static int au_fn;                          /* the foot of the first curtain, for every second column; how high its rays can reach */
static AuStar au_tw[56]; static int au_ntw;                              /* the stars that twinkle */
static void au_mkramp(float tab[66][3], const AuStop *st, int n) {
    for (int i = 0; i < 66; i++) { float t = (float)i / 64.0f, f, in; int k = 0; uint32_t c; if (t > 1) t = 1;
        while (k < n - 2 && t > st[k + 1].t) k++;
        f = clamp01((t - st[k].t) / (st[k + 1].t - st[k].t)); in = mixf(st[k].k, st[k + 1].k, f); c = rgb_mix(st[k].rgb, st[k + 1].rgb, f);
        tab[i][0] = (float)((c >> 16) & 255) / 255.0f * in; tab[i][1] = (float)((c >> 8) & 255) / 255.0f * in; tab[i][2] = (float)(c & 255) / 255.0f * in; }
}
static float au_f1(float x, int seed, int oct) { return fbm(x, (float)seed * 5.17f + 0.61f, oct); }      /* soft noise along a line */
static float au_path(const float *px, const float *py, int n, float x) {      /* a soft line through points */
    if (x <= px[0]) return py[0];
    for (int i = 0; i < n - 1; i++) if (x < px[i + 1]) return mixf(py[i], py[i + 1], smooth01((x - px[i]) / (px[i + 1] - px[i])));
    return py[n - 1];
}
static float au_rdist(const RECT *r, float x, float y) { float dx = fmaxf(fmaxf((float)r->left - x, x - (float)r->right), 0), dy = fmaxf(fmaxf((float)r->top - y, y - (float)r->bottom), 0); return sqrtf(dx * dx + dy * dy); }
static float au_keepout(float x, float y) {                              /* no stars behind the words on the sky: 0 there, 1 well away */
    RECT a = { L.M - S(8), au_g.ky - S(10), L.M + au_g.lw, au_g.uy + au_g.uh }, b = L.title;
    return smooth01(au_rdist(&a, x, y) / SF(34)) * smooth01(au_rdist(&b, x, y) / SF(14));
}
static int au_open(float x, float y) {                                   /* is this spot open sky (nothing of the window near it)? */
    for (int k = 0; k < L.nparts; k++) { RECT t = rc_grow(L.part[k], S(6), S(6)); if (in_rect(&t, (int)x, (int)y)) return 0; }
    return 1;
}
static void au_wall(Surf *s) {
    static const AuStop ra[] = { { 0.00f, 1.00f, 0xB4FFDC }, { 0.05f, 0.92f, 0x5CFFB0 }, { 0.16f, 0.66f, 0x3EF0AC }, { 0.30f, 0.44f, 0x2EE6A6 }, { 0.46f, 0.30f, 0x37D6E8 }, { 0.62f, 0.21f, 0x5A9CF4 }, { 0.78f, 0.15f, 0x8A6BFF }, { 0.92f, 0.07f, 0xC86BFF }, { 1.00f, 0.00f, 0xC86BFF } };
    static const AuStop rb[] = { { 0.00f, 0.85f, 0x9CF7E4 }, { 0.07f, 0.74f, 0x37D6E8 }, { 0.30f, 0.44f, 0x4FA8F0 }, { 0.55f, 0.27f, 0x8A6BFF }, { 0.85f, 0.10f, 0xC86BFF }, { 1.00f, 0.00f, 0xC86BFF } };
    static const AuStop rc[] = { { 0.00f, 0.80f, 0x8CF5D4 }, { 0.10f, 0.60f, 0x2EE6A6 }, { 0.45f, 0.26f, 0x37D6E8 }, { 0.80f, 0.08f, 0x6C8CF8 }, { 1.00f, 0.00f, 0x8A6BFF } };
    int W = s->W, H = s->H, hw = (W + 1) / 2, hh = (H + 1) / 2, pad, n1; float fW = (float)W, fH = (float)H, id = 1.0f / DP, *acc, *col, *cr; uint32_t *half; AuCurt cu[3];
    float bt = (float)au_g.ky, xa = (float)(L.M + au_g.lw), rx = (float)L.server.left, st = (float)L.server.top, sb = (float)L.server.bottom, HA = fH * 0.25f;
    if (!au_ramp_ok) { au_ramp_ok = 1; au_mkramp(au_ramp[0], ra, 9); au_mkramp(au_ramp[1], rb, 6); au_mkramp(au_ramp[2], rc, 5); }
    if (HA < SF(130)) HA = SF(130); if (HA > SF(300)) HA = SF(300);
    if (!au_aur || au_aw != W || au_ah != H) { free(au_aur); au_aur = malloc(sizeof(uint32_t) * (size_t)W * H); au_aw = W; au_ah = H; }
    free(au_ft); au_ft = malloc(sizeof(float) * (size_t)hw); au_fn = au_ft ? hw : 0; au_ntw = 0;
    pad = (int)(HA * 1.56f * 0.07f) + 8; n1 = hw + 2 * pad;
    acc = calloc((size_t)hw * hh * 3, sizeof(float)); col = malloc(sizeof(float) * (size_t)n1 * 4); cr = malloc(sizeof(float) * (size_t)W * 3); half = malloc(sizeof(uint32_t) * (size_t)hw * hh);
    if (!au_aur || !au_ft || !acc || !col || !cr || !half) { free(acc); free(col); free(cr); free(half); return; }
    memset(au_aur, 0, sizeof(uint32_t) * (size_t)W * H);
    /* the first curtain: over the words on the left, then up behind the server card; the second above and behind it, bluer; the third far away over the mountains */
    memset(cu, 0, sizeof cu);
    { AuCurt *q = &cu[0]; float x[5] = { 0, xa * 0.50f, xa + SF(20), (rx + fW) * 0.5f - SF(10), fW }, y[5] = { bt - SF(54), bt - SF(32), bt - SF(40), st + (sb - st) * 0.62f, st + (sb - st) * 0.40f };
      for (int i = 0; i < 5; i++) { q->px[i] = x[i]; q->py[i] = y[i]; cu[1].px[i] = x[i]; cu[1].py[i] = y[i] - HA * 0.46f; }
      q->np = 5; q->seed = 3; q->tab = 0; q->wave = SF(12); q->wfreq = 0.0060f; q->H0 = HA; q->bright = 0.96f; q->shear = -0.10f; q->soft = SF(4.5f); q->in0 = -2; q->in1 = -1;
      q = &cu[1]; q->np = 5; q->seed = 17; q->tab = 1; q->wave = SF(18); q->wfreq = 0.0046f; q->H0 = HA * 0.70f; q->bright = 0.50f; q->shear = 0.13f; q->soft = SF(7); q->in0 = fW * 0.10f; q->in1 = fW * 0.34f;
      q = &cu[2]; q->px[0] = fW * 0.30f; q->py[0] = fH - SF(150); q->px[1] = fW * 0.62f; q->py[1] = fH - SF(178); q->px[2] = fW; q->py[2] = fH - SF(156);
      q->np = 3; q->seed = 29; q->tab = 2; q->wave = SF(8); q->wfreq = 0.0070f; q->H0 = fminf(fmaxf(fH * 0.11f, SF(60)), SF(130)); q->bright = 0.34f; q->shear = -0.06f; q->soft = SF(6); q->in0 = fW * 0.28f; q->in1 = fW * 0.50f; }
    au_hmax = HA * 1.56f;
    for (int c = 0; c < 3; c++) { const AuCurt *q = &cu[c]; float *foot = col + pad, *ih = col + n1 + pad, *br = col + 2 * n1 + pad, *ray = col + 3 * n1 + pad, hmax = q->H0 * 1.56f, glow = SF(44), soft = q->soft; const float (*tab)[3] = au_ramp[q->tab];
        for (int i = -pad; i < hw + pad; i++) { float X = (float)(2 * i + 1), xd = X * id, n = 0.75f * au_f1(xd * 0.060f, q->seed + 3, 2) + 0.25f * vnoise(xd * 0.16f, (float)q->seed + 0.4f);
            foot[i] = au_path(q->px, q->py, q->np, X) + q->wave * (au_f1(xd * q->wfreq, q->seed, 3) - 0.5f) * 2.0f;
            ray[i] = 0.25f + 0.75f * smooth01((n - 0.30f) / 0.40f);
            ih[i] = 1.0f / fmaxf(q->H0 * (0.55f + 0.80f * au_f1(xd * 0.0080f, q->seed + 7, 2)) * (0.60f + 0.55f * au_f1(xd * 0.050f, q->seed + 9, 2)), 8.0f);
            br[i] = q->bright * (0.55f + 0.45f * smooth01((au_f1(xd * 0.0040f, q->seed + 11, 2) - 0.25f) / 0.5f)) * (q->in1 > q->in0 + 1 ? smooth01((X - q->in0) / (q->in1 - q->in0)) : 1.0f); }
        if (c == 0) for (int i = 0; i < hw; i++) au_ft[i] = foot[i];
        for (int yh = 0; yh < hh; yh++) { float Y = (float)(2 * yh) + 1.0f, *o = acc + (size_t)yh * hw * 3;
            for (int xh = 0; xh < hw; xh++, o += 3) { float d = foot[xh] - Y, b = br[xh], t, f, e, rf; int xs, k;
                if (d > hmax || d < -glow || b < 0.004f) continue;
                if (d < 0) { float g2 = 1 + d / glow; e = d > -soft ? 1 + d / soft : 0; e = b * (e * e + 0.10f * g2 * g2); o[0] += e * tab[0][0]; o[1] += e * tab[0][1]; o[2] += e * tab[0][2]; continue; }      /* under its foot: a crisp edge, and a breath of light below */
                { float xf = (float)xh + d * q->shear * 0.5f, x0 = floorf(xf); xs = (int)x0; rf = xf - x0; }      /* (the rays lean: between two columns, a share of each - whole steps would show as stairs) */
                t = d * (ih[xs] + (ih[xs + 1] - ih[xs]) * rf); if (t >= 1) continue;
                f = t * 64.0f; k = (int)f; f -= (float)k;
                { float sm = t * 3.2f, rr = ray[xs] + (ray[xs + 1] - ray[xs]) * rf; if (sm > 1) sm = 1; e = b * ((0.80f + 0.20f * rr) * (1 - sm) + rr * sm); }      /* (higher up it breaks into rays) */
                o[0] += e * (tab[k][0] + (tab[k + 1][0] - tab[k][0]) * f); o[1] += e * (tab[k][1] + (tab[k + 1][1] - tab[k][1]) * f); o[2] += e * (tab[k][2] + (tab[k + 1][2] - tab[k][2]) * f); } } }
    for (size_t i = 0, n = (size_t)hw * hh; i < n; i++) { uint32_t o = 0;
        for (int c = 0; c < 3; c++) { float v = acc[i * 3 + c]; int a = (int)(v / (1.0f + 0.38f * v) * 1023.0f + 0.5f); if (a > 1023) a = 1023; o |= (uint32_t)a << (20 - 10 * c); }
        half[i] = o; }
    /* the mountains' two crests (cr[0 .. W), cr[W .. 2W)) */
    for (int x = 0; x < W; x++) { float xd = ((float)x + 0.5f) * id, m1 = 1.0f - fabsf(2.0f * au_f1(xd * 0.0042f, 31, 2) - 1.0f), m2 = 1.0f - fabsf(2.0f * au_f1(xd * 0.0068f, 41, 2) - 1.0f);
        cr[x] = fH - SF(38) - SF(60) * (0.70f * m1 * m1 + 0.30f * au_f1(xd * 0.021f, 33, 3)); cr[W + x] = fH - SF(12) - SF(40) * (0.62f * m2 * m2 + 0.38f * au_f1(xd * 0.030f, 43, 3));
        { float u = ((float)x + 0.5f) / fW * 2.0f - 1.0f; cr[2 * W + x] = u * u; } }
    /* the sky: darkest at the top and in the upper corners, a little light on the horizon */
    for (int yy = s->y0; yy < s->y1; yy++) { uint32_t *row = s->px + (size_t)yy * W; float v = ((float)yy + 0.5f) / fH, r, g, b, hz, vg = 0.26f * (1 - v) * (1 - v);
        if (v < 0.55f) { float t = v / 0.55f; r = 5 + 5 * t; g = 10 + 12 * t; b = 20 + 18 * t; } else { float t = (v - 0.55f) / 0.45f; r = 10 + 4 * t; g = 22 + 12 * t; b = 38 + 13 * t; }
        hz = clamp01(1.0f - (fH - (float)yy) / SF(330)); hz = hz * hz; r += 3 * hz; g += 19 * hz; b += 20 * hz;
        for (int xx = s->x0; xx < s->x1; xx++) { float k = 1.0f - vg * cr[2 * W + xx]; row[xx] = px_f(r * k, g * k, b * k, xx, yy); } }
    /* the stars: more of them higher up, most of them faint, a few bigger with a soft light around them */
    {   int n = (int)((fW * fH) / (SF(44) * SF(44))); if (n > 6000) n = 6000;
        for (int i = 0; i < n; i++) { float hx = sc_hash(i, 11), hy = sc_hash(i, 23), mg = sc_hash(i, 37), hc = sc_hash(i, 51), x = hx * fW, y = powf(hy, 1.45f) * (fH - SF(70)), b, rad; uint32_t rgb; int xi = (int)x;
            if (xi < 0 || xi >= W || y > cr[xi] - SF(3)) continue;
            b = (0.30f + 0.70f * mg * mg * mg) * (1.0f - 0.75f * smooth01((y - (fH - SF(300))) / SF(240))) * au_keepout(x, y); if (b < 0.05f) continue;
            rgb = hc < 0.22f ? 0xFFE7CF : hc < 0.60f ? 0xFFFFFF : 0xCFE3FF;
            if (mg > 0.93f) { rad = SF(1.05f) + SF(0.5f) * (mg - 0.93f) / 0.07f; sf_glow(s, x, y, rad * 5.5f, rgb, 0.16f * b); sf_disc(s, x, y, rad, 0, rgb, b); }
            else { rad = SF(0.55f) + SF(0.35f) * mg; sf_disc(s, x, y, rad, 0, rgb, b * (0.55f + 0.45f * mg)); }
            if (mg > 0.62f && au_ntw < 56 && au_open(x, y)) { AuStar *t = &au_tw[au_ntw++]; t->x = x; t->y = y; t->r = rad; t->ph = hc * 6.283f; t->sp = 0.7f + 1.9f * hx; t->rgb = rgb; } }
    }
    /* the northern lights, worked out at half the size, laid softly over the sky */
    for (int yy = s->y0; yy < s->y1; yy++) { uint32_t *row = s->px + (size_t)yy * W, *arow = au_aur + (size_t)yy * W; int ky = yy >> 1, y0 = (yy & 1) ? ky : ky - 1, fy = (yy & 1) ? 64 : 192, y1; const uint32_t *h0, *h1;
        if (y0 < 0) { y0 = 0; fy = 0; } if (y0 > hh - 1) y0 = hh - 1; y1 = imin(y0 + 1, hh - 1); h0 = half + (size_t)y0 * hw; h1 = half + (size_t)y1 * hw;
        for (int xx = s->x0; xx < s->x1; xx++) { int kx = xx >> 1, x0 = (xx & 1) ? kx : kx - 1, fx = (xx & 1) ? 64 : 192, x1, dz, o[3]; uint32_t a, b, c, d, cur, dl = 0;
            if (x0 < 0) { x0 = 0; fx = 0; } if (x0 > hw - 1) x0 = hw - 1; x1 = imin(x0 + 1, hw - 1);
            a = h0[x0]; b = h0[x1]; c = h1[x0]; d = h1[x1]; if (!(a | b | c | d)) continue;
            cur = row[xx]; dz = (int)(sc_hash(xx, yy) * 65535.0f);
            for (int i = 0; i < 3; i++) { int sh = 20 - 10 * i, s8 = 16 - 8 * i, ta = (int)((a >> sh) & 1023) * (256 - fx) + (int)((b >> sh) & 1023) * fx, tb = (int)((c >> sh) & 1023) * (256 - fx) + (int)((d >> sh) & 1023) * fx;
                int A = (ta * (256 - fy) + tb * fy) >> 16, cv = (int)((cur >> s8) & 255), de = ((255 - cv) * A * 64 + dz) >> 16; o[i] = cv + de; dl |= (uint32_t)de << s8; }
            row[xx] = 0xFF000000u | ((uint32_t)o[0] << 16) | ((uint32_t)o[1] << 8) | (uint32_t)o[2]; arow[xx] = dl; } }
    /* the mountains: the far ridge with snow that catches the lights near its crest, the nearer one almost black */
    {   int ytop = H; for (int x = 0; x < W; x++) { if ((int)cr[x] < ytop) ytop = (int)cr[x]; if ((int)cr[W + x] < ytop) ytop = (int)cr[W + x]; }
        for (int yy = imax(s->y0, ytop - 1); yy < s->y1; yy++) { uint32_t *row = s->px + (size_t)yy * W, *arow = au_aur + (size_t)yy * W; float py = (float)yy + 0.5f;
            for (int xx = s->x0; xx < s->x1; xx++) { float c1 = py - cr[xx] + 0.5f, c2 = py - cr[W + xx] + 0.5f, r, g, b;
                if (c1 <= 0 && c2 <= 0) continue;
                if (c1 > 0 && c2 < 1) { float dd = (py - cr[xx]) * id, dpt = clamp01(dd / 58.0f), k = 1 - dpt, rim = dd < 9.0f ? (1 - dd / 9.0f) : 0, sn = 0;
                    if (dpt < 0.70f) { sn = vnoise((float)xx * id * 0.045f + dd * 0.035f, dd * 0.11f + 7.3f); sn = smooth01((sn - 0.40f) / 0.25f) * k * k; }
                    r = 9 + 11 * k * k; g = 20 + 28 * k * k; b = 32 + 26 * k * k;
                    r += (72 - r) * 0.42f * sn; g += (128 - g) * 0.42f * sn; b += (134 - b) * 0.42f * sn;
                    r += (120 - r) * 0.34f * rim * rim; g += (206 - g) * 0.34f * rim * rim; b += (196 - b) * 0.34f * rim * rim;
                    px_over(row + xx, px_f(r, g, b, xx, yy) & 0xFFFFFF, c1 > 1 ? 1 : c1); }
                if (c2 > 0) { float dd = (py - cr[W + xx]) * id, rim = dd < 5.0f ? (1 - dd / 5.0f) : 0; r = 5 + 9 * rim * rim; g = 10 + 20 * rim * rim; b = 17 + 22 * rim * rim;
                    px_over(row + xx, px_f(r, g, b, xx, yy) & 0xFFFFFF, c2 > 1 ? 1 : c2); }
                if (c1 > 0.5f || c2 > 0.5f) arow[xx] = 0; } }
    }
    free(acc); free(col); free(cr); free(half);
    free(au_bl); au_bq = au_q(); au_bl = au_soft(s->px, W, 0, 0, W, H, au_bq, 3, &au_bw, &au_bh);
}
static void au_panel(Surf *s, RECT r) {                                  /* a card of glass */
    float x = (float)r.left, y = (float)r.top, w = (float)(r.right - r.left), h = (float)(r.bottom - r.top), rad = SF(18);
    au_shadow(s, x, y, w, h, rad, SF(26), SF(10), 0.36f);
    au_glass(s, x, y, w, h, rad, 0.090f, 0.055f);
    sf_rr_line(s, x, y, w, h, rad, au_px(), 0xFFFFFF, 0.28f, 0.07f);
}
/* the server's own picture (the owner can set one): a photograph set into the right end of the Server card - sharp, as it
   is, its corners following the card's. The words and the numbers keep the glass to themselves, so they read on any picture */
static int au_ban_on; static RECT au_ban;
static RECT au_ban_rc(void) {
    RECT c = L.server, r; int in = S(10), ph = c.bottom - c.top - 2 * in, cw = c.right - c.left, pw = cw * 40 / 100, room = cw - S(24) - S(296) - S(18) - in;
    if (pw > ph * 2) pw = ph * 2; if (pw > room) pw = room;
    r.right = c.right - in; r.left = r.right - pw; r.top = c.top + in; r.bottom = r.top + ph; return r;
}
static void au_photo(Surf *s, RECT r, const uint32_t *ban) {
    int bw = r.right - r.left, bh = r.bottom - r.top; float x = (float)r.left, y = (float)r.top, w = (float)bw, h = (float)bh, rad = SF(8), hw = w * 0.5f, hh = h * 0.5f;
    sf_rr_soft(s, x, y + SF(2), w, h, rad, SF(9), 0x02060C, 0.34f, 0, 0);
    for (int yy = imax(r.top, s->y0); yy < imin(r.bottom, s->y1); yy++) { uint32_t *row = s->px + (size_t)yy * s->W; const uint32_t *src = ban + (size_t)(yy - r.top) * bw; float py = (float)yy + 0.5f;
        for (int xx = imax(r.left, s->x0); xx < imin(r.right, s->x1); xx++) { float cov = 0.5f - sd_rr((float)xx + 0.5f, py, x + hw, y + hh, hw, hh, rad);
            if (cov > 0) px_over(row + xx, src[xx - r.left] & 0xFFFFFF, cov > 1 ? 1 : cov); } }
    sf_rr_line(s, x, y, w, h, rad, au_px(), 0xFFFFFF, 0.34f, 0.12f);
}
static void au_backdrop(HDC m, void *G, Surf *s, int phase) {
    (void)m; (void)G;
    if (!phase) { au_wall(s); return; }
    au_panel(s, L.server); au_panel(s, L.notes);
    { RECT b = au_ban_rc(); const uint32_t *ban = b.right - b.left >= S(64) ? banner_px(b.right - b.left, b.bottom - b.top) : NULL;
      au_ban_on = ban != NULL; au_ban = b; if (ban) au_photo(s, b, ban); }
    { RECT r = au_g.steam; float x = (float)r.left, y = (float)r.top, w = (float)(r.right - r.left), h = (float)(r.bottom - r.top);
      au_shadow(s, x, y, w, h, h * 0.5f, SF(20), SF(7), 0.32f); au_glass(s, x, y, w, h, h * 0.5f, 0.095f, 0.060f); sf_rr_line(s, x, y, w, h, h * 0.5f, au_px(), 0xFFFFFF, 0.28f, 0.08f); }
    { const RECT *b[3] = { &L.gear, &L.bmin, &L.bclose };
      for (int i = 0; i < 3; i++) { float x = (float)b[i]->left, y = (float)b[i]->top, d = (float)(b[i]->right - b[i]->left); au_glass(s, x, y, d, d, d * 0.5f, 0.105f, 0.070f); sf_rr_line(s, x, y, d, d, d * 0.5f, au_px(), 0xFFFFFF, 0.30f, 0.09f); } }
}

/* ---- the name, the round window buttons */
static void au_title(HDC m, void *G) {
    RECT lr = L.logo; int lg = lr.right - lr.left;
    EnterCriticalSection(&g_imgcs);
    if (g_logo) GdipDrawImageRectRectI(G, g_logo, lr.left, lr.top, lg, lg, 0, 0, 128, 128, 2, NULL, NULL, NULL);
    LeaveCriticalSection(&g_imgcs);
    gflush(G);
    text_sp(m, au_f_caps, CR(AU_SOFT), lr.right + S(12), L.title.top, S(190), L.title.bottom - L.title.top, L"PSO PHOENIX LAUNCHER", DT_SINGLELINE | DT_VCENTER, S(3));
}
static void au_round(void *G, RECT r, int id, int kind, int card) {      /* kind 0 settings, 1 minimise, 2 close; card = 1: the one on the Settings card (it has no glass of its own under it) */
    float hot = av_hot[id], dn = av_dn[id], d = (float)(r.right - r.left), cx = (float)r.left + d * 0.5f, cy = (float)r.top + d * 0.5f; uint32_t ic = AU_SOFT;
    if (card) { g_disc(G, cx, cy, d * 0.5f, AC(0.06f, 0xFFFFFF)); g_ring(G, cx, cy, d * 0.5f - au_px() * 0.5f, AC(0.20f, 0xFFFFFF), au_px()); }
    if (kind == 2 && !card) { if (hot > 0.01f) g_disc(G, cx, cy, d * 0.5f, AC(hot * (1 - 0.18f * dn), AU_BAD)); ic = rgb_mix(AU_SOFT, 0x3A0A16, hot); }
    else if (hot > 0.01f) g_disc(G, cx, cy, d * 0.5f, AC((0.13f + 0.07f * dn) * hot, 0xFFFFFF));
    au_icon(G, kind == 0 ? AU_I_GEAR : kind == 1 ? AU_I_MIN : AU_I_CLOSE, cx, cy, 1.0f, AC(0.84f + 0.16f * hot, ic), SF(1.4f));
    if (av_foc[id] > 0.01f) g_ring(G, cx, cy, d * 0.5f + SF(4), AC(0.95f * av_foc[id], 0xFFFFFF), SF(2));
}

/* ---- the left column: headline, what is going on, the main button, the row under it, the Steam account */
static void au_hero(HDC m, void *G, const View *v) {
    int x = L.M, ok = v->on && v->st != ST_ERROR; uint32_t dc = v->conn || v->st == ST_CHECKING || v->st == ST_WAITING ? AU_WARN : ok ? AU_GOOD : AU_BAD; GpRectF bd; void *p;
    g_seg(G, (float)x + SF(1), (float)au_g.ky + SF(7), (float)x + SF(17), (float)au_g.ky + SF(7), AC(0.9f, AU_MINT), SF(1.4f), 1);
    gflush(G); text_sp(m, au_f_caps, CR(AU_MINT), x + S(26), au_g.ky - S(1), S(280), S(16), L"COMMUNITY SERVER", DT_SINGLELINE | DT_VCENTER, S(3));
    p = tpath(au_disp, AU_DW, 0, au_g.hp, L"Pro Soccer Online", 0, &bd);
    if (bd.Width > 0) tp_fill_v(G, p, &bd, (float)x, (float)au_g.hy + ((float)au_g.hh - bd.Height) * 0.5f, 0xFFFFFFFF, AC(1, 0xD6E8F8));
    GdipDeletePath(p);
    g_disc(G, (float)x + SF(4), (float)au_g.sy + (float)au_g.slh * 0.5f - SF(0.5f), SF(6), AC(0.20f, dc)); g_disc(G, (float)x + SF(4), (float)au_g.sy + (float)au_g.slh * 0.5f - SF(0.5f), SF(3), AC(1, dc));
    gflush(G); au_para(m, au_f_body, CR(AU_DIM), x + S(16), au_g.sy, au_g.lw - S(16), au_g.slh, 3, v->status);
}
static int au_busy_on, au_run_on, au_bar_on; static float au_ic_x, au_ic_y; static uint32_t au_ic_rgb; static RECT au_bar;      /* what the per-frame part needs to know */
static void au_play(HDC m, void *G, Surf *s, const View *v) {
    RECT r = L.play; float hot = v->en ? av_hot[HOT_PLAY] : 0, dn = v->en ? av_dn[HOT_PLAY] : 0;
    float x = (float)r.left, y = (float)r.top - SF(1) * hot * (1 - dn) + SF(1.5f) * dn, w = (float)(r.right - r.left), h = (float)(r.bottom - r.top), rad = h * 0.5f, br = (h - SF(14)) * 0.5f, bx = x + SF(7) + br, cy = y + h * 0.5f;
    int go = v->kind == 0, upd = v->kind == 1; uint32_t ink, bic; void *p; (void)m;
    au_busy_on = au_run_on = 0;
    if (go || upd) {                                                     /* the capsule that glows: mint to cyan (white to ice when it updates) */
        uint32_t c0 = go ? AU_MINT : 0xFFFFFF, c1 = go ? AU_CYAN : 0xC9E9FF;
        gflush(G);
        sf_rr_soft(s, x + SF(14), y + SF(17), w - SF(28), h - SF(21), rad, SF(17) + SF(9) * hot - SF(6) * dn, go ? 0x30DDB8 : 0x9AD4FF, (go ? 0.25f : 0.12f) + (go ? 0.15f : 0.08f) * hot - 0.10f * dn, 1, 0);
        p = rrp(x, y, w, h, rad);
        g_fill_h(G, p, x, x + w, AC(1, rgb_mix(c0, 0xFFFFFF, 0.20f * hot)), AC(1, rgb_mix(c1, 0xFFFFFF, 0.20f * hot)));
        GdipSetClipPath(G, p, 1);
        au_vfade(G, x, y, w, h * 0.5f, AC(0.30f, 0xFFFFFF), AC(0, 0xFFFFFF)); au_vfade(G, x, y + h * 0.58f, w, h * 0.42f, AC(0, AU_NAVY), AC(0.13f, AU_NAVY));
        if (dn > 0.01f) g_rect(G, x, y, w, h, AC(0.16f * dn, AU_NAVY));
        GdipResetClip(G); GdipDeletePath(p);
        gflush(G); sf_rr_line(s, x, y, w, h, rad, au_px(), 0xFFFFFF, 0.62f, 0.0f);
        g_disc(G, bx, cy, br, AC(0.92f, AU_NAVY));
        ink = AU_NAVY; bic = go ? AU_MINT : 0xDDF2FF;
    } else {                                                             /* quiet: a capsule of glass */
        gflush(G);
        au_shadow(s, x, y, w, h, rad, SF(16), SF(6), 0.26f);
        au_glass(s, x, y, w, h, rad, 0.100f + 0.060f * hot, 0.060f + 0.050f * hot);
        if (dn > 0.01f) sf_rr(s, x, y, w, h, rad, 0x02060C, 0.22f * dn);
        sf_rr_line(s, x, y, w, h, rad, au_px(), 0xFFFFFF, 0.30f + 0.22f * hot, 0.08f + 0.08f * hot);
        sf_disc(s, bx, cy, br, 0, 0xFFFFFF, 0.075f);
        ink = bic = v->en ? AU_INK : v->st == ST_RUNNING ? 0xD6F5E6 : AU_DIM;
    }
    {   /* the sign in its round badge, the word in the middle of what is left (a long word gets smaller letters) */
        float lx0 = bx + br, lx1 = x + w - SF(12), px = SF(15), tr = SF(2.4f), avail = lx1 - lx0 - SF(14), tw = type_width(F_BODY, 600, 0, px, v->btn, tr);
        if (tw > avail && tw > 1) { px *= avail / tw; tr *= avail / tw; }
        au_ic_x = bx; au_ic_y = cy; au_ic_rgb = bic;
        if (v->icon == IC_BUSY) au_busy_on = 1;
        else if (v->icon == IC_RUNNING) { au_run_on = 1; g_disc(G, bx, cy, SF(8.5f), AC(0.20f, AU_GOOD)); g_disc(G, bx, cy, SF(4.2f), AC(1, AU_GOOD)); }
        else au_icon(G, v->icon == IC_PLAY ? AU_I_PLAY : v->icon == IC_INSTALL ? AU_I_DOWN : AU_I_REFRESH, bx, cy, 1.18f, AC(1, bic), SF(1.7f));
        type_line(G, F_BODY, 600, 0, px, v->btn, tr, (lx0 + lx1) * 0.5f, cy, 1, AC(1, ink), AC(1, ink));
    }
    au_focus(G, x, y, w, h, rad, av_foc[HOT_PLAY]);
}
/* small buttons: capsules with a hairline that fill under the mouse; kind 1 = rose (it deletes) */
static void au_button(HDC m, void *G, RECT b, const wchar_t *label, int en, int id, int kind) {
    float hot = en ? av_hot[id] : 0, dn = en ? av_dn[id] : 0, x = (float)b.left, y = (float)b.top, w = (float)(b.right - b.left), h = (float)(b.bottom - b.top), rad = h * 0.5f; uint32_t tc;
    if (kind) { if (hot > 0.01f) g_rr(G, x, y, w, h, rad, AC(hot * (1 - 0.16f * dn), AU_BAD));
        g_rr_line(G, x, y, w, h, rad, AC(en ? 0.58f + 0.42f * hot : 0.20f, AU_BAD), au_px()); tc = !en ? 0x7E6570 : rgb_mix(0xFF9BA6, 0x35060F, hot); }
    else { g_rr(G, x, y, w, h, rad, AC(en ? 0.055f + 0.125f * hot - 0.05f * dn : 0.025f, 0xFFFFFF));
        g_rr_line(G, x, y, w, h, rad, AC(en ? 0.26f + 0.26f * hot : 0.11f, 0xFFFFFF), au_px()); tc = !en ? 0x66788F : rgb_mix(AU_SOFT, 0xFFFFFF, hot); }
    gflush(G); text(m, au_f_btn, CR(tc), b.left, b.top - S(1), b.right - b.left, b.bottom - b.top, label, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
    au_focus(G, x, y, w, h, rad, av_foc[id]);
}
static void au_action(HDC m, void *G, Surf *s, const View *v) {
    int x = L.M, y = au_g.uy, lw = au_g.lw;
    au_play(m, G, s, v); au_bar_on = 0;
    if (v->mode == 1) {                                                  /* the download: how far, big and light; what has come in and how fast; a thin bar */
        int wp = (int)type_width(au_disp, AU_DW, 0, SF(38), L"100%", 0) + S(18), tx = x + wp, tw = x + lw - tx, bw = imin(lw, S(400)), by = y + S(46), bh = S(6);
        type_line(G, au_disp, AU_DW, 0, SF(38), v->pct, 0, (float)x - SF(1), (float)y + SF(18), 0, 0xFFFFFFFF, AC(1, 0xD6E8F8));
        g_rr(G, (float)x, (float)by, (float)bw, (float)bh, (float)bh * 0.5f, AC(0.11f, 0xFFFFFF));
        gflush(G);
        text(m, au_f_body, CR(AU_INK), tx, y - S(1), tw, S(20), v->amt, DT_SINGLELINE | DT_END_ELLIPSIS);
        text(m, au_f_small, CR(AU_DIM), tx, y + S(19), tw, S(18), v->sp[0] ? v->sp : (v->st == ST_DOWNLOADING ? L"" : L"Paused"), DT_SINGLELINE | DT_END_ELLIPSIS);
        SetRect(&au_bar, x, by, x + bw, by + bh); au_bar_on = 1;
    } else if (v->mode == 2) {                                           /* before the first install: where the game will go, and a capsule to choose another place */
        int tx = x + S(30), tw = L.change.left - S(16) - tx, sp = S(2); const wchar_t *lbl = v->loc;
        au_icon(G, AU_I_FOLDER, (float)x + SF(9), (float)y + SF(21), 1.0f, AC(0.86f, AU_SOFT), SF(1.4f)); gflush(G);
        if (text_w_sp(m, au_f_caps, lbl, sp) > tw) lbl = L"INSTALL LOCATION";
        if (text_w_sp(m, au_f_caps, lbl, sp) > tw) lbl = L"LOCATION";
        text_sp(m, au_f_caps, CR(AU_FAINT), tx, y + S(2), tw, S(16), lbl, DT_SINGLELINE | DT_END_ELLIPSIS, sp);
        text(m, au_f_body, CR(AU_INK), tx, y + S(20), tw, S(22), g_game, DT_SINGLELINE | DT_PATH_ELLIPSIS);
        au_button(m, G, L.change, L"Change", v->can_change, HOT_CHANGE, 0);
    } else {                                                             /* last played and play time, quietly */
        const wchar_t *lbl[2] = { L"LAST PLAYED", L"PLAY TIME" }, *val[2] = { v->last, v->hours }; int cx = x, sp = S(2);
        for (int i = 0; i < 2; i++) { int wl = text_w_sp(m, au_f_caps, lbl[i], sp), wv = text_w(m, au_f_val, val[i]), wc = imax(wl, wv);
            if (i && cx + wc > x + lw) break;
            if (i) g_rect(G, (float)(cx - S(24)), (float)(y + S(4)), au_px(), (float)S(38), AC(0.12f, 0xFFFFFF));
            gflush(G);
            text_sp(m, au_f_caps, CR(AU_FAINT), cx, y + S(1), wl + S(8), S(16), lbl[i], DT_SINGLELINE, sp);
            text(m, au_f_val, CR(AU_INK), cx, y + S(20), wv + S(8), S(28), val[i], DT_SINGLELINE);
            cx += wc + S(48); }
    }
}
static void au_steam(HDC m, void *G, const View *v) {
    RECT r = au_g.steam; int d = S(40), ax = r.left + S(8), ay = r.top + (r.bottom - r.top - d) / 2, tx = ax + d + S(12), tw = r.right - S(22) - tx; float cx = (float)ax + (float)d * 0.5f, cy = (float)ay + (float)d * 0.5f; void *p;
    if (v->steam) { wchar_t ini[2] = { (wchar_t)towupper(v->name[0]), 0 };
        GdipCreatePath(0, &p); GdipAddPathEllipse(p, (float)ax, (float)ay, (float)d, (float)d);
        g_fill_v(G, p, (float)ay, (float)(ay + d), 0xFF1E4059, 0xFF12293D);
        if (!g_avatar) { gflush(G); text(m, au_f_val, CR(0xC4D8EA), ax, ay - S(1), d, d, ini, DT_CENTER | DT_VCENTER | DT_SINGLELINE); }
        GdipSetClipPath(G, p, 0); avatar_draw(G, ax, ay, d); GdipResetClip(G); GdipDeletePath(p);
        g_ring(G, cx, cy, (float)d * 0.5f, AC(0.26f, 0xFFFFFF), au_px());
        g_disc(G, (float)tx + SF(3.5f), (float)r.top + SF(38.5f), SF(3), AC(1, AU_GOOD));
        gflush(G);
        text(m, au_f_name, CR(AU_INK), tx, r.top + S(8), tw, S(22), v->name, DT_SINGLELINE | DT_END_ELLIPSIS);
        text(m, au_f_small, CR(AU_DIM2), tx + S(13), r.top + S(29), tw - S(13), S(18), v->acct2, DT_SINGLELINE | DT_END_ELLIPSIS);
    } else {                                                             /* nobody there: an empty head and shoulders */
        g_ring(G, cx, cy, (float)d * 0.5f - au_px() * 0.5f, AC(0.22f, 0xFFFFFF), au_px());
        au_icon(G, AU_I_USER, cx, cy, 1.1f, AC(0.70f, AU_SOFT), SF(1.4f)); gflush(G);
        text(m, au_f_name, CR(AU_DIM2), tx, r.top + S(8), tw, S(22), L"Steam not found", DT_SINGLELINE | DT_END_ELLIPSIS);
        text(m, au_f_small, CR(0x8FA2B8), tx, r.top + S(29), tw, S(18), L"Open Steam to see your stats", DT_SINGLELINE | DT_END_ELLIPSIS);
    }
}

/* ---- the two cards */
static void au_pill(HDC m, void *G, int right, int top, const wchar_t *s, uint32_t rgb, int dotted) {      /* a small capsule with a word in it (and a light in front of it), ending at right */
    int sp = S(1), tw = text_w_sp(m, au_f_caps, s, sp), lead = dotted ? S(13) : 0, w = tw + S(22) + lead, h = S(24), x = right - w;
    g_rr(G, (float)x, (float)top, (float)w, (float)h, (float)h * 0.5f, AC(dotted ? 0.11f : 0.05f, rgb)); g_rr_line(G, (float)x, (float)top, (float)w, (float)h, (float)h * 0.5f, AC(dotted ? 0.42f : 0.26f, rgb), au_px());
    if (dotted) { g_disc(G, (float)x + SF(13.5f), (float)top + (float)h * 0.5f, SF(5.5f), AC(0.22f, rgb)); g_disc(G, (float)x + SF(13.5f), (float)top + (float)h * 0.5f, SF(3), AC(1, rgb)); }
    gflush(G); text_sp(m, au_f_caps, CR(rgb), x + S(11) + lead, top - S(1), tw + S(8), h, s, DT_SINGLELINE | DT_VCENTER, sp);
}
static void au_server(HDC m, void *G, const View *v) {
    RECT c = L.server; int x = c.left + S(24), xr = au_ban_on ? au_ban.left - S(18) : c.right - S(24), w = xr - x, half = w / 2; uint32_t sc = v->conn ? AU_WARN : v->on ? AU_GOOD : AU_BAD;      /* (with the server's picture in the card, the words keep to the left of it) */
    static const wchar_t *lbl[2] = { L"LOBBIES OPEN", L"IN MATCHES" };
    gflush(G); text(m, au_f_h, CR(AU_INK), x, c.top + S(15), S(160), S(26), L"Server", DT_SINGLELINE);
    au_pill(m, G, xr + S(4), c.top + S(16), v->srv, sc, 1);
    g_rect(G, (float)(x + half - S(22)), (float)(c.top + S(62)), au_px(), (float)S(58), AC(0.10f, 0xFFFFFF));
    for (int i = 0; i < 2; i++) { int tx = x + i * half;
        if (v->num[i][0] != 0x2014) type_line(G, au_disp, AU_DW, 0, SF(46), v->num[i], 0, (float)tx, (float)(c.top + S(78)), 0, 0xFFFFFFFF, AC(1, 0xD6E8F8));
        else g_seg(G, (float)tx + SF(1), (float)(c.top + S(78)), (float)tx + SF(23), (float)(c.top + S(78)), AC(0.36f, 0xFFFFFF), SF(1.6f), 1);      /* (not known yet: a quiet dash) */
        gflush(G); text_sp(m, au_f_caps, CR(AU_DIM2), tx, c.top + S(106), half - S(30), S(16), lbl[i], DT_SINGLELINE | DT_END_ELLIPSIS, S(2)); }
}
static void au_note_dot(void *G, int x, int y, int lh) { g_ring(G, (float)x + SF(4.5f), (float)y + (float)lh * 0.5f + SF(0.5f), SF(2.6f), AC(1, AU_MINT), SF(1.4f)); }
static void au_notes(HDC m, void *G, Surf *s, const View *v) {
    RECT n = L.notes, b = L.ntext; int bw = b.right - b.left, bh = b.bottom - b.top, x = n.left + S(24);
    gflush(G); text(m, au_f_h, CR(AU_INK), x, n.top + S(15), S(200), S(26), L"Patch notes", DT_SINGLELINE);
    if (v->ver) au_pill(m, G, n.right - S(20), n.top + S(16), v->vtxt, AU_DIM2, 0);
    g_rect(G, (float)x, (float)(n.top + S(51)), (float)(n.right - n.left - S(48)), au_px(), AC(0.09f, 0xFFFFFF));
    if (bh < S(30) || bw < S(80)) return;
    if (v->empty) {                                                      /* nothing to read: say so, or - while the server hasn't answered yet - show quietly where the text will be */
        gflush(G);
        if (v->loading) { static const int wd[5] = { 38, 82, 70, 76, 54 };
            for (int i = 0; i < 5 && S(4) + i * S(26) + S(14) < bh; i++) sf_rr(s, (float)b.left, (float)(b.top + S(4) + i * S(26) + (i ? S(8) : 0)), (float)bw * (float)wd[i] / 100.0f, i ? SF(10) : SF(14), SF(7), 0xFFFFFF, i ? 0.055f : 0.085f); }
        else { int cy = b.top + bh / 2 - S(4); float cx = (float)(b.left + bw / 2);
            g_ring(G, cx, (float)cy - SF(34), SF(23), AC(0.16f, 0xFFFFFF), au_px()); au_icon(G, AU_I_NOTE, cx, (float)cy - SF(34), 1.0f, AC(0.72f, AU_SOFT), SF(1.4f)); gflush(G);
            text(m, au_f_row, CR(AU_INK), b.left, cy + S(4), bw, S(22), L"No patch notes yet", DT_CENTER | DT_SINGLELINE);
            text(m, au_f_small, CR(AU_DIM), b.left, cy + S(28), bw, S(18), L"They show up here with the next update.", DT_CENTER | DT_SINGLELINE | DT_END_ELLIPSIS); }
        return; }
    {   NoteStyle ns = { au_f_nt, au_f_body, CR(AU_INK), CR(AU_BODY), S(13), S(7), S(10), S(20), au_note_dot }; int maxs = notes_box(m, G, &ns, b), pos, len;
        gflush(G); notes_fades(s, b, maxs, S(28));
        if (notes_thumb(maxs, b.top, bh, S(30), &pos, &len)) sf_rr(s, (float)(n.right - S(13)), (float)pos, SF(3), (float)len, SF(1.5f), 0xFFFFFF, 0.14f + 0.30f * av_thumb); }
}
static void au_paint(HDC m, void *G, Surf *s, const RECT *clip) {
    View v; view_get(&v);
    if (hits(&L.part[0], clip)) au_title(m, G);
    if (hits(&L.part[1], clip)) au_hero(m, G, &v);
    if (hits(&L.part[2], clip)) au_action(m, G, s, &v);
    if (hits(&L.part[3], clip)) au_steam(m, G, &v);
    if (hits(&L.part[4], clip)) { au_round(G, L.gear, HOT_GEAR, 0, 0); au_round(G, L.bmin, HOT_MIN, 1, 0); au_round(G, L.bclose, HOT_CLOSE, 2, 0); }
    if (hits(&L.part[5], clip)) au_server(m, G, &v);
    if (hits(&L.part[6], clip)) au_notes(m, G, s, &v);
}

/* ---- Settings: a card of glass over the dimmed window */
static void au_toggle(void *G, Surf *s, RECT r, float on, int id) {     /* a capsule with a round knob that lights up mint when it is on */
    float hot = av_hot[id], x = (float)r.left, y = (float)r.top, w = (float)(r.right - r.left), h = (float)(r.bottom - r.top), rad = h * 0.5f, kr = rad - SF(4), kx = x + rad + on * (w - h), ky = y + rad;
    g_rr(G, x, y, w, h, rad, AC(0.075f + 0.05f * hot, 0xFFFFFF)); g_rr(G, x, y, w, h, rad, AC(0.20f * on, AU_MINT));
    g_rr_line(G, x, y, w, h, rad, AC(0.26f + 0.14f * hot + 0.34f * on, rgb_mix(0xFFFFFF, AU_MINT, on)), au_px());
    gflush(G); if (on > 0.01f) sf_glow(s, kx, ky, SF(15), AU_MINT, 0.34f * on);
    g_disc(G, kx, ky, kr, AC(1, rgb_mix(rgb_mix(0x94A7BD, 0xB4C5D8, hot), 0xC4FFE8, on)));
    au_focus(G, x, y, w, h, rad, av_foc[id]);
}
static void au_pick(void *G, RECT r, int i) {                            /* a look in the picker: its small sign in a circle; the one in use has a mint ring a little way out */
    float sel = av_sel[i], hot = av_hot[HOT_THEME + i], dn = av_dn[HOT_THEME + i], foc = av_foc[HOT_THEME + i], lift = floorf(SF(2) * hot * (1 - dn) + 0.5f);
    float d = (float)(r.right - r.left), x = (float)r.left, y = (float)r.top - lift, cx = x + d * 0.5f, cy = y + d * 0.5f; void *p; RECT q = { r.left, r.top - (int)lift, r.right, r.bottom - (int)lift };
    g_disc(G, cx, cy + SF(2.5f) + lift, d * 0.5f, AC(0.34f, 0x02060C));
    GdipCreatePath(0, &p); GdipAddPathEllipse(p, x, y, d, d); GdipSetClipPath(G, p, 0); GdipDeletePath(p);
    THEMES[i].skin->chip(G, q); GdipResetClip(G);
    g_ring(G, cx, cy, d * 0.5f - au_px() * 0.5f, AC(0.22f + 0.26f * hot, 0xFFFFFF), au_px());
    if (sel > 0.01f) g_ring(G, cx, cy, d * 0.5f + SF(3.5f), AC(sel, AU_MINT), SF(1.7f));
    if (foc > 0.01f) g_ring(G, cx, cy, d * 0.5f + SF(7), AC(0.9f * foc, 0xFFFFFF), SF(1.6f));
}
static void au_settings(HDC m, void *G, Surf *s) {
    RECT c = L.set; float x = (float)c.left, y = (float)c.top, w = (float)(c.right - c.left), h = (float)(c.bottom - c.top), rad = SF(20);
    int lx = c.left + S(26), rw = c.right - c.left - S(52), top = c.top + S(62), row = L.srow; View v; view_get(&v);
    gflush(G);
    {   /* the window behind the card, out of focus. The glass is the dear part of the card, so it is kept: while the window behind
           stays as it is (the mouse moving over the card changes nothing there), the kept glass is put back instead of made again */
        static uint32_t *keep; static int kw, kh; static uint64_t kkey;
        int gx0 = imax(s->x0, c.left - S(44)), gy0 = imax(s->y0, c.top - S(44)), gx1 = imin(s->x1, c.right + S(44)), gy1 = imin(s->y1, c.bottom + S(54)), gw = gx1 - gx0, gh = gy1 - gy0;
        uint64_t key = 1469598103934665603ull; const uint64_t K = 0x9E3779B97F4A7C15ull;
        if (gw > 0 && gh > 0) {                                          /* (a number that stands for everything the glass is made from) */
            const int geo[8] = { gx0, gy0, gw, gh, c.left, c.top, c.right - c.left, g_dpi };
            for (int i = 0; i < 8; i++) key = (key ^ (uint64_t)(uint32_t)geo[i]) * K;
            key = (key ^ (uint64_t)(uint32_t)(c.bottom - c.top)) * K;
            for (int yy = gy0; yy < gy1; yy++) { const uint32_t *p = s->px + (size_t)yy * s->W + gx0; int i = 0;
                for (; i + 1 < gw; i += 2) key = (key ^ ((uint64_t)p[i] | ((uint64_t)p[i + 1] << 32))) * K;
                if (i < gw) key = (key ^ (uint64_t)p[i]) * K; } }
        if (keep && gw > 0 && gh > 0 && kw == gw && kh == gh && kkey == key) {
            for (int yy = 0; yy < gh; yy++) memcpy(s->px + (size_t)(gy0 + yy) * s->W + gx0, keep + (size_t)yy * gw, (size_t)gw * 4);
        } else {
            int q = au_q(), mg = S(24), X0 = imax(s->x0, c.left - mg), Y0 = imax(s->y0, c.top - mg), X1 = imin(s->x1, c.right + mg), Y1 = imin(s->y1, c.bottom + mg), bw = 0, bh = 0;
            uint32_t *soft = au_soft(s->px, s->W, X0, Y0, X1, Y1, q, 3, &bw, &bh);
            au_shadow(s, x, y, w, h, rad, SF(30), SF(10), 0.52f);
            au_glass_from(s, soft, bw, bh, q, X0, Y0, x, y, w, h, rad, 0.105f, 0.065f, 0.92f); free(soft);
            sf_rr_line(s, x, y, w, h, rad, au_px(), 0xFFFFFF, 0.30f, 0.08f);
            if (gw > 0 && gh > 0) {
                if (!keep || kw != gw || kh != gh) { free(keep); keep = malloc((size_t)gw * gh * 4); kw = gw; kh = gh; }
                if (keep) { for (int yy = 0; yy < gh; yy++) memcpy(keep + (size_t)yy * gw, s->px + (size_t)(gy0 + yy) * s->W + gx0, (size_t)gw * 4); kkey = key; }
                else kw = kh = 0; } } }
    type_line(G, au_disp, AU_DW, 0, SF(24), L"Settings", 0, (float)lx, (float)(c.top + S(31)), 0, AC(1, AU_INK), AC(1, AU_INK));
    au_round(G, L.sclose, HOT_SCLOSE, 2, 1);
    for (int i = 0; i <= 5; i++) g_rect(G, (float)lx, (float)(top + i * row), (float)rw, au_px(), AC(0.085f, 0xFFFFFF));
    gflush(G);
    for (int i = 0; i < 2; i++) { int ty = top + i * row, tw = L.tog[i].left - S(20) - lx;
        text(m, au_f_row, CR(AU_INK), lx, ty + S(13), tw, S(22), SET_T[i], DT_SINGLELINE | DT_END_ELLIPSIS);
        text(m, au_f_small, CR(AU_DIM), lx, ty + S(37), tw, S(32), SET_S[i], DT_WORDBREAK | DT_END_ELLIPSIS | DT_EDITCONTROL);
        au_toggle(G, s, L.tog[i], av_tog[i], i ? HOT_TOG2 : HOT_TOG1); gflush(G); }
    {   int ty = top + 2 * row, tw = L.sw[0].left - S(20) - lx, show = theme_shown(); wchar_t line[96]; swprintf(line, 96, L"%ls  \x2022  %ls", THEMES[show].name, THEMES[show].about);
        text(m, au_f_row, CR(AU_INK), lx, ty + S(13), tw, S(22), L"Theme", DT_SINGLELINE);
        text(m, au_f_small, CR(AU_DIM), lx, ty + S(37), tw, S(32), line, DT_WORDBREAK | DT_END_ELLIPSIS | DT_EDITCONTROL);
        for (int i = 0; i < NTHEMES; i++) au_pick(G, L.sw[i], i); gflush(G); }
    {   int ty = top + 3 * row, tw = L.sfolder.left - S(20) - lx;
        text(m, au_f_row, CR(AU_INK), lx, ty + S(13), tw, S(22), L"Game folder", DT_SINGLELINE);
        text(m, au_f_small, CR(AU_DIM), lx, ty + S(37), tw, S(18), g_game, DT_SINGLELINE | DT_PATH_ELLIPSIS);
        au_button(m, G, L.sfolder, L"Open", v.have_dir, HOT_SFOLDER, 0); }
    {   int ty = top + 4 * row, tw = L.sunin.left - S(20) - lx;
        text(m, au_f_row, CR(AU_INK), lx, ty + S(13), tw, S(22), L"Uninstall the game", DT_SINGLELINE);
        text(m, au_f_small, CR(AU_DIM), lx, ty + S(37), tw, S(32), v.unin_sub, DT_WORDBREAK | DT_END_ELLIPSIS | DT_EDITCONTROL);
        au_button(m, G, L.sunin, L"Uninstall", v.can_unin, HOT_SUNIN, 1); }
    text(m, au_f_small, CR(0x8FA2B8), lx, c.bottom - S(32), rw, S(18), v.foot, DT_SINGLELINE | DT_END_ELLIPSIS);
}

/* ---- per frame: stars twinkle, soft lights travel along the curtains, now and then a shooting star; the busy sign turns,
   the download bar fills, a ring leaves the main button when it is pressed. Only on the open sky - never on the glass. */
static int *au_kx, au_kn;
static void au_light(Surf *s, RECT rg, int soft_bottom, float cx, float R, float k) {      /* the northern lights brighter around column cx (their own light, so the rays stay rays) */
    int X0 = imax(imax(s->x0, rg.left), (int)(cx - R)), X1 = imin(imin(s->x1, rg.right), (int)(cx + R) + 1), Y0 = imax(s->y0, rg.top), Y1 = imin(s->y1, rg.bottom), n = X1 - X0; float fmin = 1e9f, fmax = -1e9f, xr = (float)(L.server.left - S(26));
    if (!au_aur || !au_ft || au_fn < 1 || au_aw != s->W || au_ah != s->H || n <= 0 || Y0 >= Y1 || k <= 0.004f) return;
    if (au_kn < n) { free(au_kx); au_kx = malloc(sizeof(int) * (size_t)(n + 64)); au_kn = au_kx ? n + 64 : 0; if (!au_kx) return; }
    for (int i = 0; i < n; i++) { float px = (float)(X0 + i) + 0.5f, u = (px - cx) / R, g = 1 - u * u, f = au_ft[imin(imax((X0 + i) >> 1, 0), au_fn - 1)];
        if (g < 0) g = 0; au_kx[i] = (int)(k * g * g * smooth01((xr - px) / SF(70)) * 256.0f + 0.5f); if (f < fmin) fmin = f; if (f > fmax) fmax = f; }
    Y0 = imax(Y0, (int)(fmin - au_hmax)); Y1 = imin(Y1, (int)(fmax + SF(50)));
    for (int yy = Y0; yy < Y1; yy++) { const uint32_t *a = au_aur + (size_t)yy * s->W + X0; uint32_t *q = s->px + (size_t)yy * s->W + X0; float fy = smooth01((float)(yy - rg.top) / SF(40)); int ky;
        if (soft_bottom) fy *= smooth01((float)(rg.bottom - yy) / SF(24)); ky = (int)(fy * 256.0f); if (ky <= 0) continue;
        for (int i = 0; i < n; i++) { uint32_t d = a[i]; int kk; if (!d) continue; kk = (au_kx[i] * ky) >> 8; if (kk <= 0) continue;
            px_plus(q + i, (int)(((d >> 16) & 255) * (uint32_t)kk) >> 8, (int)(((d >> 8) & 255) * (uint32_t)kk) >> 8, (int)((d & 255) * (uint32_t)kk) >> 8); } }
}
static void au_fx(HDC m, Surf *s, float fade) {
    double now = now_s(); void *G = NULL; float t = (float)g_amb_t;
    if (!s->px) return;
    if (fade > 0.004f) {
        for (int i = 0; i < au_ntw; i++) { const AuStar *q = &au_tw[i]; float a = 0.5f + 0.5f * sinf(t * q->sp + q->ph); sf_glow(s, q->x, q->y, q->r * 3.0f + SF(1.5f), q->rgb, (0.05f + 0.40f * a * a * a) * fade); }
        for (int k = 0; k < au_g.nsky; k++) for (int i = 0; i < 3; i++) { float u = t * (0.013f + 0.006f * (float)i) + 0.37f * (float)i, span, en; u -= floorf(u);
            span = (float)(L.server.left - S(26)) + SF(300); en = sinf(3.14159265f * u);
            au_light(s, au_g.sky[k], k == 0, -SF(150) + span * u, SF(150), (0.34f + 0.10f * (float)i) * en * en * fade); }
        if (g_motion) {                                                  /* a shooting star: a short bright line that fades behind it */
            const double cyc = 11.0; int k = (int)(g_amb_t / cyc); float ph = (float)((g_amb_t - (double)k * cyc) / 0.80), x1 = (float)(L.server.left - S(250)), ytop = SF(66), ybot = (float)au_g.ky - SF(120);
            if (ph < 1.0f && sc_hash(k, 91) < 0.65f && x1 > SF(70) && ybot >= ytop) { Surf c = *s; float an = 0.36f + 0.22f * sc_hash(k, 5), dx = cosf(an), dy = sinf(an), len = SF(200), e = ease_out(ph), en = sinf(3.14159265f * ph);
                float hx = SF(60) + sc_hash(k, 3) * (x1 - SF(60)) + dx * len * e, hy = ytop + sc_hash(k, 7) * (ybot - ytop) + dy * len * e, tl = SF(70) * en;
                c.x1 = imin(s->x1, L.server.left - S(26)); c.y0 = imax(s->y0, S(50)); c.y1 = imin(s->y1, au_g.ky - S(14));
                for (int i = 0; i < 8; i++) { float a0 = (float)i / 8.0f, a1 = (float)(i + 1) / 8.0f; sf_line(&c, hx - dx * tl * a0, hy - dy * tl * a0, hx - dx * tl * a1, hy - dy * tl * a1, SF(1.5f) * (1 - 0.6f * a0), 0xEAF6FF, 0.80f * (1 - a0) * (1 - a0) * en * fade); }
                sf_glow(&c, hx, hy, SF(6), 0xCFEFFF, 0.55f * en * fade); } }
    }
    if (!g_fx_dyn) return;
    if (au_bar_on && av_prog > 0.0005f) {                                /* the bar: mint to cyan from the left, a light running along it, a glow at its head */
        float bx = (float)au_bar.left, by = (float)au_bar.top, bw = (float)(au_bar.right - au_bar.left), bh = (float)(au_bar.bottom - au_bar.top), fw = bw * av_prog, cy = by + bh * 0.5f; void *p;
        if (fw < bh) fw = bh;
        sf_glow(s, bx + fw - bh * 0.5f, cy, SF(13), 0x58F0D4, 0.46f);
        G = graphics_on(m); p = rrp(bx, by, fw, bh, bh * 0.5f);
        g_fill_h(G, p, bx, bx + bw, AC(1, AU_MINT), AC(1, AU_CYAN));
        if (g_motion && g_state == ST_DOWNLOADING) { float ph = (float)fmod(now * 0.55, 1.0), sx = bx - SF(60) + (fw + SF(120)) * ph;
            GdipSetClipPath(G, p, 0); au_hfade(G, sx - SF(26), by, SF(26), bh, AC(0, 0xFFFFFF), AC(0.60f, 0xFFFFFF)); au_hfade(G, sx, by, SF(26), bh, AC(0.60f, 0xFFFFFF), AC(0, 0xFFFFFF)); GdipResetClip(G); }
        GdipDeletePath(p); g_disc(G, bx + fw - bh * 0.5f, cy, bh * 0.5f + SF(1), AC(0.95f, 0xF2FFFB));
    }
    if (au_busy_on && spinning()) { if (!G) G = graphics_on(m);
        g_ring(G, au_ic_x, au_ic_y, SF(8.5f), AC(0.20f, au_ic_rgb), SF(1.8f)); g_arc(G, au_ic_x, au_ic_y, SF(8.5f), g_spin, 100, AC(1, au_ic_rgb), SF(1.8f), 1); }
    else if (au_busy_on) { if (!G) G = graphics_on(m); au_icon(G, AU_I_REFRESH, au_ic_x, au_ic_y, 1.18f, AC(1, au_ic_rgb), SF(1.7f)); }
    if (au_run_on && g_motion) { float ph = (float)fmod(now, 2.4) / 2.4f; if (!G) G = graphics_on(m);
        g_ring(G, au_ic_x, au_ic_y, SF(5) + SF(13) * ease_out(ph), AC(0.55f * (1 - ph) * (1 - ph), AU_GOOD), SF(1.5f)); }
    if (g_motion && now - g_pulse_t0 >= 0 && now - g_pulse_t0 < 0.60) {  /* pressed: a mint ring leaves the capsule */
        float ph = (float)((now - g_pulse_t0) / 0.60), o = SF(2) + SF(20) * ease_out(ph); RECT r = L.play; float h = (float)(r.bottom - r.top); if (!G) G = graphics_on(m);
        g_rr_line(G, (float)r.left - o, (float)r.top - o, (float)(r.right - r.left) + 2 * o, h + 2 * o, h * 0.5f + o, AC(0.60f * (1 - ph) * (1 - ph), AU_MINT), SF(1.7f)); }
    if (G) { gflush(G); GdipDeleteGraphics(G); }
}
/* this look as a small sign: a ribbon of light, green to violet, over the night, and two stars */
static void au_chip(void *G, RECT r) {
    if (look_pic(G, r, T_AURORA)) return;      /* build 39: a piece of this look's own picture; below, the sign of the builds before, if the picture is not there */
    float x = (float)r.left, y = (float)r.top, w = (float)(r.right - r.left), h = (float)(r.bottom - r.top), u = w / 28.0f; void *p = rrp(x, y, w, h, 0);
    g_fill_v(G, p, y, y + h, 0xFF050A14, 0xFF10283C); GdipDeletePath(p);
    for (int k = 0; k < 2; k++) { float o = k ? 0 : -5.0f * u, a = k ? 1.0f : 0.34f;      /* (first its rays, fainter and higher; then the ribbon) */
        GdipCreatePath(0, &p);
        GdipAddPathBezier(p, x - u, y + 18.5f * u + o, x + 8.0f * u, y + 11.0f * u + o, x + 17.0f * u, y + 22.0f * u + o, x + w + u, y + 14.5f * u + o);
        GdipAddPathLine(p, x + w + u, y + 14.5f * u + o, x + w + u, y + 8.0f * u + o);
        GdipAddPathBezier(p, x + w + u, y + 8.0f * u + o, x + 17.0f * u, y + 15.5f * u + o, x + 8.0f * u, y + 4.5f * u + o, x - u, y + 12.0f * u + o);
        GdipClosePathFigure(p); g_fill_h(G, p, x, x + w, AC(a, 0x5CFFB0), AC(a, 0x8A6BFF)); GdipDeletePath(p); }
    g_disc(G, x + 6.5f * u, y + 4.6f * u, 0.95f * u, 0xFFFFFFFF); g_disc(G, x + 21.5f * u, y + 23.4f * u, 0.75f * u, AC(0.9f, 0xFFFFFF));
}
static const Skin SK_AURORA = { au_fonts, au_layout, au_backdrop, au_paint, au_settings, au_fx, au_chip, 30.0f, 1 };
