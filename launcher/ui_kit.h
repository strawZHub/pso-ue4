/* ui_kit.h - build 35: what every look draws with.
 * Two ways of drawing work on the same picture: GDI / GDI+ (text, paths, pictures) and direct pixel work (soft shadows,
 * glows, grain, gradients without bands, shapes with exact soft edges). After GDI / GDI+ drawing and before pixel work,
 * call gflush(G) so that everything already drawn has arrived in the pixels. Colours are 0xRRGGBB, strengths 0 .. 1. */
int WINAPI GdipFlush(void *, int);
int WINAPI GdipCreatePath2I(const GpPointI *, const BYTE *, INT, int, void **);
int WINAPI GdipCreateImageAttributes(void **);
int WINAPI GdipDisposeImageAttributes(void *);
int WINAPI GdipSetImageAttributesColorMatrix(void *, int, BOOL, const float *, const float *, int);
int WINAPI GdipSaveImageToFile(void *, const WCHAR *, const CLSID *, const void *);
int WINAPI GdipSetWorldTransform(void *, void *);
int WINAPI GdipRotateWorldTransform(void *, float, int);
int WINAPI GdipScaleWorldTransform(void *, float, float, int);
int WINAPI GdipSetPathFillMode(void *, int);
int WINAPI GdipSetPenDashOffset(void *, float);
int WINAPI GdipSetPenDashCap197819(void *, int);
int WINAPI GdipDrawBezier(void *, void *, float, float, float, float, float, float, float, float);
int WINAPI GdipDrawPolygon(void *, void *, const void *, INT);
int WINAPI GdipSetPenMiterLimit(void *, float);
int WINAPI GdipAddPathPolygon(void *, const void *, INT);
int WINAPI GdipAddPathRectangle(void *, float, float, float, float);
int WINAPI GdipSetClipRect(void *, float, float, float, float, int);
int WINAPI GdipFillRectangle(void *, void *, float, float, float, float);
int WINAPI GdipSetCompositingQuality(void *, int);
int WINAPI GdipGraphicsClear(void *, DWORD);

#define DP ((float)g_dpi / 96.0f)             /* one design pixel on this screen */
#define SF(v) ((float)(v) * DP)
static inline int imin(int a, int b) { return a < b ? a : b; }
static inline int imax(int a, int b) { return a > b ? a : b; }
static inline float clamp01(float v) { return v < 0 ? 0 : v > 1 ? 1 : v; }
static inline float mixf(float a, float b, float t) { return a + (b - a) * t; }
static inline float smooth01(float t) { t = clamp01(t); return t * t * (3 - 2 * t); }
static inline float ease_out(float t) { t = 1 - clamp01(t); return 1 - t * t * t; }                      /* fast start, soft landing */
static inline float ease_io(float t) { t = clamp01(t); return t < 0.5f ? 4 * t * t * t : 1 - powf(-2 * t + 2, 3) / 2; }
static inline float ease_back(float t) { t = clamp01(t) - 1; return 1 + t * t * (2.2f * t + 1.2f); }      /* a little past the end, then back */
static void gflush(void *G) { if (G) GdipFlush(G, 1); GdiFlush(); }
static inline uint32_t rgb_mix(uint32_t a, uint32_t b, float t) {
    int k = (int)(clamp01(t) * 256.0f + 0.5f);
    int r = (int)((a >> 16) & 255), g = (int)((a >> 8) & 255), bl = (int)(a & 255);
    r += (((int)((b >> 16) & 255) - r) * k) >> 8; g += (((int)((b >> 8) & 255) - g) * k) >> 8; bl += (((int)(b & 255) - bl) * k) >> 8;
    return ((uint32_t)r << 16) | ((uint32_t)g << 8) | (uint32_t)bl;
}
#define AC(a, rgb) ((DWORD)(((DWORD)(clamp01(a) * 255.0f + 0.5f) << 24) | ((DWORD)(rgb) & 0xFFFFFFu)))     /* a colour at a strength, for GDI+ */
#define CR(rgb) RGB(((rgb) >> 16) & 255, ((rgb) >> 8) & 255, (rgb) & 255)                                  /* a colour for GDI text */

/* ------------------------------------------------------------ a picture's pixels */
typedef struct { uint32_t *px; int W, H, x0, y0, x1, y1; } Surf;        /* x0 .. x1, y0 .. y1: the part that may be written (x1, y1 not included) */
static Surf surf_make(uint32_t *px, int W, int H, const RECT *clip) {
    Surf s = { px, W, H, 0, 0, W, H };
    if (clip) { s.x0 = imax(0, clip->left); s.y0 = imax(0, clip->top); s.x1 = imin(W, clip->right); s.y1 = imin(H, clip->bottom); }
    if (!px) s.x1 = s.x0;
    return s;
}
static inline void px_over(uint32_t *q, uint32_t rgb, float a) {        /* the colour over what is there */
    if (a <= 0.002f) return;
    int k = a >= 1 ? 256 : (int)(a * 256.0f + 0.5f); uint32_t c = *q;
    int r = (int)((c >> 16) & 255), g = (int)((c >> 8) & 255), b = (int)(c & 255);
    r += (((int)((rgb >> 16) & 255) - r) * k + 128) >> 8; g += (((int)((rgb >> 8) & 255) - g) * k + 128) >> 8; b += (((int)(rgb & 255) - b) * k + 128) >> 8;
    *q = 0xFF000000u | ((uint32_t)r << 16) | ((uint32_t)g << 8) | (uint32_t)b;
}
static inline void px_plus(uint32_t *q, int dr, int dg, int db) {       /* light added (or taken away) */
    uint32_t c = *q; int r = (int)((c >> 16) & 255) + dr, g = (int)((c >> 8) & 255) + dg, b = (int)(c & 255) + db;
    if (r > 255) r = 255; if (g > 255) g = 255; if (b > 255) b = 255; if (r < 0) r = 0; if (g < 0) g = 0; if (b < 0) b = 0;
    *q = 0xFF000000u | ((uint32_t)r << 16) | ((uint32_t)g << 8) | (uint32_t)b;
}
static inline void px_light(uint32_t *q, uint32_t rgb, float a) {       /* a coloured light at a strength, added */
    if (a <= 0.002f) return;
    px_plus(q, (int)((float)((rgb >> 16) & 255) * a), (int)((float)((rgb >> 8) & 255) * a), (int)((float)(rgb & 255) * a));
}
static inline uint32_t px_f(float r, float g, float b, int x, int y) {  /* three numbers into a pixel, with half a step of grain so slow gradients show no bands */
    float n = sc_hash(x, y); int ri = (int)(r + n), gi = (int)(g + n), bi = (int)(b + n);
    if (ri > 255) ri = 255; if (gi > 255) gi = 255; if (bi > 255) bi = 255; if (ri < 0) ri = 0; if (gi < 0) gi = 0; if (bi < 0) bi = 0;
    return 0xFF000000u | ((uint32_t)ri << 16) | ((uint32_t)gi << 8) | (uint32_t)bi;
}
/* soft noise: 0 .. 1, changing smoothly from place to place */
static float vnoise(float x, float y) {
    int xi = (int)floorf(x), yi = (int)floorf(y); float fx = x - (float)xi, fy = y - (float)yi;
    fx = fx * fx * (3 - 2 * fx); fy = fy * fy * (3 - 2 * fy);
    float a = sc_hash(xi, yi), b = sc_hash(xi + 1, yi), c = sc_hash(xi, yi + 1), d = sc_hash(xi + 1, yi + 1);
    return a + (b - a) * fx + (c - a) * fy + (a - b - c + d) * fx * fy;
}
static float fbm(float x, float y, int oct) {
    float s = 0, a = 0.5f, n = 0;
    for (int i = 0; i < oct; i++) { s += a * vnoise(x, y); n += a; x = x * 2.03f + 17.1f; y = y * 2.03f + 9.7f; a *= 0.5f; }
    return s / n;
}
/* how far a point is outside a box with round corners (negative = inside) */
static inline float sd_rr(float px, float py, float cx, float cy, float hw, float hh, float r) {
    float qx = fabsf(px - cx) - (hw - r), qy = fabsf(py - cy) - (hh - r), ox = qx > 0 ? qx : 0, oy = qy > 0 ? qy : 0, m = qx > qy ? qx : qy;
    return sqrtf(ox * ox + oy * oy) + (m < 0 ? m : 0) - r;
}
/* a box with round corners, its colour going from c0 to c1 (dir 0: top to bottom, 1: left to right), strength a0 to a1 */
static void sf_rr_g(Surf *s, float x, float y, float w, float h, float r, uint32_t c0, uint32_t c1, float a0, float a1, int dir) {
    if (w <= 0 || h <= 0 || (a0 <= 0 && a1 <= 0)) return;
    float hw = w * 0.5f, hh = h * 0.5f, cx = x + hw, cy = y + hh; if (r > hw) r = hw; if (r > hh) r = hh; if (r < 0) r = 0;
    int X0 = imax(s->x0, (int)floorf(x - 1)), X1 = imin(s->x1, (int)ceilf(x + w + 1)), Y0 = imax(s->y0, (int)floorf(y - 1)), Y1 = imin(s->y1, (int)ceilf(y + h + 1));
    int same = c0 == c1 && a0 == a1;
    for (int yy = Y0; yy < Y1; yy++) { uint32_t *row = s->px + (size_t)yy * s->W; float py = (float)yy + 0.5f; int inner = py > y + r + 1 && py < y + h - r - 1;
        float tv = clamp01((py - y) / h); uint32_t cv = dir ? c0 : rgb_mix(c0, c1, tv); float av = dir ? a0 : mixf(a0, a1, tv);
        for (int xx = X0; xx < X1; xx++) { float pxx = (float)xx + 0.5f, cov = 1;
            if (!(inner && pxx > x + 1 && pxx < x + w - 1)) { cov = 0.5f - sd_rr(pxx, py, cx, cy, hw, hh, r); if (cov <= 0) continue; if (cov > 1) cov = 1; }
            if (dir && !same) { float th = clamp01((pxx - x) / w); px_over(row + xx, rgb_mix(c0, c1, th), mixf(a0, a1, th) * cov); }
            else px_over(row + xx, cv, av * cov); } }
}
static void sf_rr(Surf *s, float x, float y, float w, float h, float r, uint32_t rgb, float a) { sf_rr_g(s, x, y, w, h, r, rgb, rgb, a, a, 0); }
static void sf_fill(Surf *s, int x, int y, int w, int h, uint32_t rgb, float a) {
    int X0 = imax(s->x0, x), X1 = imin(s->x1, x + w), Y0 = imax(s->y0, y), Y1 = imin(s->y1, y + h);
    for (int yy = Y0; yy < Y1; yy++) { uint32_t *row = s->px + (size_t)yy * s->W; for (int xx = X0; xx < X1; xx++) px_over(row + xx, rgb, a); }
}
/* the edge of such a box, lw wide, lying just inside it; strength a0 at the top going to a1 at the bottom */
static void sf_rr_line(Surf *s, float x, float y, float w, float h, float r, float lw, uint32_t rgb, float a0, float a1) {
    if (w <= 0 || h <= 0) return;
    float hw = w * 0.5f, hh = h * 0.5f, cx = x + hw, cy = y + hh; if (r > hw) r = hw; if (r > hh) r = hh; if (r < 0) r = 0;
    int X0 = imax(s->x0, (int)floorf(x - 1)), X1 = imin(s->x1, (int)ceilf(x + w + 1)), Y0 = imax(s->y0, (int)floorf(y - 1)), Y1 = imin(s->y1, (int)ceilf(y + h + 1));
    for (int yy = Y0; yy < Y1; yy++) { uint32_t *row = s->px + (size_t)yy * s->W; float py = (float)yy + 0.5f, av = mixf(a0, a1, clamp01((py - y) / h));
        int inner = py > y + lw + r + 1 && py < y + h - lw - r - 1;
        for (int xx = X0; xx < X1; xx++) { float pxx = (float)xx + 0.5f;
            if (inner && pxx > x + lw + 1 && pxx < x + w - lw - 1) { xx = (int)(x + w - lw - 2); continue; }      /* (the middle of a row is empty: jump across) */
            float d = sd_rr(pxx, py, cx, cy, hw, hh, r), cov = clamp01(0.5f - d) * clamp01(0.5f + d + lw);
            if (cov > 0) px_over(row + xx, rgb, av * cov); } }
}
/* a soft shadow (or a soft coloured light, lit = 1) around such a box: full at its edge, gone blur pixels out.
   Nothing is written inside the box itself when hole = 1 (for see-through boxes). */
static void sf_rr_soft(Surf *s, float x, float y, float w, float h, float r, float blur, uint32_t rgb, float a, int lit, int hole) {
    if (w <= 0 || h <= 0 || blur <= 0 || a <= 0) return;
    float hw = w * 0.5f, hh = h * 0.5f, cx = x + hw, cy = y + hh; if (r > hw) r = hw; if (r > hh) r = hh; if (r < 0) r = 0;
    int X0 = imax(s->x0, (int)floorf(x - blur - 1)), X1 = imin(s->x1, (int)ceilf(x + w + blur + 1)), Y0 = imax(s->y0, (int)floorf(y - blur - 1)), Y1 = imin(s->y1, (int)ceilf(y + h + blur + 1));
    for (int yy = Y0; yy < Y1; yy++) { uint32_t *row = s->px + (size_t)yy * s->W; float py = (float)yy + 0.5f;
        for (int xx = X0; xx < X1; xx++) { float d = sd_rr((float)xx + 0.5f, py, cx, cy, hw, hh, r), f;
            if (d <= 0) { if (hole) { if (d < -1 && py > y + r && py < y + h - r && (float)xx > x + r && (float)xx < x + w - r) { xx = (int)(x + w - r - 1); } continue; } f = 1; }
            else { if (d >= blur) continue; f = 1 - d / blur; f = f * f; }
            if (lit) px_light(row + xx, rgb, a * f); else px_over(row + xx, rgb, a * f); } }
}
/* a round soft light, brightest in the middle, added */
static void sf_glow(Surf *s, float cx, float cy, float R, uint32_t rgb, float peak) {
    if (R < 1 || peak <= 0) return;
    int X0 = imax(s->x0, (int)(cx - R)), X1 = imin(s->x1, (int)(cx + R) + 1), Y0 = imax(s->y0, (int)(cy - R)), Y1 = imin(s->y1, (int)(cy + R) + 1);
    float cr = (float)((rgb >> 16) & 255) * peak, cg = (float)((rgb >> 8) & 255) * peak, cb = (float)(rgb & 255) * peak;
    for (int yy = Y0; yy < Y1; yy++) { uint32_t *row = s->px + (size_t)yy * s->W; float dy = (float)yy + 0.5f - cy;
        for (int xx = X0; xx < X1; xx++) { float dx = (float)xx + 0.5f - cx, d = sqrtf(dx * dx + dy * dy) / R; if (d >= 1) continue;
            float f = 1 - d; f = f * f; px_plus(row + xx, (int)(cr * f + sc_hash(xx, yy)), (int)(cg * f + sc_hash(xx + 7, yy)), (int)(cb * f + sc_hash(xx, yy + 5))); } }
}
/* a filled circle with an exact soft edge; ring > 0: only its edge, that wide */
static void sf_disc(Surf *s, float cx, float cy, float r, float ring, uint32_t rgb, float a) {
    int X0 = imax(s->x0, (int)floorf(cx - r - 1)), X1 = imin(s->x1, (int)ceilf(cx + r + 1)), Y0 = imax(s->y0, (int)floorf(cy - r - 1)), Y1 = imin(s->y1, (int)ceilf(cy + r + 1));
    for (int yy = Y0; yy < Y1; yy++) { uint32_t *row = s->px + (size_t)yy * s->W; float dy = (float)yy + 0.5f - cy;
        for (int xx = X0; xx < X1; xx++) { float dx = (float)xx + 0.5f - cx, d = sqrtf(dx * dx + dy * dy) - r, cov = clamp01(0.5f - d);
            if (ring > 0) cov *= clamp01(0.5f + d + ring);
            if (cov > 0) px_over(row + xx, rgb, a * cov); } }
}
/* a straight stroke with round ends */
static void sf_line(Surf *s, float ax, float ay, float bx, float by, float lw, uint32_t rgb, float a) {
    float hw = lw * 0.5f, minx = fminf(ax, bx) - hw - 1, maxx = fmaxf(ax, bx) + hw + 1, miny = fminf(ay, by) - hw - 1, maxy = fmaxf(ay, by) + hw + 1;
    int X0 = imax(s->x0, (int)floorf(minx)), X1 = imin(s->x1, (int)ceilf(maxx)), Y0 = imax(s->y0, (int)floorf(miny)), Y1 = imin(s->y1, (int)ceilf(maxy));
    float vx = bx - ax, vy = by - ay, vv = vx * vx + vy * vy; if (vv < 1e-6f) vv = 1e-6f;
    for (int yy = Y0; yy < Y1; yy++) { uint32_t *row = s->px + (size_t)yy * s->W; float py = (float)yy + 0.5f;
        for (int xx = X0; xx < X1; xx++) { float pxx = (float)xx + 0.5f, t = clamp01(((pxx - ax) * vx + (py - ay) * vy) / vv), dx = pxx - (ax + vx * t), dy = py - (ay + vy * t);
            float cov = clamp01(hw + 0.5f - sqrtf(dx * dx + dy * dy)); if (cov > 0) px_over(row + xx, rgb, a * cov); } }
}
/* grain: every pixel a little lighter or darker, by chance (amount in steps of 255) */
static void sf_grain(Surf *s, int x, int y, int w, int h, float amount, int seed) {
    int X0 = imax(s->x0, x), X1 = imin(s->x1, x + w), Y0 = imax(s->y0, y), Y1 = imin(s->y1, y + h);
    for (int yy = Y0; yy < Y1; yy++) { uint32_t *row = s->px + (size_t)yy * s->W;
        for (int xx = X0; xx < X1; xx++) { int v = (int)((sc_hash(xx + seed, yy - seed) - 0.5f) * 2.0f * amount + (amount < 0 ? -0.5f : 0.5f)); if (v) px_plus(row + xx, v, v, v); } }
}
/* everything in the writable part goes towards one colour (the veil behind Settings) */
static void sf_veil(Surf *s, uint32_t rgb, float a) {
    if (a <= 0.002f) return;
    int k = (int)(clamp01(a) * 256.0f + 0.5f), vr = (int)((rgb >> 16) & 255) * k, vg = (int)((rgb >> 8) & 255) * k, vb = (int)(rgb & 255) * k, ik = 256 - k;
    for (int yy = s->y0; yy < s->y1; yy++) { uint32_t *q = s->px + (size_t)yy * s->W + s->x0;
        for (int xx = s->x0; xx < s->x1; xx++, q++) { uint32_t c = *q;
            *q = 0xFF000000u | ((uint32_t)((((int)((c >> 16) & 255)) * ik + vr) >> 8) << 16) | ((uint32_t)((((int)((c >> 8) & 255)) * ik + vg) >> 8) << 8) | (uint32_t)((((int)(c & 255)) * ik + vb) >> 8); } }
}
/* part r of another picture of the same size, drawn dx, dy away at strength a */
static void sf_from(Surf *s, const uint32_t *src, RECT r, int dx, int dy, float a) {
    if (!src || a <= 0.002f) return;
    int k = a >= 1 ? 256 : (int)(a * 256.0f + 0.5f), ik = 256 - k;
    int X0 = imax(imax(s->x0, r.left + dx), dx), X1 = imin(imin(s->x1, r.right + dx), s->W + dx), Y0 = imax(imax(s->y0, r.top + dy), dy), Y1 = imin(imin(s->y1, r.bottom + dy), s->H + dy);
    for (int yy = Y0; yy < Y1; yy++) { uint32_t *q = s->px + (size_t)yy * s->W + X0; const uint32_t *p = src + (size_t)(yy - dy) * s->W + (X0 - dx);
        if (k == 256) { memcpy(q, p, (size_t)(X1 - X0) * 4); continue; }
        for (int xx = X0; xx < X1; xx++, q++, p++) { uint32_t c = *q, n = *p;
            *q = 0xFF000000u | ((((c >> 16) & 255) * ik + ((n >> 16) & 255) * k) >> 8 << 16) | ((((c >> 8) & 255) * ik + ((n >> 8) & 255) * k) >> 8 << 8) | (((c & 255) * ik + (n & 255) * k) >> 8); } }
}
/* the same, made bigger or smaller about the middle of r (sc = 1: as it is) and moved down by dy: the Settings card arriving */
static void sf_from_scaled(Surf *s, const uint32_t *src, RECT r, float sc, float dy, float a) {
    if (!src || a <= 0.002f || sc <= 0.01f) return;
    if (fabsf(sc - 1.0f) < 0.0005f && fabsf(dy - floorf(dy + 0.5f)) < 0.01f) { sf_from(s, src, r, 0, (int)floorf(dy + 0.5f), a); return; }
    float cx = (float)(r.left + r.right) * 0.5f, cy = (float)(r.top + r.bottom) * 0.5f, hw = (float)(r.right - r.left) * 0.5f * sc, hh = (float)(r.bottom - r.top) * 0.5f * sc;
    int X0 = imax(s->x0, (int)floorf(cx - hw)), X1 = imin(s->x1, (int)ceilf(cx + hw)), Y0 = imax(s->y0, (int)floorf(cy + dy - hh)), Y1 = imin(s->y1, (int)ceilf(cy + dy + hh));
    int k = a >= 1 ? 256 : (int)(a * 256.0f + 0.5f), ik = 256 - k; float inv = 1.0f / sc;
    for (int yy = Y0; yy < Y1; yy++) { float sy = cy + ((float)yy + 0.5f - cy - dy) * inv - 0.5f; int y0 = (int)floorf(sy), fy = (int)((sy - (float)y0) * 256.0f);
        if (y0 < r.top) { y0 = r.top; fy = 0; } if (y0 >= r.bottom - 1) { y0 = r.bottom - 2; fy = 256; } if (y0 < 0 || y0 + 1 >= s->H) continue;
        const uint32_t *p0 = src + (size_t)y0 * s->W, *p1 = p0 + s->W; uint32_t *q = s->px + (size_t)yy * s->W;
        for (int xx = X0; xx < X1; xx++) { float sx = cx + ((float)xx + 0.5f - cx) * inv - 0.5f; int x0 = (int)floorf(sx), fx = (int)((sx - (float)x0) * 256.0f);
            if (x0 < r.left) { x0 = r.left; fx = 0; } if (x0 >= r.right - 1) { x0 = r.right - 2; fx = 256; } if (x0 < 0 || x0 + 1 >= s->W) continue;
            uint32_t a0 = p0[x0], a1 = p0[x0 + 1], b0 = p1[x0], b1 = p1[x0 + 1], c = q[xx]; int ch[3];
            for (int i = 0; i < 3; i++) { int sh = i * 8, t = (int)((a0 >> sh) & 255) * (256 - fx) + (int)((a1 >> sh) & 255) * fx, u = (int)((b0 >> sh) & 255) * (256 - fx) + (int)((b1 >> sh) & 255) * fx;
                int v = (t * (256 - fy) + u * fy) >> 16; ch[i] = (((int)((c >> sh) & 255)) * ik + v * k) >> 8; }
            q[xx] = 0xFF000000u | ((uint32_t)ch[2] << 16) | ((uint32_t)ch[1] << 8) | (uint32_t)ch[0]; } }
}

/* ------------------------------------------------------------ GDI+ shapes with exact (not whole-pixel) sizes */
static void *rrp(float x, float y, float w, float h, float r) {         /* the outline of a box with round corners */
    void *p; GdipCreatePath(0, &p); if (r > w * 0.5f) r = w * 0.5f; if (r > h * 0.5f) r = h * 0.5f;
    if (r < 0.5f) { GdipAddPathRectangle(p, x, y, w, h); return p; }
    float d = r * 2;
    GdipAddPathArc(p, x, y, d, d, 180, 90); GdipAddPathArc(p, x + w - d, y, d, d, 270, 90); GdipAddPathArc(p, x + w - d, y + h - d, d, d, 0, 90); GdipAddPathArc(p, x, y + h - d, d, d, 90, 90);
    GdipClosePathFigure(p); return p;
}
static void g_fill(void *G, void *path, DWORD argb) { void *b; GdipCreateSolidFill(argb, &b); GdipFillPath(G, b, path); GdipDeleteBrush(b); }
static void g_fill_v(void *G, void *path, float y0, float y1, DWORD top, DWORD bot) {      /* top to bottom */
    void *b; GpPointF a = { 0, y0 - 1 }, z = { 0, y1 + 1 }; GdipCreateLineBrush(&a, &z, top, bot, 0, &b); GdipFillPath(G, b, path); GdipDeleteBrush(b);
}
static void g_fill_h(void *G, void *path, float x0, float x1, DWORD left, DWORD right) {
    void *b; GpPointF a = { x0 - 1, 0 }, z = { x1 + 1, 0 }; GdipCreateLineBrush(&a, &z, left, right, 0, &b); GdipFillPath(G, b, path); GdipDeleteBrush(b);
}
static void g_line_path(void *G, void *path, DWORD argb, float lw) { void *pen; GdipCreatePen1(argb, lw, 2, &pen); GdipSetPenLineJoin(pen, 2); GdipDrawPath(G, pen, path); GdipDeletePen(pen); }
static void g_rr(void *G, float x, float y, float w, float h, float r, DWORD argb) { void *p = rrp(x, y, w, h, r); g_fill(G, p, argb); GdipDeletePath(p); }
static void g_rr_line(void *G, float x, float y, float w, float h, float r, DWORD argb, float lw) { void *p = rrp(x + lw * 0.5f, y + lw * 0.5f, w - lw, h - lw, r - lw * 0.5f); g_line_path(G, p, argb, lw); GdipDeletePath(p); }
static void g_seg(void *G, float ax, float ay, float bx, float by, DWORD argb, float lw, int round_ends) {
    void *pen; GdipCreatePen1(argb, lw, 2, &pen); if (round_ends) { GdipSetPenStartCap(pen, 2); GdipSetPenEndCap(pen, 2); }
    GdipDrawLine(G, pen, ax, ay, bx, by); GdipDeletePen(pen);
}
static void g_disc(void *G, float cx, float cy, float r, DWORD argb) { void *b; GdipCreateSolidFill(argb, &b); GdipFillEllipse(G, b, cx - r, cy - r, 2 * r, 2 * r); GdipDeleteBrush(b); }
static void g_ring(void *G, float cx, float cy, float r, DWORD argb, float lw) { void *pen; GdipCreatePen1(argb, lw, 2, &pen); GdipDrawEllipse(G, pen, cx - r, cy - r, 2 * r, 2 * r); GdipDeletePen(pen); }
static void g_arc(void *G, float cx, float cy, float r, float from, float sweep, DWORD argb, float lw, int round_ends) {
    void *pen; GdipCreatePen1(argb, lw, 2, &pen); if (round_ends) { GdipSetPenStartCap(pen, 2); GdipSetPenEndCap(pen, 2); }
    GdipDrawArc(G, pen, cx - r, cy - r, 2 * r, 2 * r, from, sweep); GdipDeletePen(pen);
}
static void g_poly(void *G, const GpPointF *pt, int n, DWORD argb) { void *b; GdipCreateSolidFill(argb, &b); GdipFillPolygon(G, b, pt, n, 0); GdipDeleteBrush(b); }
static void g_rect(void *G, float x, float y, float w, float h, DWORD argb) { void *b; GdipCreateSolidFill(argb, &b); GdipFillRectangle(G, b, x, y, w, h); GdipDeleteBrush(b); }

/* ------------------------------------------------------------ letters as outlines
 * For headlines: any Windows font (also the narrow and light cuts GDI+ can't name), with soft edges in both directions,
 * and free to be filled with a gradient, outlined, moved by parts of a pixel or turned. The outline is taken at four times
 * the size and made smaller, so curves keep their shape. bd = the box around the ink. */
static HDC g_tp_dc;
static void *tpath(const wchar_t *face, int weight, int italic, float px, const wchar_t *s, float track, GpRectF *bd) {
    void *p = NULL; const int K = 4; if (bd) memset(bd, 0, sizeof *bd);
    if (!g_tp_dc) { g_tp_dc = CreateCompatibleDC(NULL); SetBkMode(g_tp_dc, TRANSPARENT); }
    HFONT f = CreateFontW(-(int)(px * (float)K + 0.5f), 0, 0, 0, weight, italic, 0, 0, DEFAULT_CHARSET, OUT_TT_PRECIS, CLIP_DEFAULT_PRECIS, ANTIALIASED_QUALITY, DEFAULT_PITCH, face);
    HGDIOBJ old = SelectObject(g_tp_dc, f);
    SetTextCharacterExtra(g_tp_dc, (int)(track * (float)K)); SetTextAlign(g_tp_dc, TA_LEFT | TA_TOP);
    BeginPath(g_tp_dc); TextOutW(g_tp_dc, 0, 0, s, (int)wcslen(s)); EndPath(g_tp_dc);
    int n = GetPath(g_tp_dc, NULL, NULL, 0);
    if (n > 0) { POINT *pt = malloc((size_t)n * sizeof(POINT)); BYTE *ty = malloc((size_t)n);
        if (pt && ty && GetPath(g_tp_dc, pt, ty, n) == n) {
            for (int i = 0; i < n; i++) { BYTE t = ty[i], k = (t & 6) == PT_MOVETO ? 0 : (t & 6) == PT_BEZIERTO ? 3 : 1; if (t & PT_CLOSEFIGURE) k |= 0x80; ty[i] = k; }
            GdipCreatePath2I((const GpPointI *)pt, ty, n, 1, &p);
            if (p) { void *mx; GdipCreateMatrix2(1.0f / (float)K, 0, 0, 1.0f / (float)K, 0, 0, &mx); GdipTransformPath(p, mx); GdipDeleteMatrix(mx); if (bd) GdipGetPathWorldBounds(p, bd, NULL, NULL); } }
        free(pt); free(ty); }
    AbortPath(g_tp_dc); SetTextCharacterExtra(g_tp_dc, 0); SelectObject(g_tp_dc, old); DeleteObject(f);
    if (!p) GdipCreatePath(1, &p);
    return p;
}
/* the outline moved so that the ink's top left corner is at x, y; then filled */
static void tp_at(void *G, void *path, const GpRectF *bd, float x, float y) { GdipTranslateWorldTransform(G, x - bd->X, y - bd->Y, 0); (void)path; }
static void tp_fill(void *G, void *path, const GpRectF *bd, float x, float y, DWORD argb) {
    tp_at(G, path, bd, x, y); g_fill(G, path, argb); GdipResetWorldTransform(G);
}
static void tp_fill_v(void *G, void *path, const GpRectF *bd, float x, float y, DWORD top, DWORD bot) {
    tp_at(G, path, bd, x, y); g_fill_v(G, path, bd->Y, bd->Y + bd->Height, top, bot); GdipResetWorldTransform(G);
}
static void tp_line(void *G, void *path, const GpRectF *bd, float x, float y, DWORD argb, float lw) {
    tp_at(G, path, bd, x, y); g_line_path(G, path, argb, lw); GdipResetWorldTransform(G);
}
/* one line of outline letters. align 0: the ink begins at x, 1: its middle is at x, 2: it ends at x; cy = the middle of its
   height (so for capitals and numbers: of their height). top -> bot: its colour from top to bottom. Returns the ink's width. */
static float type_line(void *G, const wchar_t *face, int weight, int italic, float px, const wchar_t *s, float track, float x, float cy, int align, DWORD top, DWORD bot) {
    GpRectF bd; void *p = tpath(face, weight, italic, px, s, track, &bd); float w = bd.Width, ox = align == 1 ? x - w * 0.5f : align == 2 ? x - w : x;
    if (w > 0) { if (top == bot) tp_fill(G, p, &bd, ox, cy - bd.Height * 0.5f, top); else tp_fill_v(G, p, &bd, ox, cy - bd.Height * 0.5f, top, bot); }
    GdipDeletePath(p); return w;
}
static float type_width(const wchar_t *face, int weight, int italic, float px, const wchar_t *s, float track) {
    GpRectF bd; void *p = tpath(face, weight, italic, px, s, track, &bd); GdipDeletePath(p); return bd.Width;
}
/* is this font on the PC? (every look names the Windows fonts it likes and what to take when one is missing) */
static int CALLBACK font_seen_cb(const LOGFONTW *lf, const TEXTMETRICW *tm, DWORD type, LPARAM p) { (void)lf; (void)tm; (void)type; *(int *)p = 1; return 0; }
static int font_there(const wchar_t *face) {
    LOGFONTW lf; int seen = 0; HDC dc = GetDC(NULL); memset(&lf, 0, sizeof lf); lf.lfCharSet = DEFAULT_CHARSET; wcsncpy(lf.lfFaceName, face, LF_FACESIZE - 1);
    EnumFontFamiliesExW(dc, &lf, font_seen_cb, (LPARAM)&seen, 0); ReleaseDC(NULL, dc); return seen;
}
static const wchar_t *font_pick(const wchar_t *a, const wchar_t *b, const wchar_t *c) { return font_there(a) ? a : b && font_there(b) ? b : c; }
static HFONT mkfont_q(float px, int weight, int italic, const wchar_t *face, int quality) {      /* px already in this screen's pixels */
    return CreateFontW(-(int)(px + 0.5f), 0, 0, 0, weight, italic, 0, 0, DEFAULT_CHARSET, OUT_TT_PRECIS, CLIP_DEFAULT_PRECIS, quality, DEFAULT_PITCH, face);
}
/* a picture drawn in one colour (its own colours ignored, its see-through parts kept), at a strength */
static void img_tint(void *G, void *img, int x, int y, int w, int h, uint32_t rgb, float a) {
    if (!img) return;
    UINT iw = 0, ih = 0; GdipGetImageWidth(img, &iw); GdipGetImageHeight(img, &ih); void *ia = NULL;
    float m[25] = { 0, 0, 0, 0, 0,  0, 0, 0, 0, 0,  0, 0, 0, 0, 0,  0, 0, 0, a, 0,
                    (float)((rgb >> 16) & 255) / 255.0f, (float)((rgb >> 8) & 255) / 255.0f, (float)(rgb & 255) / 255.0f, 0, 1 };
    if (GdipCreateImageAttributes(&ia) == 0 && ia) { GdipSetImageAttributesColorMatrix(ia, 0, TRUE, m, NULL, 0);
        GdipDrawImageRectRectI(G, img, x, y, w, h, 0, 0, (int)iw, (int)ih, 2, ia, NULL, NULL); GdipDisposeImageAttributes(ia); }
}
static void img_alpha(void *G, void *img, int x, int y, int w, int h, float a) {      /* a picture in its own colours, at a strength */
    if (!img) return;
    UINT iw = 0, ih = 0; GdipGetImageWidth(img, &iw); GdipGetImageHeight(img, &ih); void *ia = NULL;
    float m[25] = { 1, 0, 0, 0, 0,  0, 1, 0, 0, 0,  0, 0, 1, 0, 0,  0, 0, 0, a, 0,  0, 0, 0, 0, 1 };
    if (a >= 0.999f) { GdipDrawImageRectRectI(G, img, x, y, w, h, 0, 0, (int)iw, (int)ih, 2, NULL, NULL, NULL); return; }
    if (GdipCreateImageAttributes(&ia) == 0 && ia) { GdipSetImageAttributesColorMatrix(ia, 0, TRUE, m, NULL, 0);
        GdipDrawImageRectRectI(G, img, x, y, w, h, 0, 0, (int)iw, (int)ih, 2, ia, NULL, NULL); GdipDisposeImageAttributes(ia); }
}
/* a value on its way to where it should be: quick at first, slowing as it arrives. Returns 1 while it still moves */
static int approach(float *v, float target, double dt, float tau) {
    float d = target - *v; if (fabsf(d) < 0.004f) { if (*v == target) return 0; *v = target; return 1; }
    *v += d * (1.0f - expf(-(float)dt / tau)); return 1;
}
