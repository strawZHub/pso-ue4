/* th_nebula.h - build 35, the look "Nebula": the ball is a planet.
 * Floodlight's arrangement - title bar, picture panel, play bar, patch notes beside the server card - and in the picture
 * panel a scene that is made anew for every frame: gas that flows, stars at three depths that shift against the mouse, a
 * football that turns as a dark planet with its seams as lines of light, a ring of plasma around it, a star behind its
 * edge, comets. The launcher's state drives the scene (the ring fills with the download, a line of light scans the ball
 * while files are checked, the ball burns while the game runs, goes cold when the server can't be reached, red on an
 * error). The controls and the type in front of it stay plain: dark glass panels with one hairline, white letters, one
 * violet. What is special about them is light, not ornament: plasma in the main button, a light on its edge, the mouse's
 * light on the panels' edges, a ring of light through the window when the button is pressed. */
enum { NB_INK = 0xF4F3FA, NB_DIM = 0xA9A6B9, NB_LBL = 0x878499, NB_FAINT = 0x5B586B, NB_BODY = 0xC8C6D5,      /* text; second lines; small labels; what can't be used; the notes */
       NB_ACC = 0x8358FF, NB_MARK = 0x7B5FE0,                                                                  /* the one violet; the same, quieter, for small marks */
       NB_GOOD = 0x5CF2A6, NB_WARN = 0xFFCB6B, NB_BAD = 0xFF5C7A };                                            /* fine / wait / not fine */
#define NB_R SF(6)                                                        /* the one radius of panels; small things take NB_R2 */
#define NB_R2 SF(4)
static HFONT nb_f_lbl, nb_f_val, nb_f_body, nb_f_small, nb_f_h2, nb_f_title, nb_f_name, nb_f_btn;
static const wchar_t *nb_cond = L"Bahnschrift Condensed", *nb_semi = L"Bahnschrift SemiCondensed";
static void nb_fonts(void) {
    static int looked; HFONT *all[] = { &nb_f_lbl, &nb_f_val, &nb_f_body, &nb_f_small, &nb_f_h2, &nb_f_title, &nb_f_name, &nb_f_btn };
    if (!looked) { looked = 1; nb_cond = font_pick(L"Bahnschrift Condensed", L"Arial Narrow", f_disp(1)); nb_semi = font_pick(L"Bahnschrift SemiCondensed", L"Bahnschrift", F_BODY); }
    for (unsigned i = 0; i < sizeof all / sizeof *all; i++) if (*all[i]) DeleteObject(*all[i]);
    nb_f_lbl = mkfont(11, g_fonts_ok ? 500 : 700, f_disp(0)); nb_f_title = mkfont(12, 700, f_disp(1)); nb_f_h2 = mkfont(17, 700, f_disp(1)); nb_f_btn = mkfont(12, 700, f_disp(1));
    nb_f_val = mkfont(21, 600, nb_semi); nb_f_body = mkfont(14, 400, F_BODY); nb_f_small = mkfont(12, 400, F_BODY); nb_f_name = mkfont(15, 600, F_BODY);
}
static void nb_layout(void) {
    int gap = S(12), acth = S(92), rw = L.W * 27 / 100;
    if (rw < S(318)) rw = S(318); if (rw > S(400)) rw = S(400);
    L.M = S(20); L.tb = S(54); L.ipad = S(32);
    int heroH = (L.W - 2 * L.M) / 4, maxH = L.H - L.tb - gap - acth - gap - S(196) - L.M;
    if (heroH > maxH) heroH = maxH; if (heroH > S(360)) heroH = S(360); if (heroH < S(150)) heroH = S(150);
    SetRect(&L.hero, L.M, L.tb, L.W - L.M, L.tb + heroH);
    SetRect(&L.act, L.M, L.hero.bottom + gap, L.W - L.M, L.hero.bottom + gap + acth);
    SetRect(&L.play, L.act.left + S(14), L.act.top + S(14), L.act.left + S(14) + S(210), L.act.bottom - S(14));
    SetRect(&L.title, L.M, S(11), L.M + S(240), S(43));
    { int lg = S(22), ty = (L.title.top + L.title.bottom - lg) / 2; SetRect(&L.logo, L.M + S(2), ty, L.M + S(2) + lg, ty + lg); }
    { int bw = S(36), bh = S(30), by = S(12), x = L.W - L.M; SetRect(&L.bclose, x - bw, by, x, by + bh); SetRect(&L.bmin, x - 2 * bw - S(4), by, x - bw - S(4), by + bh); SetRect(&L.gear, x - 3 * bw - S(8), by, x - 2 * bw - S(8), by + bh); }
    { int r = L.act.right - S(262) - S(24), w = S(88), hh = S(30), y = L.act.top + (acth - hh) / 2; SetRect(&L.change, r - w, y, r, y + hh); }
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
static float nb_px(void) { float l = floorf(DP + 0.25f); return l < 1 ? 1 : l; }      /* a hairline on this screen */
static void *nb_slab_path(float x, float y, float w, float h, float r, float c) {      /* the main button's shape: a box with round corners whose lower right corner is cut off */
    void *p; float d = 2 * r; GdipCreatePath(0, &p);
    GdipAddPathArc(p, x, y, d, d, 180, 90); GdipAddPathArc(p, x + w - d, y, d, d, 270, 90); GdipAddPathLine(p, x + w, y + r, x + w, y + h - c); GdipAddPathLine(p, x + w, y + h - c, x + w - c, y + h); GdipAddPathArc(p, x, y + h - d, d, d, 90, 90);
    GdipClosePathFigure(p); return p;
}
/* the place d pixels along that shape's edge (clockwise, from its upper left corner; the round corners taken as sharp), and how long the edge is */
static float nb_perim(float w, float h, float c) { return 2 * w + 2 * h - 2 * c + 1.4142136f * c; }
static void nb_edge_at(float x, float y, float w, float h, float c, float d, float *ox, float *oy) {
    float q = 1.4142136f * c, P = nb_perim(w, h, c), t;
    d = fmodf(d, P); if (d < 0) d += P;
    if (d < w) { *ox = x + d; *oy = y; return; } d -= w;
    if (d < h - c) { *ox = x + w; *oy = y + d; return; } d -= h - c;
    if (d < q) { t = d * 0.70710678f; *ox = x + w - t; *oy = y + h - c + t; return; } d -= q;
    if (d < w - c) { *ox = x + w - c - d; *oy = y + h; return; } d -= w - c;
    *ox = x; *oy = y + h - d;
}
static void nb_mark(void *G, float x, float y, float h) { g_rect(G, x, y, SF(3), h, AC(1, NB_MARK)); }      /* the small flat bar in front of a heading */
static void nb_sep(void *G, float x, float y, float h) { g_rect(G, floorf(x), y, nb_px(), h, AC(0.085f, 0xFFFFFF)); }      /* between two things: a hairline */
static void nb_rule(void *G, float x, float y, float w) { g_rect(G, x, y, w, nb_px(), AC(0.065f, 0xFFFFFF)); }      /* a line across a panel */
static void nb_hfade(void *G, float x, float y, float w, float h, DWORD left, DWORD right) {
    void *b; GpPointF a = { x - 0.5f, 0 }, z = { x + w + 0.5f, 0 }; if (w <= 0 || h <= 0) return;
    GdipCreateLineBrush(&a, &z, left, right, 3, &b); GdipFillRectangle(G, b, x, y, w, h); GdipDeleteBrush(b);
}
static void nb_focus(void *G, float x, float y, float w, float h, float rad, float a) {      /* where the keyboard is */
    if (a > 0.01f) g_rr_line(G, x - SF(3.5f), y - SF(3.5f), w + SF(7), h + SF(7), rad + SF(3.5f), AC(0.92f * a, 0xFFFFFF), SF(2));
}
static void nb_panel(Surf *s, RECT r) {                                  /* a panel of dark glass: the wall's stars show faintly through it; one hairline, a soft shadow */
    float x = (float)r.left, y = (float)r.top, w = (float)(r.right - r.left), h = (float)(r.bottom - r.top);
    sf_rr_soft(s, x, y + SF(3), w, h, NB_R, SF(12), 0x000000, 0.5f, 0, 0);
    sf_rr_g(s, x, y, w, h, NB_R, 0x14131D, 0x0C0B12, 0.80f, 0.86f, 0);
    sf_rr_line(s, x, y, w, h, NB_R, nb_px(), 0xFFFFFF, 0.105f, 0.04f);
}

/* ---- line icons, one family: thin lines, square ends, sharp corners, drawn for a box of 16 design pixels (k makes them bigger) */
enum { NB_I_GEAR, NB_I_MIN, NB_I_CLOSE, NB_I_PLAY, NB_I_DOWN, NB_I_REFRESH, NB_I_FOLDER, NB_I_USER, NB_I_NOTE };
static void *nb_pen(DWORD argb, float lw) { void *pen; GdipCreatePen1(argb, lw, 2, &pen); GdipSetPenStartCap(pen, 1); GdipSetPenEndCap(pen, 1); GdipSetPenLineJoin(pen, 0); GdipSetPenMiterLimit(pen, 4.0f); return pen; }
static void nb_lines(void *G, void *pen, const GpPointF *pt, int n) {     /* a line through points, left open */
    void *p; GdipCreatePath(0, &p); for (int i = 0; i + 1 < n; i++) GdipAddPathLine(p, pt[i].X, pt[i].Y, pt[i + 1].X, pt[i + 1].Y); GdipDrawPath(G, pen, p); GdipDeletePath(p);
}
static void nb_boxl(void *G, void *pen, float x, float y, float w, float h) { void *p; GdipCreatePath(0, &p); GdipAddPathRectangle(p, x, y, w, h); GdipDrawPath(G, pen, p); GdipDeletePath(p); }
static void nb_icon(void *G, int kind, float cx, float cy, float k, DWORD c, float lw) {
    float u = DP * k; void *pen = nb_pen(c, lw), *p;
    switch (kind) {
    case NB_I_MIN: GdipDrawLine(G, pen, cx - 4.6f * u, cy, cx + 4.6f * u, cy); break;
    case NB_I_CLOSE: GdipDrawLine(G, pen, cx - 4.0f * u, cy - 4.0f * u, cx + 4.0f * u, cy + 4.0f * u); GdipDrawLine(G, pen, cx - 4.0f * u, cy + 4.0f * u, cx + 4.0f * u, cy - 4.0f * u); break;
    case NB_I_GEAR: {                                                    /* settings: two rails, a square slider on each */
        float y1 = cy - 3.3f * u, y2 = cy + 3.3f * u, k1 = cx + 2.4f * u, k2 = cx - 2.6f * u, q = 2.0f * u;
        GdipDrawLine(G, pen, cx - 6.2f * u, y1, k1 - q - 0.9f * u, y1); GdipDrawLine(G, pen, k1 + q + 0.9f * u, y1, cx + 6.2f * u, y1);
        GdipDrawLine(G, pen, cx - 6.2f * u, y2, k2 - q - 0.9f * u, y2); GdipDrawLine(G, pen, k2 + q + 0.9f * u, y2, cx + 6.2f * u, y2);
        nb_boxl(G, pen, k1 - q, y1 - q, 2 * q, 2 * q); nb_boxl(G, pen, k2 - q, y2 - q, 2 * q, 2 * q); } break;
    case NB_I_PLAY: { GpPointF pt[3] = { { cx - 4.2f * u, cy - 6.6f * u }, { cx - 4.2f * u, cy + 6.6f * u }, { cx + 7.0f * u, cy } }; g_poly(G, pt, 3, c); } break;
    case NB_I_DOWN: { GpPointF pt[3] = { { cx - 4.6f * u, cy - 1.8f * u }, { cx, cy + 2.8f * u }, { cx + 4.6f * u, cy - 1.8f * u } };
        GdipDrawLine(G, pen, cx, cy - 6.8f * u, cx, cy + 1.8f * u); nb_lines(G, pen, pt, 3);
        GdipDrawLine(G, pen, cx - 6.0f * u, cy + 6.6f * u, cx + 6.0f * u, cy + 6.6f * u); } break;
    case NB_I_REFRESH: { float r = 6.0f * u, a = 320.0f * 3.14159265f / 180.0f, ex = cx + r * cosf(a), ey = cy + r * sinf(a), tx = sinf(a), ty = -cosf(a), q = 0.72f, hl = 4.0f * u;
        GpPointF pt[3] = { { ex + (tx * cosf(q) - ty * sinf(q)) * hl, ey + (tx * sinf(q) + ty * cosf(q)) * hl }, { ex, ey }, { ex + (tx * cosf(-q) - ty * sinf(-q)) * hl, ey + (tx * sinf(-q) + ty * cosf(-q)) * hl } };
        GdipDrawArc(G, pen, cx - r, cy - r, 2 * r, 2 * r, 20.0f, 300.0f); nb_lines(G, pen, pt, 3); } break;
    case NB_I_FOLDER: { GpPointF pt[6] = { { cx - 6.2f * u, cy - 4.6f * u }, { cx - 2.2f * u, cy - 4.6f * u }, { cx - 0.6f * u, cy - 2.4f * u }, { cx + 6.2f * u, cy - 2.4f * u }, { cx + 6.2f * u, cy + 4.8f * u }, { cx - 6.2f * u, cy + 4.8f * u } };
        GdipCreatePath(0, &p); GdipAddPathPolygon(p, pt, 6); GdipDrawPath(G, pen, p); GdipDeletePath(p); } break;
    case NB_I_USER: nb_boxl(G, pen, cx - 2.7f * u, cy - 5.8f * u, 5.4f * u, 5.4f * u);
        { GpPointF pt[4] = { { cx - 5.8f * u, cy + 6.0f * u }, { cx - 5.8f * u, cy + 2.6f * u }, { cx + 5.8f * u, cy + 2.6f * u }, { cx + 5.8f * u, cy + 6.0f * u } }; nb_lines(G, pen, pt, 4); } break;
    case NB_I_NOTE: { GpPointF pt[5] = { { cx - 5.2f * u, cy - 6.8f * u }, { cx + 2.0f * u, cy - 6.8f * u }, { cx + 5.2f * u, cy - 3.6f * u }, { cx + 5.2f * u, cy + 6.8f * u }, { cx - 5.2f * u, cy + 6.8f * u } };
        GdipCreatePath(0, &p); GdipAddPathPolygon(p, pt, 5); GdipDrawPath(G, pen, p); GdipDeletePath(p);
        for (int i = 0; i < 3; i++) GdipDrawLine(G, pen, cx - 2.4f * u, cy - 1.6f * u + 2.9f * u * (float)i, cx + (i == 2 ? 0.2f : 2.4f) * u, cy - 1.6f * u + 2.9f * u * (float)i); } break;
    }
    GdipDeletePen(pen);
}

/* ---- the picture, made anew for every frame: deep space with gas that flows, stars at three depths, and a football that is
   a planet - a dark ball that turns, its seams lines of light, a ring of plasma around it, a star just behind its edge.
   Everything is built from tables made once (two soft noises, the ball's seams) or once per window size (what every pixel
   of the ball and of the ring is), so a frame is a few lookups per pixel. */
typedef struct { float x, y, r, ph, sp, b; uint32_t rgb; int layer; } NbStar;
enum { NB_NSTAR = 900, NB_NPART = 96, NB_NTRAIL = 56, NB_OCT = 512 };
static NbStar nb_st[NB_NSTAR]; static int nb_nst;
static uint8_t *nb_n1, *nb_n2; static uint16_t *nb_oct;                  /* two noises, 256 x 256, that repeat; the ball's skin (seam light, and which patches are the five-sided ones) */
static int nb_art_on, nb_hello_on, nb_hello_x, nb_hello_y, nb_hello_w, nb_ready;
static RECT nb_hr, nb_tb, nb_er; static float nb_bx, nb_by, nb_rb;              /* the picture's box, the box of the words on it; the ball: middle and radius */
static uint32_t *nb_gas, *nb_grow; static uint8_t *nb_env; static int nb_gw, nb_gh, *nb_rx;      /* the gas at half size (ten bits a colour), how much of it each place lets through; per row: from .. to */
typedef struct { float nz; uint8_t lit, rim, cov, cor; } NbBall;         /* a pixel of the ball: how far it faces us, how lit, how near the edge, how much of it is ball, the glow outside */
static NbBall *nb_bt; static int nb_bw, nb_bh, nb_bx0, nb_by0;
typedef struct { uint16_t th; uint8_t rad, a; } NbRing;                  /* a pixel of the ring: where round it, how far out, how much shows */
static NbRing *nb_rt; static int nb_rw, nb_rh, nb_rgx0, nb_rgy0; static uint8_t nb_prof[256], nb_rpal[256][3];
static const float NB_RK = 0.27f, NB_RPSI = -0.30f, NB_RHO0 = 1.32f, NB_RHO1 = 2.28f;      /* the ring: how flat we see it, how it leans, from .. to (in ball radii) */
/* the clocks (they stand still with Animations off) and what the launcher's state makes of the scene, eased */
typedef struct { float ring, rspd, cor, seam, flow, scan, ign, cold, err, pulse, fill; } NbP;
static NbP nb_p; static int nb_p_ok; static double nb_ts, nb_tstar, nb_spin, nb_ringa, nb_orb, nb_plt, nb_last_amb, nb_last_now = -1;
static double g_cost;                                                    /* (the launcher's own measure of what a frame costs; it is defined further down) */
static float nb_mx, nb_my, nb_min; static struct { float x, y; double t; } nb_trail[NB_NTRAIL]; static int nb_trail_n;

static float nb_vnw(float x, float y, int per, int seed) {              /* soft noise that comes round again after per steps */
    int xi = (int)floorf(x), yi = (int)floorf(y), x0 = ((xi % per) + per) % per, x1 = (x0 + 1) % per, y0 = ((yi % per) + per) % per, y1 = (y0 + 1) % per; float fx = x - (float)xi, fy = y - (float)yi, a, b, c, d;
    fx = fx * fx * (3 - 2 * fx); fy = fy * fy * (3 - 2 * fy);
    a = sc_hash(x0 + seed * 131, y0 + seed * 17); b = sc_hash(x1 + seed * 131, y0 + seed * 17); c = sc_hash(x0 + seed * 131, y1 + seed * 17); d = sc_hash(x1 + seed * 131, y1 + seed * 17);
    return a + (b - a) * fx + (c - a) * fy + (a - b - c + d) * fx * fy;
}
static void nb_tables(void) {                                            /* once */
    if (nb_n1) return;
    nb_n1 = malloc(65536); nb_n2 = malloc(65536); nb_oct = malloc(sizeof(uint16_t) * NB_OCT * NB_OCT);
    if (!nb_n1 || !nb_n2 || !nb_oct) { free(nb_n1); free(nb_n2); free(nb_oct); nb_n1 = nb_n2 = NULL; nb_oct = NULL; return; }
    for (int k = 0; k < 2; k++) { uint8_t *o = k ? nb_n2 : nb_n1;
        for (int y = 0; y < 256; y++) for (int x = 0; x < 256; x++) { float v = 0, amp = 0.5f, n = 0; int per = 4;
            for (int q = 0; q < 5; q++) { v += amp * nb_vnw((float)(x * per) / 256.0f, (float)(y * per) / 256.0f, per, 7 + k * 40 + q); n += amp; amp *= 0.5f; per *= 2; }
            v = (v / n - 0.5f) * 1.38f + 0.5f; o[y << 8 | x] = (uint8_t)(clamp01(v) * 255.0f + 0.5f); } }
    {   /* a football's patches are the faces of a solid: twelve five-sided ones where the corners of a twenty-sider point, twenty six-sided ones on its faces */
        float c[32][3], hh[32]; int n = 0; const float ph = 1.6180340f, ip = 0.6180340f;
        for (int a = -1; a <= 1; a += 2) for (int b = -1; b <= 1; b += 2) { float v[3][3] = { { 0, (float)a, (float)b * ph }, { (float)a, (float)b * ph, 0 }, { (float)b * ph, 0, (float)a } };
            for (int k = 0; k < 3; k++) { float l = sqrtf(v[k][0] * v[k][0] + v[k][1] * v[k][1] + v[k][2] * v[k][2]); c[n][0] = v[k][0] / l; c[n][1] = v[k][1] / l; c[n][2] = v[k][2] / l; hh[n++] = 1.0f / 1.0265f; } }
        for (int a = -1; a <= 1; a += 2) for (int b = -1; b <= 1; b += 2) { float v[5][3] = { { (float)a * ip, 0, (float)b * ph }, { 0, (float)b * ph, (float)a * ip }, { (float)b * ph, (float)a * ip, 0 }, { 1, (float)a, (float)b }, { -1, (float)a, (float)b } };
            for (int k = 0; k < 5; k++) { float l = sqrtf(v[k][0] * v[k][0] + v[k][1] * v[k][1] + v[k][2] * v[k][2]); c[n][0] = v[k][0] / l; c[n][1] = v[k][1] / l; c[n][2] = v[k][2] / l; hh[n++] = 1.0f; } }
        for (int j = 0; j < NB_OCT; j++) for (int i = 0; i < NB_OCT; i++) { float ox = ((float)i + 0.5f) / (float)NB_OCT * 2 - 1, oy = ((float)j + 0.5f) / (float)NB_OCT * 2 - 1, z = 1 - fabsf(ox) - fabsf(oy), x, y, l, q1 = -9, q2 = -9, d, se, gl; int best = 0;
            if (z >= 0) { x = ox; y = oy; } else { x = (1 - fabsf(oy)) * (ox < 0 ? -1.0f : 1.0f); y = (1 - fabsf(ox)) * (oy < 0 ? -1.0f : 1.0f); }
            l = 1.0f / sqrtf(x * x + y * y + z * z); x *= l; y *= l; z *= l;
            for (int k = 0; k < 32; k++) { float q = (c[k][0] * x + c[k][1] * y + c[k][2] * z) * hh[k]; if (q > q1) { q2 = q1; q1 = q; best = k; } else if (q > q2) q2 = q; }
            d = q1 - q2; se = d < 0.0040f ? 1.0f : d < 0.0115f ? 1.0f - (d - 0.0040f) / 0.0075f : 0.0f; gl = 1.0f - d / 0.050f; if (gl > 0 && 0.24f * gl * gl > se) se = 0.24f * gl * gl;
            nb_oct[j * NB_OCT + i] = (uint16_t)((int)(se * 255.0f + 0.5f) | ((best < 12 ? (int)(smooth01(d / 0.024f) * 255.0f) : 0) << 8)); } }
    for (int i = 0; i < 256; i++) { float u = (float)i / 255.0f, e = smooth01(u / 0.10f) * smooth01((1 - u) / 0.16f), bands = 0.50f + 0.50f * sinf(u * 23.0f + 1.0f) * sinf(u * 9.0f), gap = 1.0f - 0.85f * expf(-(u - 0.42f) * (u - 0.42f) / 0.0016f); uint32_t cc;
        nb_prof[i] = (uint8_t)(255.0f * clamp01(e * (0.30f + 0.70f * bands) * gap));      /* (the ring across its width: bands, one dark gap) */
        cc = u < 0.5f ? rgb_mix(0x9B6CFF, 0xFF6ACB, u * 2) : rgb_mix(0xFF6ACB, 0x55E0F0, (u - 0.5f) * 2); nb_rpal[i][0] = (uint8_t)(cc >> 16); nb_rpal[i][1] = (uint8_t)(cc >> 8); nb_rpal[i][2] = (uint8_t)cc; }
}
/* how much of the sky's light a place lets through: little at the left, where the headline stands, none under the words */
static float nb_dark(float wx, float wy) {
    float W = (float)(nb_hr.right - nb_hr.left), H = (float)(nb_hr.bottom - nb_hr.top), u = (wx - (float)nb_hr.left) / W, ev = ((wy - (float)nb_hr.top) / H - 0.5f) * 2.0f;
    float bx = fmaxf(fmaxf((float)nb_tb.left - wx, wx - (float)nb_tb.right), 0), by = fmaxf(fmaxf((float)nb_tb.top - wy, wy - (float)nb_tb.bottom), 0), d = bx > 0 && by > 0 ? sqrtf(bx * bx + by * by) : bx + by;
    float gx = fmaxf((float)(L.gear.left - S(12)) - wx, 0), gy = fmaxf(wy - (float)(L.bclose.bottom + S(2)), 0);      /* (and none round the window's buttons) */
    return (0.20f + 0.80f * smooth01((u - 0.14f) / 0.40f)) * smooth01(d / SF(30)) * (1.0f - 0.22f * ev * ev * ev * ev) * smooth01(sqrtf(gx * gx + gy * gy) / SF(34));
}
static void nb_build(RECT hr, RECT tb) {                                 /* once per window size */
    int hw = hr.right - hr.left, hh = hr.bottom - hr.top; float W = (float)hw, H = (float)hh, rb, cs = cosf(NB_RPSI), sn = sinf(NB_RPSI);
    nb_ready = 0; nb_tables(); if (!nb_n1 || hw < 64 || hh < 48) return;
    nb_hr = hr; nb_tb = tb; rb = nb_rb = floorf(H * 0.50f); nb_bx = (float)hr.left + floorf(W * 0.79f) + 0.5f; nb_by = (float)hr.top + floorf(H * 0.44f) + 0.5f;
    /* (the ball and its ring are not held by the picture's frame: the ball rises over its upper edge into the title bar - not as far right as the window's buttons -, the ring runs out to the window's edge) */
    SetRect(&nb_er, hr.left + 2, imax(S(3), hr.top - S(50)), L.W - 1, imin(L.H - 1, L.act.top > hr.bottom ? L.act.top + S(9) : hr.bottom + S(10)));
    free(nb_gas); free(nb_grow); free(nb_env); free(nb_rx); free(nb_bt); free(nb_rt);
    nb_gw = hw / 2 + 2; nb_gh = hh / 2 + 2; nb_gas = malloc(sizeof(uint32_t) * (size_t)nb_gw * nb_gh); nb_grow = malloc(sizeof(uint32_t) * (size_t)nb_gw); nb_env = malloc((size_t)nb_gw * nb_gh); nb_rx = malloc(sizeof(int) * 2 * (size_t)hh);
    nb_bw = imin((int)(rb * 3.3f), hw); nb_by0 = nb_er.top; nb_bh = nb_er.bottom - nb_by0; nb_bx0 = (int)nb_bx - nb_bw / 2; if (nb_bx0 + nb_bw > nb_er.right) nb_bx0 = nb_er.right - nb_bw; nb_bt = malloc(sizeof(NbBall) * (size_t)nb_bw * nb_bh);
    {   float a = NB_RHO1 * rb, b = a * NB_RK, hx = fabsf(a * cs) + fabsf(b * sn) + 2, hy = fabsf(a * sn) + fabsf(b * cs) + 2; int x0 = imax(hr.left + 1, (int)(nb_bx - hx)), x1 = imin(nb_er.right, (int)(nb_bx + hx) + 1), y0 = imax(nb_er.top, (int)(nb_by - hy)), y1 = imin(nb_er.bottom, (int)(nb_by + hy) + 1);
        nb_rgx0 = x0; nb_rgy0 = y0; nb_rw = x1 - x0; nb_rh = y1 - y0; nb_rt = malloc(sizeof(NbRing) * (size_t)nb_rw * nb_rh); }
    if (!nb_gas || !nb_grow || !nb_env || !nb_rx || !nb_bt || !nb_rt) return;
    for (int y = 0; y < hh; y++) { int in = 1; float R = NB_R, t = y < (int)R ? R - (float)y - 0.5f : y >= hh - (int)R ? (float)y + 0.5f - ((float)hh - R) : -1;      /* (inside the round corners, and not on the hairline) */
        if (t > 0) in = (int)ceilf(R - sqrtf(fmaxf(R * R - t * t, 0))) + 1;
        if (y < 1 || y >= hh - 1) { nb_rx[2 * y] = nb_rx[2 * y + 1] = 0; } else { nb_rx[2 * y] = in; nb_rx[2 * y + 1] = hw - in; } }
    for (int j = 0; j < nb_gh; j++) for (int i = 0; i < nb_gw; i++) { float wx = (float)hr.left + (float)i * 2.0f, wy = (float)hr.top + (float)j * 2.0f, u = (wx - (float)hr.left) / W, v = (wy - (float)hr.top) / H, a, b, e;      /* where the gas gathers: round the ball, and in an arm that reaches up and left */
        a = (u - 0.78f) / 0.30f; b = (v - 0.45f) / 0.80f; e = 0.26f + 0.74f * expf(-a * a - b * b); a = (u - 0.58f) / 0.16f; b = (v - 0.10f) / 0.40f; e += 0.40f * expf(-a * a - b * b);
        nb_env[(size_t)j * nb_gw + i] = (uint8_t)(255.0f * clamp01(e) * nb_dark(wx, wy) * smooth01((wx - (float)tb.right + SF(40)) / (0.16f * W))); }      /* (and none of it over the words) */
    {   const float Lx = 0.640f, Ly = -0.520f, Lz = -0.566f;             /* the star stands behind the ball, up and to the right */
        for (int y = 0; y < nb_bh; y++) for (int x = 0; x < nb_bw; x++) { NbBall *e = nb_bt + (size_t)y * nb_bw + x; float dx = ((float)(nb_bx0 + x) + 0.5f - nb_bx) / rb, dy = ((float)(nb_by0 + y) + 0.5f - nb_by) / rb, r = sqrtf(dx * dx + dy * dy), side = r > 1e-4f ? (dx * Lx + dy * Ly) / (r * 0.8246f) : 0;
            e->nz = 0; e->lit = e->rim = e->cov = e->cor = 0;
            if (r < 1.0f + 0.6f / rb) { float nz = sqrtf(fmaxf(1 - r * r, 0)), nl = dx * Lx + dy * Ly + nz * Lz, k = clamp01((nl + 0.30f) / 0.62f), f = 1 - nz;
                e->nz = nz; e->cov = (uint8_t)(255.0f * clamp01((1.0f - r) * rb + 0.5f)); e->lit = (uint8_t)(255.0f * k * k); e->rim = (uint8_t)(255.0f * clamp01(f * f * f * (0.22f + 0.78f * clamp01(side * 0.5f + 0.5f) * clamp01(side * 0.5f + 0.5f)) * 1.5f)); }
            if (r >= 1.0f - 0.6f / rb) { float d = fmaxf(r - 1.0f, 0), s2 = clamp01(side * 0.5f + 0.5f), g = (0.62f * expf(-d / 0.055f) + 0.24f * expf(-d / 0.24f)) * (0.20f + 0.80f * s2 * s2) * nb_dark((float)(nb_bx0 + x), (float)(nb_by0 + y)) * smooth01((1.48f - r) / 0.5f);
                e->cor = (uint8_t)(255.0f * clamp01(g)); } } }
    for (int y = 0; y < nb_rh; y++) for (int x = 0; x < nb_rw; x++) { NbRing *e = nb_rt + (size_t)y * nb_rw + x; float dx = (float)(nb_rgx0 + x) + 0.5f - nb_bx, dy = (float)(nb_rgy0 + y) + 0.5f - nb_by, ex = dx * cs + dy * sn, ey = -dx * sn + dy * cs, X = ex / rb, Y = ey / (rb * NB_RK), rho = sqrtf(X * X + Y * Y), a, th;
        e->a = 0; e->rad = 0; e->th = 0; if (rho <= NB_RHO0 || rho >= NB_RHO1) continue;
        a = nb_dark((float)(nb_rgx0 + x), (float)(nb_rgy0 + y)); if (ey < 0) a *= clamp01((sqrtf(dx * dx + dy * dy) - rb) * 0.7f);      /* (its far half passes behind the ball) */
        th = atan2f(Y, X); if (th < 0) th += 6.2831853f;
        e->a = (uint8_t)(255.0f * a); e->rad = (uint8_t)((rho - NB_RHO0) / (NB_RHO1 - NB_RHO0) * 255.0f); e->th = (uint16_t)((int)(th * (4096.0f / 6.2831853f)) & 4095); }
    nb_nst = (int)(W * H / (SF(24) * SF(24))); if (nb_nst > NB_NSTAR) nb_nst = NB_NSTAR;
    for (int i = 0; i < nb_nst; i++) { NbStar *t = &nb_st[i]; float hc = sc_hash(i, 307), mg = sc_hash(i, 331), ly = sc_hash(i, 347); int lay = ly < 0.10f ? 2 : ly < 0.40f ? 1 : 0;
        t->x = sc_hash(i, 311); t->y = sc_hash(i, 317); t->layer = lay; t->ph = hc * 6.2831853f; t->sp = 0.5f + 2.2f * sc_hash(i, 353);
        t->r = lay == 2 ? SF(0.80f) + SF(0.75f) * mg * mg : lay == 1 ? SF(0.50f) + SF(0.40f) * mg : SF(0.30f) + SF(0.30f) * mg; t->b = lay == 2 ? 0.62f + 0.38f * mg : lay == 1 ? 0.40f + 0.45f * mg : 0.22f + 0.50f * mg * mg;
        t->rgb = hc < 0.20f ? 0xFFE2C4 : hc < 0.34f ? 0xFFC8EC : hc < 0.66f ? 0xFFFFFF : 0xCFE0FF; }
    nb_ready = 1;
}
/* the launcher's state as the scene shows it, and the clocks. Called before a frame is made */
static void nb_tick(void) {
    double now = now_s(); float dt = nb_last_now < 0 ? 0.0f : (float)(now - nb_last_now), dts, k, hot = av_hot[HOT_PLAY]; NbP t = { 1, 1, 1, 1, 1, 0, 0, 0, 0, 0, 0 };
    if (nb_last_now < 0) { nb_ts = nb_tstar = nb_ringa = nb_plt = g_amb_t; nb_spin = g_amb_t * 0.30; nb_last_amb = g_amb_t; }
    nb_last_now = now; if (dt < 0) dt = 0; if (dt > 0.25f) dt = 0.25f;
    dts = (float)(g_amb_t - nb_last_amb); nb_last_amb = g_amb_t; if (dts < 0) dts = 0; if (dts > 0.10f) dts = 0.10f;
    switch (g_state) {
    case ST_DOWNLOADING: t.fill = 1; t.rspd = 1.35f; break;
    case ST_CHECKING: t.scan = 1; break;
    case ST_RUNNING: t.ign = 1; t.cor = 2.1f; t.rspd = 2.2f; t.seam = 1.7f; t.ring = 1.35f; break;
    case ST_CONNECTING: case ST_WAITING: t.pulse = 1; t.ring = 0.80f; t.seam = 0.75f; break;
    case ST_OFFLINE: t.cold = 1; t.ring = 0.26f; t.rspd = 0.22f; t.flow = 0.10f; t.seam = 0.30f; t.cor = 0.30f; break;
    case ST_ERROR: t.err = 1; t.ring = 0.70f; break;
    default: break; }
    if (g_state == ST_READY || g_state == ST_NEED) { t.rspd += 0.9f * hot; t.ring += 0.40f * hot; }      /* (the mouse on the main button stirs the ring) */
    k = nb_p_ok && g_motion ? 1.0f - expf(-dt * 7.0f) : 1.0f; nb_p_ok = 1;
    { float *a = (float *)&nb_p; const float *b = (const float *)&t; for (unsigned i = 0; i < sizeof(NbP) / sizeof(float); i++) a[i] += (b[i] - a[i]) * k; }
    nb_ts += dts * (0.25f + 0.75f * nb_p.flow); nb_tstar += dts * nb_p.flow; nb_spin += dts * 0.30f * (0.2f + 0.8f * nb_p.flow) * (1.0f + 1.2f * nb_p.ign); nb_ringa += dts * nb_p.rspd; nb_plt += dts * (1.0f + 1.6f * hot);
    if (g_motion) nb_orb += dt * (0.36f + 0.90f * hot);
    {   /* the mouse, followed slowly: the stars shift against it, the ball leans after it; where it went over the picture it leaves dust */
        float tx = 0, ty = 0, in = 0;
        if (g_motion && g_mouse_in && g_state != ST_RUNNING) { tx = clamp01((float)g_mouse.x / (float)L.W) * 2 - 1; ty = clamp01((float)g_mouse.y / (float)L.H) * 2 - 1; in = 1; }
        if (dt <= 0 || !g_motion) { nb_mx = tx; nb_my = ty; nb_min = in; } else { float q = 1.0f - expf(-dt / 0.40f); nb_mx += (tx - nb_mx) * q; nb_my += (ty - nb_my) * q; nb_min += (in - nb_min) * (1.0f - expf(-dt / 0.18f)); }
        if (in > 0 && nb_ready && in_rect(&nb_hr, g_mouse.x, g_mouse.y)) { int last = (nb_trail_n + NB_NTRAIL - 1) % NB_NTRAIL; float dx = (float)g_mouse.x - nb_trail[last].x, dy = (float)g_mouse.y - nb_trail[last].y;
            if (dx * dx + dy * dy >= SF(4) * SF(4) || now - nb_trail[last].t > 1.0) { nb_trail[nb_trail_n].x = (float)g_mouse.x; nb_trail[nb_trail_n].y = (float)g_mouse.y; nb_trail[nb_trail_n].t = now; nb_trail_n = (nb_trail_n + 1) % NB_NTRAIL; } } }
}
/* a small soft light at any place between the pixels, added: what stars and sparks are made of */
static void nb_spark(Surf *s, float cx, float cy, float r, uint32_t rgb, float a) {
    float R = r * 2.2f + 0.8f, iR2 = 1.0f / (R * R), cr, cg, cb; int X0, X1, Y0, Y1;
    if (a <= 0.004f) return;
    X0 = imax(s->x0, (int)floorf(cx - R)); X1 = imin(s->x1, (int)ceilf(cx + R)); Y0 = imax(s->y0, (int)floorf(cy - R)); Y1 = imin(s->y1, (int)ceilf(cy + R));
    cr = (float)((rgb >> 16) & 255) * a; cg = (float)((rgb >> 8) & 255) * a; cb = (float)(rgb & 255) * a;
    for (int yy = Y0; yy < Y1; yy++) { uint32_t *row = s->px + (size_t)yy * s->W; float dy = (float)yy + 0.5f - cy;
        for (int xx = X0; xx < X1; xx++) { float dx = (float)xx + 0.5f - cx, f = 1.0f - (dx * dx + dy * dy) * iR2; if (f <= 0) continue;
            f = f * f * f; px_plus(row + xx, (int)(cr * f + 0.5f), (int)(cg * f + 0.5f), (int)(cb * f + 0.5f)); } }
}
static void nb_streak(Surf *s, float ax, float ay, float bx, float by, float r, uint32_t rgb, float a0, float a1) {      /* a line of light from a to b, fading from a0 to a1 */
    float dx = bx - ax, dy = by - ay, len = sqrtf(dx * dx + dy * dy); int n = (int)(len / (r * 1.2f + 0.8f)) + 1; if (n > 400) n = 400;
    for (int i = 0; i <= n; i++) { float t = (float)i / (float)n; nb_spark(s, ax + dx * t, ay + dy * t, r * (1.0f - 0.5f * t), rgb, a0 + (a1 - a0) * t); }
}
static uint32_t nb_mix3(uint32_t base) { return rgb_mix(rgb_mix(rgb_mix(base, 0x6E7C9C, 0.85f * clamp01(nb_p.cold)), 0xFF4F66, 0.90f * clamp01(nb_p.err)), 0xFFF2DC, 0.80f * clamp01(nb_p.ign)); }      /* a colour of the scene as the state has it: cold when offline, red on an error, white-hot while the game runs */
/* the scene into the picture's box. live = 0: all of it (for the kept still); 1: over a frame, leaving the words alone.
   warp 0 .. 1: the stars are drawn out into lines (the moment after the main button was pressed) */
static void nb_scene(Surf *s, int live, float warp) {
    RECT hr = nb_hr; int hw = hr.right - hr.left, hh = hr.bottom - hr.top, gw = nb_gw, gh = nb_gh; float W = (float)hw, H = (float)hh, rb = nb_rb; Surf h = *s, xs = *s; static unsigned frame_n;
    if (!nb_ready || hr.right > s->W || hr.bottom > s->H) return;
    h.x0 = imax(s->x0, hr.left + 2); h.x1 = imin(s->x1, hr.right - 2); h.y0 = imax(s->y0, hr.top + 2); h.y1 = imin(s->y1, hr.bottom - 2);
    xs.x0 = imax(s->x0, nb_er.left); xs.x1 = imin(imin(s->x1, nb_er.right), s->W); xs.y0 = imax(s->y0, nb_er.top); xs.y1 = imin(imin(s->y1, nb_er.bottom), s->H);
    if (!(live && g_cost > 0.009 && (frame_n++ & 1))) {                  /* the gas, at half size: one noise pushes the other about, so it churns as it drifts. (On a slow PC: every other frame) */
        const uint8_t *n1 = nb_n1, *n2 = nb_n2; int st = (int)(65536.0f * 250.0f / H), WA = 30000, lvl = (int)(256.0f * (1.0f - 0.45f * nb_p.cold)), pal[256][3];
        int o1x = (int)(fmod(nb_ts * 2.8, 256.0) * 65536.0), o1y = (int)(fmod(nb_ts * 0.9, 256.0) * 65536.0), o2x = (int)(fmod(nb_ts * -4.6, 256.0) * 65536.0), o2y = (int)(fmod(nb_ts * 2.0, 256.0) * 65536.0), o3x = (int)(fmod(nb_ts * 1.5, 256.0) * 65536.0), o3y = (int)(fmod(nb_ts * -1.1, 256.0) * 65536.0);
        for (int i = 0; i < 256; i++) { float u = (float)i / 255.0f; uint32_t c = u < 0.34f ? rgb_mix(0x1E46C8, 0x3BD6E6, u / 0.34f) : u < 0.62f ? rgb_mix(0x3BD6E6, 0x8A5CFF, (u - 0.34f) / 0.28f) : rgb_mix(0x8A5CFF, 0xFF58C4, clamp01((u - 0.62f) / 0.30f));
            c = rgb_mix(rgb_mix(c, 0x55688C, 0.88f * clamp01(nb_p.cold)), 0xE0465E, 0.55f * clamp01(nb_p.err));
            pal[i][0] = (int)((c >> 16) & 255) * 4; pal[i][1] = (int)((c >> 8) & 255) * 4; pal[i][2] = (int)(c & 255) * 4; }
        for (int j = 0; j < gh; j++) { int V = j * st, br = 16 + j * 8 / gh, bg = 13 + j * 6 / gh, bb = 36 + j * 22 / gh; uint32_t base = (uint32_t)br << 20 | (uint32_t)bg << 10 | (uint32_t)bb, *o = nb_gas + (size_t)j * gw; const uint8_t *ev = nb_env + (size_t)j * gw;
            for (int i = 0; i < gw; i++) { int U = i * st, e = ev[i], a, b, c, n, d, hi, r, g, bl;
                if (!e) { o[i] = base; continue; }
                a = n1[((((V + o1y) >> 16) & 255) << 8) | (((U + o1x) >> 16) & 255)]; b = n1[(((((V + o1y) >> 16) + 73) & 255) << 8) | ((((U + o1x) >> 16) + 151) & 255)];
                { int U2 = U + (a - 128) * WA + o2x, V2 = V + (b - 128) * WA + o2y, xi = (U2 >> 16) & 255, yi = (V2 >> 16) & 255, fx = (U2 >> 8) & 255, fy = (V2 >> 8) & 255, x1 = (xi + 1) & 255, y1 = (yi + 1) & 255;
                  int p00 = n2[yi << 8 | xi], p10 = n2[yi << 8 | x1], p01 = n2[y1 << 8 | xi], p11 = n2[y1 << 8 | x1], t0 = p00 * 256 + (p10 - p00) * fx, t1 = p01 * 256 + (p11 - p01) * fx; n = (t0 * 256 + (t1 - t0) * fy) >> 16; }
                c = n1[(((((V >> 1) + o3y) >> 16) & 255) << 8) | ((((U >> 1) + (b - 128) * (WA / 2) + o3x) >> 16) & 255)];
                { int rdg = 255 - (n > 127 ? 2 * n - 255 : 255 - 2 * n); d = ((n * 3 + rdg) >> 2) + (a >> 1) - 132; }      /* (clouds, and bright threads where the noise turns) */
                if (d <= 0) { o[i] = base; continue; }
                d = (d * d) >> 7; if (d > 255) d = 255; d = (d * e * lvl) >> 16;
                hi = (c - 128) * 2 + 128 + (d >> 3); hi = hi < 0 ? 0 : hi > 255 ? 255 : hi;
                r = br + ((pal[hi][0] * d) >> 8); g = bg + ((pal[hi][1] * d) >> 8); bl = bb + ((pal[hi][2] * d) >> 8);
                if (d > 205) { int w = (d - 205) * 3; r += w; g += w; bl += w; }
                if (r > 1020) r = 1020; if (g > 1020) g = 1020; if (bl > 1020) bl = 1020;
                o[i] = (uint32_t)r << 20 | (uint32_t)g << 10 | (uint32_t)bl; } } }
    for (int y = 1; y < hh - 1; y++) {                                   /* ... brought to full size, row by row, with a grain so that the dark has no steps */
        static const uint32_t bay[4][4] = { { 0, 2, 0, 2 }, { 3, 1, 3, 1 }, { 0, 2, 0, 2 }, { 3, 1, 3, 1 } }; int yy = hr.top + y, j = (y >> 1) + 1 - 1, j2, nseg = 1, seg0[2], seg1[2]; const uint32_t *A, *B, *bq = bay[y & 3]; uint32_t *t = nb_grow, *row;
        if (yy < s->y0 || yy >= s->y1) continue;
        j2 = (y & 1) ? imin(j + 1, gh - 1) : imax(j - 1, 0); A = nb_gas + (size_t)j * gw; B = nb_gas + (size_t)j2 * gw;
        for (int i = 0; i < gw; i++) { uint32_t a = A[i], b = B[i]; t[i] = ((((a & 0x3FF003FFu) * 3 + (b & 0x3FF003FFu)) >> 2) & 0x3FF003FFu) | ((((a & 0xFFC00u) * 3 + (b & 0xFFC00u)) >> 2) & 0xFFC00u); }
        seg0[0] = imax(nb_rx[2 * y], s->x0 - hr.left); seg1[0] = imin(nb_rx[2 * y + 1], s->x1 - hr.left);
        if (live && yy >= nb_tb.top && yy < nb_tb.bottom) { seg0[1] = imax(seg0[0], nb_tb.right - hr.left); seg1[1] = seg1[0]; seg1[0] = imin(seg1[0], nb_tb.left - hr.left); nseg = 2; }
        row = s->px + (size_t)yy * s->W + hr.left;
        for (int q = 0; q < nseg; q++) for (int x = imax(seg0[q], 1); x < seg1[q]; x++) { int i = x >> 1, i2 = (x & 1) ? i + 1 : i - 1; uint32_t a = t[i], b = t[i2], v;
            v = ((((a & 0x3FF003FFu) * 3 + (b & 0x3FF003FFu)) >> 2) & 0x3FF003FFu) | ((((a & 0xFFC00u) * 3 + (b & 0xFFC00u)) >> 2) & 0xFFC00u); v += bq[x & 3] * 0x00100401u;
            row[x] = 0xFF000000u | ((v >> 22) & 255) << 16 | ((v >> 12) & 255) << 8 | ((v >> 2) & 255); } }
    {   /* the stars: far ones barely move, near ones drift, twinkle and shift against the mouse; the brightest carry four fine rays */
        float rb2 = (rb + 2.5f) * (rb + 2.5f), span = W + SF(60), ts = (float)nb_tstar;
        for (int i = 0; i < nb_nst; i++) { const NbStar *q = &nb_st[i]; float dep = q->layer == 2 ? 1.0f : q->layer == 1 ? 0.50f : 0.18f, x, y, a, tw, dx, dy, d2;
            x = q->x * span - ts * SF(3.0f) * dep; x -= floorf(x / span) * span; x += (float)hr.left - SF(30) - nb_mx * SF(18) * dep; y = (float)hr.top + q->y * H - nb_my * SF(10) * dep;
            if (x < (float)hr.left + 2 || x > (float)hr.right - 2 || y < (float)hr.top + 2 || y > (float)hr.bottom - 2) continue;
            dx = x - nb_bx; dy = y - nb_by; d2 = dx * dx + dy * dy; if (d2 < rb2) continue;
            a = q->b * nb_dark(x, y); if (a < 0.012f) continue;
            tw = 0.5f + 0.5f * sinf(ts * q->sp + q->ph); a *= 0.50f + 0.50f * tw;
            if (warp > 0.002f) { float d = sqrtf(d2), len = warp * (SF(14) + 0.42f * d) * (0.35f + 0.65f * dep); nb_streak(&h, x, y, x + dx / d * len, y + dy / d * len, q->r * 0.8f, q->rgb, a, 0.0f); continue; }
            nb_spark(&h, x, y, q->r, q->rgb, a);
            if (q->layer == 2 && q->r > SF(1.15f)) { float L1 = q->r * 5.5f, k = a * 0.36f * (0.4f + 0.6f * tw);
                for (int j = 1; j <= (int)L1; j++) { float f = 1.0f - (float)j / L1; f = f * f * k; nb_spark(&h, x + (float)j, y, 0.1f, q->rgb, f); nb_spark(&h, x - (float)j, y, 0.1f, q->rgb, f); nb_spark(&h, x, y + (float)j, 0.1f, q->rgb, f); nb_spark(&h, x, y - (float)j, 0.1f, q->rgb, f); } } }
        if (g_motion) {                                                  /* a comet every few seconds, each on its own line; it passes behind the ball */
            const double cyc = 4.3; int k = (int)(nb_ts / cyc); float ph = (float)((nb_ts - (double)k * cyc) / 1.15);
            if (ph < 1.0f && sc_hash(k, 91) < 0.86f) { float an = (sc_hash(k, 5) - 0.5f) * 1.5f + (sc_hash(k, 9) < 0.5f ? 0.0f : 3.14159265f), dx = cosf(an), dy = fabsf(sinf(an)) * 0.8f + 0.12f, len = H * (0.9f + 0.9f * sc_hash(k, 13)), e = ease_io(ph), en = sinf(3.14159265f * ph);
                float sx0 = (float)hr.left + W * (0.30f + 0.62f * sc_hash(k, 3)) - dx * len * 0.5f, sy0 = (float)hr.top + H * (0.04f + 0.30f * sc_hash(k, 7)), hx = sx0 + dx * len * e, hy = sy0 + dy * len * e, tl = H * 0.42f * en;
                for (int i = 0; i < 60; i++) { float a0 = (float)i / 60.0f, px = hx - dx * tl * a0, py = hy - dy * tl * a0, ddx = px - nb_bx, ddy = py - nb_by; if (ddx * ddx + ddy * ddy < rb2) continue;
                    nb_spark(&h, px, py, SF(0.95f) * (1 - 0.75f * a0), i < 6 ? 0xFFFFFF : 0xD8D0FF, (i ? 0.60f * (1 - a0) * (1 - a0) : 1.0f) * en * nb_dark(px, py)); } } }
    }
    {   /* the star behind the ball's edge: its light swells and sinks; the ball stands in front of it */
        float fa = -0.685f, fx = nb_bx + cosf(fa) * rb * 0.985f, fy = nb_by + sinf(fa) * rb * 0.985f, br = 0.5f + 0.5f * sinf((float)nb_ts * 0.75f), k = nb_dark(fx, fy) * (0.30f + 0.70f * nb_p.cor < 2.0f ? 0.30f + 0.70f * nb_p.cor : 2.0f) * (1.0f - 0.65f * nb_p.cold); uint32_t fc = nb_mix3(0xCFDDFF);
        sf_glow(&h, fx, fy, rb * (0.95f + 0.25f * br), fc, (0.20f + 0.10f * br) * k); sf_glow(&h, fx, fy, rb * 0.34f, 0xFFFFFF, (0.50f + 0.30f * br) * k);
    }
    {   /* the ball: every pixel is a place on a sphere; turned, it finds its place on the football's skin */
        float R[9], yaw = (float)nb_spin + nb_mx * 0.55f, pit = 0.42f + nb_my * 0.34f, rol = -0.30f, cy = cosf(yaw), sy = sinf(yaw), cp = cosf(pit), sp = sinf(pit), cr = cosf(rol), sr = sinf(rol);
        float irb = 1.0f / rb, scan = nb_p.scan, sweep = -1.35f + 2.7f * (float)fmod(nb_ts * 0.62, 1.0), seamk = nb_p.seam * (1.0f - 0.25f * nb_p.pulse * (0.5f + 0.5f * sinf((float)nb_ts * 2.6f))), bodyk = 1.0f + 0.9f * nb_p.ign - 0.45f * nb_p.cold;
        uint32_t sc = nb_mix3(0x86C8FF), rc = nb_mix3(0xA9C4FF), cc = nb_mix3(0x8FA8FF); float scr = (float)((sc >> 16) & 255), scg = (float)((sc >> 8) & 255), scb = (float)(sc & 255), rcr = (float)((rc >> 16) & 255), rcg = (float)((rc >> 8) & 255), rcb = (float)(rc & 255);
        int ccr = (int)((cc >> 16) & 255), ccg = (int)((cc >> 8) & 255), ccb = (int)(cc & 255), corK = (int)(256.0f * fminf(nb_p.cor, 2.4f) * (0.80f + 0.20f * sinf((float)nb_ts * 0.75f)));
        /* (screen -> skin: lean, tilt, then the spin about the ball's own axis) */
        R[0] = cy * cr + sy * sp * sr; R[1] = -cy * sr + sy * sp * cr; R[2] = sy * cp; R[3] = cp * sr; R[4] = cp * cr; R[5] = -sp; R[6] = -sy * cr + cy * sp * sr; R[7] = sy * sr + cy * sp * cr; R[8] = cy * cp;
        for (int y = 0; y < nb_bh; y++) { int yy = nb_by0 + y; const NbBall *e = nb_bt + (size_t)y * nb_bw; uint32_t *row; float ny = ((float)yy + 0.5f - nb_by) * irb;
            if (yy < xs.y0 || yy >= xs.y1) continue; row = s->px + (size_t)yy * s->W + nb_bx0;
            for (int x = 0; x < nb_bw; x++, e++) { float nx, nz, tx, ty, tz, inv, ox, oy, fu, fv, se, pe, lit, rim, k, r, g, b; int iu, iv, wu, wv, s0, s1; const uint16_t *t0;
                if (nb_bx0 + x < xs.x0 || nb_bx0 + x >= xs.x1) continue;
                if (!e->cov) { if (e->cor) { int c = (e->cor * corK) >> 8; px_plus(row + x, (ccr * c) >> 8, (ccg * c) >> 8, (ccb * c) >> 8); } continue; }
                nx = ((float)(nb_bx0 + x) + 0.5f - nb_bx) * irb; nz = e->nz; tx = R[0] * nx + R[1] * ny + R[2] * nz; ty = R[3] * nx + R[4] * ny + R[5] * nz; tz = R[6] * nx + R[7] * ny + R[8] * nz;
                inv = 1.0f / (fabsf(tx) + fabsf(ty) + fabsf(tz) + 1e-6f); tx *= inv; ty *= inv;
                if (tz < 0) { ox = (1 - fabsf(ty)) * (tx < 0 ? -1.0f : 1.0f); oy = (1 - fabsf(tx)) * (ty < 0 ? -1.0f : 1.0f); } else { ox = tx; oy = ty; }
                fu = (ox * 0.5f + 0.5f) * (float)NB_OCT - 0.5f; fv = (oy * 0.5f + 0.5f) * (float)NB_OCT - 0.5f; if (fu < 0) fu = 0; if (fv < 0) fv = 0; iu = (int)fu; iv = (int)fv; if (iu > NB_OCT - 2) iu = NB_OCT - 2; if (iv > NB_OCT - 2) iv = NB_OCT - 2;
                wu = (int)((fu - (float)iu) * 256.0f); wv = (int)((fv - (float)iv) * 256.0f); if (wu > 256) wu = 256; if (wv > 256) wv = 256; t0 = nb_oct + iv * NB_OCT + iu;
                s0 = (t0[0] & 255) * (256 - wu) + (t0[1] & 255) * wu; s1 = (t0[NB_OCT] & 255) * (256 - wu) + (t0[NB_OCT + 1] & 255) * wu; se = (float)(s0 * (256 - wv) + s1 * wv) * (1.0f / 16711680.0f); pe = (float)(t0[0] >> 8) * (1.0f / 255.0f);
                lit = (float)e->lit * (1.0f / 255.0f); rim = (float)e->rim * (1.0f / 255.0f); k = (0.42f + 1.5f * lit) * bodyk;
                r = (8.0f + 20.0f * pe) * k + 60.0f * lit * lit; g = (9.0f + 9.0f * pe) * k + 96.0f * lit * lit; b = (22.0f + 40.0f * pe) * k + 170.0f * lit * lit;
                k = se * seamk * (0.62f + 1.0f * lit);
                if (scan > 0.01f) { float q = (ny + nx * 0.35f - sweep) * 9.0f, bd = 1.0f / (1.0f + q * q); bd *= bd * scan; k += se * 2.6f * bd; r += 30.0f * bd; g += 90.0f * bd; b += 120.0f * bd; }      /* (checking: a line of light sweeps over it) */
                r += scr * k + rcr * rim; g += scg * k + rcg * rim; b += scb * k + rcb * rim;
                { int ir = r > 255 ? 255 : (int)r, ig = g > 255 ? 255 : (int)g, ib = b > 255 ? 255 : (int)b; uint32_t c = (uint32_t)ir << 16 | (uint32_t)ig << 8 | (uint32_t)ib;
                  if (e->cov == 255) row[x] = 0xFF000000u | c; else { px_over(row + x, c, (float)e->cov * (1.0f / 255.0f)); if (e->cor) { int c2 = (e->cor * corK * (255 - e->cov)) >> 16; px_plus(row + x, (ccr * c2) >> 8, (ccg * c2) >> 8, (ccb * c2) >> 8); } } } } }
    }
    {   /* ... and the same star again, small, spilling over the edge: the "diamond ring" */
        float fa = -0.685f, fx = nb_bx + cosf(fa) * rb * 1.012f, fy = nb_by + sinf(fa) * rb * 1.012f, br = 0.5f + 0.5f * sinf((float)nb_ts * 0.75f), k = nb_dark(fx, fy) * fminf(0.25f + 0.75f * nb_p.cor, 1.6f) * (1.0f - 0.7f * nb_p.cold), Ls = rb * (0.9f + 0.5f * br); uint32_t fc = nb_mix3(0xDCE6FF); int yy = (int)fy, xx0 = (int)fx;
        sf_glow(&h, fx, fy, rb * 0.16f, 0xFFFFFF, (0.55f + 0.35f * br) * k); nb_spark(&h, fx, fy, SF(1.6f), 0xFFFFFF, k);
        if (yy >= h.y0 && yy < h.y1) for (int xx = imax(h.x0, (int)(fx - Ls)); xx < imin(h.x1, (int)(fx + Ls) + 1); xx++) { float d = fabsf((float)xx + 0.5f - fx) / Ls, f = (1 - d) * (1 - d); px_light(s->px + (size_t)yy * s->W + xx, fc, f * f * (0.30f + 0.30f * br) * k); }
        if (xx0 >= h.x0 && xx0 < h.x1) for (int y2 = imax(h.y0, (int)(fy - Ls * 0.45f)); y2 < imin(h.y1, (int)(fy + Ls * 0.45f) + 1); y2++) { float d = fabsf((float)y2 + 0.5f - fy) / (Ls * 0.45f), f = (1 - d) * (1 - d); px_light(s->px + (size_t)y2 * s->W + xx0, fc, f * f * (0.22f + 0.22f * br) * k); }
    }
    {   /* the ring: every pixel knows where on the ring it lies; two noises run round it at the pace of its orbit - the inside
           faster -, brighter where it comes towards us, dark where the ball's shadow falls. While a download runs it is lit as
           far round as the download has come */
        int shA[256], shB[256], side[256], hot[256], lvl = (int)(256.0f * nb_p.ring * (1.0f - 0.40f * nb_p.pulse * (0.5f + 0.5f * sinf((float)nb_ts * 1.7f)))); const uint8_t *n1 = nb_n1, *n2 = nb_n2; float fill = nb_p.fill, prog = clamp01(av_prog);
        uint32_t tint = nb_mix3(0xFFFFFF); int tr = (int)((tint >> 16) & 255), tg = (int)((tint >> 8) & 255), tb = (int)(tint & 255), mono = nb_p.cold > 0.02f || nb_p.err > 0.02f || nb_p.ign > 0.02f; float mk = fmaxf(fmaxf(nb_p.cold, nb_p.err), nb_p.ign * 0.6f);
        for (int i = 0; i < 256; i++) { float rho = NB_RHO0 + (NB_RHO1 - NB_RHO0) * (float)i / 255.0f, w = powf(rho / NB_RHO0, -1.5f), th = (float)i * (6.2831853f / 256.0f), sd, q, f = (float)i / 256.0f, lit;
            shA[i] = (int)(fmod(nb_ringa * 0.16 * (double)w, 1.0) * 4096.0); shB[i] = (int)(fmod(nb_ringa * 0.23 * (double)w + 0.37, 1.0) * 4096.0);
            sd = 1.0f + 0.50f * cosf(th - 0.35f); q = (th - 2.45f) / 0.50f; sd *= 1.0f - 0.78f * expf(-q * q);
            lit = fill > 0.01f ? smooth01((prog - f) / 0.012f + 0.5f) : 0; sd *= 1.0f + fill * (lit * 1.25f - (1 - lit) * 0.72f);
            side[i] = (int)(sd * 256.0f); q = (f - prog) / 0.022f; hot[i] = (int)(fill * 255.0f * (0.30f * lit + (prog > 0.002f && prog < 0.998f ? expf(-q * q) : 0.0f))); }
        for (int y = 0; y < nb_rh; y++) { int yy = nb_rgy0 + y; const NbRing *e = nb_rt + (size_t)y * nb_rw; uint32_t *row; if (yy < xs.y0 || yy >= xs.y1) continue; row = s->px + (size_t)yy * s->W + nb_rgx0;
            for (int x = 0; x < nb_rw; x++, e++) { int a, b, v, rad, ti, r, g, bl; if (!e->a || nb_rgx0 + x < xs.x0 || nb_rgx0 + x >= xs.x1) continue;
                rad = e->rad; if (!nb_prof[rad]) continue;
                a = n1[(((rad * 3) & 255) << 8) | (((((int)e->th + 4096 - shA[rad]) & 4095) * 3 >> 4) & 255)]; b = n2[(((rad * 5 + 40) & 255) << 8) | (((((int)e->th + 4096 - shB[rad]) & 4095) * 11 >> 4) & 255)];
                ti = (((int)e->th + 4096 - shA[rad]) & 4095) >> 4; v = (nb_prof[rad] * (50 + ((a * b) >> 7))) >> 8; v = (v * side[e->th >> 4]) >> 8; v = (v * e->a * lvl) >> 16; (void)ti;
                r = nb_rpal[rad][0]; g = nb_rpal[rad][1]; bl = nb_rpal[rad][2];
                if (mono) { r += (int)((float)(tr - r) * mk); g += (int)((float)(tg - g) * mk); bl += (int)((float)(tb - bl) * mk); }
                { int w = (hot[e->th >> 4] * nb_prof[rad] * e->a) >> 16; r = (r * v) >> 8; g = (g * v) >> 8; bl = (bl * v) >> 8; r += w; g += w; bl += w; }
                if (r | g | bl) px_plus(row + x, r, g, bl); } }
        for (int i = 0; i < NB_NPART; i++) {                             /* the bright grains that travel in it */
            float u = sc_hash(i, 701), rho = NB_RHO0 + (NB_RHO1 - NB_RHO0) * (0.08f + 0.84f * u), w = powf(rho / NB_RHO0, -1.5f), th = sc_hash(i, 709) * 6.2831853f + (float)fmod(nb_ringa * 0.16 * 6.2831853 * (double)w * (1.0 + 0.5 * (double)sc_hash(i, 719)), 6.2831853);
            float X = rho * cosf(th), Y = rho * sinf(th), ex = X * rb, ey = Y * rb * NB_RK, cs = cosf(NB_RPSI), sn = sinf(NB_RPSI), px = nb_bx + ex * cs - ey * sn, py = nb_by + ex * sn + ey * cs, a, ddx = px - nb_bx, ddy = py - nb_by; int ti = ((int)(th * (256.0f / 6.2831853f))) & 255;
            if (ey < 0 && ddx * ddx + ddy * ddy < (rb + 2) * (rb + 2)) continue;
            a = (0.30f + 0.70f * sc_hash(i, 727)) * (float)side[ti] * (1.0f / 256.0f) * nb_dark(px, py) * fminf(nb_p.ring, 1.6f) + (float)hot[ti] * (1.0f / 400.0f);
            nb_spark(&xs, px, py, SF(0.55f) + SF(0.65f) * sc_hash(i, 733), i % 3 ? rgb_mix(0xFFFFFF, tint, mk) : nb_mix3(0xFFC6EE), a); }
    }
    if (live && g_motion) {                                              /* the dust the mouse leaves behind it */
        double now = now_s();
        for (int i = 0; i < NB_NTRAIL; i++) { float age = (float)(now - nb_trail[i].t), k, x, y; if (nb_trail[i].t <= 0 || age < 0 || age > 1.1f) continue;
            k = 1.0f - age / 1.1f; x = nb_trail[i].x + (sc_hash(i, 811) - 0.5f) * SF(16) * age; y = nb_trail[i].y + (sc_hash(i, 823) - 0.3f) * SF(22) * age;
            nb_spark(&h, x, y, SF(0.6f) + SF(0.9f) * sc_hash(i, 829), i & 1 ? 0xE6DCFF : 0xBFEFFF, 0.85f * k * k * nb_dark(x, y)); }
    }
}

/* ---- the main button's plasma: two noises drifting through each other in the button's violet, inside its shape */
#define NB_PCUT SF(14)                                                    /* how much of the main button's corner is cut off */
static uint8_t *nb_pm; static int nb_pmw, nb_pmh;
static inline int nb_nz(const uint8_t *n, int U, int V) {                 /* a noise at a place between its points (U, V in 256ths) */
    int xi = (U >> 8) & 255, yi = (V >> 8) & 255, fx = U & 255, fy = V & 255, x1 = (xi + 1) & 255, y1 = (yi + 1) & 255, t0 = n[yi << 8 | xi] * 256 + (n[yi << 8 | x1] - n[yi << 8 | xi]) * fx, t1 = n[y1 << 8 | xi] * 256 + (n[y1 << 8 | x1] - n[y1 << 8 | xi]) * fx;
    return (t0 * 256 + (t1 - t0) * fy) >> 16;
}
static void nb_plasma(Surf *s, int x0, int y0, float hot, float dn) {
    int w = L.play.right - L.play.left, h = L.play.bottom - L.play.top, st = (int)(256.0f * 0.55f / DP); uint32_t pal[256];
    int ox = (int)(fmod(nb_plt * 22.0, 256.0) * 256.0), oy = (int)(fmod(nb_plt * 6.0, 256.0) * 256.0), ox2 = (int)(fmod(nb_plt * -15.0, 256.0) * 256.0), oy2 = (int)(fmod(nb_plt * 9.0, 256.0) * 256.0);
    nb_tables(); if (!nb_n1 || w < 8 || h < 8) return;
    if (!nb_pm || nb_pmw != w || nb_pmh != h) { free(nb_pm); nb_pm = malloc((size_t)w * h); nb_pmw = w; nb_pmh = h; if (!nb_pm) { nb_pmw = 0; return; }
        for (int y = 0; y < h; y++) for (int x = 0; x < w; x++) { float px = (float)x + 0.5f, py = (float)y + 0.5f, d = sd_rr(px, py, (float)w * 0.5f, (float)h * 0.5f, (float)w * 0.5f, (float)h * 0.5f, NB_R), dc = ((px - (float)w) + (py - (float)h) + NB_PCUT) * 0.70710678f;
            if (dc > d) d = dc; nb_pm[(size_t)y * w + x] = (uint8_t)(255.0f * clamp01(0.5f - d)); } }
    for (int i = 0; i < 256; i++) { float u = (float)i / 255.0f; uint32_t c = rgb_mix(0x4A20CE, 0x7C4EFA, smooth01(u / 0.55f)); c = rgb_mix(c, 0xD0A8FF, 0.85f * smooth01((u - 0.55f) / 0.45f));
        pal[i] = rgb_mix(rgb_mix(c, 0xFFFFFF, 0.12f * hot), 0x16083A, 0.24f * dn); }
    for (int y = 0; y < h; y++) { int yy = y0 + y, Y = y * st, sh = (h / 2 - y) * 44 / h; const uint8_t *mk = nb_pm + (size_t)y * w; uint32_t *row; if (yy < s->y0 || yy >= s->y1) continue; row = s->px + (size_t)yy * s->W;
        for (int x = 0; x < w; x++) { int xx = x0 + x, X = x * st, a, b, v, f; if (!mk[x] || xx < s->x0 || xx >= s->x1) continue;
            a = nb_nz(nb_n1, X + ox, Y + oy); b = nb_nz(nb_n2, X + ox2 + a * 110, Y * 2 + oy2 + a * 60);
            f = a - b; if (f < 0) f = -f; f = 64 - f * 4; if (f < 0) f = 0;      /* (where the two meet: threads of light) */
            v = ((a + b) >> 1) + ((a + b - 256) >> 2) + sh + f; v = v < 0 ? 0 : v > 255 ? 255 : v;
            if (mk[x] == 255) row[xx] = 0xFF000000u | pal[v]; else px_over(row + xx, pal[v], (float)mk[x] * (1.0f / 255.0f)); } }
}
static int nb_wall_n(void) { int n = (int)((float)L.W * (float)L.H / (SF(38) * SF(38))); return n > 1400 ? 1400 : n; }      /* the stars of the wall */
static void nb_hero(HDC m, void *G, Surf *s) {
    RECT hr = L.hero; int hw = hr.right - hr.left, hh = hr.bottom - hr.top; float rad = NB_R, x = (float)hr.left, y = (float)hr.top; const uint32_t *ban = banner_px(hw, hh);
    nb_art_on = !ban; nb_hello_on = 0;
    sf_rr_soft(s, x, y + SF(3), (float)hw, (float)hh, rad, SF(12), 0x000000, 0.5f, 0, 0);
    if (ban) {                                                           /* the server's own picture, as it is */
        for (int yy = imax(hr.top, s->y0); yy < imin(hr.bottom, s->y1); yy++) for (int xx = imax(hr.left, s->x0); xx < imin(hr.right, s->x1); xx++) {
            float cov = 0.5f - sd_rr((float)xx + 0.5f, (float)yy + 0.5f, x + (float)hw * 0.5f, y + (float)hh * 0.5f, (float)hw * 0.5f, (float)hh * 0.5f, rad);
            if (cov > 0) px_over(s->px + (size_t)yy * s->W + xx, ban[(size_t)(yy - hr.top) * hw + (xx - hr.left)] & 0xFFFFFF, cov > 1 ? 1 : cov); }
    } else {
        /* the headline: a small line above it, the name of the game in plain white, a short violet bar under it */
        float px = fminf((float)hh * 0.300f, (float)hw * 0.064f), cap = px * 0.70f, x0 = (float)(hr.left + S(36)), tr = SF(1.2f);
        float total = SF(14) + SF(13) + cap + SF(16) + SF(3), top, tw; int hello = (float)hh >= total + SF(34) + SF(40); RECT tb;
        if (hello) total += SF(13) + SF(20);
        top = y + ((float)hh - total) * 0.5f; tw = type_width(nb_cond, 700, 0, px, L"PRO SOCCER ONLINE", tr);
        SetRect(&tb, (int)x0 - S(10), (int)top - S(8), (int)(x0 + fmaxf(tw, SF(220))) + S(10), (int)(top + total) + S(8));
        {   /* the picture's box first gets the wall's own dark, with round corners; then the scene as it stands now */
            for (int yy = imax(hr.top, s->y0); yy < imin(hr.bottom, s->y1); yy++) for (int xx = imax(hr.left, s->x0); xx < imin(hr.right, s->x1); xx++) { float cov = 1;
                if ((xx < hr.left + (int)rad + 1 || xx >= hr.right - (int)rad - 1) && (yy < hr.top + (int)rad + 1 || yy >= hr.bottom - (int)rad - 1)) cov = clamp01(0.5f - sd_rr((float)xx + 0.5f, (float)yy + 0.5f, x + (float)hw * 0.5f, y + (float)hh * 0.5f, (float)hw * 0.5f, (float)hh * 0.5f, rad));
                if (cov > 0) px_over(s->px + (size_t)yy * s->W + xx, 0x05040C, cov); }
            sf_rr_line(s, x, y, (float)hw, (float)hh, rad, nb_px(), 0xFFFFFF, 0.15f, 0.06f);      /* (the frame's hairline first: the ball stands in front of it) */
            nb_build(hr, tb); nb_tick(); nb_scene(s, 0, 0.0f); }
        nb_mark(G, x0, floorf(top + SF(1.5f)), SF(11)); gflush(G);
        text_sp(m, nb_f_lbl, CR(0xC6C3D4), (int)x0 + S(11), (int)top - S(3), S(300), S(20), L"COMMUNITY SERVER", DT_SINGLELINE | DT_VCENTER, S(2));
        { float cy = top + SF(27) + cap * 0.5f;
          type_line(G, nb_cond, 700, 0, px, L"PRO SOCCER ONLINE", tr, x0, cy + SF(2), 0, AC(0.55f, 0x05040A), AC(0.55f, 0x05040A));
          type_line(G, nb_cond, 700, 0, px, L"PRO SOCCER ONLINE", tr, x0, cy, 0, 0xFFFFFFFF, 0xFFFFFFFF); }
        { float by = floorf(top + SF(27) + cap + SF(16)); g_rect(G, x0, by, SF(40), floorf(SF(3) + 0.5f), AC(1, NB_ACC));
          nb_hello_on = hello; nb_hello_x = (int)x0; nb_hello_y = (int)(by + SF(3) + SF(13)); nb_hello_w = (int)fmaxf(tw, SF(220)); }
        gflush(G);
    }
    if (ban) sf_rr_line(s, x, y, (float)hw, (float)hh, rad, nb_px(), 0xFFFFFF, 0.15f, 0.06f);
}
static void nb_backdrop(HDC m, void *G, Surf *s, int phase) {
    if (!phase) {                                                        /* the wall: the same space, far out - near black and small stars here; its gas is laid on for every frame. The panels are dark glass in front of it */
        float W = (float)s->W, H = (float)s->H; int n = nb_wall_n(); RECT t = rc_grow(L.title, S(6), S(4)), b = { L.gear.left - S(6), L.gear.top - S(4), L.bclose.right + S(6), L.bclose.bottom + S(4) };
        nb_tables();
        for (int yy = s->y0; yy < s->y1; yy++) { uint32_t *row = s->px + (size_t)yy * s->W; float v = ((float)yy + 0.5f) / H;
            for (int xx = s->x0; xx < s->x1; xx++) { float r = 7.0f - 1.5f * v, g = 7.0f - 1.8f * v, bl = 13.0f - 3.0f * v;
                row[xx] = px_f(r, g, bl, xx, yy); } }
        for (int i = 0; i < n; i++) { float x = sc_hash(i, 601) * W, y = sc_hash(i, 613) * H, mg = sc_hash(i, 617), hc = sc_hash(i, 631);
            if (in_rect(&t, (int)x, (int)y) || in_rect(&b, (int)x, (int)y)) continue;
            nb_spark(s, x, y, SF(0.30f) + SF(0.40f) * mg, hc < 0.25f ? 0xFFC8EC : hc < 0.6f ? 0xFFFFFF : 0xCFE0FF, 0.16f + 0.60f * mg * mg); }
        return;
    }
    nb_panel(s, L.act); nb_panel(s, L.notes); nb_panel(s, L.server);
    nb_hero(m, G, s);
}

/* ---- the title bar */
static void nb_title(HDC m, void *G) {
    RECT lr = L.logo; int lg = lr.right - lr.left, sp = S(1), tx = lr.right + S(11), h = L.title.bottom - L.title.top, w1 = text_w_sp(m, nb_f_title, L"PSO Phoenix", sp);
    EnterCriticalSection(&g_imgcs);
    if (g_logo) GdipDrawImageRectRectI(G, g_logo, lr.left, lr.top, lg, lg, 0, 0, 128, 128, 2, NULL, NULL, NULL);
    LeaveCriticalSection(&g_imgcs);
    gflush(G);
    text_sp(m, nb_f_title, CR(NB_INK), tx, L.title.top, w1 + S(8), h, L"PSO Phoenix", DT_SINGLELINE | DT_VCENTER, sp);
    text_sp(m, nb_f_title, CR(NB_LBL), tx + w1 + S(6), L.title.top, S(130), h, L"LAUNCHER", DT_SINGLELINE | DT_VCENTER, sp);
}
static void nb_winbtn(void *G, RECT r, int id, int kind) {              /* 0 settings, 1 minimise, 2 close, 3 close (of the Settings card) */
    float hot = av_hot[id], dn = av_dn[id], x = (float)r.left, y = (float)r.top, w = (float)(r.right - r.left), h = (float)(r.bottom - r.top), cx = x + w * 0.5f, cy = y + h * 0.5f;
    if (hot > 0.01f && kind == 3) g_rr(G, x, y, w, h, NB_R2, AC((0.085f + 0.05f * dn) * hot, 0xFFFFFF));      /* (the title bar's three get their light per frame: a star's flare, a red nova for closing) */
    nb_icon(G, kind == 0 ? NB_I_GEAR : kind == 1 ? NB_I_MIN : NB_I_CLOSE, cx, cy, 1.0f, AC(0.60f + 0.40f * hot, 0xFFFFFF), SF(1.4f));
    nb_focus(G, x, y, w, h, NB_R2, av_foc[id]);
}

/* ---- the play bar */
static int nb_busy_on, nb_run_on, nb_bar_on; static float nb_ic_x, nb_ic_y, nb_bar_x0, nb_bar_x1, nb_bar_y; static uint32_t nb_ic_rgb;      /* what the per-frame part needs to know */
static int nb_pl_go, nb_pl_icon; static float nb_pl_px, nb_pl_tr, nb_pl_tx; static wchar_t nb_pl_txt[40];      /* (the main button's word, for when its plasma is drawn anew under it) */
static void nb_play(HDC m, void *G, Surf *s, const View *v) {
    RECT r = L.play; float hot = v->en ? av_hot[HOT_PLAY] : 0, dn = v->en ? av_dn[HOT_PLAY] : 0;
    float x = (float)r.left, y = (float)r.top + nb_px() * dn, w = (float)(r.right - r.left), h = (float)(r.bottom - r.top), cy = y + h * 0.5f;
    int go = v->kind == 0, upd = v->kind == 1; uint32_t ink; void *p = nb_slab_path(x, y, w, h, NB_R, NB_PCUT); (void)m;
    nb_busy_on = nb_run_on = 0;
    if (go) {                                                            /* the one loud thing: violet plasma, lighter under the mouse, darker when pressed */
        gflush(G); nb_plasma(s, r.left, r.top + (int)(nb_px() * dn + 0.5f), hot, dn);
        ink = 0xFFFFFF;
    } else if (upd) {                                                    /* an update waits: the same slab in white */
        g_fill_v(G, p, y, y + h, AC(1, rgb_mix(rgb_mix(0xF3F2F8, 0xFFFFFF, hot), 0xDDDBE8, dn)), AC(1, rgb_mix(rgb_mix(0xDCDAE8, 0xECEAF4, hot), 0xC8C5D8, dn)));
        ink = 0x14121E;
    } else {                                                             /* quiet: a dark slab with a hairline */
        g_fill_v(G, p, y, y + h, AC(1, rgb_mix(0x1C1B25, 0x272631, hot)), AC(1, rgb_mix(0x15141C, 0x1E1D27, hot)));
        if (dn > 0.01f) g_fill(G, p, AC(0.20f * dn, 0x000000));
        g_line_path(G, p, AC(v->en ? 0.22f + 0.28f * hot : 0.09f, 0xFFFFFF), nb_px());
        ink = v->en ? 0xFFFFFF : v->st == ST_RUNNING ? 0xE4E3EC : 0xB3B1C0;
    }
    GdipDeletePath(p);
    {   /* the sign and the word, together in the middle (a long word gets smaller letters) */
        float px = SF(29), tr = SF(1.4f), avail = w - SF(62), tw = type_width(nb_cond, 700, 0, px, v->btn, tr), gx;
        if (tw > avail && tw > 1) { px *= avail / tw; tr *= avail / tw; tw = avail; }
        gx = x + (w - (SF(22) + SF(12) + tw)) * 0.5f; if (gx < x + SF(14)) gx = x + SF(14);
        nb_ic_x = gx + SF(11); nb_ic_y = cy; nb_ic_rgb = ink;
        nb_pl_go = go; nb_pl_icon = v->icon; nb_pl_px = px; nb_pl_tr = tr; nb_pl_tx = gx + SF(22) + SF(12); wcsncpy(nb_pl_txt, v->btn, 39); nb_pl_txt[39] = 0;
        if (v->icon == IC_BUSY) nb_busy_on = 1;
        else if (v->icon == IC_RUNNING) { nb_run_on = 1; g_disc(G, nb_ic_x, cy, SF(4.5f), AC(1, NB_GOOD)); }
        else nb_icon(G, v->icon == IC_PLAY ? NB_I_PLAY : v->icon == IC_INSTALL ? NB_I_DOWN : NB_I_REFRESH, nb_ic_x, cy, 1.2f, AC(1, ink), SF(2.0f));
        type_line(G, nb_cond, 700, 0, px, v->btn, tr, gx + SF(22) + SF(12), cy + SF(0.5f), 0, AC(1, ink), AC(1, ink));
    }
    if (av_foc[HOT_PLAY] > 0.01f) { float o = SF(3.5f); p = nb_slab_path(x - o, y - o, w + 2 * o, h + 2 * o, NB_R + o, NB_PCUT + 0.586f * o); g_line_path(G, p, AC(0.92f * av_foc[HOT_PLAY], 0xFFFFFF), SF(2)); GdipDeletePath(p); }
}
/* small buttons: an outline that fills under the mouse; kind 1 = red (it deletes) */
static void nb_button(HDC m, void *G, RECT b, const wchar_t *label, int en, int id, int kind) {
    float hot = en ? av_hot[id] : 0, dn = en ? av_dn[id] : 0, x = (float)b.left, y = (float)b.top, w = (float)(b.right - b.left), h = (float)(b.bottom - b.top);
    uint32_t c = kind ? 0xE0405A : 0xFFFFFF, tc = !en ? NB_FAINT : rgb_mix(kind ? 0xFF8FA3 : NB_INK, kind ? 0xFFFFFF : 0x100F18, hot); int sp = S(1), tw = text_w_sp(m, nb_f_btn, label, sp) - sp;
    if (hot > 0.01f) g_rr(G, x, y, w, h, NB_R2, AC(hot * (1 - 0.16f * dn), c));
    g_rr_line(G, x, y, w, h, NB_R2, AC(en ? (kind ? 0.50f : 0.26f) + 0.30f * hot : 0.09f, c), nb_px());
    gflush(G); text_sp(m, nb_f_btn, CR(tc), b.left + (b.right - b.left - tw) / 2, b.top - S(1), tw + S(8), b.bottom - b.top, label, DT_VCENTER | DT_SINGLELINE, sp);
    nb_focus(G, x, y, w, h, NB_R2, av_foc[id]);
}
static int nb_sd_on, nb_av_on; static float nb_sd_x, nb_sd_y, nb_av_x, nb_av_y;      /* (the divider between the two figures, the middle of the Steam picture: lights travel there) */
static void nb_action(HDC m, void *G, Surf *s, const View *v) {
    RECT a = L.act; int cy = (a.top + a.bottom) / 2, sx = L.play.right + S(34), right = a.right - S(262) - S(24);
    nb_play(m, G, s, v); nb_bar_on = 0; nb_sd_on = 0; nb_av_on = 0;
    if (v->mode == 1) {                                                  /* the download: how far in big numbers, what has come in, how fast; a thin track (what fills it is drawn per frame) */
        int bx = sx + S(96), bw = right - bx, by = cy + S(9); if (bw > S(540)) bw = S(540);
        type_line(G, nb_cond, 700, 0, SF(40), v->pct, SF(0.5f), (float)sx, (float)cy + SF(1), 0, 0xFFFFFFFF, 0xFFFFFFFF);
        if (bw > S(60)) { float th = floorf(SF(4) + 0.5f);
            g_rr(G, (float)bx, (float)by - th * 0.5f, (float)bw, th, th * 0.5f, AC(0.10f, 0xFFFFFF));
            gflush(G);
            text(m, nb_f_small, CR(NB_BODY), bx, cy - S(22), bw, S(18), v->amt, DT_SINGLELINE);
            text(m, nb_f_small, CR(NB_DIM), bx, cy - S(22), bw, S(18), v->sp[0] ? v->sp : (v->st == ST_DOWNLOADING ? L"" : L"Paused"), DT_SINGLELINE | DT_RIGHT);
            nb_bar_x0 = (float)bx; nb_bar_x1 = (float)(bx + bw); nb_bar_y = (float)by; nb_bar_on = 1; }
    } else if (v->mode == 2) {                                           /* before the first install: where the game will go, and a button to choose another place */
        int tx = sx + S(34), tw = L.change.left - S(18) - tx, lsp = S(1); const wchar_t *lbl = v->loc;
        nb_icon(G, NB_I_FOLDER, (float)sx + SF(11), (float)cy, 1.5f, AC(0.72f, 0xFFFFFF), SF(1.5f)); gflush(G);
        if (text_w_sp(m, nb_f_lbl, lbl, lsp) > tw) lbl = L"INSTALL LOCATION";
        if (text_w_sp(m, nb_f_lbl, lbl, lsp) > tw) lbl = L"LOCATION";
        text_sp(m, nb_f_lbl, CR(NB_LBL), tx, cy - S(21), tw, S(18), lbl, DT_SINGLELINE | DT_END_ELLIPSIS, lsp);
        text(m, nb_f_name, CR(NB_INK), tx, cy - S(3), tw, S(24), g_game, DT_SINGLELINE | DT_PATH_ELLIPSIS);
        nb_button(m, G, L.change, L"CHANGE", v->can_change, HOT_CHANGE, 0);
    } else {                                                             /* last played and play time */
        const wchar_t *lbl[2] = { L"Last played", L"Play time" }, *val[2] = { v->last, v->hours }; int x = sx;
        for (int i = 0; i < 2; i++) { int wl = text_w(m, nb_f_small, lbl[i]), wv = text_w(m, nb_f_val, val[i]), wc = imax(wl, wv);
            if (x + wc > right) break;
            if (i) { nb_sep(G, (float)(x - S(24)), (float)(cy - S(19)), SF(38)); nb_sd_on = 1; nb_sd_x = (float)(x - S(24)); nb_sd_y = (float)(cy - S(19)); }
            gflush(G);
            text(m, nb_f_small, CR(NB_LBL), x, cy - S(23), wl + S(8), S(18), lbl[i], DT_SINGLELINE);
            text(m, nb_f_val, CR(NB_INK), x, cy - S(5), wv + S(8), S(30), val[i], DT_SINGLELINE);
            x += wc + S(48); }
    }
    {   /* the Steam account */
        int ax = a.right - S(262) + S(18), av = S(44), ay = cy - av / 2, tx = ax + av + S(13), tw = a.right - S(16) - tx;
        nb_sep(G, (float)(a.right - S(262)), (float)(a.top + S(20)), (float)(a.bottom - a.top - S(40)));
        if (v->steam) {
            void *clip = rrp((float)ax, (float)ay, (float)av, (float)av, NB_R); wchar_t ini[2] = { (wchar_t)towupper(v->name[0]), 0 };
            g_fill_v(G, clip, (float)ay, (float)(ay + av), 0xFF25242F, 0xFF191821);
            if (!g_avatar) { gflush(G); text(m, nb_f_h2, CR(0x9896A8), ax, ay, av, av, ini, DT_CENTER | DT_VCENTER | DT_SINGLELINE); }
            GdipSetClipPath(G, clip, 0); avatar_draw(G, ax, ay, av); GdipResetClip(G); GdipDeletePath(clip);
            g_rr_line(G, (float)ax, (float)ay, (float)av, (float)av, NB_R, AC(0.14f, 0xFFFFFF), nb_px());
            g_ring(G, (float)ax + (float)av * 0.5f, (float)ay + (float)av * 0.5f, SF(30), AC(0.15f, 0xFFFFFF), nb_px()); nb_av_on = 1; nb_av_x = (float)ax + (float)av * 0.5f; nb_av_y = (float)ay + (float)av * 0.5f;      /* (its orbit; a dot travels on it) */
            g_disc(G, (float)tx + SF(4), (float)ay + SF(33.5f), SF(3), AC(1, NB_GOOD));
            gflush(G);
            text(m, nb_f_name, CR(NB_INK), tx, ay + S(1), tw, S(22), v->name, DT_SINGLELINE | DT_END_ELLIPSIS);
            text(m, nb_f_small, CR(NB_DIM), tx + S(13), ay + S(24), tw - S(13), S(18), v->acct2, DT_SINGLELINE | DT_END_ELLIPSIS);
        } else {                                                         /* nobody there: an empty frame with a head and shoulders */
            g_rr_line(G, (float)ax, (float)ay, (float)av, (float)av, NB_R, AC(0.14f, 0xFFFFFF), nb_px());
            nb_icon(G, NB_I_USER, (float)ax + (float)av * 0.5f, (float)cy, 1.3f, AC(0.42f, 0xFFFFFF), SF(1.5f));
            gflush(G);
            text(m, nb_f_name, CR(NB_DIM), tx, ay + S(1), tw, S(22), L"Steam not found", DT_SINGLELINE | DT_END_ELLIPSIS);
            text(m, nb_f_small, CR(NB_LBL), tx, ay + S(24), tw, S(18), L"Open Steam to see your stats", DT_SINGLELINE | DT_END_ELLIPSIS);
        }
    }
}

/* ---- patch notes and the server card */
static void nb_head(HDC m, void *G, RECT r, const wchar_t *label) {      /* a panel's heading: the small bar and capitals */
    nb_mark(G, (float)(r.left + S(22)), (float)(r.top + S(19)), (float)S(12)); gflush(G);
    text_sp(m, nb_f_lbl, CR(0xE2E1EA), r.left + S(33), r.top + S(15), S(220), S(20), label, DT_SINGLELINE | DT_VCENTER, S(1));
}
static void nb_tag(HDC m, void *G, int right, int top, const wchar_t *s, uint32_t rgb, int dotted) {      /* a small flat box with a word in it, ending at right */
    int sp = S(1), tw = text_w_sp(m, nb_f_lbl, s, sp) - sp, lead = dotted ? S(11) : 0, w = tw + S(16) + lead, h = S(20), x = right - w;
    g_rr(G, (float)x, (float)top, (float)w, (float)h, SF(3), AC(dotted ? 0.11f : 0.07f, rgb));
    if (dotted) g_disc(G, (float)x + SF(11), (float)top + (float)h * 0.5f, SF(2.6f), AC(1, rgb));
    gflush(G); text_sp(m, nb_f_lbl, CR(dotted ? rgb : NB_DIM), x + S(8) + lead, top, tw + S(8), h, s, DT_SINGLELINE | DT_VCENTER, sp);
}
/* the notes' points are small stars - the per-frame part lets them twinkle and joins them into a constellation */
static int nb_nt_n, nb_th_dir = 1, nb_th_last = -1, nb_vt_on; static float nb_nt_x[24], nb_nt_y[24]; static RECT nb_vt;
static void nb_note_tick(void *G, int x, int y, int lh) { float px = nb_px(), cx = floorf((float)x + SF(4) + ((nb_nt_n & 1) ? SF(1.5f) : -SF(1.5f))) + 0.5f, cy = floorf((float)y + (float)lh * 0.5f) + 0.5f, r = floorf(SF(3.5f));
    g_rect(G, cx - r, cy - px * 0.5f, 2 * r, px, AC(0.60f, 0xC9B8FF)); g_rect(G, cx - px * 0.5f, cy - r, px, 2 * r, AC(0.60f, 0xC9B8FF)); g_disc(G, cx, cy, SF(1.5f), 0xFFFFFFFF);
    if (nb_nt_n < 24) { nb_nt_x[nb_nt_n] = cx; nb_nt_y[nb_nt_n] = cy; nb_nt_n++; } }
static void nb_notes(HDC m, void *G, Surf *s, const View *v) {
    RECT n = L.notes, b = L.ntext; int bw = b.right - b.left, bh = b.bottom - b.top;
    nb_head(m, G, n, L"PATCH NOTES");
    if (v->ver) nb_tag(m, G, n.right - S(20), n.top + S(15), v->vtxt, 0xFFFFFF, 0);
    nb_vt_on = v->ver != 0; if (nb_vt_on) SetRect(&nb_vt, n.right - S(20) - (text_w_sp(m, nb_f_lbl, v->vtxt, S(1)) - S(1) + S(16)), n.top + S(15), n.right - S(20), n.top + S(15) + S(20));
    nb_nt_n = 0;
    nb_rule(G, (float)(n.left + S(22)), (float)(n.top + S(46)), (float)(n.right - n.left - S(44)));
    if (bh < S(30) || bw < S(80)) return;
    if (v->empty) {                                                      /* nothing to read: say so, or - while the server hasn't answered yet - show where the text will be */
        gflush(G);
        if (v->loading) { static const int wd[4] = { 46, 78, 64, 70 }; for (int i = 0; i < 4 && S(8) + i * S(24) + S(12) < bh; i++) sf_fill(s, b.left, b.top + S(8) + i * S(24), bw * wd[i] / 100, i ? S(9) : S(13), 0xFFFFFF, i ? 0.045f : 0.075f); }
        else { int cy = b.top + bh / 2 - S(8); float cx = (float)(b.left + bw / 2);
            nb_icon(G, NB_I_NOTE, cx, (float)cy - SF(30), 2.0f, AC(0.30f, 0xFFFFFF), SF(1.5f)); gflush(G);
            text(m, nb_f_name, CR(0xDAD9E3), b.left, cy + S(2), bw, S(22), L"No patch notes yet", DT_CENTER | DT_SINGLELINE);
            text(m, nb_f_small, CR(NB_LBL), b.left, cy + S(25), bw, S(18), L"They show up here with the next update.", DT_CENTER | DT_SINGLELINE | DT_END_ELLIPSIS); }
        return; }
    {   NoteStyle ns = { nb_f_h2, nb_f_body, CR(0xFFFFFF), CR(NB_BODY), S(12), S(6), S(10), S(18), nb_note_tick }; int maxs = notes_box(m, G, &ns, b), pos, len;
        gflush(G);
        { Surf c = *s; c.x0 = imax(c.x0, b.left); c.x1 = imin(c.x1, b.right); c.y0 = imax(c.y0, b.top); c.y1 = imin(c.y1, b.bottom);      /* (the constellation's lines, star to star) */
          for (int i = 1; i < nb_nt_n; i++) if (nb_nt_y[i] - nb_nt_y[i - 1] <= SF(44)) sf_line(&c, nb_nt_x[i - 1], nb_nt_y[i - 1] + SF(6), nb_nt_x[i], nb_nt_y[i] - SF(6), nb_px(), 0xA998FF, 0.34f); }
        notes_fades(s, b, maxs, S(26));
        if (notes_thumb(maxs, b.top, bh, S(28), &pos, &len)) {           /* the bar's thumb is a comet: its head leads the way the notes were last moved */
            if (pos != nb_th_last) { if (nb_th_last >= 0) nb_th_dir = pos > nb_th_last ? 1 : -1; nb_th_last = pos; }
            for (int k = 0; k < len; k++) { float u = nb_th_dir > 0 ? (float)(k + 1) / (float)len : 1.0f - (float)k / (float)len; sf_fill(s, n.right - S(13), pos + k, S(3), 1, 0xFFFFFF, (0.04f + 0.44f * u * u) * (0.65f + 0.35f * av_thumb)); }
            sf_disc(s, (float)(n.right - S(13)) + SF(1.5f), nb_th_dir > 0 ? (float)(pos + len) - SF(2) : (float)pos + SF(2), SF(2.6f), 0, 0xFFFFFF, 0.60f + 0.35f * av_thumb); } }
}
/* a small pitch seen from above, in thin lines; the dots on it (one for every player in a match) are drawn per frame */
static int nb_mp_on; static float nb_mp_x, nb_mp_y, nb_mp_w, nb_mp_h;
static void nb_minipitch(void *G, float x, float y, float w, float h) {
    DWORD c = AC(0.13f, 0xFFFFFF); float lw = nb_px(), cx = floorf(x + w * 0.5f), cy = y + h * 0.5f, bw = floorf(w * 0.15f), bh = floorf(h * 0.58f), gw = floorf(w * 0.055f), gh = floorf(h * 0.27f);
    g_rr(G, x, y, w, h, NB_R2, AC(0.025f, 0xFFFFFF)); g_rr_line(G, x, y, w, h, NB_R2, c, lw);
    g_rect(G, cx, y + lw, lw, h - 2 * lw, c); g_ring(G, cx + lw * 0.5f, cy, h * 0.17f, c, lw); g_disc(G, cx + lw * 0.5f, cy, SF(1.7f), c);
    for (int k = 0; k < 2; k++) {                                        /* the two areas, each with its small box */
        float by = floorf(cy - bh * 0.5f), gy = floorf(cy - gh * 0.5f), bx = k ? x + w - lw - bw : x + lw, gx = k ? x + w - lw - gw : x + lw;
        g_rect(G, bx, by, bw, lw, c); g_rect(G, bx, by + bh - lw, bw, lw, c); g_rect(G, k ? bx : bx + bw - lw, by + lw, lw, bh - 2 * lw, c);
        g_rect(G, gx, gy, gw, lw, c); g_rect(G, gx, gy + gh - lw, gw, lw, c); g_rect(G, k ? gx : gx + gw - lw, gy + lw, lw, gh - 2 * lw, c); }
}
static int nb_pul_on; static float nb_pul_x, nb_pul_y;                  /* (the server's dot, which beats while it is online) */
static void nb_server(HDC m, void *G, const View *v) {
    RECT s = L.server; int sw = s.right - s.left, sh = s.bottom - s.top, half = (sw - S(44)) / 2; uint32_t sc = v->conn ? NB_WARN : v->on ? NB_GOOD : NB_BAD;
    static const wchar_t *lbl[2] = { L"Lobbies open", L"In matches" };
    nb_head(m, G, s, L"SERVER");
    nb_tag(m, G, s.right - S(20), s.top + S(15), v->srv, sc, 1);
    nb_pul_on = v->on && !v->conn; nb_pul_x = (float)(s.right - S(20) - (text_w_sp(m, nb_f_lbl, v->srv, S(1)) - S(1) + S(16) + S(11))) + SF(11); nb_pul_y = (float)(s.top + S(15)) + (float)S(20) * 0.5f;
    nb_rule(G, (float)(s.left + S(22)), (float)(s.top + S(46)), (float)(sw - S(44)));
    for (int i = 0; i < 2; i++) { int tx = s.left + S(22) + i * half; int known = v->num[i][0] != 0x2014;
        if (i) nb_sep(G, (float)(tx - S(20)), (float)(s.top + S(62)), SF(62));
        if (known) type_line(G, nb_cond, 700, 0, SF(52), v->num[i], 0, (float)tx, (float)(s.top + S(83)), 0, 0xFFFFFFFF, 0xFFFFFFFF);
        else g_rect(G, (float)tx, (float)(s.top + S(81)), SF(22), SF(3), AC(0.22f, 0xFFFFFF));      /* (not known yet: a quiet dash) */
        gflush(G); text(m, nb_f_small, CR(NB_LBL), tx, s.top + S(108), half - S(18), S(18), lbl[i], DT_SINGLELINE | DT_END_ELLIPSIS); }
    if (sh >= S(178)) {                                                  /* where things stand, in a sentence */
        int y0 = s.top + S(144), ok = v->on && v->st != ST_ERROR; uint32_t dc = v->conn || v->st == ST_CHECKING || v->st == ST_WAITING ? NB_WARN : ok ? NB_GOOD : NB_BAD;
        nb_rule(G, (float)(s.left + S(22)), (float)(y0 - S(10)), (float)(sw - S(44)));
        g_disc(G, (float)(s.left + S(26)), (float)(y0 + S(8)) + SF(0.5f), SF(3), AC(1, dc)); gflush(G);
        { RECT rc = { s.left + S(37), y0, s.right - S(22), s.bottom - S(12) }; int lh, lines, need, py, ph, pw; TEXTMETRICW tm; SelectObject(m, nb_f_small); GetTextMetricsW(m, &tm); lh = tm.tmHeight;
          need = (text_h(m, nb_f_small, v->status, rc.right - rc.left) + lh - 1) / lh; lines = imax(1, (rc.bottom - rc.top) / lh); if (lines > need) lines = imax(1, need);
          if (lines > 3 && sh >= S(300)) lines = 3;                        /* (a tall card keeps room for the small pitch) */
          rc.bottom = rc.top + lines * lh; SelectObject(m, nb_f_small); SetTextColor(m, CR(NB_BODY)); DrawTextW(m, v->status, -1, &rc, DT_WORDBREAK | DT_EDITCONTROL | DT_END_ELLIPSIS | DT_NOPREFIX);
          py = rc.bottom + S(40); ph = s.bottom - S(22) - py; pw = sw - S(44); nb_mp_on = 0;
          if (ph >= S(70) && v->on) {                                    /* who is on the pitch right now */
              if (ph > pw * 60 / 100) ph = pw * 60 / 100; else if (ph < pw * 34 / 100) pw = ph * 100 / 34;
              nb_rule(G, (float)(s.left + S(22)), (float)(rc.bottom + S(12)), (float)(sw - S(44))); gflush(G);
              text(m, nb_f_small, CR(NB_LBL), s.left + S(22), py - S(22), sw - S(44), S(18), L"On the pitch now", DT_SINGLELINE | DT_END_ELLIPSIS);
              nb_mp_x = (float)(s.left + S(22)); nb_mp_y = (float)py; nb_mp_w = (float)pw; nb_mp_h = (float)ph; nb_mp_on = 1;
              nb_minipitch(G, nb_mp_x, nb_mp_y, nb_mp_w, nb_mp_h); } }
    } else nb_mp_on = 0;
}
static void nb_paint(HDC m, void *G, Surf *s, const RECT *clip) {
    View v; view_get(&v);
    if (hits(&L.part[0], clip)) { nb_title(m, G); nb_winbtn(G, L.gear, HOT_GEAR, 0); nb_winbtn(G, L.bmin, HOT_MIN, 1); nb_winbtn(G, L.bclose, HOT_CLOSE, 2); }
    if (hits(&L.part[1], clip) && nb_art_on && nb_hello_on && v.steam && v.name[0]) { wchar_t t[120]; swprintf(t, 120, L"Welcome back, %.40ls.", v.name);
        gflush(G); text(m, nb_f_body, CR(0xCBC9D8), nb_hello_x, nb_hello_y, nb_hello_w, S(20), t, DT_SINGLELINE | DT_END_ELLIPSIS); }
    if (hits(&L.part[2], clip)) nb_action(m, G, s, &v);
    if (hits(&L.part[3], clip)) nb_notes(m, G, s, &v);
    if (hits(&L.part[4], clip)) nb_server(m, G, &v);
}

/* ---- Settings */
static void nb_toggle(void *G, RECT r, float on, int id) {              /* a flat switch with a square knob; violet when it is on */
    float hot = av_hot[id], x = (float)r.left, y = (float)r.top, w = (float)(r.right - r.left), h = (float)(r.bottom - r.top), ks = h - SF(8), kx = x + SF(4) + on * (w - SF(8) - ks);
    g_rr(G, x, y, w, h, NB_R2, AC(1, rgb_mix(rgb_mix(0x24232D, 0x32313D, hot), rgb_mix(NB_ACC, 0x9877FF, hot), on)));
    g_rr_line(G, x, y, w, h, NB_R2, AC(0.10f * (1 - on), 0xFFFFFF), nb_px());
    g_rr(G, kx, y + SF(5), ks, ks, SF(2.5f), AC(0.25f, 0x000000)); g_rr(G, kx, y + SF(4), ks, ks, SF(2.5f), AC(1, rgb_mix(0x8D8B9C, 0xFFFFFF, on)));
    nb_focus(G, x, y, w, h, NB_R2, av_foc[id]);
}
static void nb_pick(void *G, RECT r, int i) {                            /* a look in the picker: its small sign; the one in use has a violet frame */
    float sel = av_sel[i], hot = av_hot[HOT_THEME + i], dn = av_dn[HOT_THEME + i], foc = av_foc[HOT_THEME + i], lift = floorf(SF(2) * hot * (1 - dn) + 0.5f), rad = SF(5);
    float x = (float)r.left, y = (float)r.top - lift, w = (float)(r.right - r.left); void *p; RECT q = { r.left, r.top - (int)lift, r.right, r.bottom - (int)lift };
    g_rr(G, x, y + SF(3) + lift, w, w, rad, AC(0.40f, 0x000000));
    p = rrp(x, y, w, w, rad); GdipSetClipPath(G, p, 0); THEMES[i].skin->chip(G, q); GdipResetClip(G); GdipDeletePath(p);
    g_rr_line(G, x, y, w, w, rad, AC(0.20f + 0.25f * hot, 0xFFFFFF), nb_px());
    if (sel > 0.01f) g_rr_line(G, x - SF(3.5f), y - SF(3.5f), w + SF(7), w + SF(7), rad + SF(3), AC(sel, 0x9273FF), SF(2));
    if (foc > 0.01f) g_rr_line(G, x - SF(3.5f), y - SF(3.5f), w + SF(7), w + SF(7), rad + SF(3), AC(0.95f * foc, 0xFFFFFF), SF(2));      /* (the keyboard: the same frame in white) */
}
static void nb_settings(HDC m, void *G, Surf *s) {
    RECT c = L.set; float x = (float)c.left, y = (float)c.top, w = (float)(c.right - c.left), h = (float)(c.bottom - c.top);
    int lx = c.left + S(24), rw = c.right - c.left - S(48), top = c.top + S(60), row = L.srow; View v; view_get(&v);
    gflush(G);
    sf_rr_soft(s, x, y + SF(10), w, h, NB_R, SF(30), 0x000000, 0.62f, 0, 0);
    sf_rr_g(s, x, y, w, h, NB_R, 0x15141C, 0x0D0C12, 1, 1, 0); sf_rr_line(s, x, y, w, h, NB_R, nb_px(), 0xFFFFFF, 0.13f, 0.05f);
    nb_mark(G, (float)lx, (float)(c.top + S(24)), (float)S(12)); gflush(G);
    text_sp(m, nb_f_lbl, CR(0xE2E1EA), lx + S(11), c.top + S(20), S(200), S(20), L"SETTINGS", DT_SINGLELINE | DT_VCENTER, S(1));
    nb_winbtn(G, L.sclose, HOT_SCLOSE, 3);
    for (int i = 0; i <= 5; i++) nb_rule(G, (float)lx, (float)(top + i * row), (float)rw);
    gflush(G);
    for (int i = 0; i < 2; i++) { int ty = top + i * row, tw = L.tog[i].left - S(20) - lx;
        text(m, nb_f_name, CR(NB_INK), lx, ty + S(14), tw, S(22), SET_T[i], DT_SINGLELINE | DT_END_ELLIPSIS);
        text(m, nb_f_small, CR(NB_DIM), lx, ty + S(37), tw, S(32), SET_S[i], DT_WORDBREAK | DT_END_ELLIPSIS | DT_EDITCONTROL);
        nb_toggle(G, L.tog[i], av_tog[i], i ? HOT_TOG2 : HOT_TOG1); gflush(G); }
    {   int ty = top + 2 * row, tw = L.sw[0].left - S(20) - lx, show = theme_shown(); wchar_t line[96]; swprintf(line, 96, L"%ls  \x2022  %ls", THEMES[show].name, THEMES[show].about);
        text(m, nb_f_name, CR(NB_INK), lx, ty + S(14), tw, S(22), L"Theme", DT_SINGLELINE);
        text(m, nb_f_small, CR(NB_DIM), lx, ty + S(37), tw, S(32), line, DT_WORDBREAK | DT_END_ELLIPSIS | DT_EDITCONTROL);
        for (int i = 0; i < NTHEMES; i++) nb_pick(G, L.sw[i], i); gflush(G); }
    {   int ty = top + 3 * row, tw = L.sfolder.left - S(20) - lx;
        text(m, nb_f_name, CR(NB_INK), lx, ty + S(14), tw, S(22), L"Game folder", DT_SINGLELINE);
        text(m, nb_f_small, CR(NB_DIM), lx, ty + S(37), tw, S(18), g_game, DT_SINGLELINE | DT_PATH_ELLIPSIS);
        nb_button(m, G, L.sfolder, L"OPEN", v.have_dir, HOT_SFOLDER, 0); }
    {   int ty = top + 4 * row, tw = L.sunin.left - S(20) - lx;
        text(m, nb_f_name, CR(NB_INK), lx, ty + S(14), tw, S(22), L"Uninstall the game", DT_SINGLELINE);
        text(m, nb_f_small, CR(NB_DIM), lx, ty + S(37), tw, S(32), v.unin_sub, DT_WORDBREAK | DT_END_ELLIPSIS | DT_EDITCONTROL);
        nb_button(m, G, L.sunin, L"UNINSTALL", v.can_unin, HOT_SUNIN, 1); }
    text(m, nb_f_small, CR(NB_LBL), lx, c.bottom - S(33), rw, S(18), v.foot, DT_SINGLELINE | DT_END_ELLIPSIS);
}

/* ---- per frame: the scene; the wall's stars twinkling; the light the mouse throws on the panels' edges; the players'
   dots; the main button's plasma and the light on its edge; the download's beam; the busy sign; and when the main button
   is pressed, a ring of light that runs out from it over the whole window while the stars are drawn out into lines */
static void nb_edge_light(Surf *s, RECT r, float mx, float my, float a) {      /* the hairline of a panel, lit where the mouse is near */
    float R = SF(250), iR = 1.0f / R; int lw = (int)nb_px(), in = (int)NB_R;
    if (a <= 0.004f || mx < (float)r.left - R || mx > (float)r.right + R || my < (float)r.top - R || my > (float)r.bottom + R) return;
    for (int e = 0; e < 2; e++) for (int k = 0; k < lw; k++) { int yy = e ? r.bottom - 1 - k : r.top + k; float dy = (float)yy + 0.5f - my; uint32_t *row; if (yy < s->y0 || yy >= s->y1 || fabsf(dy) >= R) continue; row = s->px + (size_t)yy * s->W;
        for (int xx = imax(imax(r.left + in, (int)(mx - R)), s->x0); xx < imin(imin(r.right - in, (int)(mx + R) + 1), s->x1); xx++) { float dx = (float)xx + 0.5f - mx, d = sqrtf(dx * dx + dy * dy) * iR, f; if (d >= 1) continue; f = (1 - d) * (1 - d); px_light(row + xx, 0xCDBEFF, a * f * f * 0.80f); } }
    for (int e = 0; e < 2; e++) for (int k = 0; k < lw; k++) { int xx = e ? r.right - 1 - k : r.left + k; float dx = (float)xx + 0.5f - mx; if (xx < s->x0 || xx >= s->x1 || fabsf(dx) >= R) continue;
        for (int yy = imax(imax(r.top + in, (int)(my - R)), s->y0); yy < imin(imin(r.bottom - in, (int)(my + R) + 1), s->y1); yy++) { float dy = (float)yy + 0.5f - my, d = sqrtf(dx * dx + dy * dy) * iR, f; if (d >= 1) continue; f = (1 - d) * (1 - d); px_light(s->px + (size_t)yy * s->W + xx, 0xCDBEFF, a * f * f * 0.80f); } }
}
/* ---- the wall: the same gas far out, behind everything. It is made at a quarter of the size (every other row of it per
   frame), and laid as light only on what is dark: the bare wall takes all of it, the panels' glass less than half, and
   anything bright - letters, signs, buttons - none. The ball's own light falls on what is near it; comets pass behind. */
static uint8_t *nb_wc, *nb_wenv, *nb_wsp; static uint32_t *nb_wv; static int nb_wcw, nb_wch, nb_wW, nb_wH, nb_wfr, nb_wkey; static uint16_t nb_wlut[1024];
static inline int nb_wf(uint32_t c) { return nb_wlut[((c >> 16) & 255) + ((c >> 7) & 0x1FE) + (c & 255)]; }      /* how much of the far light a pixel takes */
static void nb_wstreak(Surf *s, float hx, float hy, float dx, float dy, float len, uint32_t rgb, float a, RECT *skip) {      /* a comet behind the glass: head at h, tail against d */
    for (float d = 0; d < len; d += 1.0f) { float u = 1.0f - d / len, x = hx - dx * d, y = hy - dy * d; int xi = (int)x, yi = (int)y;
        if (xi < s->x0 || xi >= s->x1 - 1 || yi < s->y0 || yi >= s->y1 - 1 || in_rect(skip, xi, yi)) continue;
        { uint32_t *p = s->px + (size_t)yi * s->W + xi; float k = a * u * u * (1.0f / 256.0f); px_light(p, rgb, k * (float)nb_wf(*p)); px_light(p + 1, rgb, 0.4f * k * (float)nb_wf(p[1])); px_light(p + s->W, rgb, 0.4f * k * (float)nb_wf(p[s->W])); } }
}
static void nb_wall(Surf *s, float fade) {
    int W = L.W, H = L.H, cw = W / 4 + 2, ch = H / 4 + 2, full = 0, key, fk = (int)(fade * 256.0f); RECT hr = L.hero; uint8_t pal[256][3];
    if (fade <= 0.004f || !s->px || s->W != W) return; nb_tables(); if (!nb_n1) return;
    if (!nb_wc || nb_wW != W || nb_wH != H) {
        free(nb_wc); free(nb_wenv); free(nb_wsp); free(nb_wv); nb_wc = calloc((size_t)cw * ch, 3); nb_wenv = malloc((size_t)cw * ch); nb_wsp = malloc((size_t)cw * ch); nb_wv = malloc(sizeof(uint32_t) * 2 * (size_t)cw); nb_wW = nb_wH = 0;
        if (!nb_wc || !nb_wenv || !nb_wsp || !nb_wv) { free(nb_wc); free(nb_wenv); free(nb_wsp); free(nb_wv); nb_wc = nb_wenv = nb_wsp = NULL; nb_wv = NULL; return; }
        nb_wW = W; nb_wH = H; nb_wcw = cw; nb_wch = ch; nb_wkey = -1; full = 1;
        for (int j = 0; j < ch; j++) for (int i = 0; i < cw; i++) { float u = (float)(i * 4) / (float)W, v = (float)(j * 4) / (float)H, d = ((u - 0.77f) * 0.72f + (v - 0.30f) * 0.69f) / 0.22f;      /* (most of it in a band from the ball down to the left) */
            nb_wenv[j * cw + i] = (uint8_t)(255.0f * (0.34f + 0.66f * expf(-d * d))); }
        for (int i = 0; i < 1024; i++) nb_wlut[i] = (uint16_t)(i <= 40 ? 256 : i <= 70 ? 256 - (i - 40) * 150 / 30 : i < 250 ? 106 * (250 - i) / 180 : 0);
    }
    key = nb_art_on && nb_ready ? (int)nb_bx * 31 + (int)nb_by * 7 + (int)nb_rb : 0;
    if (key != nb_wkey) { nb_wkey = key; full = 1;                       /* (where the ball's light falls - but not round the window's buttons, which are fine lines) */
        for (int j = 0; j < ch; j++) for (int i = 0; i < cw; i++) { float px = (float)(i * 4), py = (float)(j * 4), dx = px - nb_bx, dy = py - nb_by, d = key ? sqrtf(dx * dx + dy * dy) / nb_rb : 99.0f, bx = fmaxf((float)(L.gear.left - S(12)) - px, 0), by = fmaxf(py - (float)(L.bclose.bottom + S(8)), 0), m = smooth01(sqrtf(bx * bx + by * by) / SF(44));
            nb_wsp[j * cw + i] = (uint8_t)(255.0f * m * clamp01(0.95f * expf(-fmaxf(d - 1.0f, 0) / 0.50f))); if (m < 1.0f) { float u = px / (float)W, v = py / (float)H, q = ((u - 0.77f) * 0.72f + (v - 0.30f) * 0.69f) / 0.22f; nb_wenv[j * cw + i] = (uint8_t)(255.0f * m * (0.34f + 0.66f * expf(-q * q))); } } }
    for (int i = 0; i < 256; i++) { float u = (float)i / 255.0f; uint32_t c = u < 0.5f ? rgb_mix(0x4630B8, 0x8E2C84, u * 2) : rgb_mix(0x8E2C84, 0x127888, (u - 0.5f) * 2);
        c = rgb_mix(rgb_mix(c, 0x4A5470, 0.85f * clamp01(nb_p.cold)), 0x9A2638, 0.60f * clamp01(nb_p.err)); pal[i][0] = (uint8_t)((c >> 16 & 255) * 5 / 8); pal[i][1] = (uint8_t)((c >> 8 & 255) * 5 / 8); pal[i][2] = (uint8_t)((c & 255) * 5 / 8); }
    {   int st = (int)(256.0f * 4.0f * 0.30f / DP), o1x = (int)(fmod(nb_ts * 1.7, 256.0) * 256.0), o1y = (int)(fmod(nb_ts * 0.6, 256.0) * 256.0), o2x = (int)((256.0 - fmod(nb_ts * 2.9, 256.0)) * 256.0), o2y = (int)(fmod(nb_ts * 1.3, 256.0) * 256.0), o3 = (int)(nb_ts * 0.9);
        uint32_t sc = rgb_mix(rgb_mix(rgb_mix(0x7450FF, 0x56607C, clamp01(nb_p.cold)), 0xFF4058, 0.9f * clamp01(nb_p.err)), 0xC4B6FF, 0.7f * clamp01(nb_p.ign)); int sr = (int)(sc >> 16 & 255), sg = (int)(sc >> 8 & 255), sb = (int)(sc & 255), sk = (int)(256.0f * (0.62f + 0.30f * clamp01(nb_p.ign)) * (1.0f - 0.55f * clamp01(nb_p.cold))), dk = (int)(256.0f * (1.0f - 0.55f * clamp01(nb_p.cold)));
        for (int j = full ? 0 : (nb_wfr & 1); j < ch; j += full ? 1 : 2) { uint8_t *o = nb_wc + (size_t)j * cw * 3; const uint8_t *en = nb_wenv + (size_t)j * cw, *sp = nb_wsp + (size_t)j * cw; int V = j * st;
            for (int i = 0; i < cw; i++, o += 3) { int U = i * st, a = nb_nz(nb_n1, U + o1x, V + o1y), b = nb_nz(nb_n2, U * 2 + o2x + a * 120, V * 2 + o2y + a * 70), d = ((a * 3 + b) >> 2) + (en[i] >> 1) - 166, q = (sp[i] * sk) >> 8, r, g, bl; const uint8_t *pc;
                if (d < 0) d = 0; d = (d * d) >> 5; if (d > 255) d = 255; d = (d * dk) >> 8; if (d < 5) d = 0; if (q > 255) q = 255; if (q < 6) q = 0;
                pc = pal[nb_n2[(((V >> 9) + 40) & 255) << 8 | (((U >> 9) + o3) & 255)]];
                r = ((pc[0] * d) >> 8) + ((sr * q) >> 9); g = ((pc[1] * d) >> 8) + ((sg * q) >> 9); bl = ((pc[2] * d) >> 8) + ((sb * q) >> 9);
                o[0] = (uint8_t)(r > 127 ? 127 : r); o[1] = (uint8_t)(g > 127 ? 127 : g); o[2] = (uint8_t)(bl > 127 ? 127 : bl); } }
        nb_wfr++; }
    for (int y = imax(s->y0, 0); y < imin(s->y1, H); y++) { uint32_t *row = s->px + (size_t)y * W, *v = nb_wv; const uint8_t *A = nb_wc + (size_t)(y >> 2) * cw * 3, *B = A + cw * 3; int fy = y & 3, inh = y >= hr.top && y < hr.bottom;
        for (int i = 0; i < cw; i++, A += 3, B += 3) { v[2 * i] = (uint32_t)(A[0] * (4 - fy) + B[0] * fy) << 16 | (uint32_t)(A[2] * (4 - fy) + B[2] * fy); v[2 * i + 1] = (uint32_t)(A[1] * (4 - fy) + B[1] * fy); }
        for (int i = imax(s->x0, 0) >> 2; i < cw - 1; i++) { uint32_t arb = v[2 * i], ag = v[2 * i + 1], brb = v[2 * i + 2], bg = v[2 * i + 3]; int x = i * 4;
            if (x >= s->x1) break; if (!(arb | ag | brb | bg)) continue;
            if (inh && x >= hr.left && x + 3 < hr.right) { i = (hr.right >> 2) - 1; if (i < x >> 2) i = x >> 2; continue; }
            for (int k = 0; k < 4; k++, x++) { uint32_t c, rb, g; int f; if (x < s->x0 || x >= s->x1 || x >= W || (inh && x >= hr.left && x < hr.right)) continue;
                c = row[x]; f = nb_wf(c); if (!f) continue; f = (f * fk) >> 8;
                rb = ((arb * (uint32_t)(4 - k) + brb * (uint32_t)k) >> 4) & 0x007F007Fu; g = ((ag * (uint32_t)(4 - k) + bg * (uint32_t)k) >> 4) & 0x7Fu;
                row[x] = c + (((rb * (uint32_t)f) >> 8) & 0x00FF00FFu) + ((((g * (uint32_t)f) >> 8) & 0xFFu) << 8); } } }
    if (g_motion) for (int q = 0; q < 2; q++) {                          /* comets: one every few seconds, right across the window */
        double per = q ? 10.3 : 6.7, tt = nb_tstar / per + (q ? 0.37 : 0.0); int n = (int)floor(tt); float ph = (float)(tt - floor(tt)) / (q ? 0.13f : 0.19f), h1 = sc_hash(n, 811 + q), h2 = sc_hash(n, 823 + q), an, dx, dy, sx, sy, run;
        if (ph >= 1.0f) continue;
        an = 2.45f + 0.55f * h2; dx = cosf(an); dy = sinf(an); run = (float)(W + H) * 0.80f; sx = (float)W * (0.30f + 0.85f * h1); sy = -(float)H * 0.08f;
        nb_wstreak(s, sx + dx * run * ph, sy + dy * run * ph, dx, dy, SF(170), q ? 0xBFEFFF : 0xE8DCFF, 0.85f * fade * sinf(3.14159265f * ph), &hr); }
}
/* light on the glass that never falls on letters: a small soft dot, a wide soft glow */
static inline float nb_gm(uint32_t c) { int sm = (int)(((c >> 16) & 255) + ((c >> 7) & 0x1FE) + (c & 255)); return sm <= 260 ? 1.0f : sm >= 420 ? 0.0f : (float)(420 - sm) * (1.0f / 160.0f); }
static void nb_gspark(Surf *s, float cx, float cy, float r, uint32_t rgb, float a) {
    float R = r + 1.0f; int x0 = imax(s->x0, (int)floorf(cx - R)), x1 = imin(s->x1, (int)ceilf(cx + R) + 1), y0 = imax(s->y0, (int)floorf(cy - R)), y1 = imin(s->y1, (int)ceilf(cy + R) + 1); if (a <= 0.004f) return;
    for (int yy = y0; yy < y1; yy++) for (int xx = x0; xx < x1; xx++) { float dx = (float)xx + 0.5f - cx, dy = (float)yy + 0.5f - cy, f = 1.0f - sqrtf(dx * dx + dy * dy) / R; uint32_t *p = s->px + (size_t)yy * s->W + xx; if (f > 0) px_light(p, rgb, a * f * f * nb_gm(*p)); }
}
static void nb_gglow(Surf *s, float cx, float cy, float R, uint32_t rgb, float peak) {
    int x0 = imax(s->x0, (int)(cx - R)), x1 = imin(s->x1, (int)(cx + R) + 1), y0 = imax(s->y0, (int)(cy - R)), y1 = imin(s->y1, (int)(cy + R) + 1); float iR = 1.0f / R; if (peak <= 0.004f) return;
    for (int yy = y0; yy < y1; yy++) { uint32_t *row = s->px + (size_t)yy * s->W; float dy = ((float)yy + 0.5f - cy) * iR;
        for (int xx = x0; xx < x1; xx++) { float dx = ((float)xx + 0.5f - cx) * iR, d = dx * dx + dy * dy, f; if (d >= 1) continue; f = 1.0f - sqrtf(d); px_light(row + xx, rgb, peak * f * f * nb_gm(row[xx])); } }
}
/* the server as a small system: a planet, one moon for every open lobby - those with a match on are bright and draw a
   trail -, the two numbers in a soft light, and the ONLINE dot beating like a pulsar. No server: no moons, one dim ring */
static void nb_system(Surf *s, float t, float fade) {
    RECT sv = L.server; int sw = sv.right - sv.left, half = (sw - S(44)) / 2; float n0 = av_num[0], n1 = av_num[1], avail = (float)(sv.right - S(20)) - (float)(sv.left + S(22) + half + S(60)), R = fminf(avail * 0.5f, SF(48)), cx = (float)(sv.right - S(20)) - R, cy = (float)(sv.top + S(86));
    const float ct = 0.9553f, st = -0.2955f, br = 0.5f + 0.5f * sinf(t * 0.9f); int off = g_state == ST_OFFLINE || n0 < 0;
    if (fade <= 0.004f) return;
    for (int i = 0; i < 2; i++) if (av_num[i] >= 0) nb_gglow(s, (float)(sv.left + S(22) + i * half) + SF(24), (float)(sv.top + S(84)), SF(54), 0x7B5CFF, (0.15f + 0.05f * br) * fade);
    if (nb_pul_on) { float ph = (float)fmod((double)t, 1.9) / 1.9f, q = 1.0f - ph; if (!g_motion) ph = 0.35f, q = 0.65f;
        nb_spark(s, nb_pul_x, nb_pul_y, SF(2.6f), 0xFFFFFF, 0.90f * expf(-ph * 7.0f) * fade);
        for (int k = 0; k < 26; k++) { float a = (float)k * (6.2831853f / 26.0f), rr = SF(3) + SF(12) * ph; nb_gspark(s, nb_pul_x + rr * cosf(a), nb_pul_y + rr * sinf(a), SF(0.5f), NB_GOOD, 0.60f * q * q * fade); } }
    if (R < SF(17)) return;
    {   int nl = off ? 0 : (int)ceilf(fminf(n0, 8.0f)), nm = n1 <= 0 ? 0 : imin(nl, ((int)n1 + 9) / 10); uint32_t pc = off ? 0x6A7088 : nb_mix3(0x9478FF);
        if (off) for (int k = 0; k < 44; k++) { float a = (float)k * (6.2831853f / 44.0f), ex = R * 0.80f * cosf(a), ey = R * 0.80f * 0.42f * sinf(a); nb_gspark(s, cx + ex * ct - ey * st, cy + ex * st + ey * ct, SF(0.4f), 0x8088A0, 0.22f * fade); }
        for (int i = 0; i < nl; i++) { float ri = R * (0.40f + 0.60f * (float)(i + 1) / (float)nl), al = clamp01(n0 - (float)i) * fade, w = 0.50f * powf(R / ri, 1.5f), a0 = sc_hash(i, 91) * 6.2831853f + t * w, ex, ey; int hot = i >= nl - nm;
            for (int k = 0; k < 40; k++) { float a = (float)k * (6.2831853f / 40.0f); ex = ri * cosf(a); ey = ri * 0.52f * sinf(a); nb_gspark(s, cx + ex * ct - ey * st, cy + ex * st + ey * ct, SF(0.45f), 0xA998FF, (hot ? 0.42f : 0.28f) * al); }
            if (hot) for (int k = 10; k >= 1; k--) { float a = a0 - (float)k * 0.075f, u = 1.0f - (float)k / 11.0f; ex = ri * cosf(a); ey = ri * 0.52f * sinf(a); nb_gspark(s, cx + ex * ct - ey * st, cy + ex * st + ey * ct, SF(1.1f), 0xBFEFFF, 0.70f * u * u * al); }
            ex = ri * cosf(a0); ey = ri * 0.52f * sinf(a0); nb_gspark(s, cx + ex * ct - ey * st, cy + ex * st + ey * ct, hot ? SF(2.4f) : SF(1.7f), hot ? 0xE6F7FF : 0xB7A4FF, (hot ? 1.0f : 0.75f) * al); }
        nb_gspark(s, cx, cy, SF(6.5f), pc, (off ? 0.40f : 1.0f) * fade); if (!off) { nb_gglow(s, cx, cy, SF(15), pc, 0.30f * fade); nb_gspark(s, cx - SF(1.6f), cy - SF(1.6f), SF(2.2f), 0xFFFFFF, 0.75f * fade); } }
}
/* the patch notes, per frame: the stars twinkle, a light runs down the constellation, the line under the mouse is lit, a light sweeps the version tag now and then */
static void nb_notes_fx(Surf *s, float t, float fade) {
    RECT b = L.ntext; Surf c = *s; c.x0 = imax(c.x0, b.left - S(8)); c.x1 = imin(c.x1, b.right); c.y0 = imax(c.y0, b.top); c.y1 = imin(c.y1, b.bottom);
    if (fade <= 0.004f) return;
    for (int i = 0; i < nb_nt_n; i++) if (nb_nt_y[i] > (float)(b.top + S(8)) && nb_nt_y[i] < (float)(b.bottom - S(8))) nb_spark(&c, nb_nt_x[i], nb_nt_y[i], SF(1.7f), 0xFFFFFF, 0.55f * fade * (0.5f + 0.5f * sinf(t * (1.1f + 0.23f * (float)(i % 5)) + (float)i * 2.4f)));
    if (g_motion && nb_nt_n >= 2) { float u = (float)fmod((double)t * 0.20, 1.5), p = u * (float)(nb_nt_n - 1); int i = (int)p;
        if (u < 1.0f && i < nb_nt_n - 1 && nb_nt_y[i + 1] - nb_nt_y[i] <= SF(44)) { float f = p - (float)i; nb_gspark(&c, nb_nt_x[i] + (nb_nt_x[i + 1] - nb_nt_x[i]) * f, nb_nt_y[i] + (nb_nt_y[i + 1] - nb_nt_y[i]) * f, SF(1.5f), 0xE6DCFF, 0.95f * fade); } }
    if (nb_min > 0.01f && in_rect(&b, g_mouse.x, g_mouse.y)) { float my = (float)g_mouse.y + 0.5f, mx = (float)g_mouse.x, hh = SF(12), iw = 1.0f / SF(460);
        for (int yy = imax(c.y0, (int)(my - hh)); yy < imin(c.y1, (int)(my + hh) + 1); yy++) { uint32_t *row = s->px + (size_t)yy * s->W; float fy = 1.0f - fabsf((float)yy + 0.5f - my) / hh; if (fy <= 0) continue;
            for (int xx = c.x0; xx < c.x1; xx++) { float fx = 1.0f - fabsf((float)xx - mx) * iw; if (fx > 0) px_light(row + xx, 0x9A86FF, 0.13f * nb_min * fade * fy * fy * fx * nb_gm(row[xx])); } } }
    if (nb_vt_on && g_motion) { float ph = (float)fmod((double)t, 8.0) / 0.9f; if (ph < 1.0f) { Surf q = *s; q.x0 = imax(q.x0, nb_vt.left); q.x1 = imin(q.x1, nb_vt.right); q.y0 = imax(q.y0, nb_vt.top); q.y1 = imin(q.y1, nb_vt.bottom);
            nb_gglow(&q, (float)nb_vt.left - SF(16) + ph * ((float)(nb_vt.right - nb_vt.left) + SF(32)), (float)(nb_vt.top + nb_vt.bottom) * 0.5f, SF(18), 0xFFFFFF, 0.34f * fade); } }
}
/* the play bar, per frame: lights that travel on the dividers, a dot on the orbit round the Steam picture (green while the
   game runs), and while a download runs a beam of plasma along the bar's lower edge as far as the download has come */
static void nb_bar_fx(Surf *s, float t, double now, float fade) {
    RECT a = L.act; if (fade <= 0.004f) return;
    if (nb_sd_on) { float u = 0.5f + 0.5f * sinf(t * 0.8f), y = nb_sd_y + SF(38) * u; nb_gglow(s, nb_sd_x + 0.5f, y, SF(9), 0x8E78FF, 0.22f * fade); nb_gspark(s, nb_sd_x + 0.5f, y, SF(1.2f), 0xD8CCFF, 0.85f * fade); }
    {   float x = (float)(a.right - S(262)) + 0.5f, u = 0.5f + 0.5f * sinf(t * 0.55f + 1.3f), y = (float)(a.top + S(20)) + (float)(a.bottom - a.top - S(40)) * u; nb_gglow(s, x, y, SF(10), 0x8E78FF, 0.22f * fade); nb_gspark(s, x, y, SF(1.2f), 0xD8CCFF, 0.85f * fade); }
    if (nb_av_on) { float R = SF(30), an = t * 0.9f; uint32_t dc = g_state == ST_RUNNING ? NB_GOOD : 0xD8CCFF;
        for (int k = 9; k >= 0; k--) { float q = an - (float)k * 0.09f, u = 1.0f - (float)k / 10.0f; nb_gspark(s, nb_av_x + R * cosf(q), nb_av_y + R * sinf(q), k ? SF(0.8f) : SF(1.7f), dc, (k ? 0.5f * u * u : 1.0f) * fade); } }
    if (g_state == ST_DOWNLOADING && av_prog > 0.0005f && nb_n1) { float p = clamp01(av_prog), x0 = (float)a.left + NB_R, x1 = x0 + ((float)(a.right - a.left) - 2 * NB_R) * p; int yb = a.bottom - 1 - (int)nb_px(), off = (int)fmod(nb_plt * 90.0, 256.0), hg = S(22), core = imax(1, S(2));
        for (int yy = imax(s->y0, yb - hg); yy <= imin(s->y1 - 1, yb); yy++) { uint32_t *row = s->px + (size_t)yy * s->W; float fy = 1.0f - (float)(yb - yy) / (float)hg; int in = yb - yy < core; fy = fy * fy * fy;
            for (int xx = imax(s->x0, (int)x0); xx < imin(s->x1, (int)x1); xx++) { float hd = smooth01(((float)xx - (x1 - SF(110))) / SF(110)); uint32_t c = rgb_mix(0x7A4DFF, 0x62DCF6, (float)nb_n1[(((yy * 7) & 255) << 8) | ((xx * 2 - off) & 255)] * (1.0f / 255.0f));
                px_light(row + xx, c, fade * (in ? 0.50f + 0.50f * hd : (0.10f + 0.22f * hd) * fy * nb_gm(row[xx]))); } }
        sf_glow(s, x1, (float)yb, SF(15), 0x8FB8FF, 0.45f * fade); nb_spark(s, x1, (float)yb, SF(2.2f), 0xFFFFFF, fade);
        if (g_motion) for (int i = 0; i < 8; i++) { float ph = (float)fmod(now * 0.8 + (double)i / 8.0, 1.0); nb_gspark(s, x1 - ph * SF(64), (float)yb - ph * SF(16) * sc_hash(i, 933), SF(0.8f), i & 1 ? 0xBFF2FF : 0xE0D2FF, (1 - ph) * (1 - ph) * 0.9f * fade); } }
}
/* the window's buttons under the mouse: a star's flare behind the sign - a small red nova behind the cross -, drawn in when pressed. And now and then a glint on the logo */
static void nb_flare(Surf *s, RECT r, float hot, float dn, int nova, float fade) {
    float cx = (float)(r.left + r.right) * 0.5f, cy = (float)(r.top + r.bottom) * 0.5f, k = hot * (1.0f - 0.55f * dn), Lh = SF(20) * k, a = hot * fade; uint32_t c = nova ? 0xFF3A5C : 0xCFC2FF, lc = nova ? 0xFF8098 : 0xFFFFFF; int yy = (int)cy, xx0 = (int)cx;
    if (a <= 0.01f) return;
    nb_gglow(s, cx, cy, (nova ? SF(25) : SF(20)) * (0.35f + 0.65f * k), c, (nova ? 0.90f : 0.50f) * a); if (nova) nb_gglow(s, cx, cy, SF(11) * k + 1.0f, 0xFFD0D8, 0.55f * a);
    for (int d = -(int)Lh; d <= (int)Lh; d++) { float f = 1.0f - fabsf((float)d) / (Lh + 1.0f); int x = xx0 + d, y2 = yy + d * 3 / 5; f = f * f * 0.60f * a;
        if (x >= s->x0 && x < s->x1 && yy >= s->y0 && yy < s->y1) { uint32_t *p = s->px + (size_t)yy * s->W + x; px_light(p, lc, f * nb_gm(*p)); }
        if (xx0 >= s->x0 && xx0 < s->x1 && y2 >= s->y0 && y2 < s->y1) { uint32_t *p = s->px + (size_t)y2 * s->W + xx0; px_light(p, lc, f * nb_gm(*p)); } }
}
static void nb_title_fx(Surf *s, float t, float fade) {
    nb_flare(s, L.gear, av_hot[HOT_GEAR], av_dn[HOT_GEAR], 0, fade); nb_flare(s, L.bmin, av_hot[HOT_MIN], av_dn[HOT_MIN], 0, fade); nb_flare(s, L.bclose, av_hot[HOT_CLOSE], av_dn[HOT_CLOSE], 1, fade);
    if (g_motion) { float ph = (float)fmod((double)t, 11.0) / 0.7f; if (ph < 1.0f) { float a = sinf(3.14159265f * ph) * fade, x = (float)L.logo.right - SF(4), y = (float)L.logo.top + SF(5), l = SF(8) * a;
            nb_spark(s, x, y, SF(1.5f), 0xFFFFFF, a); nb_streak(s, x, y, x - l, y, SF(0.5f), 0xFFFFFF, 0.8f * a, 0.0f); nb_streak(s, x, y, x + l, y, SF(0.5f), 0xFFFFFF, 0.8f * a, 0.0f); nb_streak(s, x, y, x, y - l, SF(0.5f), 0xFFFFFF, 0.8f * a, 0.0f); nb_streak(s, x, y, x, y + l, SF(0.5f), 0xFFFFFF, 0.8f * a, 0.0f); } }
}
/* a press of the mouse anywhere: a small ring of starlight runs out from the place (it never falls on letters) */
static void nb_click_fx(Surf *s, double now, float fade) {
    float age = (float)(now - g_click_t0), p, e, R, cx = (float)g_click.x + 0.5f, cy = (float)g_click.y + 0.5f; if (!g_motion || age < 0 || age >= 0.85f || fade <= 0.004f) return;
    p = age / 0.85f; e = ease_out(p); R = SF(7) + SF(64) * e;
    nb_gglow(s, cx, cy, SF(26), 0xB9A8FF, 0.40f * (1 - p) * (1 - p) * (1 - p) * fade);
    for (int k = 0; k < 44; k++) { float h1 = sc_hash(k, 951), h2 = sc_hash(k, 967), a = ((float)k + h1) * (6.2831853f / 44.0f), rr = R * (0.86f + 0.22f * h2); nb_gspark(s, cx + rr * cosf(a), cy + rr * sinf(a), k % 4 ? SF(0.6f) : SF(1.2f), k % 3 ? 0xFFFFFF : 0xBFEFFF, (0.35f + 0.65f * h2) * (1 - p) * (1 - p) * fade); }
}
static float nb_warp_now(double now) {                                  /* how far the stars are drawn out: up fast after the press, down slowly */
    double a = now - g_pulse_t0; float p; if (!g_motion || a < 0 || a >= 0.70) return 0;
    p = (float)(a / 0.70); return p < 0.22f ? smooth01(p / 0.22f) : 1.0f - smooth01((p - 0.22f) / 0.78f);
}
static void nb_fx(HDC m, Surf *s, float fade) {
    double now = now_s(); void *G = NULL; float t;
    if (!s->px) return;
    nb_tick(); t = (float)nb_tstar;
    nb_wall(s, fade);
    if (nb_art_on) nb_scene(s, 1, nb_warp_now(now));
    if (g_motion && fade > 0.004f) {                                     /* some of the wall's stars twinkle (not where there is something to read) */
        int n = nb_wall_n(); RECT ex = rc_grow(L.ntext, S(10), S(6));
        for (int i = 0; i < n; i += 2) { float x = sc_hash(i, 601) * (float)L.W, y = sc_hash(i, 613) * (float)L.H, mg = sc_hash(i, 617), hc = sc_hash(i, 631), a; int xi = (int)x, yi = (int)y;
            if (in_rect(&L.hero, xi, yi) || in_rect(&ex, xi, yi) || in_rect(&L.act, xi, yi) || (in_rect(&L.server, xi, yi) && yi < L.server.top + S(170)) || yi < L.tb) continue;
            a = (0.16f + 0.60f * mg * mg) * (0.5f + 0.5f * sinf(t * (0.8f + 1.8f * hc) + hc * 40.0f)) * fade * (in_rect(&L.notes, xi, yi) || in_rect(&L.server, xi, yi) ? 0.30f : 1.0f);
            nb_spark(s, x, y, SF(0.34f) + SF(0.40f) * mg, 0xFFFFFF, a); } }
    if (nb_min > 0.01f && av_set < 0.01f) {                              /* the mouse: its light on the edges of the panels near it, a breath of light on the glass under it */
        float mx = (float)g_mouse.x + 0.5f, my = (float)g_mouse.y + 0.5f; RECT *pr[4] = { &L.hero, &L.act, &L.notes, &L.server };
        for (int i = 0; i < 4; i++) nb_edge_light(s, *pr[i], mx, my, nb_min);
        for (int i = 1; i < 4; i++) if (in_rect(pr[i], g_mouse.x, g_mouse.y)) { Surf c = *s; c.x0 = imax(s->x0, pr[i]->left + 1); c.x1 = imin(s->x1, pr[i]->right - 1); c.y0 = imax(s->y0, pr[i]->top + 1); c.y1 = imin(s->y1, pr[i]->bottom - 1);
            sf_glow(&c, mx, my, SF(190), 0x7B62EA, 0.050f * nb_min); }
    }
    if (nb_mp_on && fade > 0.004f) {                                     /* one dot for every player in a match, violet against white, never quite still */
        static const float ux[11] = { 0.44f, 0.31f, 0.19f, 0.06f, 0.42f, 0.33f, 0.17f, 0.30f, 0.36f, 0.20f, 0.21f }, uy[11] = { 0.38f, 0.56f, 0.40f, 0.50f, 0.66f, 0.30f, 0.64f, 0.84f, 0.12f, 0.16f, 0.86f };
        float n = av_num[1] < 0 ? 0 : av_num[1]; if (n > 22) n = 22;
        for (int i = 0; i < 22; i++) { float a = clamp01(n - (float)i) * fade, h1 = sc_hash(i, 41), h2 = sc_hash(i, 77), x, y; int away = i & 1, k = i >> 1; if (a <= 0.01f) break;
            x = nb_mp_x + nb_mp_w * (away ? 1.0f - ux[k] : ux[k]) + SF(3.0f) * sinf(t * (0.35f + 0.40f * h1) + h2 * 6.28f);
            y = nb_mp_y + nb_mp_h * (away ? 1.0f - uy[k] : uy[k]) + SF(2.4f) * sinf(t * (0.30f + 0.40f * h2) + h1 * 6.28f);
            sf_disc(s, x, y, SF(2.6f), 0, away ? 0xECEBF3 : 0x9477FF, a); }
    }
    if (av_set < 0.99f) { nb_system(s, t, fade); nb_notes_fx(s, t, fade); nb_bar_fx(s, t, now, fade); nb_title_fx(s, t, fade); nb_click_fx(s, now, fade); }
    if (!g_fx_dyn) return;
    if (nb_pl_go) {                                                      /* the main button: its plasma flows, a light travels round its edge (faster under the mouse); then its sign and word again */
        RECT r = L.play; float hot = av_hot[HOT_PLAY], dn = av_dn[HOT_PLAY], x = (float)r.left + 0.5f, y = (float)r.top + nb_px() * dn + 0.5f, w = (float)(r.right - r.left) - 1, h = (float)(r.bottom - r.top) - 1;
        nb_plasma(s, r.left, r.top + (int)(nb_px() * dn + 0.5f), hot, dn);
        if (g_motion) { float P = nb_perim(w, h, NB_PCUT), head = P * (float)fmod(nb_orb, 1.0), len = SF(64) + SF(46) * hot, ox, oy;
            for (float d = 0; d < len; d += 1.0f) { float u = 1.0f - d / len; nb_edge_at(x, y, w, h, NB_PCUT, head - d, &ox, &oy); nb_spark(s, ox, oy, SF(0.75f), 0xFFFFFF, u * u * (0.70f + 0.30f * hot)); }
            nb_edge_at(x, y, w, h, NB_PCUT, head, &ox, &oy); sf_glow(s, ox, oy, SF(13), 0xD9C8FF, 0.42f + 0.25f * hot); nb_spark(s, ox, oy, SF(1.5f), 0xFFFFFF, 1.0f); }
        G = graphics_on(m);
        if (nb_pl_icon != IC_BUSY) nb_icon(G, nb_pl_icon == IC_PLAY ? NB_I_PLAY : nb_pl_icon == IC_INSTALL ? NB_I_DOWN : NB_I_REFRESH, nb_ic_x, nb_ic_y, 1.2f, 0xFFFFFFFF, SF(2.0f));
        type_line(G, nb_cond, 700, 0, nb_pl_px, nb_pl_txt, nb_pl_tr, nb_pl_tx, nb_ic_y + SF(0.5f), 0, 0xFFFFFFFF, 0xFFFFFFFF);
    }
    if (nb_bar_on && av_prog > 0.0005f) {                                /* the download: a beam of plasma, brightest at its head; sparks fall back from it while it runs */
        float p = clamp01(av_prog), th = floorf(SF(4) + 0.5f), x0 = nb_bar_x0, fw = (nb_bar_x1 - x0) * p, y = nb_bar_y, hx; int run = g_state == ST_DOWNLOADING, yt = (int)(y - th * 0.5f), sc = (int)(256.0f * 2.0f / DP), off = (int)(fmod(nb_plt * 110.0, 256.0) * 256.0);
        if (fw < th) fw = th; hx = x0 + fw - th * 0.5f;
        if (G) gflush(G);
        for (int yy = imax(yt, s->y0); yy < imin(yt + (int)th, s->y1); yy++) { uint32_t *row = s->px + (size_t)yy * s->W;
            for (int xx = imax((int)x0, s->x0); xx < imin((int)(x0 + fw), s->x1); xx++) { int v = nb_n1 ? nb_n1[(((yy * 9) & 255) << 8) | ((((xx - (int)x0) * sc - off) >> 8) & 255)] : 128; float hd = smooth01(((float)xx - (hx - SF(70))) / SF(70));
                row[xx] = 0xFF000000u | rgb_mix(rgb_mix(0x6A3DF2, 0x62DCF6, (float)v * (1.0f / 255.0f)), 0xFFFFFF, run ? 0.75f * hd * hd : 0.25f * hd); } }
        if (run) { if (g_motion) for (int i = 0; i < 9; i++) { float ph = (float)fmod(now * 0.9 + (double)i / 9.0, 1.0), h1 = sc_hash(i, 911), dx = ph * SF(58), a = (1 - ph) * (1 - ph) * 0.85f;
                if (hx - dx > x0) nb_spark(s, hx - dx, y + (h1 - 0.5f) * SF(16) * ph, SF(0.7f), i & 1 ? 0xBFF2FF : 0xE0D2FF, a); }
            sf_glow(s, hx, y, SF(13), 0x8FB8FF, 0.42f); }
        nb_spark(s, hx, y, SF(1.7f), 0xFFFFFF, 1.0f);
    }
    if (nb_busy_on && spinning()) { float a = g_spin * 3.14159265f / 180.0f, R = SF(8); if (!G) G = graphics_on(m);      /* busy: a small body on its orbit */
        g_ring(G, nb_ic_x, nb_ic_y, R, AC(0.24f, nb_ic_rgb), SF(1.6f));
        g_arc(G, nb_ic_x, nb_ic_y, R, g_spin - 70.0f, 70.0f, AC(0.55f, nb_ic_rgb), SF(1.6f), 0);
        g_disc(G, nb_ic_x + R * cosf(a), nb_ic_y + R * sinf(a), SF(2.6f), AC(1, nb_ic_rgb)); }
    else if (nb_busy_on) { if (!G) G = graphics_on(m); nb_icon(G, NB_I_REFRESH, nb_ic_x, nb_ic_y, 1.2f, AC(1, nb_ic_rgb), SF(2.0f)); }
    if (nb_run_on && g_motion) { float ph = (float)fmod(now, 2.4) / 2.4f; if (!G) G = graphics_on(m);      /* the game runs: a ring leaves the green dot */
        g_ring(G, nb_ic_x, nb_ic_y, SF(5) + SF(10) * ease_out(ph), AC(0.50f * (1 - ph) * (1 - ph), NB_GOOD), SF(1.4f)); }
    if (G) { gflush(G); GdipDeleteGraphics(G); G = NULL; }
    if (g_motion && now - g_pulse_t0 >= 0 && now - g_pulse_t0 < 0.80) {  /* pressed: a ring of light runs out from the button across the window */
        float ph = (float)((now - g_pulse_t0) / 0.80), e = ease_out(ph), a = (1 - ph) * (1 - ph); RECT r = L.play; float x = (float)r.left, y = (float)r.top, w = (float)(r.right - r.left), h = (float)(r.bottom - r.top), cx = x + w * 0.5f, cy = y + h * 0.5f, P = nb_perim(w, h, NB_PCUT);
        for (int q = 0; q < 2; q++) { float Rr = (SF(30) + e * sqrtf((float)L.W * (float)L.W + (float)L.H * (float)L.H) * 0.95f) * (q ? 0.80f : 1.0f); int n = (int)(6.2831853f * Rr / 1.7f); if (n > 5200) n = 5200;
            for (int i = 0; i < n; i++) { float an = (float)i * 6.2831853f / (float)n, px = cx + Rr * cosf(an), py = cy + Rr * sinf(an); if (px < -2 || py < -2 || px > (float)L.W + 2 || py > (float)L.H + 2) continue;
                nb_spark(s, px, py, q ? SF(2.2f) : SF(1.0f), q ? 0x8E78FF : 0xE6DCFF, (q ? 0.10f : 0.55f) * a); } }
        if (ph < 0.45f) { float fl = 1.0f - ph / 0.45f; (void)P; sf_rr_soft(s, x, y, w, h, floorf(NB_R), SF(22), 0xB9A2FF, 0.60f * fl * fl, 1, 1); } }      /* (and the button itself flares) */
}
/* ---- the opening and the closing. Opening: while the logo stands in the middle the stars rush in from outside towards
   the place of the ball and come to rest where the wall has them; when the picture has risen into place the ball flashes.
   Closing: the whole window falls into the ball and is gone in a flash. */
static uint32_t *nb_scr; static size_t nb_scr_n;
static int nb_stage(HDC m, Surf *f, const uint32_t *ui, int kind, double t) {
    float W = (float)L.W, H = (float)L.H, cx = nb_ready && nb_art_on ? nb_bx : W * 0.74f, cy = nb_ready && nb_art_on ? nb_by : H * 0.28f; (void)m;
    if (kind == 0) { float a = seg(t, 0.10, 0.30) * (1.0f - seg(t, 1.20, 0.55)); int n = nb_wall_n();
        nb_last_amb = g_amb_t; if (nb_last_now >= 0) nb_last_now = now_s();      /* (the scene's clocks wait for the opening to end) */
        if (!g_motion || a <= 0.004f) return 0;
        for (int i = 0; i < n; i++) { float x = sc_hash(i, 601) * W, y = sc_hash(i, 613) * H, mg = sc_hash(i, 617), st = 0.10f + 0.34f * sc_hash(i, 641), e0 = ease_out(seg(t, st, 0.95)), e1 = ease_out(seg(t - 0.075, st, 0.95)), k0 = 1.0f + 3.4f * (1 - e0) * (1 - e0), k1 = 1.0f + 3.4f * (1 - e1) * (1 - e1);
            float ax = cx + (x - cx) * k0, ay = cy + (y - cy) * k0, bx = cx + (x - cx) * k1, by = cy + (y - cy) * k1; if ((ax < 0 && bx < 0) || (ay < 0 && by < 0) || (ax > W && bx > W) || (ay > H && by > H)) continue;
            nb_streak(f, ax, ay, bx, by, SF(0.55f) + SF(0.35f) * mg, 0xE4DCFF, a * (0.30f + 0.60f * mg), 0.0f); }
        return 0; }
    if (kind == 1) { float b = (float)((t - 1.50) / 0.21), e = seg(t, 0.96 + 0.085, 0.60), dy = (1 - e) * (float)S(30), fx = cx + 0.7745f * nb_rb, fy = cy - 0.6326f * nb_rb;      /* (the star behind the ball's edge lights up) */
        nb_wall(f, seg(t, 1.00, 0.80));
        if (!nb_ready || !nb_art_on || !g_motion) return 0;
        if (t >= 1.66) nb_scene(f, 1, 0.0f);                              /* (the picture is in its place: from here on it is the living one) */
        b = 1.0f - b * b; if (b > 0) { Surf q = *f; q.x0 = imax(q.x0, nb_hr.left + 1); q.x1 = imin(q.x1, nb_hr.right - 1); q.y0 = imax(q.y0, nb_hr.top + 1 + (int)dy); q.y1 = imin(q.y1, nb_hr.bottom - 1 + (int)dy); b *= b;
            sf_glow(&q, fx, fy + dy, nb_rb * 2.3f, 0xAFC0FF, 0.50f * b * e); sf_glow(&q, fx, fy + dy, nb_rb * 0.55f, 0xFFFFFF, 0.85f * b * e);
            nb_streak(&q, fx, fy + dy, fx - nb_rb * 2.6f * b, fy + dy, SF(1.1f), 0xFFFFFF, 0.80f * b * e, 0.0f); nb_streak(&q, fx, fy + dy, fx + nb_rb * 2.6f * b, fy + dy, SF(1.1f), 0xFFFFFF, 0.80f * b * e, 0.0f); }
        return 0; }
    {   size_t n = (size_t)L.W * L.H; float p = clamp01((float)(t / 0.34)), e = p * p * (3 - 2 * p), sc = 1.0f - 0.985f * e * (0.35f + 0.65f * e), al = 1.0f - smooth01((p - 0.50f) / 0.50f), inv = 1.0f / sc, bell = sinf(3.14159265f * clamp01(p * 1.05f)); uint32_t bg = 0xFF000000u | TH->bg; int ka = (int)(al * 256.0f);
        if (!g_motion || !ui || !f->px) return 0;
        if (nb_scr_n != n) { free(nb_scr); nb_scr = malloc(n * 4); nb_scr_n = nb_scr ? n : 0; } if (!nb_scr) return 0;
        memcpy(nb_scr, ui, n * 4);
        { Surf q = *f; q.px = nb_scr; nb_wall(&q, 1.0f); if (nb_ready && nb_art_on) nb_scene(&q, 1, 0.0f); }
        for (int yy = 0; yy < L.H; yy++) { uint32_t *o = f->px + (size_t)yy * L.W; int sy = (int)floorf(cy + ((float)yy + 0.5f - cy) * inv), fx = (int)((cx + (0.5f - cx) * inv) * 65536.0f), st = (int)(inv * 65536.0f); const uint32_t *src;
            if (sy < 0 || sy >= L.H || ka <= 0) { for (int xx = 0; xx < L.W; xx++) o[xx] = bg; continue; }
            src = nb_scr + (size_t)sy * L.W;
            for (int xx = 0; xx < L.W; xx++, fx += st) { int sx = fx >> 16; uint32_t c; if (sx < 0 || sx >= L.W) { o[xx] = bg; continue; }
                c = src[sx]; if (ka < 256) { uint32_t rb = (((c & 0xFF00FFu) * (uint32_t)ka + (bg & 0xFF00FFu) * (uint32_t)(256 - ka)) >> 8) & 0xFF00FFu, g = (((c & 0xFF00u) * (uint32_t)ka + (bg & 0xFF00u) * (uint32_t)(256 - ka)) >> 8) & 0xFF00u; c = 0xFF000000u | rb | g; }
                o[xx] = c; } }
        if (bell > 0.01f) { float R0 = nb_ready ? nb_rb : SF(80), k = bell * p, Ls = W * 0.30f * k; sf_glow(f, cx, cy, R0 * (0.8f + 2.2f * bell), 0xBFCBFF, 0.55f * bell); sf_glow(f, cx, cy, R0 * 0.55f, 0xFFFFFF, 0.90f * k);
            nb_streak(f, cx, cy, cx - Ls, cy, SF(1.2f), 0xFFFFFF, 0.90f * k, 0.0f); nb_streak(f, cx, cy, cx + Ls, cy, SF(1.2f), 0xFFFFFF, 0.90f * k, 0.0f); }      /* (the last of it: a star that goes out) */
        return 1; }
}
/* this look as a small sign: the ball with its ring in a cloud of violet */
static void nb_chip(void *G, RECT r) {
    if (look_pic(G, r, T_NEBULA)) return;      /* build 39: a piece of this look's own picture; below, the sign of the builds before, if the picture is not there */
    float x = (float)r.left, y = (float)r.top, w = (float)(r.right - r.left), h = (float)(r.bottom - r.top), u = w / 28.0f, bx = x + 14.5f * u, by = y + 14.5f * u; void *p = rrp(x, y, w, h, 0), *b, *pen;
    g_fill_v(G, p, y, y + h, 0xFF07061A, 0xFF05040C); GdipDeletePath(p);
    for (int k = 0; k < 2; k++) { float cx = x + (k ? 20.0f : 8.0f) * u, cy = y + (k ? 8.0f : 19.0f) * u, rr = (k ? 12.0f : 12.5f) * u; DWORD sur = 0; INT n = 1; GpPointF c = { cx, cy }; uint32_t col = k ? 0x3BC8E6 : 0xD04CD0;
        GdipCreatePath(0, &p); GdipAddPathEllipse(p, cx - rr, cy - rr, 2 * rr, 2 * rr);
        if (GdipCreatePathGradientFromPath(p, &b) == 0 && b) { GdipSetPathGradientCenterColor(b, AC(k ? 0.50f : 0.62f, col)); sur = AC(0, col); GdipSetPathGradientSurroundColorsWithCount(b, &sur, &n); GdipSetPathGradientCenterPoint(b, &c); GdipFillPath(G, b, p); GdipDeleteBrush(b); }
        GdipDeletePath(p); }
    pen = nb_pen(AC(0.95f, 0xC9B4FF), 1.5f * u); GdipDrawArc(G, pen, bx - 11.5f * u, by - 3.2f * u, 23.0f * u, 6.4f * u, 180.0f, 180.0f); GdipDeletePen(pen);
    g_disc(G, bx, by, 6.6f * u, 0xFF0B0A1C); g_arc(G, bx, by, 6.1f * u, 265.0f, 110.0f, AC(1, 0xA9D4FF), 1.1f * u, 1);
    pen = nb_pen(AC(1, 0xE0D0FF), 1.5f * u); GdipDrawArc(G, pen, bx - 11.5f * u, by - 3.2f * u, 23.0f * u, 6.4f * u, 0.0f, 180.0f); GdipDeletePen(pen);
    g_disc(G, x + 22.5f * u, y + 5.0f * u, 0.9f * u, 0xFFFFFFFF); g_disc(G, x + 5.0f * u, y + 6.0f * u, 0.65f * u, AC(0.9f, 0xFFFFFF));
}
static const Skin SK_NEBULA = { nb_fonts, nb_layout, nb_backdrop, nb_paint, nb_settings, nb_fx, nb_chip, 60.0f, 1, nb_stage };
