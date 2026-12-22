/* th_pso.h - build 39, the standard look for new players: "PSO UE4".
 * The launcher as a screen of the game itself, in the game's dark dress (the Moon theme of Pro Soccer Online 1.6.4): the
 * stadium behind everything (the game's Prospect Park map picture, in the evening), flat square panels in Moon's greys
 * (#38383C sheets, #262629 fields), Moon's light #E8E8EA for every letter and sign, Montserrat (the game's menu font,
 * carried in this exe), a thing under the mouse turning to its inverse - light box, dark sign - exactly as the game's tabs
 * and picture buttons do, the game's own signs (the gears for Settings, the arrow in a disc to go back, the triangle in a
 * disc on Play), its logo, and the bar beside a heading or a number (the Discords / Extras tiles).
 * The arrangement is the game's main menu: a bar across the top, a panel left and right (there: Friends List and News,
 * here: Patch Notes and Server), the middle left free for the pitch - with the logo and the name as on the title screen,
 * and Play where "Press Any Key To Start..." stands - and one row of plain white words along the bottom.
 * The pitch is alive (see "the live pitch" below): its lines glow, light runs along them, Play sends a ring of light out;
 * what is pointed at or pressed answers, the busy sign turns, the download bar fills. */
enum { PS_SIGN = 0xE8E8EA, PS_SIGN2 = 0xFFFFFF, PS_SHEET = 0x38383C, PS_FIELD = 0x262629, PS_WHITE = 0xFFFFFF, PS_INK = 0xD9D9DD, PS_DIM = 0xA6A6AE, PS_FAINT = 0x77777F,
       PS_GOOD = 0x35D07A, PS_WARN = 0xF2B01E, PS_BAD = 0xD42A2A, PS_OFFL = 0xFF5C5C, PS_ACC = 0x000080 };      /* signs and letters, pressed, sheet, field, ...; PS_ACC: the game's navy (this look's small sign) */
static HFONT ps_f_bar, ps_f_h, ps_f_body, ps_f_small, ps_f_lbl, ps_f_val, ps_f_name, ps_f_nt, ps_f_btn, ps_f_row, ps_f_sub, ps_f_name_fb, ps_f_nt_fb, ps_f_body_fb, ps_f_small_fb;
static const wchar_t *ps_med = F_BODY, *ps_semi = F_BODY, *ps_bold = F_BODY, *ps_xb = F_BODY;
static void ps_fonts(void) {
    HFONT *all[] = { &ps_f_bar, &ps_f_h, &ps_f_body, &ps_f_small, &ps_f_lbl, &ps_f_val, &ps_f_name, &ps_f_nt, &ps_f_btn, &ps_f_row, &ps_f_sub, &ps_f_name_fb, &ps_f_nt_fb, &ps_f_body_fb, &ps_f_small_fb };
    for (unsigned i = 0; i < sizeof all / sizeof *all; i++) if (*all[i]) DeleteObject(*all[i]);
    if (g_mont_ok) { ps_med = L"PSO Mont Medium"; ps_semi = L"PSO Mont SemiBold"; ps_bold = L"PSO Mont Bold"; ps_xb = L"PSO Mont ExtraBold"; }
    ps_f_bar = mkfont(13, 600, ps_semi); ps_f_h = mkfont(16, 600, ps_semi); ps_f_body = mkfont(13, 500, ps_med); ps_f_small = mkfont(12, 500, ps_med);
    ps_f_lbl = mkfont(10, 700, ps_bold); ps_f_val = mkfont(15, 600, ps_semi); ps_f_name = mkfont(18, 700, ps_bold); ps_f_nt = mkfont(15, 700, ps_bold);
    ps_f_btn = mkfont(12, 700, ps_bold); ps_f_row = mkfont(14, 600, ps_semi); ps_f_sub = mkfont(14, 500, ps_med);
    ps_f_name_fb = mkfont(18, 700, F_BODY); ps_f_nt_fb = mkfont(15, 700, F_BODY); ps_f_body_fb = mkfont(13, 400, F_BODY); ps_f_small_fb = mkfont(12, 400, F_BODY);
}
/* Montserrat travels cut down to Latin letters: anything else (a Steam name in another script, say) is set in Segoe UI */
static int ps_latin(const wchar_t *s) {
    if (!g_mont_ok) return 1;
    for (; s && *s; s++) { wchar_t c = *s; if (c < 0x20) { if (c == L'\r' || c == L'\n' || c == L'\t') continue; return 0; }
        if (c < 0x7F || (c >= 0xA0 && c < 0x180) || (c >= 0x2010 && c <= 0x2026) || c == 0x2030 || c == 0x2039 || c == 0x203A || c == 0x20AC || c == 0x2122 || (c >= 0x2190 && c <= 0x2193) || c == 0x2212 || c == 0x25CF || c == 0x2713) continue;
        return 0; }
    return 1;
}

/* ---- where things are */
static int ps_em_x, ps_em_y, ps_em_w, ps_em_h, ps_t_cy, ps_sub_y, ps_info_y; static float ps_t_px;
static void ps_layout(void) {
    int gap = S(16), bot = S(46), pw = L.W * 29 / 100, top = S(74), pb, sx0, sx1, sw, sh, cx;
    if (pw < S(264)) pw = S(264); if (pw > S(420)) pw = S(420);
    L.M = S(20); L.tb = S(62); L.ipad = S(10);
    pb = L.H - L.M - bot - S(16);
    SetRect(&L.title, L.M, S(14), L.M + S(260), S(50));
    { int bw = S(46), x = L.W - L.M; SetRect(&L.bclose, x - bw, S(14), x, S(50)); SetRect(&L.bmin, x - 2 * bw, S(14), x - bw, S(50)); SetRect(&L.gear, x - 3 * bw, S(14), x - 2 * bw, S(50)); }
    SetRect(&L.notes, L.M, top, L.M + pw, pb); SetRect(&L.server, L.W - L.M - pw, top, L.W - L.M, pb);
    SetRect(&L.ntext, L.notes.left + S(8) + S(14), L.notes.top + S(42) + S(12), L.notes.right - S(8) - S(18), L.notes.bottom - S(8) - S(10));
    sx0 = L.notes.right + gap; sx1 = L.server.left - gap; sw = sx1 - sx0; sh = pb - top; cx = (sx0 + sx1) / 2;
    SetRect(&L.hero, sx0, top, sx1, pb); SetRect(&L.act, L.M, L.H - L.M - bot, L.W - L.M, L.H - L.M);
    {   /* the middle, from the top: the logo, the name, a line under it, the main button, and room below it for the download or the install folder */
        int em = L.H * 17 / 100, playw = sw - S(28), playh = S(62), total, y, tcap;
        if (em > S(176)) em = S(176); if (em > sw * 38 / 100) em = sw * 38 / 100; if (em < S(64)) em = S(64);
        if (playw > S(280)) playw = S(280);
        ps_t_px = (float)em * 0.285f; { float mx = (float)sw / 9.6f; if (ps_t_px > mx) ps_t_px = mx; } tcap = (int)(ps_t_px * 0.74f);
        total = em + S(16) + tcap + S(9) + S(20) + S(24) + playh + S(108);
        y = top + (sh - total) / 2; if (y < top + S(4)) y = top + S(4);
        ps_em_h = em; ps_em_w = em * 420 / 404; ps_em_x = cx - ps_em_w / 2; ps_em_y = y; y += em + S(16);
        ps_t_cy = y + tcap / 2; y += tcap + S(9);
        ps_sub_y = y; y += S(20) + S(24);
        SetRect(&L.play, cx - playw / 2, y, cx - playw / 2 + playw, y + playh); y += playh;
        ps_info_y = y + S(8);                                            /* the light box under the button: the download, or where the game will go */
        SetRect(&L.change, cx - S(56), ps_info_y + S(58), cx + S(56), ps_info_y + S(58) + S(30));
        SetRect(&L.logo, ps_em_x, ps_em_y, ps_em_x + ps_em_w, ps_em_y + ps_em_h);      /* the opening's logo comes to rest exactly on the game's logo */
    }
    L.nparts = 5; SetRect(&L.part[0], 0, 0, L.W, L.tb - S(6)); L.part[1] = L.hero; L.part[2] = L.notes; L.part[3] = L.server; SetRect(&L.part[4], 0, L.H - L.M - bot - S(6), L.W, L.H);
    L.dlmask = (1u << 1) | (1u << 3);
    {   int rowh = S(70), ctop = set_card(S(600), S(64), rowh, S(44)), x = L.set.left, y = L.set.top, cw = L.set.right - L.set.left, rx = x + cw - S(24);
        SetRect(&L.sclose, x + cw - S(16) - S(36), y + S(14), x + cw - S(16), y + S(14) + S(36));
        for (int i = 0; i < 2; i++) SetRect(&L.tog[i], rx - S(132), ctop + i * rowh + S(20), rx, ctop + i * rowh + S(50));
        { int d = S(30), g2 = S(8), x0 = rx - (NTHEMES * d + (NTHEMES - 1) * g2), sy = ctop + 2 * rowh + S(20); for (int i = 0; i < NTHEMES; i++) SetRect(&L.sw[i], x0 + i * (d + g2), sy, x0 + i * (d + g2) + d, sy + d); }
        SetRect(&L.sfolder, rx - S(112), ctop + 3 * rowh + S(20), rx, ctop + 3 * rowh + S(50));
        SetRect(&L.sunin, rx - S(112), ctop + 4 * rowh + S(20), rx, ctop + 4 * rowh + S(50)); }
}

/* ---- small things */
static float ps_px(void) { float l = floorf(DP + 0.25f); return l < 1 ? 1 : l; }      /* a hairline on this screen */
static void ps_focus(void *G, float x, float y, float w, float h, float a, uint32_t rgb) {      /* where the keyboard is: a square frame a little way out */
    if (a > 0.01f) g_rr_line(G, x - SF(3), y - SF(3), w + SF(6), h + SF(6), 0, AC(a, rgb), SF(2));
}
static float ps_flip(float hot) { return clamp01((hot - 0.40f) / 0.20f); }      /* box and sign swap light and dark under the mouse: the sign changes sides in the middle, it never passes through the box's own colour */
static void ps_sign(void *G, int which, float cx, float cy, float d, uint32_t rgb, float a) {      /* one of the game's own signs (0 gears, 1 back, 2 play), in one colour */
    int q = (int)(d + 0.5f); img_tint(G, g_pso_ic[which], (int)(cx - d * 0.5f + 0.5f), (int)(cy - d * 0.5f + 0.5f), q, q, rgb, a);
}
/* a box that turns to its inverse under the mouse: dark with a light sign -> light with a dark sign (the game's picture buttons) */
static uint32_t *ps_wall; static int ps_wall_w, ps_wall_h, ps_wall_dpi;      /* the finished stadium for the window's size */
/* ---- the live pitch (after build 40): the stadium darker, the pitch's own white lines glow and light runs along them,
 * the sheets are frosted glass. Found in the picture itself, once per window size: the grass (green), and on it what is
 * clearly lighter than its surroundings (the lines, the goals). Per frame only those pixels are touched. */
typedef struct { uint32_t i; uint16_t p1, p2, d; uint8_t g, c; } PsLit;
static PsLit *ps_lit; static int ps_lit_n, ps_live_w, ps_live_h, ps_live_dpi; static uint32_t *ps_frost; static float ps_lit_dmax;
static int ps_live_ok(void) { return ps_frost && ps_live_w == L.W && ps_live_h == L.H && ps_live_dpi == g_dpi; }
static void ps_boxf(float *a, float *tmp, int W, int H, int r) {
    float k = 1.0f / (float)(2 * r + 1);
    if (r < 1) return;
    for (int y = 0; y < H; y++) { float *row = a + (size_t)y * W, acc = 0; for (int x = -r; x <= r; x++) acc += row[x < 0 ? 0 : x >= W ? W - 1 : x];
        for (int x = 0; x < W; x++) { int xo = x - r, xi = x + r + 1; tmp[x] = acc * k; acc += row[xi >= W ? W - 1 : xi] - row[xo < 0 ? 0 : xo]; }
        memcpy(row, tmp, (size_t)W * sizeof(float)); }
    for (int x = 0; x < W; x++) { float acc = 0; for (int y = -r; y <= r; y++) acc += a[(size_t)(y < 0 ? 0 : y >= H ? H - 1 : y) * W + x];
        for (int y = 0; y < H; y++) { int yo = y - r, yi = y + r + 1; tmp[y] = acc * k; acc += a[(size_t)(yi >= H ? H - 1 : yi) * W + x] - a[(size_t)(yo < 0 ? 0 : yo) * W + x]; }
        for (int y = 0; y < H; y++) a[(size_t)y * W + x] = tmp[y]; }
}
static void ps_blur(float *a, float *tmp, int W, int H, int r) { ps_boxf(a, tmp, W, H, r); ps_boxf(a, tmp, W, H, r); ps_boxf(a, tmp, W, H, r); }
static int ps_live_make(Surf *s) {                                      /* s = the whole stadium as the picture gives it; leaves it darkened */
    int W = s->W, H = s->H, n = 0, band = S(132), yb = H - band; size_t N = (size_t)W * H; float dp = (float)g_dpi / 96.0f, dmax = 1;
    float *lum = malloc(N * 4), *pit = malloc(N * 4), *a = malloc(N * 4), *b = malloc(N * 4), *tmp = malloc((size_t)imax(W, H) * 4);
    uint32_t *fr = realloc(ps_frost, N * 4); float pcx = (float)(L.play.left + L.play.right) * 0.5f, pcy = (float)(L.play.top + L.play.bottom) * 0.5f;
    if (fr) ps_frost = fr;
    ps_live_w = 0; free(ps_lit); ps_lit = NULL; ps_lit_n = 0;
    if (!lum || !pit || !a || !b || !tmp || !fr) { free(lum); free(pit); free(a); free(b); free(tmp); return 0; }
    for (size_t i = 0; i < N; i++) { uint32_t c = s->px[i]; float r = (float)((c >> 16) & 255), g = (float)((c >> 8) & 255), bl = (float)(c & 255);
        lum[i] = (r + g + bl) / 765.0f; pit[i] = (g > r * 1.12f && g > bl * 1.12f) ? 1.0f : 0.0f; }
    ps_blur(pit, tmp, W, H, (int)(15 * dp + 0.5f));
    for (size_t i = 0; i < N; i++) pit[i] = clamp01((pit[i] - 0.55f) * 4);
    memcpy(a, lum, N * 4); ps_blur(a, tmp, W, H, imax(2, (int)(3 * dp + 0.5f)));
    for (size_t i = 0; i < N; i++) a[i] = clamp01((lum[i] - a[i] - 0.05f) * 9) * clamp01((pit[i] - 0.5f) * 3);
    memcpy(lum, a, N * 4); memcpy(b, a, N * 4);                          /* lum: the lines themselves; a, b: their near and their wide glow */
    ps_blur(a, tmp, W, H, imax(1, (int)(3.5f * dp + 0.5f))); ps_blur(b, tmp, W, H, imax(2, (int)(13 * dp + 0.5f)));
    for (size_t i = 0; i < N; i++) { a[i] = (lum[i] + a[i] * 2.4f + b[i] * 2.0f) * 0.95f; if (a[i] * 255.0f >= 4.0f) n++; }
    ps_lit = n ? malloc((size_t)n * sizeof(PsLit)) : NULL;
    if (ps_lit) { PsLit *q = ps_lit;
        for (int y = 0; y < H; y++) for (int x = 0; x < W; x++) { size_t i = (size_t)y * W + x; float gl = a[i] * 255.0f, u, v, d;
            if (gl < 4.0f) continue;
            u = ((float)x + 0.5f) / (float)W; v = ((float)y + 0.5f) / (float)H; d = hypotf((float)x - pcx, (float)y - pcy); if (d > dmax) dmax = d;
            q->i = (uint32_t)i; q->g = (uint8_t)(gl > 255 ? 255 : gl); q->c = (uint8_t)(lum[i] * 128.0f);
            q->p1 = (uint16_t)((int)((u * 1.3f + v * 0.9f) * 9.5f * 162.97f) & 1023); q->p2 = (uint16_t)((int)((u * 0.7f - v * 1.4f + 4.0f) * 7.0f * 162.97f + 212.0f) & 1023);
            q->d = (uint16_t)(d > 65535 ? 65535 : d); q++; }
        ps_lit_n = n; ps_lit_dmax = dmax; }
    for (int y = 0; y < H; y++) { float v = ((float)y + 0.5f) / (float)H, t = y > yb ? (float)(y - yb) / (float)band : 0, a2 = t * t * 0.34f, vv = (v - 0.44f) / 0.34f; uint32_t *row = s->px + (size_t)y * W;
        for (int x = 0; x < W; x++) { uint32_t c = row[x]; float uu = (((float)x + 0.5f) / (float)W - 0.56f) / 0.46f, k = 0.74f * (1.0f + 0.55f * expf(-(uu * uu + vv * vv)) * pit[(size_t)y * W + x]);
            float r = (float)((c >> 16) & 255) * 0.40f * k, g = (float)((c >> 8) & 255) * 0.46f * k, bl = (float)(c & 255) * 0.52f * k;
            r = r * (1 - a2) + 4 * a2; g = g * (1 - a2) + 5 * a2; bl = bl * (1 - a2) + 10 * a2;
            row[x] = 0xFF000000u | ((uint32_t)(r > 255 ? 255 : r) << 16) | ((uint32_t)(g > 255 ? 255 : g) << 8) | (uint32_t)(bl > 255 ? 255 : bl); } }
    for (int ch = 0; ch < 3; ch++) { int sh = ch * 8;                    /* the stadium out of focus, for the glass */
        for (size_t i = 0; i < N; i++) a[i] = (float)((s->px[i] >> sh) & 255);
        ps_blur(a, tmp, W, H, imax(2, (int)(13 * dp + 0.5f)));
        for (size_t i = 0; i < N; i++) ps_frost[i] = (ch ? ps_frost[i] : 0xFF000000u) | ((uint32_t)(a[i] + 0.5f) << sh); }
    free(lum); free(pit); free(a); free(b); free(tmp);
    ps_live_w = W; ps_live_h = H; ps_live_dpi = g_dpi; return 1;
}
static void ps_glass(void *G, Surf *s, int x, int y, int w, int h) {    /* a sheet: Moon's grey with a little of the stadium behind it, out of focus */
    if (!s || !ps_live_ok() || s->W != L.W) { g_rect(G, (float)x, (float)y, (float)w, (float)h, AC(1, PS_SHEET)); return; }
    gflush(G);
    for (int yy = imax(y, s->y0); yy < imin(y + h, s->y1); yy++) { uint32_t *row = s->px + (size_t)yy * s->W; const uint32_t *f = ps_frost + (size_t)yy * s->W;
        for (int xx = imax(x, s->x0); xx < imin(x + w, s->x1); xx++) { uint32_t c = f[xx]; int r = 0x35 + (int)(((c >> 16) & 255) * 70 >> 8), g = 0x35 + (int)(((c >> 8) & 255) * 70 >> 8), b = 0x39 + (int)((c & 255) * 70 >> 8);
            row[xx] = 0xFF000000u | ((uint32_t)(r > 255 ? 255 : r) << 16) | ((uint32_t)(g > 255 ? 255 : g) << 8) | (uint32_t)(b > 255 ? 255 : b); } }
}
static void ps_live_fx(Surf *s, float fade) {                           /* per frame: the glow, the light running along the lines, Play's answer */
    static float l6[1024], l8[1024]; static int have;
    if (!ps_lit || !ps_live_ok() || !ps_wall || ps_wall_w != L.W || ps_wall_h != L.H || s->W != L.W || fade <= 0.004f) return;
    if (!have) { have = 1; for (int k = 0; k < 1024; k++) { float c = cosf((float)k * 6.2831853f / 1024.0f), c2 = c * c; l6[k] = c2 * c2 * c2; l8[k] = c2 * c2 * c2 * c2; } }
    {   int o1 = (int)(g_amb_t * 102.0) & 1023, o2 = (int)(g_amb_t * 70.0) & 1023, whole = s->x0 == 0 && s->y0 == 0 && s->x1 == L.W && s->y1 == L.H;
        float boost = 1.0f + 0.45f * av_hot[HOT_PLAY], tp = (float)(now_s() - g_pulse_t0), ring = tp * SF(1100), wd = SF(70), amp = tp >= 0 && tp < 1.4f ? 1.6f * (1.0f - tp / 1.4f) : 0;
        float rv0 = fade * 1.6f * ps_lit_dmax, rvw = 0.25f * ps_lit_dmax + 1; const PsLit *q = ps_lit;
        for (int n = ps_lit_n; n > 0; n--, q++) { uint32_t i = q->i, c = s->px[i]; float k, a; int gg, cc, r, g, b;
            if ((c ^ ps_wall[i]) & 0xFFFFFF) continue;                   /* something of the launcher lies here */
            if (!whole) { int y = (int)(i / (uint32_t)L.W), x = (int)(i - (uint32_t)y * (uint32_t)L.W); if (x < s->x0 || x >= s->x1 || y < s->y0 || y >= s->y1) continue; }
            k = l6[(q->p1 - o1) & 1023] + 0.5f * l8[(q->p2 + o2) & 1023]; if (k > 1) k = 1;
            a = (0.42f + 0.58f * k) * boost;
            if (amp > 0) { float dd = ((float)q->d - ring) / wd; if (dd > -2.6f && dd < 2.6f) a += amp * expf(-dd * dd); }
            if (fade < 1.0f) a *= clamp01((rv0 - (float)q->d) / rvw);    /* after the opening the light spreads from Play outwards */
            gg = (int)((float)q->g * a); cc = (int)((float)q->c * a);
            r = (int)((c >> 16) & 255) + (gg * 141 >> 8) + cc; g = (int)((c >> 8) & 255) + gg + cc; b = (int)(c & 255) + (gg * 184 >> 8) + cc;
            s->px[i] = 0xFF000000u | ((uint32_t)(r > 255 ? 255 : r) << 16) | ((uint32_t)(g > 255 ? 255 : g) << 8) | (uint32_t)(b > 255 ? 255 : b); } }
}
static uint32_t ps_cell(void *G, RECT r, int id, int en, uint32_t rest) {
    float hot = en ? av_hot[id] : 0, dn = en ? av_dn[id] : 0, x = (float)r.left, y = (float)r.top, w = (float)(r.right - r.left), h = (float)(r.bottom - r.top);
    if (rest != PS_SHEET) g_rect(G, x, y, w, h, AC(1, rgb_mix(rgb_mix(rest, PS_SIGN, hot), PS_SIGN2, dn)));
    else if (hot > 0.004f || dn > 0.004f) g_rect(G, x, y, w, h, AC(clamp01(hot * 4 + dn * 4), rgb_mix(rgb_mix(rest, PS_SIGN, hot), PS_SIGN2, dn)));      /* (at rest the glass of the bar shows) */
    return rgb_mix(PS_SIGN, PS_SHEET, ps_flip(hot));
}
static void ps_button(HDC m, void *G, RECT b, const wchar_t *label, int en, int id, int kind) {      /* kind 1 = it deletes: red under the mouse; 2 = it stands on a sheet: the field's colour */
    float hot = en ? av_hot[id] : 0, dn = en ? av_dn[id] : 0, x = (float)b.left, y = (float)b.top, w = (float)(b.right - b.left), h = (float)(b.bottom - b.top);
    uint32_t on = kind == 1 ? PS_BAD : PS_SIGN, rest = kind == 2 ? PS_FIELD : PS_SHEET, fill = !en ? (kind == 2 ? 0x303033 : 0x2D2D30) : rgb_mix(rgb_mix(rest, on, hot), kind == 1 ? 0xA81C1C : PS_SIGN2, dn),
             tc = !en ? 0x66666C : rgb_mix(kind == 1 ? 0xFF8A8A : PS_SIGN, kind == 1 ? PS_WHITE : PS_SHEET, ps_flip(hot));
    g_rect(G, x, y, w, h, AC(1, fill)); gflush(G);
    text_sp(m, ps_f_btn, CR(tc), b.left + S(1), b.top, b.right - b.left, b.bottom - b.top, label, DT_CENTER | DT_VCENTER | DT_SINGLELINE, S(1));
    ps_focus(G, x, y, w, h, av_foc[id], on);
}
/* a panel as the game's menu has them: the sheet, its heading in the middle of the top, the darker field inside */
static RECT ps_inner(RECT r) { RECT q = { r.left + S(8), r.top + S(42), r.right - S(8), r.bottom - S(8) }; return q; }
static void ps_panel(void *G, Surf *s, RECT r) {
    RECT q = ps_inner(r);
    ps_glass(G, s, r.left, r.top, r.right - r.left, r.bottom - r.top);
    g_rect(G, (float)q.left, (float)q.top, (float)(q.right - q.left), (float)(q.bottom - q.top), AC(1, PS_FIELD));
}

/* ---- what never changes at this size: the stadium, and on it the bar, the logo and the name, the game's line bottom right
 * (the two panels are as tall as what they say, so they are drawn with their contents) */
#define PS_EVENING 0.44f
static void ps_bg_ready(void) {                                         /* the stadium, unpacked once: left as a JPEG it would be unpacked again for every new window size */
    static int done; void *bmp = NULL, *g2 = NULL; UINT w = 0, h = 0;
    if (done || !g_pso_bg) return;
    done = 1; GdipGetImageWidth(g_pso_bg, &w); GdipGetImageHeight(g_pso_bg, &h);
    if (!w || !h || GdipCreateBitmapFromScan0((int)w, (int)h, 0, 0x00022009 /* 32-bit, no alpha */, NULL, &bmp) != 0 || !bmp) return;
    if (GdipGetImageGraphicsContext(bmp, &g2) == 0 && g2) { GdipDrawImageRectI(g2, g_pso_bg, 0, 0, (int)w, (int)h); GdipDeleteGraphics(g2); GdipDisposeImage(g_pso_bg); g_pso_bg = bmp; }
    else GdipDisposeImage(bmp);
}
static void ps_backdrop(HDC m, void *G, Surf *s, int phase) {
    if (!phase) {
        int whole = s->x0 == 0 && s->y0 == 0 && s->x1 == L.W && s->y1 == L.H && s->W == L.W;
        if (whole && ps_wall && ps_wall_w == L.W && ps_wall_h == L.H && ps_wall_dpi == g_dpi) { gflush(G); memcpy(s->px, ps_wall, (size_t)L.W * L.H * 4); return; }
        if (!whole && s->W == L.W && ps_wall && ps_wall_w == L.W && ps_wall_h == L.H && ps_wall_dpi == g_dpi) { gflush(G); for (int yy = s->y0; yy < s->y1; yy++) memcpy(s->px + (size_t)yy * s->W + s->x0, ps_wall + (size_t)yy * s->W + s->x0, (size_t)(s->x1 - s->x0) * 4); return; }
        ps_bg_ready();
        if (g_pso_bg) { GdipSetInterpolationMode(G, 6); draw_img(G, g_pso_bg, -1, -1, L.W + 2, L.H + 2); GdipSetInterpolationMode(G, 7); }      /* (the quicker of the two good ways to make a picture smaller: a third less time, no difference to the eye) */
        else g_rect(G, 0, 0, (float)L.W, (float)L.H, AC(1, 0x1F6B2A));
        gflush(G);
        if (!(whole && g_pso_bg && ps_live_make(s))) {   int band = S(132), y0 = L.H - band;                          /* (without the live pitch) evening: the whole picture darker, the lowest rows more (white words stand there) */
            for (int yy = s->y0; yy < s->y1; yy++) { float t = yy > y0 ? (float)(yy - y0) / (float)band : 0, a = PS_EVENING + t * t * 0.30f; uint32_t *row = s->px + (size_t)yy * s->W;
                int ka = (int)(a * 256.0f + 0.5f), ik = 256 - ka;
                for (int xx = s->x0; xx < s->x1; xx++) { uint32_t c = row[xx]; row[xx] = 0xFF000000u | ((((c >> 16) & 255) * ik + 0x04 * ka) >> 8 << 16) | ((((c >> 8) & 255) * ik + 0x05 * ka) >> 8 << 8) | (((c & 255) * ik + 0x0A * ka) >> 8); } } }
        if (whole) { uint32_t *keep = realloc(ps_wall, (size_t)L.W * L.H * 4); if (keep) { ps_wall = keep; ps_wall_w = L.W; ps_wall_h = L.H; ps_wall_dpi = g_dpi; memcpy(ps_wall, s->px, (size_t)L.W * L.H * 4); } }
        return;
    }
    ps_glass(G, s, L.M, S(14), L.W - 2 * L.M, S(36));      /* the bar */
    {   float cx = (float)(L.hero.left + L.hero.right) * 0.5f;
        if (g_pso_emblem) img_alpha(G, g_pso_emblem, ps_em_x, ps_em_y, ps_em_w, ps_em_h, 1.0f);
        type_line(G, ps_semi, 600, 0, ps_t_px, L"Pro Soccer Online", 0, cx, (float)ps_t_cy, 1, 0xFFFFFFFF, 0xFFFFFFFF);
        gflush(G); text(m, ps_f_sub, CR(0xEFEFF4), L.hero.left, ps_sub_y, L.hero.right - L.hero.left, S(20), L"UE4 Community Server", DT_CENTER | DT_SINGLELINE | DT_VCENTER); }
    {   /* bottom right, as in the game's menu: its name and version, and the small logo */
        int lg = S(26), x1 = L.W - L.M, cy = L.H - L.M - S(46) / 2, tw = text_w(m, ps_f_val, L"Pro Soccer Online Beta 1.6.4");
        EnterCriticalSection(&g_imgcs); if (g_logo) GdipDrawImageRectRectI(G, g_logo, x1 - lg, cy - lg / 2, lg, lg, 0, 0, 128, 128, 2, NULL, NULL, NULL); LeaveCriticalSection(&g_imgcs);
        gflush(G); text(m, ps_f_val, CR(PS_WHITE), x1 - lg - S(10) - tw, cy - S(12), tw + S(4), S(24), L"Pro Soccer Online Beta 1.6.4", DT_SINGLELINE | DT_VCENTER); }
}

/* ---- opening and closing. A part of this look is not a closed panel: it is things lying on the stadium. Moved as a whole box,
 * the stadium inside it would move too (a second, shifted stadium for a moment). So only what is not stadium rises or sinks.
 * The logo in the middle does not rise: the opening's own logo - the same picture - flies to exactly that place and stays.
 * (t = the opening's time; below 0: the closing, where the logo leaves with its part.) */
static void ps_rise(Surf *f, const uint32_t *ui, const uint32_t *wall, int k, int dy, float e, double t) {
    RECT r = L.part[k], em = { ps_em_x - 2, ps_em_y - 2, ps_em_x + ps_em_w + 2, ps_em_y + ps_em_h + 2 };
    int W = f->W, H = f->H, ka = (int)(clamp01(e) * 256.0f + 0.5f), ik = 256 - ka, logo = k == 1 && t >= 0, x0 = imax(r.left, 0), x1 = imin(r.right, W);
    if (!ui || !wall) return;
    if (ka > 0) for (int y = imax(r.top, 0); y < imin(r.bottom, H); y++) { int ty = y + dy, lrow = logo && y >= em.top && y < em.bottom; const uint32_t *u = ui + (size_t)y * W, *w = wall + (size_t)y * W; uint32_t *q;
        if (ty < 0 || ty >= H) continue;
        q = f->px + (size_t)ty * W;
        for (int x = x0; x < x1; x++) { uint32_t c = u[x], d;
            if (!((c ^ w[x]) & 0xFFFFFF)) continue;                      /* stadium: it stays where it is */
            if (lrow && x >= em.left && x < em.right) continue;          /* the logo: see below */
            d = q[x]; q[x] = 0xFF000000u | ((((d >> 16) & 255) * ik + ((c >> 16) & 255) * ka) >> 8 << 16) | ((((d >> 8) & 255) * ik + ((c >> 8) & 255) * ka) >> 8 << 8) | (((d & 255) * ik + (c & 255) * ka) >> 8); } }
    if (logo && t >= 1.40) for (int y = imax(em.top, 0); y < imin(em.bottom, H); y++) { const uint32_t *u = ui + (size_t)y * W, *w = wall + (size_t)y * W; uint32_t *q = f->px + (size_t)y * W;      /* the opening's logo has landed: from here on it is the window's own */
        for (int x = imax(em.left, 0); x < imin(em.right, W); x++) if ((u[x] ^ w[x]) & 0xFFFFFF) q[x] = u[x]; }
}

/* ---- the bar */
static void ps_title(HDC m, void *G) {
    RECT t = L.title; int lg = S(22), lx = t.left + S(12), ly = (t.top + t.bottom - lg) / 2, tx = lx + lg + S(10), h = t.bottom - t.top, w1;
    EnterCriticalSection(&g_imgcs); if (g_logo) GdipDrawImageRectRectI(G, g_logo, lx, ly, lg, lg, 0, 0, 128, 128, 2, NULL, NULL, NULL); LeaveCriticalSection(&g_imgcs);      /* (as it is: white, with the ball's patches) */
    gflush(G); w1 = text_w(m, ps_f_bar, L"PSO Phoenix ");
    text(m, ps_f_bar, CR(PS_SIGN), tx, t.top, w1 + S(4), h, L"PSO Phoenix", DT_SINGLELINE | DT_VCENTER);
    text(m, ps_f_bar, CR(PS_DIM), tx + w1, t.top, S(120), h, L"Launcher", DT_SINGLELINE | DT_VCENTER);
}
static void ps_winbtn(void *G, RECT r, int id, int kind) {              /* 0 settings, 1 minimise, 2 close */
    uint32_t c = ps_cell(G, r, id, 1, PS_SHEET); float cx = (float)(r.left + r.right) * 0.5f, cy = (float)(r.top + r.bottom) * 0.5f, k = SF(5.5f);
    if (kind) g_rect(G, (float)r.left, (float)r.top + SF(8), ps_px(), (float)(r.bottom - r.top) - SF(16), AC(0.16f * (1 - av_hot[id]), PS_SIGN));
    if (kind == 0) ps_sign(G, 0, cx, cy, SF(30), c, 1.0f);
    else if (kind == 1) g_rect(G, cx - SF(6), cy - SF(1), SF(12), SF(2), AC(1, c));
    else { g_seg(G, cx - k, cy - k, cx + k, cy + k, AC(1, c), SF(2), 0); g_seg(G, cx - k, cy + k, cx + k, cy - k, AC(1, c), SF(2), 0); }
    ps_focus(G, (float)r.left + SF(5), (float)r.top + SF(5), (float)(r.right - r.left) - SF(10), (float)(r.bottom - r.top) - SF(10), av_foc[id], PS_SIGN);
}

/* ---- the middle: the main button, and under it the download or the install folder */
static int ps_busy_on, ps_bar_on; static float ps_ic_x, ps_ic_y; static DWORD ps_ic_col; static RECT ps_bar;      /* what the per-frame part needs to know */
static void ps_play(HDC m, void *G, const View *v) {
    RECT r = L.play; float hot = v->en ? av_hot[HOT_PLAY] : 0, dn = v->en ? av_dn[HOT_PLAY] : 0;
    float x = (float)r.left, y = (float)r.top + SF(1) * dn, w = (float)(r.right - r.left), h = (float)(r.bottom - r.top), cy = y + h * 0.5f;
    int loud = v->kind != 2; uint32_t fill, ink; (void)m;
    if (loud) { fill = rgb_mix(rgb_mix(PS_SIGN, PS_FIELD, hot), 0x121214, dn * hot); ink = rgb_mix(PS_FIELD, PS_SIGN, ps_flip(hot)); }      /* Play, Install, Update: the light box, dark letters; under the mouse the inverse */
    else { fill = rgb_mix(rgb_mix(PS_SHEET, PS_SIGN, hot), PS_SIGN2, dn); ink = !v->en ? (v->st == ST_RUNNING ? PS_SIGN : PS_DIM) : rgb_mix(PS_SIGN, PS_SHEET, ps_flip(hot)); }      /* busy, Retry: the sheet's colour */
    g_rect(G, x, y, w, h, AC(1, fill));
    if (loud && hot > 0.01f) g_rr_line(G, x + SF(1.5f), y + SF(1.5f), w - SF(3), h - SF(3), 0, AC(hot, PS_SIGN), SF(3));
    {   float px = SF(25), isz = SF(30), gp = SF(12), tw = type_width(ps_xb, 800, 0, px, v->btn, SF(1.5f)), avail = w - SF(40) - isz - gp, gx;
        if (tw > avail && tw > 1) { px *= avail / tw; tw = avail; }
        gx = x + (w - (isz + gp + tw)) * 0.5f;
        ps_ic_x = gx + isz * 0.5f; ps_ic_y = cy; ps_ic_col = AC(1, ink); ps_busy_on = 0;
        if (v->icon == IC_PLAY) ps_sign(G, 2, ps_ic_x, cy, isz + SF(8), ink, 1.0f);
        else if (v->icon == IC_INSTALL) { DWORD c = AC(1, ink); float q = SF(6);      /* an arrow down onto a line */
            g_rect(G, ps_ic_x - SF(1.5f), cy - SF(10), SF(3), SF(11), c); { GpPointF t[3] = { { ps_ic_x - q - SF(1), cy - SF(1) }, { ps_ic_x + q + SF(1), cy - SF(1) }, { ps_ic_x, cy + SF(6.5f) } }; g_poly(G, t, 3, c); }
            g_rect(G, ps_ic_x - SF(9), cy + SF(8.5f), SF(18), SF(3), c); }
        else if (v->icon == IC_ARROW) draw_update_arrow(G, ps_ic_x, cy, SF(9), 0, AC(1, ink));
        else if (v->icon == IC_RUNNING) { g_disc(G, ps_ic_x, cy, SF(10), AC(0.22f, PS_GOOD)); g_disc(G, ps_ic_x, cy, SF(5.5f), AC(1, PS_GOOD)); }
        else ps_busy_on = 1;
        type_line(G, ps_xb, 800, 0, px, v->btn, SF(1.5f), gx + isz + gp, cy, 0, AC(1, ink), AC(1, ink)); }
    ps_focus(G, x, y, w, h, av_foc[HOT_PLAY], PS_WHITE);
}
static void ps_stage(HDC m, void *G, const View *v) {
    RECT p = L.play; int pw = p.right - p.left, y = ps_info_y, x0 = p.left + S(14), x1 = p.right - S(14), tw = x1 - x0;
    ps_play(m, G, v); ps_bar_on = 0;
    if (v->mode == 1) {                                                  /* the download: how far, what has come in, the bar, how fast */
        g_rect(G, (float)p.left, (float)y, (float)pw, (float)S(78), AC(1, PS_SHEET));
        type_line(G, ps_xb, 800, 0, SF(22), v->pct, 0, (float)x0, (float)y + SF(22), 0, AC(1, PS_SIGN), AC(1, PS_SIGN));
        gflush(G); text(m, ps_f_val, CR(PS_SIGN), x0 + S(64), y + S(10), tw - S(64), S(24), v->amt, DT_SINGLELINE | DT_RIGHT | DT_VCENTER);
        g_rect(G, (float)x0, (float)(y + S(40)), (float)tw, (float)S(8), AC(1, PS_FIELD));
        SetRect(&ps_bar, x0, y + S(40), x1, y + S(48)); ps_bar_on = 1;
        gflush(G); text(m, ps_f_small, CR(PS_DIM), x0, y + S(54), tw, S(18), v->sp[0] ? v->sp : (v->st == ST_DOWNLOADING ? L"" : L"Paused"), DT_SINGLELINE | DT_CENTER | DT_END_ELLIPSIS);
    } else if (v->mode == 2) {                                           /* before the first install: where the game will go, and a button to choose another place */
        const wchar_t *lbl = v->loc;
        g_rect(G, (float)p.left, (float)y, (float)pw, (float)S(100), AC(1, PS_SHEET)); gflush(G);
        if (text_w_sp(m, ps_f_lbl, lbl, S(1)) > tw) lbl = L"INSTALL LOCATION";
        text_sp(m, ps_f_lbl, CR(PS_DIM), x0, y + S(10), tw, S(16), lbl, DT_SINGLELINE | DT_CENTER, S(1));
        text(m, ps_latin(g_game) ? ps_f_small : ps_f_small_fb, CR(PS_SIGN), x0, y + S(29), tw, S(20), g_game, DT_SINGLELINE | DT_CENTER | DT_PATH_ELLIPSIS);
        ps_button(m, G, L.change, L"CHANGE", v->can_change, HOT_CHANGE, 2);
    }
}

/* ---- the bottom row: play time on the left, the Steam account in the middle (the game shows it there too) */
static void ps_bottom(HDC m, void *G, const View *v) {
    RECT a = L.act; int cy = (a.top + a.bottom) / 2, cx = L.W / 2, av = S(40);
    {   const wchar_t *nm = v->steam ? v->name : L"Steam not found", *sub = v->steam ? v->acct2 : L"Open Steam to see your stats"; HFONT fn = ps_latin(nm) ? ps_f_name : ps_f_name_fb;
        int maxw = L.W * 30 / 100, wn = text_w(m, fn, nm), ws = text_w(m, ps_f_small, sub) + (v->steam ? S(13) : 0), tw = imax(wn, ws), tot, ax, tx; if (tw > maxw) tw = maxw;
        tot = av + S(12) + tw; ax = cx - tot / 2; tx = ax + av + S(12);
        if (v->steam) {
            wchar_t ini[2] = { (wchar_t)towupper(v->name[0]), 0 };
            g_rect(G, (float)ax, (float)(cy - av / 2), (float)av, (float)av, AC(1, PS_SHEET));
            if (!g_avatar) { gflush(G); text(m, ps_f_name_fb, CR(PS_SIGN), ax, cy - av / 2, av, av, ini, DT_CENTER | DT_VCENTER | DT_SINGLELINE); }
            GdipSetClipRectI(G, ax, cy - av / 2, av, av, 0); avatar_draw(G, ax, cy - av / 2, av); GdipResetClip(G);
            g_disc(G, (float)tx + SF(4), (float)cy + SF(13), SF(3.5f), AC(1, v->st == ST_RUNNING ? 0x3BE07A : 0xDCDCE6));
        } else {                                                         /* nobody there: an empty head and shoulders */
            float hx = (float)ax + (float)av * 0.5f;
            g_rr_line(G, (float)ax + SF(1), (float)(cy - av / 2) + SF(1), (float)av - SF(2), (float)av - SF(2), 0, AC(0.8f, PS_WHITE), SF(2));
            g_ring(G, hx, (float)cy - SF(5), SF(5), AC(0.8f, PS_WHITE), SF(2)); g_arc(G, hx, (float)cy + SF(15), SF(10), 205, 130, AC(0.8f, PS_WHITE), SF(2), 0);
        }
        gflush(G);
        text(m, fn, CR(PS_WHITE), tx, cy - S(22), tw + S(4), S(24), nm, DT_SINGLELINE | DT_VCENTER | DT_END_ELLIPSIS);
        text(m, ps_f_small, CR(0xE4E4EC), tx + (v->steam ? S(13) : 0), cy + S(4), tw + S(4) - (v->steam ? S(13) : 0), S(18), sub, DT_SINGLELINE | DT_VCENTER | DT_END_ELLIPSIS);
        {   /* last played and play time, as far as there is room left of the name */
            const wchar_t *lbl[2] = { L"LAST PLAYED", L"PLAY TIME" }, *val[2] = { v->last, v->hours }; int x = L.M, lim = ax - S(28);
            for (int i = 0; i < 2; i++) { int wl = text_w_sp(m, ps_f_lbl, lbl[i], S(1)), wv = text_w(m, ps_f_val, val[i]), wc = imax(wl, wv);
                if (x + wc > lim) break;
                if (i) { g_rect(G, (float)(x - S(18)), (float)(cy - S(15)), ps_px(), (float)S(30), AC(0.45f, PS_WHITE)); gflush(G); }
                text_sp(m, ps_f_lbl, CR(0xE4E4EC), x, cy - S(20), wl + S(8), S(16), lbl[i], DT_SINGLELINE | DT_VCENTER, S(1));
                text(m, ps_f_val, CR(PS_WHITE), x, cy - S(3), wv + S(8), S(24), val[i], DT_SINGLELINE | DT_VCENTER);
                x += wc + S(36); } } }
}

/* ---- patch notes */
static void ps_head(HDC m, void *G, RECT r, const wchar_t *label) {      /* a panel's heading, in the middle as in the game */
    gflush(G); text(m, ps_f_h, CR(PS_SIGN), r.left, r.top, r.right - r.left, S(42), label, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
}
static void ps_tile_bar(void *G, int x, int y, int h) { g_rect(G, (float)x, (float)y, SF(4), (float)h, AC(1, PS_SIGN)); }      /* the bar beside a heading or a number (the game's tiles) */
static void ps_note_tick(void *G, int x, int y, int lh) { g_rect(G, (float)x + SF(2), (float)y + (float)lh * 0.5f - SF(2.5f), SF(5), SF(5), AC(1, PS_SIGN)); }
static void ps_melt(Surf *s, RECT box, int maxs, int fh) {              /* the notes' first and last rows melt into the field while there is more to scroll to */
    if (maxs <= 0 || fh < 2) return;
    float topf = clamp01(av_scroll / (float)fh), botf = clamp01(((float)maxs - av_scroll) / (float)fh);
    for (int k = 0; k < 2; k++) { float f = k ? botf : topf; if (f <= 0.01f) continue;
        for (int i = 0; i < fh; i++) { int yy = k ? box.bottom - 1 - i : box.top + i; float a = 1.0f - (float)i / (float)fh; uint32_t *q;
            if (yy < s->y0 || yy >= s->y1) continue;
            a = a * a * f; q = s->px + (size_t)yy * s->W;
            for (int xx = imax(box.left, s->x0); xx < imin(box.right, s->x1); xx++) px_over(q + xx, PS_FIELD, a); } }
}
/* how tall the notes are, set in this width: measured once per text, not at every frame of a scroll */
static int ps_notes_h(HDC m, const NoteStyle *ns, int x, int w, int lat) {
    static uint32_t kh; static int kw, kd, kl, val; uint32_t h = 2166136261u;
    EnterCriticalSection(&g_cs); for (const wchar_t *q = g_notes; q && *q; q++) h = (h ^ (uint32_t)*q) * 16777619u; LeaveCriticalSection(&g_cs);
    if (val > 0 && h == kh && w == kw && g_dpi == kd && lat == kl) return val;
    val = notes_text(m, NULL, ns, x, 0, w, 1); kh = h; kw = w; kd = g_dpi; kl = lat; return val;
}
/* the panel is as tall as its notes - up to the whole column, and from there on they scroll */
static void ps_notes(HDC m, void *G, Surf *s, const View *v) {
    RECT n = L.notes, b = L.ntext, in; int bw = b.right - b.left, full = b.bottom - b.top, want, lat = 1;
    NoteStyle ns = { ps_f_nt, ps_f_body, CR(PS_SIGN), CR(PS_INK), S(12), S(7), S(10), S(16), ps_note_tick };
    if (full < S(30) || bw < S(80)) { ps_panel(G, s, n); ps_head(m, G, n, L"Patch Notes"); return; }
    if (v->empty) want = v->loading ? S(92) : S(72);
    else { EnterCriticalSection(&g_cs); lat = ps_latin(g_notes); LeaveCriticalSection(&g_cs);
        if (!lat) { ns.title = ps_f_nt_fb; ns.body = ps_f_body_fb; }
        gflush(G); want = ps_notes_h(m, &ns, b.left, bw, lat) + S(2); }
    if (want > full) want = full; if (want < S(40)) want = S(40);
    b.bottom = b.top + want; n.bottom = b.bottom + (L.notes.bottom - L.ntext.bottom);
    ps_panel(G, s, n); in = ps_inner(n); ps_head(m, G, n, L"Patch Notes");
    if (v->ver) { wchar_t t[40]; swprintf(t, 40, L"v%d", v->ver); text(m, ps_f_small, CR(PS_DIM), n.left, n.top, n.right - n.left - S(14), S(42), t, DT_RIGHT | DT_VCENTER | DT_SINGLELINE); }
    if (v->empty) {                                                      /* nothing to read: say so, or - while the server hasn't answered yet - show where the text will be */
        if (v->loading) { static const int wd[4] = { 46, 82, 66, 74 }; for (int i = 0; i < 4; i++) g_rect(G, (float)b.left, (float)(b.top + S(4) + i * S(24)), (float)bw * (float)wd[i] / 100.0f, i ? SF(9) : SF(13), AC(1, i ? 0x303033 : PS_SHEET)); }
        else { gflush(G);
            text(m, ps_f_row, CR(PS_SIGN), b.left, b.top + S(6), bw, S(22), L"No patch notes yet", DT_CENTER | DT_SINGLELINE);
            text(m, ps_f_small, CR(PS_DIM), b.left, b.top + S(32), bw, S(36), L"They show up here with the next update.", DT_CENTER | DT_WORDBREAK); }
        return; }
    {   int maxs = notes_box(m, G, &ns, b), pos, len;
        gflush(G); ps_melt(s, b, maxs, S(22));
        if (notes_thumb(maxs, b.top, want, S(28), &pos, &len)) g_rect(G, (float)(in.right - S(8)), (float)pos, SF(3), (float)len, AC(0.22f + 0.50f * av_thumb, PS_SIGN)); }
}

/* ---- the server panel: is it up, how many lobbies, how many in matches, where things stand. It is as tall as what it says;
 * when the server has a picture of its own, that stands on top (as the game's News panel shows one) */
static void ps_server(HDC m, void *G, Surf *s, const View *v) {
    RECT p = L.server, in; int iw = p.right - p.left - S(16), x0 = p.left + S(8) + S(14), x1 = p.right - S(8) - S(14), w = x1 - x0, half = w / 2, colh = p.bottom - p.top;
    int fixed = S(42) + S(12) + S(30) + S(70) + S(12) + S(12) + S(8), ban_h = iw * 10 / 38, lh, need, room, lines, y; TEXTMETRICW tm; const uint32_t *ban;
    HFONT f = ps_latin(v->status) ? ps_f_small : ps_f_small_fb; uint32_t sc = v->conn ? PS_WARN : v->on ? PS_GOOD : PS_OFFL; static const wchar_t *lbl[2] = { L"LOBBIES OPEN", L"IN MATCHES" };
    gflush(G); SelectObject(m, f); GetTextMetricsW(m, &tm); lh = tm.tmHeight > 0 ? tm.tmHeight : S(16);
    need = (text_h(m, f, v->status, w) + lh - 1) / lh; if (need < 1) need = 1;
    ban = colh >= fixed + ban_h + 3 * lh ? banner_px(iw, ban_h) : NULL; if (!ban) ban_h = 0;
    room = (colh - fixed - ban_h) / lh; lines = need < room ? need : room; if (lines < 1) lines = 1;
    p.bottom = imin(L.server.bottom, p.top + fixed + ban_h + lines * lh);
    ps_panel(G, s, p); ps_head(m, G, p, L"Server"); in = ps_inner(p); y = in.top;
    if (ban) { gflush(G); for (int yy = imax(in.top, s->y0); yy < imin(in.top + ban_h, s->y1); yy++) for (int xx = imax(in.left, s->x0); xx < imin(in.left + iw, s->x1); xx++) s->px[(size_t)yy * s->W + xx] = 0xFF000000u | (ban[(size_t)(yy - in.top) * iw + (xx - in.left)] & 0xFFFFFF);
        y += ban_h; }
    y += S(12);
    g_disc(G, (float)x0 + SF(5), (float)y + SF(9), SF(4.5f), AC(1, sc)); gflush(G);
    text_sp(m, ps_f_btn, CR(PS_SIGN), x0 + S(17), y, w - S(17), S(18), v->srv, DT_SINGLELINE | DT_VCENTER, S(1));
    y += S(30);
    for (int i = 0; i < 2; i++) { int tx = x0 + i * half, known = v->num[i][0] != 0x2014;
        ps_tile_bar(G, tx, y, S(54));
        if (known) type_line(G, ps_xb, 800, 0, SF(36), v->num[i], 0, (float)(tx + S(13)), (float)y + SF(17), 0, AC(1, PS_SIGN), AC(1, PS_SIGN));
        else g_rect(G, (float)(tx + S(13)), (float)y + SF(15), SF(20), SF(4), AC(0.35f, PS_SIGN));      /* (not known yet: a quiet dash) */
        gflush(G); text_sp(m, ps_f_lbl, CR(PS_DIM), tx + S(13), y + S(38), half - S(16), S(16), lbl[i], DT_SINGLELINE | DT_VCENTER | DT_END_ELLIPSIS, S(1)); }
    y += S(70);
    {   RECT rc = { x0, y + S(12), x1, y + S(12) + lines * lh };          /* where things stand, in a sentence */
        g_rect(G, (float)x0, (float)y, (float)w, ps_px(), AC(0.14f, PS_SIGN)); gflush(G);
        SelectObject(m, f); SetBkMode(m, TRANSPARENT); SetTextColor(m, CR(PS_INK)); DrawTextW(m, v->status, -1, &rc, DT_WORDBREAK | DT_EDITCONTROL | DT_END_ELLIPSIS | DT_NOPREFIX); }
}
static void ps_paint(HDC m, void *G, Surf *s, const RECT *clip) {
    View v; view_get(&v);
    if (hits(&L.part[0], clip)) { ps_title(m, G); ps_winbtn(G, L.gear, HOT_GEAR, 0); ps_winbtn(G, L.bmin, HOT_MIN, 1); ps_winbtn(G, L.bclose, HOT_CLOSE, 2); }
    if (hits(&L.part[1], clip)) ps_stage(m, G, &v);
    if (hits(&L.part[2], clip)) ps_notes(m, G, s, &v);
    if (hits(&L.part[3], clip)) ps_server(m, G, s, &v);
    if (hits(&L.part[4], clip)) ps_bottom(m, G, &v);
}

/* ---- Settings: a sheet as the game's own screens, rows with "< On >" as in the game's Settings, the game's back button */
static void ps_select(void *G, RECT r, float on, int id) {              /* the game's way of choosing: an arrow at each end, the value between them */
    uint32_t c = ps_cell(G, r, id, 1, PS_SHEET); float x = (float)r.left, y = (float)r.top, w = (float)(r.right - r.left), h = (float)(r.bottom - r.top), cy = y + h * 0.5f, k = SF(5);
    { GpPointF a[3] = { { x + SF(18), cy - k }, { x + SF(18), cy + k }, { x + SF(10), cy } }, b[3] = { { x + w - SF(18), cy - k }, { x + w - SF(18), cy + k }, { x + w - SF(10), cy } }; g_poly(G, a, 3, AC(1, c)); g_poly(G, b, 3, AC(1, c)); }
    if (on < 0.99f) type_line(G, ps_semi, 600, 0, SF(14), L"Off", 0, x + w * 0.5f, cy, 1, AC(1 - on, c), AC(1 - on, c));
    if (on > 0.01f) type_line(G, ps_semi, 600, 0, SF(14), L"On", 0, x + w * 0.5f, cy, 1, AC(on, c), AC(on, c));
    ps_focus(G, x, y, w, h, av_foc[id], PS_SIGN);
}
static void ps_pick(void *G, RECT r, int i) {                            /* a look in the picker: its small sign, square; the one in use has a light frame */
    float sel = av_sel[i], hot = av_hot[HOT_THEME + i], foc = av_foc[HOT_THEME + i], x = (float)r.left, y = (float)r.top, w = (float)(r.right - r.left);
    GdipSetClipRectI(G, r.left, r.top, r.right - r.left, r.bottom - r.top, 0); THEMES[i].skin->chip(G, r); GdipResetClip(G);
    g_rr_line(G, x + ps_px() * 0.5f, y + ps_px() * 0.5f, w - ps_px(), w - ps_px(), 0, AC(0.25f + 0.35f * hot, PS_SIGN), ps_px());
    if (sel > 0.01f) g_rr_line(G, x - SF(3), y - SF(3), w + SF(6), w + SF(6), 0, AC(sel, PS_SIGN), SF(2));
    if (foc > 0.01f) g_rr_line(G, x - SF(6.5f), y - SF(6.5f), w + SF(13), w + SF(13), 0, AC(0.75f * foc, PS_DIM), SF(1.5f));
}
static void ps_settings(HDC m, void *G, Surf *s) {
    RECT c = L.set; float x = (float)c.left, y = (float)c.top, w = (float)(c.right - c.left), h = (float)(c.bottom - c.top);
    int lx = c.left + S(24), rw = c.right - c.left - S(48), top = c.top + S(64), row = L.srow; View v; view_get(&v); (void)s;
    g_rect(G, x, y, w, h, AC(1, PS_FIELD)); g_rect(G, x, y, w, (float)S(64), AC(1, PS_SHEET));
    ps_tile_bar(G, lx, c.top + S(20), S(24));
    type_line(G, ps_xb, 800, 0, SF(22), L"SETTINGS", SF(0.5f), (float)(lx + S(14)), (float)(c.top + S(32)), 0, AC(1, PS_SIGN), AC(1, PS_SIGN));
    { uint32_t ic = ps_cell(G, L.sclose, HOT_SCLOSE, 1, PS_FIELD); ps_sign(G, 1, (float)(L.sclose.left + L.sclose.right) * 0.5f, (float)(L.sclose.top + L.sclose.bottom) * 0.5f, (float)(L.sclose.right - L.sclose.left), ic, 1.0f);
      ps_focus(G, (float)L.sclose.left, (float)L.sclose.top, (float)(L.sclose.right - L.sclose.left), (float)(L.sclose.bottom - L.sclose.top), av_foc[HOT_SCLOSE], PS_SIGN); }
    for (int i = 1; i <= 5; i++) g_rect(G, (float)lx, (float)(top + i * row), (float)rw, ps_px(), AC(0.12f, PS_SIGN));
    gflush(G);
    for (int i = 0; i < 2; i++) { int ty = top + i * row, tw = L.tog[i].left - S(20) - lx;
        text(m, ps_f_row, CR(PS_SIGN), lx, ty + S(13), tw, S(22), SET_T[i], DT_SINGLELINE | DT_END_ELLIPSIS);
        text(m, ps_f_small, CR(PS_DIM), lx, ty + S(35), tw, S(32), SET_S[i], DT_WORDBREAK | DT_END_ELLIPSIS | DT_EDITCONTROL);
        ps_select(G, L.tog[i], av_tog[i], i ? HOT_TOG2 : HOT_TOG1); gflush(G); }
    {   int ty = top + 2 * row, tw = L.sw[0].left - S(20) - lx, show = theme_shown(); wchar_t line[96]; swprintf(line, 96, L"%ls  \x2022  %ls", THEMES[show].name, THEMES[show].about);
        text(m, ps_f_row, CR(PS_SIGN), lx, ty + S(13), tw, S(22), L"Theme", DT_SINGLELINE);
        text(m, ps_f_small, CR(PS_DIM), lx, ty + S(35), tw, S(32), line, DT_WORDBREAK | DT_END_ELLIPSIS | DT_EDITCONTROL);
        for (int i = 0; i < NTHEMES; i++) ps_pick(G, L.sw[i], i); gflush(G); }
    {   int ty = top + 3 * row, tw = L.sfolder.left - S(20) - lx;
        text(m, ps_f_row, CR(PS_SIGN), lx, ty + S(13), tw, S(22), L"Game folder", DT_SINGLELINE);
        text(m, ps_latin(g_game) ? ps_f_small : ps_f_small_fb, CR(PS_DIM), lx, ty + S(35), tw, S(18), g_game, DT_SINGLELINE | DT_PATH_ELLIPSIS);
        ps_button(m, G, L.sfolder, L"OPEN", v.have_dir, HOT_SFOLDER, 0); gflush(G); }
    {   int ty = top + 4 * row, tw = L.sunin.left - S(20) - lx;
        text(m, ps_f_row, CR(PS_SIGN), lx, ty + S(13), tw, S(22), L"Uninstall the game", DT_SINGLELINE);
        text(m, ps_f_small, CR(PS_DIM), lx, ty + S(35), tw, S(32), v.unin_sub, DT_WORDBREAK | DT_END_ELLIPSIS | DT_EDITCONTROL);
        ps_button(m, G, L.sunin, L"UNINSTALL", v.can_unin, HOT_SUNIN, 1); gflush(G); }
    text(m, ps_f_small, CR(PS_FAINT), lx, c.bottom - S(31), rw, S(18), v.foot, DT_SINGLELINE | DT_END_ELLIPSIS);
}

/* ---- per frame: only what has to move - the download bar fills, the busy sign turns */
static void ps_fx(HDC m, Surf *s, float fade) {
    void *G = NULL;
    ps_live_fx(s, fade);
    if (!g_fx_dyn) return;
    if (ps_bar_on && av_prog > 0.0005f) { int fw = (int)((float)(ps_bar.right - ps_bar.left) * av_prog + 0.5f); if (fw < 1) fw = 1;
        sf_fill(s, ps_bar.left, ps_bar.top, fw, ps_bar.bottom - ps_bar.top, PS_SIGN, 1.0f); }
    if (ps_busy_on) { G = graphics_on(m);
        if (spinning()) { g_ring(G, ps_ic_x, ps_ic_y, SF(9), (ps_ic_col & 0xFFFFFF) | 0x40000000, SF(3)); g_arc(G, ps_ic_x, ps_ic_y, SF(9), g_spin, 100, ps_ic_col, SF(3), 0); }
        else draw_update_arrow(G, ps_ic_x, ps_ic_y, SF(9), 0, ps_ic_col); }
    if (G) { gflush(G); GdipDeleteGraphics(G); }
}
/* this look as a small sign: the game's logo on its navy */
static void ps_chip(void *G, RECT r) {
    if (look_pic(G, r, T_PSO)) return;      /* build 39: a piece of this look's own picture; below, the sign of the builds before, if the picture is not there */
    int w = r.right - r.left, h = r.bottom - r.top, d = w * 20 / 28;
    g_rect(G, (float)r.left, (float)r.top, (float)w, (float)h, AC(1, PS_ACC));
    EnterCriticalSection(&g_imgcs); if (g_logo) GdipDrawImageRectRectI(G, g_logo, r.left + (w - d) / 2, r.top + (h - d) / 2, d, d, 0, 0, 128, 128, 2, NULL, NULL, NULL); LeaveCriticalSection(&g_imgcs);
}
static const Skin SK_PSO = { ps_fonts, ps_layout, ps_backdrop, ps_paint, ps_settings, ps_fx, ps_chip, 30.0f, 0 };
