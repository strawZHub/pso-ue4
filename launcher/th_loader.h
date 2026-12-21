/* th_loader.h - build 46, the only look: "Loader". PSO Admin's feel, made our own.
 * A compact black and white window: a side bar with the glowing logo tile, four tabs (Play, Patch notes, Servers,
 * Settings), the Discord tab (its choice opens beside the side bar) and the Steam row; on the right the page. The wall behind
 * everything is the screen behind the window, blurred and darkened (glass, see glass_* in psolauncher.c), with a floodlight
 * and the faint lines of a pitch; the cards are thin white glass on it. One white button. The EU card is a 24-hour clock
 * face: the EU servers' hours (6 AM to 10 PM New York) in the player's own time, a hand at the time now, soft green when EU
 * is up and soft red when it is off. Every word goes through TR() (English, or Turkish when the player picks it). */
enum { LO_INK = 0xF0F0F2, LO_DIM = 0x8E8E96, LO_FAINT = 0x5A5A62, LO_SOFT = 0xC4C4CA, LO_BTN = 0xECECEF, LO_DARK = 0x0A0A0B, LO_RED = 0xF43F5E,
       LO_GREEN = 0x30D158, LO_GREEN2 = 0x7CE495, LO_OFF = 0xFF453A, LO_OFF2 = 0xFF8C82, LO_BLURPLE = 0x5865F2, LO_GOLD = 0xD9B45E,
       LO_ST_ON = 0x5DB8D6, LO_ST_GAME = 0x8FBF4A, LO_MENU = 0x0E0E12, AP_BLUE = 0x0A84FF };
/* the Discord mark (official shape, flattened): x, y from the middle, 1 = its width */
static const float DC_PTS[] = {
    0.3471f, -0.3155f, 0.3306f, -0.3228f, 0.3140f, -0.3298f, 0.2972f, -0.3364f, 0.2803f, -0.3426f, 0.2632f, -0.3485f, 0.2460f, -0.3540f, 0.2287f, -0.3591f, 0.2113f, -0.3638f, 0.1938f, -0.3682f, 0.1762f, -0.3722f, 0.1585f, -0.3757f, 0.1408f, -0.3790f, 0.1384f, -0.3746f, 0.1360f, -0.3702f, 0.1337f, -0.3658f, 0.1314f, -0.3614f, 0.1291f, -0.3569f, 0.1269f, -0.3524f, 0.1247f, -0.3480f, 0.1225f, -0.3434f, 0.1204f, -0.3389f, 0.1184f, -0.3344f, 0.1163f, -0.3298f, 0.1144f, -0.3252f, 0.0954f, -0.3278f, 0.0764f, -0.3300f, 0.0573f, -0.3317f, 0.0382f, -0.3329f, 0.0190f, -0.3336f, -0.0001f, -0.3338f, -0.0193f, -0.3336f, -0.0384f, -0.3329f, -0.0575f, -0.3317f, -0.0766f, -0.3300f, -0.0956f, -0.3278f, -0.1146f, -0.3252f, -0.1166f, -0.3298f, -0.1186f, -0.3344f, -0.1207f, -0.3389f, -0.1228f, -0.3434f, -0.1249f, -0.3480f, -0.1271f, -0.3524f, -0.1293f, -0.3569f, -0.1316f, -0.3614f, -0.1339f, -0.3658f, -0.1362f, -0.3702f, -0.1386f, -0.3746f, -0.1410f, -0.3790f, -0.1588f, -0.3757f, -0.1765f, -0.3721f, -0.1941f, -0.3681f, -0.2116f, -0.3637f, -0.2290f, -0.3590f, -0.2463f, -0.3539f, -0.2635f, -0.3484f, -0.2806f, -0.3425f, -0.2975f, -0.3362f, -0.3143f, -0.3296f, -0.3310f, -0.3227f, -0.3475f, -0.3153f, -0.3838f, -0.2575f, -0.4147f, -0.2000f, -0.4404f, -0.1427f, -0.4612f, -0.0857f, -0.4772f, -0.0289f, -0.4888f, 0.0277f, -0.4962f, 0.0840f, -0.4997f, 0.1402f, -0.4994f, 0.1961f, -0.4958f, 0.2519f, -0.4958f, 0.2519f, -0.4765f, 0.2657f, -0.4568f, 0.2790f, -0.4368f, 0.2917f, -0.4164f, 0.3038f, -0.3957f, 0.3153f, -0.3747f, 0.3263f, -0.3533f, 0.3366f, -0.3317f, 0.3463f, -0.3098f, 0.3554f, -0.2877f, 0.3639f, -0.2653f, 0.3718f, -0.2427f, 0.3790f, -0.2377f, 0.3720f, -0.2327f, 0.3650f, -0.2278f, 0.3580f, -0.2230f, 0.3509f, -0.2184f, 0.3437f, -0.2138f, 0.3364f, -0.2093f, 0.3291f, -0.2050f, 0.3217f, -0.2007f, 0.3143f, -0.1965f, 0.3067f, -0.1925f, 0.2992f, -0.1885f, 0.2916f, -0.1959f, 0.2888f, -0.2032f, 0.2858f, -0.2105f, 0.2828f, -0.2178f, 0.2797f, -0.2250f, 0.2764f, -0.2321f, 0.2731f, -0.2392f, 0.2696f, -0.2462f, 0.2661f, -0.2532f, 0.2624f, -0.2602f, 0.2586f, -0.2670f, 0.2548f, -0.2739f, 0.2508f, -0.2717f, 0.2493f, -0.2696f, 0.2477f, -0.2675f, 0.2461f, -0.2654f, 0.2445f, -0.2633f, 0.2430f, -0.2612f, 0.2414f, -0.2591f, 0.2398f, -0.2570f, 0.2382f, -0.2550f, 0.2367f, -0.2529f, 0.2351f, -0.2129f, 0.2522f, -0.1717f, 0.2663f, -0.1296f, 0.2773f, -0.0868f, 0.2852f, -0.0435f, 0.2900f, -0.0000f, 0.2916f, 0.0435f, 0.2900f, 0.0868f, 0.2852f, 0.1296f, 0.2773f, 0.1717f, 0.2663f, 0.2129f, 0.2522f, 0.2529f, 0.2351f, 0.2550f, 0.2368f, 0.2571f, 0.2384f, 0.2591f, 0.2400f, 0.2612f, 0.2417f, 0.2633f, 0.2433f, 0.2654f, 0.2448f, 0.2675f, 0.2464f, 0.2696f, 0.2479f, 0.2718f, 0.2494f, 0.2739f, 0.2508f, 0.2670f, 0.2548f, 0.2601f, 0.2587f, 0.2532f, 0.2624f, 0.2462f, 0.2661f, 0.2391f, 0.2697f, 0.2320f, 0.2731f, 0.2249f, 0.2765f, 0.2177f, 0.2797f, 0.2104f, 0.2829f, 0.2031f, 0.2859f, 0.1958f, 0.2888f, 0.1884f, 0.2916f, 0.1923f, 0.2993f, 0.1964f, 0.3068f, 0.2005f, 0.3143f, 0.2048f, 0.3218f, 0.2091f, 0.3291f, 0.2136f, 0.3365f, 0.2182f, 0.3437f, 0.2229f, 0.3509f, 0.2276f, 0.3580f, 0.2325f, 0.3651f, 0.2375f, 0.3720f, 0.2426f, 0.3790f, 0.2652f, 0.3718f, 0.2876f, 0.3640f, 0.3097f, 0.3555f, 0.3316f, 0.3464f, 0.3533f, 0.3367f, 0.3746f, 0.3264f, 0.3957f, 0.3155f, 0.4164f, 0.3039f, 0.4368f, 0.2918f, 0.4568f, 0.2791f, 0.4765f, 0.2658f, 0.4958f, 0.2520f, 0.4958f, 0.2520f, 0.4997f, 0.1883f, 0.4991f, 0.1262f, 0.4942f, 0.0657f, 0.4850f, 0.0069f, 0.4717f, -0.0504f, 0.4543f, -0.1063f, 0.4330f, -0.1606f, 0.4080f, -0.2136f, 0.3793f, -0.2652f, 0.3471f, -0.3155f,
    -0.1661f, 0.1377f, -0.1806f, 0.1364f, -0.1944f, 0.1326f, -0.2073f, 0.1266f, -0.2191f, 0.1184f, -0.2296f, 0.1085f, -0.2387f, 0.0968f, -0.2460f, 0.0838f, -0.2515f, 0.0694f, -0.2550f, 0.0541f, -0.2562f, 0.0379f, -0.2550f, 0.0217f, -0.2517f, 0.0063f, -0.2463f, -0.0080f, -0.2391f, -0.0211f, -0.2302f, -0.0328f, -0.2198f, -0.0429f, -0.2080f, -0.0511f, -0.1950f, -0.0572f, -0.1811f, -0.0610f, -0.1663f, -0.0623f, -0.1514f, -0.0610f, -0.1374f, -0.0572f, -0.1243f, -0.0511f, -0.1124f, -0.0429f, -0.1019f, -0.0328f, -0.0929f, -0.0211f, -0.0857f, -0.0080f, -0.0803f, 0.0063f, -0.0771f, 0.0217f, -0.0761f, 0.0379f, -0.0775f, 0.0541f, -0.0810f, 0.0694f, -0.0865f, 0.0838f, -0.0937f, 0.0968f, -0.1026f, 0.1085f, -0.1130f, 0.1184f, -0.1247f, 0.1266f, -0.1375f, 0.1326f, -0.1514f, 0.1364f, -0.1661f, 0.1377f,
    0.1661f, 0.1377f, 0.1516f, 0.1364f, 0.1378f, 0.1326f, 0.1249f, 0.1266f, 0.1131f, 0.1184f, 0.1026f, 0.1085f, 0.0936f, 0.0968f, 0.0862f, 0.0838f, 0.0808f, 0.0694f, 0.0773f, 0.0541f, 0.0761f, 0.0379f, 0.0773f, 0.0217f, 0.0806f, 0.0063f, 0.0860f, -0.0080f, 0.0932f, -0.0211f, 0.1021f, -0.0328f, 0.1126f, -0.0429f, 0.1243f, -0.0511f, 0.1373f, -0.0572f, 0.1513f, -0.0610f, 0.1661f, -0.0623f, 0.1810f, -0.0610f, 0.1950f, -0.0572f, 0.2080f, -0.0511f, 0.2199f, -0.0429f, 0.2304f, -0.0328f, 0.2393f, -0.0211f, 0.2466f, -0.0080f, 0.2519f, 0.0063f, 0.2551f, 0.0217f, 0.2560f, 0.0379f, 0.2546f, 0.0541f, 0.2512f, 0.0694f, 0.2457f, 0.0838f, 0.2385f, 0.0968f, 0.2296f, 0.1085f, 0.2192f, 0.1184f, 0.2075f, 0.1266f, 0.1947f, 0.1326f, 0.1808f, 0.1364f, 0.1661f, 0.1377f,
};
static const int DC_N[3] = { 187, 41, 41 };
static void lo_discord(void *G, float cx, float cy, float w, DWORD argb) {      /* the Discord mark, w wide, holes for the eyes */
    void *p; const float *q = DC_PTS; GdipCreatePath(0, &p);
    for (int k = 0; k < (int)(sizeof DC_N / sizeof *DC_N); k++) { GpPointF pt[200]; int n = DC_N[k] < 200 ? DC_N[k] : 200;
        for (int i = 0; i < n; i++) { pt[i].X = cx + q[2 * i] * w; pt[i].Y = cy + q[2 * i + 1] * w; } GdipAddPathPolygon(p, pt, n); q += 2 * DC_N[k]; }
    g_fill(G, p, argb); GdipDeletePath(p);
}
int WINAPI GdipAddPathLine2(void *, const GpPointF *, INT);
static void *g_bl;                                                       /* build 46c: the Ballers League badge (art.h) */
static HFONT lo_f_title, lo_f_sub, lo_f_brand, lo_f_brand2, lo_f_nav, lo_f_kick, lo_f_lbl, lo_f_val, lo_f_num, lo_f_cd, lo_f_cdb, lo_f_btn, lo_f_body, lo_f_h2,
             lo_f_small, lo_f_row, lo_f_chip, lo_f_seg, lo_f_dial, lo_f_ini, lo_f_hero, lo_f_hsub;
static const wchar_t *lo_med = F_BODY, *lo_semi = F_BODY, *lo_bold = F_BODY, *lo_xb = F_BODY;
static int sy_font_there(const wchar_t *face);
static void lo_fonts(void) {                                             /* build 46e: Apple's sizes and weights, in Windows 11's Segoe UI Variable (else Segoe UI) */
    HFONT *all[] = { &lo_f_title, &lo_f_sub, &lo_f_brand, &lo_f_brand2, &lo_f_nav, &lo_f_kick, &lo_f_lbl, &lo_f_val, &lo_f_num, &lo_f_cd, &lo_f_cdb, &lo_f_btn, &lo_f_body, &lo_f_h2,
                     &lo_f_small, &lo_f_row, &lo_f_chip, &lo_f_seg, &lo_f_dial, &lo_f_ini, &lo_f_hero, &lo_f_hsub };
    static wchar_t dsp[40], txt[40];
    for (unsigned i = 0; i < sizeof all / sizeof *all; i++) if (*all[i]) DeleteObject(*all[i]);
    wcscpy(dsp, sy_font_there(L"Segoe UI Variable Display") ? L"Segoe UI Variable Display" : F_BODY);
    wcscpy(txt, sy_font_there(L"Segoe UI Variable Text") ? L"Segoe UI Variable Text" : F_BODY);
    lo_med = lo_semi = lo_bold = lo_xb = txt;
    lo_f_title = mkfont(15, 600, dsp); lo_f_sub = mkfont(12, 400, txt); lo_f_brand = mkfont(14, 600, dsp); lo_f_brand2 = mkfont(11, 400, txt);
    lo_f_nav = mkfont(13, 400, txt); lo_f_kick = mkfont(11, 600, txt); lo_f_lbl = mkfont(11, 500, txt); lo_f_val = mkfont(13, 600, txt);
    lo_f_num = mkfont(30, 700, dsp); lo_f_cd = mkfont(26, 600, dsp); lo_f_cdb = mkfont(32, 700, dsp); lo_f_btn = mkfont(15, 600, txt);
    lo_f_body = mkfont(13, 400, txt); lo_f_h2 = mkfont(17, 700, dsp); lo_f_small = mkfont(12, 400, txt); lo_f_row = mkfont(13, 600, txt);
    lo_f_chip = mkfont(10, 700, txt); lo_f_seg = mkfont(12, 500, txt); lo_f_dial = mkfont(9, 600, txt); lo_f_ini = mkfont(11, 700, txt);
    lo_f_hero = mkfont(30, 700, dsp); lo_f_hsub = mkfont(15, 400, txt);
}
static float lo_px(void) { float l = floorf(DP + 0.25f); return l < 1 ? 1 : l; }
#define LO_SB 208                                                        /* the side bar's width (design pixels) */

/* ---- the EU servers' hours: 6 AM to 10 PM in New York, shown in the player's own time. New York's offset is worked out
   here (second Sunday of March to first Sunday of November, at 2 AM there = summer time), so it doesn't depend on Windows
   knowing that time zone (Wine, old PCs). */
static __time64_t lo_sunday(int year, int mon, int nth, int hour) {
    struct tm t; memset(&t, 0, sizeof t); t.tm_year = year - 1900; t.tm_mon = mon; t.tm_mday = 1; t.tm_hour = hour;
    __time64_t x = _mkgmtime64(&t); struct tm g; _gmtime64_s(&g, &x);
    t.tm_mday = 1 + (7 - g.tm_wday) % 7 + 7 * (nth - 1); return _mkgmtime64(&t);
}
static int lo_ny_off(__time64_t u) {                                     /* hours: -4 in summer time, -5 otherwise */
    struct tm g; _gmtime64_s(&g, &u); int y = g.tm_year + 1900;
    return u >= lo_sunday(y, 2, 2, 7) && u < lo_sunday(y, 10, 1, 6) ? -4 : -5;
}
static __time64_t lo_ny_at(__time64_t day_local, int hour) {             /* day_local: midnight of a New York day, counted in New York seconds */
    __time64_t l = day_local + (__time64_t)hour * 3600, u = l + 5 * 3600; u = l - (__time64_t)lo_ny_off(u) * 3600; return l - (__time64_t)lo_ny_off(u) * 3600;
}
typedef struct { int up, sched, known, left; float hopen, hclose, hnow; __time64_t open, close; wchar_t topen[32], tclose[32], count[16]; } EuNow;
static int lo_local_st(__time64_t u, SYSTEMTIME *sl) {
    ULARGE_INTEGER q; q.QuadPart = ((ULONGLONG)u + 11644473600ULL) * 10000000ULL; FILETIME ft = { q.LowPart, q.HighPart }; SYSTEMTIME su;
    return FileTimeToSystemTime(&ft, &su) && SystemTimeToTzSpecificLocalTime(NULL, &su, sl);
}
static void lo_local_time(__time64_t u, wchar_t *out, int cap) {
    SYSTEMTIME sl; out[0] = 0; if (!lo_local_st(u, &sl)) return;
    if (!GetTimeFormatEx(NULL, TIME_NOSECONDS, &sl, NULL, out, cap)) swprintf(out, cap, L"%d:%02d", sl.wHour, sl.wMinute);
}
static float lo_local_hour(__time64_t u) { SYSTEMTIME sl; if (!lo_local_st(u, &sl)) return 0; return (float)sl.wHour + (float)sl.wMinute / 60.0f + (float)sl.wSecond / 3600.0f; }
static void eu_now(EuNow *e) {
    __time64_t u = _time64(NULL), l = u + (__time64_t)lo_ny_off(u) * 3600, day = (l / 86400) * 86400, target;
    memset(e, 0, sizeof *e);
    e->open = lo_ny_at(day, 6); e->close = lo_ny_at(day, 22);
    e->sched = u >= e->open && u < e->close;
    e->known = g_eu >= 0; e->up = e->known ? g_eu > 0 : e->sched;
    if (e->sched) target = e->close; else target = u < e->open ? e->open : lo_ny_at(day + 86400, 6);
    e->left = (int)(target - u); if (e->left < 0) e->left = 0;
    swprintf(e->count, 16, L"%02d:%02d:%02d", e->left / 3600, e->left / 60 % 60, e->left % 60);
    lo_local_time(e->open, e->topen, 32); lo_local_time(e->close, e->tclose, 32);
    e->hopen = lo_local_hour(e->open); e->hclose = lo_local_hour(e->close); e->hnow = lo_local_hour(u);
}

/* ---- the layout: side bar, header, the page. Parts (what flies in when the window opens) and where each comes from. */
static int lo_s1, lo_s2;                                                 /* Settings: where its two cards begin */
static int lo_gk1, lo_gk2, lo_g1, lo_grh;                                /* build 46d: Settings > Glass: its two headings, where its card begins, its rows' height */
static void lo_part(int k, RECT r, int dx, int dy) { L.part[k] = r; L.pdx[k] = dx; L.pdy[k] = dy; if (L.nparts < k + 1) L.nparts = k + 1; }
static void lo_layout(void) {                                           /* build 46e: a Mac window - the side bar floats, the window's buttons sit in its corner */
    int W = L.W, H = L.H, sb = S(LO_SB), cx = sb + S(24), cr = W - S(24), ct = S(64), gap = S(12), bot = H - S(22);
    L.fly = 1; L.setpad = S(2); L.ipad = S(10); L.M = cx; L.tb = ct;
    SetRect(&L.logo, S(25), S(51), S(25) + S(22), S(51) + S(22));
    for (int i = 0; i < 4; i++) SetRect(&L.tab[i], S(16), S(100) + i * S(36), sb - S(16), S(100) + i * S(36) + S(32));
    {   int sy = H - S(16) - S(52); SetRect(&L.steam, S(16), sy, sb - S(16), sy + S(52));
        SetRect(&L.bdisc, S(16), sy - S(10) - S(32), sb - S(16), sy - S(10));
        {   int rh = S(54), mh = S(8) + S(30) + rh + S(5) + rh + S(8), mb = L.bdisc.bottom + S(2), mt = mb - mh;      /* the Discord choice: beside the side bar, level with its tab */
            SetRect(&L.dmenu, cx, mt, cx + S(284), mb);
            SetRect(&L.drow[0], L.dmenu.left + S(8), mt + S(38), L.dmenu.right - S(8), mt + S(38) + rh);
            SetRect(&L.drow[1], L.dmenu.left + S(8), L.drow[0].bottom + S(5), L.dmenu.right - S(8), L.drow[0].bottom + S(5) + rh); } }
    { int d = S(20), y = S(17), x0 = S(17); SetRect(&L.bclose, x0, y, x0 + d, y + d); SetRect(&L.bmin, x0 + d, y, x0 + 2 * d, y + d); }      /* close, minimise (zoom greyed) */
    SetRect(&L.title, cx, S(16), cr - S(220), S(46));
    L.nparts = 0;
    lo_part(0, rc_make(0, 0, sb, H), 0, 0);
    lo_part(1, rc_make(sb, 0, W - sb, ct - S(6)), 0, 0);
    if (g_page == 1) {                                                   /* the patch notes */
        SetRect(&L.notes, cx, ct, cr, bot); SetRect(&L.ntext, cx + S(22), ct + S(54), cr - S(26), bot - S(16));
        lo_part(2, L.notes, 0, 1);
    } else if (g_page == 2) {                                            /* the servers */
        int mid = (cx + cr) / 2, ch = imin(S(320), bot - ct - S(96) - gap);
        SetRect(&L.eu2, cx, ct, mid - gap / 2, ct + ch); SetRect(&L.na, mid + gap / 2, ct, cr, ct + ch); SetRect(&L.srvrow, cx, ct + ch + gap, cr, imin(bot, ct + ch + gap + S(84)));
        lo_part(2, L.eu2, 0, 1); lo_part(3, L.na, 0, 1); lo_part(4, L.srvrow, 0, 1);
    } else {                                                             /* Play: the hero (newest update, Play, Patch notes), then Today's widgets */
        int ra = cx + (cr - cx - gap) * 56 / 100, rb = ra + gap, r2 = bot - S(108), r1b = r2 - gap, r1 = r1b - S(136);
        SetRect(&L.play, cx, S(151), cx + S(264), S(195));
        SetRect(&L.nlink, L.play.right + S(12), S(151), L.play.right + S(12) + S(212), S(195));
        for (int i=0;i<2;i++)
            SetRect(&L.play_dx[i],cx+S(132*i),S(205),cx+S(132*(i+1)),S(243));
        SetRect(&L.status, cx, S(246), cr, S(282));
        SetRect(&L.change, cr - S(92), L.status.top + S(2), cr, L.status.top + S(30));
        SetRect(&L.eu, cx, r1, ra, r1b); SetRect(&L.server, rb, r1, cr, r1b);
        SetRect(&L.friends, cx, r2, ra, bot); SetRect(&L.you, rb, r2, cr, bot);
        lo_part(2, L.eu, 0, 1); lo_part(3, L.server, 0, 1); lo_part(4, L.friends, 0, 1); lo_part(5, L.you, 0, 1);
        lo_part(6, rc_make(cx, S(58), cr - cx, S(282) - S(58)), 0, 1);
        L.dlmask = 1u << 6;
    }
    {   int k = L.nparts; L.part[k] = rc_make(sb, ct - S(6), W - sb, H - ct + S(6)); L.norise |= 1u << k; L.nparts = k + 1; }      /* the whole page: only for fading from one page to the next */
    {   int row = S(56), kh = S(24); SetRect(&L.set, cx, ct, cr, bot); L.srow = row;      /* Settings: General (language, graphics API, two switches) and Game files */
        lo_s1 = ct + kh; lo_s2 = lo_s1 + 4 * row + S(14) + kh;
        {   int sw = S(180), sh = S(30), x = cr - S(16), y = lo_s1 + (row - sh) / 2; SetRect(&L.lang[0], x - sw, y, x - sw / 2, y + sh); SetRect(&L.lang[1], x - sw / 2, y, x, y + sh);
            for(int i=0;i<2;i++) { L.dx[i]=L.lang[i]; OffsetRect(&L.dx[i],0,row); } }
        for (int i = 0; i < 2; i++) { int y = lo_s1 + (i + 2) * row; SetRect(&L.tog[i], cr - S(16) - S(40), y + (row - S(22)) / 2, cr - S(16), y + (row + S(22)) / 2); }
        { int bw = S(104), bh = S(30), x = cr - S(16);
          SetRect(&L.sfolder, x - bw, lo_s2 + (row - bh) / 2, x, lo_s2 + (row + bh) / 2);
          SetRect(&L.brepair, x - bw, lo_s2 + row + (row - bh) / 2, x, lo_s2 + row + (row + bh) / 2);
          SetRect(&L.sunin, x - bw, lo_s2 + 2 * row + (row - bh) / 2, x, lo_s2 + 2 * row + (row + bh) / 2); } }
    {   int chy = ct + S(28), chh = S(56), cg = S(8), cw = (cr - cx - 5 * cg) / 6;      /* build 46d: Settings > Glass - the styles, then one card of seven rows */
        lo_gk1 = ct; SetRect(&L.greset, cr - S(78), ct, cr, ct + S(22));
        for (int i = 0; i < 6; i++) SetRect(&L.gsty[i], cx + i * (cw + cg), chy, cx + i * (cw + cg) + cw, chy + chh);
        lo_gk2 = chy + chh + S(12); lo_g1 = lo_gk2 + S(24); lo_grh = imax(S(36), imin(S(48), (bot - lo_g1) / 7));
        {   static const int slot[5] = { 0, 1, 2, 3, 5 }; int tx1 = cr - S(16) - S(48), tx0 = tx1 - S(232);
            for (int k = 0; k < 5; k++) { int yc = lo_g1 + slot[k] * lo_grh + lo_grh / 2; SetRect(&L.gsl[k], tx0, yc - S(12), tx1, yc + S(12)); } }
        {   int yc = lo_g1 + 4 * lo_grh + lo_grh / 2; for (int j = 0; j < 8; j++) { int x = cr - S(16) - S(13) - (7 - j) * S(30); SetRect(&L.gtn[j], x - S(13), yc - S(13), x + S(13), yc + S(13)); } }
        {   int yc = lo_g1 + 6 * lo_grh + lo_grh / 2; SetRect(&L.gtog, cr - S(16) - S(40), yc - S(11), cr - S(16), yc + S(11)); }
        SetRect(&L.secseg[0], cr - S(196), S(16), cr - S(98), S(44)); SetRect(&L.secseg[1], cr - S(98), S(16), cr, S(44)); }
}

/* ---- build 46d: liquid glass. Made after Lucent's lens (github.com/Ayoub-Yone/Lucent, a WebGL shader), here on the
   processor: a pane is a lens with a curved rim. The rim bends what lies behind it inward and shows it sharp; the middle
   shows it frosted; colours behind come out a little livelier; a dark veil that thickens over bright screens keeps the words
   readable; a tint can fill it; light runs along its edges (a thin bright line, a lip at the top, a sheen, a diagonal glint,
   a caustic low down) and a soft shadow lies under it. What lies behind is the screen behind the window. Settings > Glass. */
static float av_gsl[5] = { -1, -1, -1, -1, -1 }, av_gtog = -1, av_glint;
#define LG_NTINT 8
static const uint32_t LG_TINT[LG_NTINT][3] = { { 0xF2F2F4, 0xC8C8CE, 0xFFFFFF }, { 0x0088F2, 0x2063E6, 0x00AFE7 }, { 0x863EF3, 0x631AE3, 0xBC56E5 }, { 0x00BE7D, 0x009D6D, 0x68CA80 },
    { 0x414853, 0x1B1F27, 0x2C333D }, { 0xE25D8A, 0xCA3A80, 0xEA808A }, { 0xE19B1B, 0xD06F00, 0xDCBA5C }, { 0x007994, 0x00567D, 0x1C989E } };      /* Lucent's tints (dominant, mid, far end) */
static const wchar_t *LG_TINT_NM[LG_NTINT] = { L"Clear", L"Azure", L"Violet", L"Mint", L"Smoke", L"Rose", L"Amber", L"Ocean" };
typedef struct { const wchar_t *nm; float frost, refr, rim; int tint; } LgStyle;
#define LG_NSTY 6
static const LgStyle LG_STY[LG_NSTY] = { { L"Calibrated", 0.25f, 1.0f, 1.0f, 0 }, { L"Optical", 0.0f, 1.4f, 1.2f, 0 }, { L"Frosted", 0.85f, 0.8f, 0.8f, 0 },
    { L"Smoked", 0.55f, 1.0f, 0.6f, 4 }, { L"Lagoon", 0.30f, 1.2f, 1.0f, 7 }, { L"Blush", 0.35f, 1.1f, 1.0f, 5 } };
static const float LG_LO[5] = { 0, 0.5f, 0, 0, 0 }, LG_HI[5] = { 1, 2, 1.5f, 1, 1 };      /* the sliders: frost, refraction, highlights, see-through, tint strength */
static float *lg_val(int i) { return i == 0 ? &g_glo.frost : i == 1 ? &g_glo.refr : i == 2 ? &g_glo.rim : i == 3 ? &g_glo.see : &g_glo.tinta; }
static float lg_norm(int i) { return (*lg_val(i) - LG_LO[i]) / (LG_HI[i] - LG_LO[i]); }
static void lg_set_norm(int i, float v) { v = v < 0 ? 0 : v > 1 ? 1 : v; v = floorf(v * 100.0f + 0.5f) / 100.0f; *lg_val(i) = LG_LO[i] + v * (LG_HI[i] - LG_LO[i]); }
static int lg_style_on(void) {
    for (int i = 0; i < LG_NSTY; i++) { const LgStyle *t = &LG_STY[i];
        if (fabsf(g_glo.frost - t->frost) < 0.006f && fabsf(g_glo.refr - t->refr) < 0.008f && fabsf(g_glo.rim - t->rim) < 0.008f && g_glo.tint == t->tint) return i; }
    return -1;
}
static inline float lg_cl01(float x) { return x < 0 ? 0 : x > 1 ? 1 : x; }
static inline float lg_ss(float a, float b, float x) { float t = lg_cl01((x - a) / (b - a)); return t * t * (3 - 2 * t); }
static float lg_radius(float t) { float c = 0.4f + 0.6f * t * t * t * t; return 2 + (0.3f + 164.0f * powf(t, 3.6f)) * c; }      /* Lucent's blur radius for a frost level */
/* the distance to a rounded box (negative inside) and, if asked, which way its edge faces */
static inline float lg_sdf(float px, float py, float hw, float hh, float r, float *nx, float *ny) {
    float qx = fabsf(px) - hw + r, qy = fabsf(py) - hh + r, mx = qx > 0 ? qx : 0, my = qy > 0 ? qy : 0, l = sqrtf(mx * mx + my * my);
    float d = l + fminf(fmaxf(qx, qy), 0) - r;
    if (nx) { if (l > 1e-4f) { *nx = mx / l; *ny = my / l; } else if (qx > qy) { *nx = 1; *ny = 0; } else { *nx = 0; *ny = 1; }
        if (px < 0) *nx = -*nx; if (py < 0) *ny = -*ny; }
    return d;
}
/* what lies behind: the screen behind the window, at half its size - sharp, frosted (for the panes) and very soft (for the wall) */
static void gl_blur(uint32_t *p, int w, int h, int r);
static struct { uint32_t *sh, *fr, *wl; size_t n; int w, h, cap; float sc, bx, by; unsigned kseq; int khave, kx, ky, kw, kh; float kf; } LG;
static unsigned g_lg_gen;
/* build 46e: the Apple look. The window's own picture: a silk wallpaper (soft folds of colour, like macOS's) fills the top as
   the hero and runs under the side bar; below, the same colours very blurred and dark. The glass panes bend this picture.
   No screen capture any more. Clear = sunset silk over deep blue; a tint (Settings > Glass) colours both. */
static void ap_pal(int hero, float P[4][3]) {
    static const float SUN[4][3] = { { .16f, .05f, .18f }, { .70f, .20f, .48f }, { 1, .48f, .35f }, { 1, .84f, .62f } },
                       TAH[4][3] = { { .03f, .09f, .25f }, { .10f, .30f, .85f }, { .25f, .62f, 1 }, { .78f, .90f, 1 } };
    if (!g_glo.tint) { memcpy(P, hero ? SUN : TAH, sizeof SUN); return; }
    const uint32_t *q = LG_TINT[g_glo.tint]; float c[3][3];
    for (int i = 0; i < 3; i++) for (int k = 0; k < 3; k++) c[i][k] = (float)((q[i] >> (16 - 8 * k)) & 255) / 255.0f;
    for (int k = 0; k < 3; k++) { P[0][k] = c[1][k] * (hero ? 0.22f : 0.16f); P[1][k] = c[1][k] * 0.85f; P[2][k] = c[0][k]; P[3][k] = c[2][k] + (1 - c[2][k]) * 0.65f; }
}
typedef struct { float cy[6], sn[6]; } ApCol;                            /* a column of silk: where each fold's edge is, and its sheen */
static void ap_col(float qx, float seed, ApCol *c) {
    const float tm = 14.0f;
    for (int i = 0; i < 6; i++) { float fi = (float)i;
        c->cy[i] = 0.04f + fi * 0.165f + 0.11f * sinf(qx * (1.05f + 0.22f * fi) + tm * (0.045f + 0.01f * fi) + fi * 2.1f + seed) + 0.04f * sinf(qx * 2.6f - tm * 0.035f + fi * 1.3f + seed * 1.7f);
        c->sn[i] = 0.88f + 0.12f * sinf(qx * 3 + fi * 1.9f); }
}
static void ap_silk(float qx, float qy, float soft, const ApCol *col, float P[4][3], float H, float *o) {      /* q: window pixels / window height */
    const float aa = soft * 1.5f * SF(1) / H, ws = 0.03f + soft * 0.0007f, wh = 0.009f + soft * 0.0005f; float c[3], y = lg_cl01(qy);
    for (int k = 0; k < 3; k++) c[k] = P[0][k] * 1.3f + (P[0][k] * 0.45f - P[0][k] * 1.3f) * y;
    {   float dx = qx - 1.1f, dy = qy - 0.1f, e = expf(-2.4f * sqrtf(dx * dx + dy * dy)) * 0.2f; for (int k = 0; k < 3; k++) c[k] += P[2][k] * e; }
    for (int i = 0; i < 6; i++) { float kk = (float)i / 5, sc[3], d = qy - col->cy[i];
        if (d < 0) { float e = d / ws; if (e > -12) { float sh = 1 - 0.34f * expf(e); for (int k = 0; k < 3; k++) c[k] *= sh; } }
        float m = lg_ss(-aa, aa, d); if (m <= 0) continue;
        for (int k = 0; k < 3; k++) sc[k] = kk < 0.5f ? P[1][k] + (P[2][k] - P[1][k]) * kk * 2 : P[2][k] + (P[3][k] - P[2][k]) * (kk * 2 - 1);
        float dp = d > 0 ? d : 0, body = (0.4f + 0.78f * expf(-dp / 0.11f)) * col->sn[i], shine = dp / wh < 12 ? 0.3f * expf(-dp / wh) : 0;
        for (int k = 0; k < 3; k++) c[k] += (sc[k] * body + shine - c[k]) * m; }
    for (int k = 0; k < 3; k++) o[k] = lg_cl01(c[k]);
}
static struct { uint32_t *px; int w, h, tint; } AW;
/* D3D unavailable: keep the in-game stadium and graphite/scarlet palette.
   Render once into the existing background cache for the CPU glass. */
static uint32_t fallback_accent(void) {
    return (g_ph ? WALL_EMBER : g_wall) == WALL_GLACIER ? 0x1769DD : (g_ph ? WALL_EMBER : g_wall) == WALL_EMBER ? 0xDA241E : (g_ph ? WALL_EMBER : g_wall) == WALL_CRIMSON ? 0xE8213D : 0xF52F43;
}
static int ap_obsidian(int W, int H) {
    void *bmp = NULL, *g = NULL; int ok = 0;
    if (!g_pso_bg || GdipCreateBitmapFromScan0(W,H,W*4,0x00022009,(BYTE *)AW.px,&bmp) || !bmp) return 0;
    if (!GdipGetImageGraphicsContext(bmp,&g) && g) {
        GdipSetInterpolationMode(g,7); GdipSetPixelOffsetMode(g,4);
        EnterCriticalSection(&g_imgcs); draw_img(g,g_pso_bg,0,0,W,H); GdipFlush(g,1); LeaveCriticalSection(&g_imgcs);
        GdipDeleteGraphics(g); ok = 1;
    }
    GdipDisposeImage(bmp);
    if (!ok) return 0;
    for (int y=0; y<H; ++y) for (int x=0; x<W; ++x) {
        uint32_t *px=AW.px+(size_t)y*W+x, p=*px;
        float r=(p>>16)&255, g1=(p>>8)&255, b=p&255;
        float lum=(.26f*r+.62f*g1+.12f*b)/255.f;
        float u=(float)x/W, v=(float)y/H;
        float ax=(u-.836f)/.279f, ay=(v-.003f)/.27f;
        float bx=(u-.078f)/.3125f, by=(v+.067f)/.473f;
        float ex=(u-1.016f)/.15f, ey=(v-.27f)/.258f;
        float silver=expf(-ax*ax-ay*ay), slate=expf(-bx*bx-by*by), edge=expf(-ex*ex-ey*ey);
        float field=(lum-.21f)*lg_ss(.323f,.833f,u)*(1-lg_ss(.21f,.517f,v))*70;
        *px=px_f(5+17*slate+52*silver+30*edge+.93f*field,6+18*slate+55*silver+3*edge+.96f*field,8+21*slate+59*silver+4*edge+field,x,y);
        if ((g_ph ? WALL_EMBER : g_wall) >= WALL_GLACIER) {
            float x1=(u-.79f)*3.6f,y1=(v-.25f)*3.3f,x2=(u-.18f)*4,y2=(v-.82f)*3;
            float d=fabsf(v-.84f+.61f*u+.128f*sinf(5.13f*u));
            float mix=.09f+.34f*expf(-x1*x1-y1*y1)+.25f*expf(-x2*x2-y2*y2)+.18f*expf(-d*16);
            if ((g_ph ? WALL_EMBER : g_wall) == WALL_EMBER) mix *= .62f;
            px_over(px, fallback_accent(), mix);
        }
    }
    return 1;
}
static void ap_wall(int W, int H) {                                      /* the soft lower part at a quarter size (it is very blurred), the hero at full size */
    if (AW.px && AW.w == W && AW.h == H && AW.tint == g_glo.tint) return;
    free(AW.px); AW.px = (uint32_t *)malloc((size_t)W * H * 4); AW.w = W; AW.h = H; AW.tint = g_glo.tint; if (!AW.px) return;
    if ((g_ph ? WALL_EMBER : g_wall) >= WALL_OBSIDIAN && ap_obsidian(W,H)) return;
    float PH[4][3], PB[4][3], fH = (float)H, sb = SF(LO_SB), hy0 = SF(200), hy1 = SF(320); ap_pal(1, PH); ap_pal(0, PB);
    int bw = W / 4 + 2, bh = H / 4 + 2; float *bs = (float *)malloc((size_t)bw * bh * 3 * sizeof(float)); ApCol *cols = (ApCol *)malloc((size_t)(bw > W ? bw : W) * sizeof(ApCol));
    if (!bs || !cols) { free(bs); free(cols); for (size_t i = 0; i < (size_t)W * H; i++) AW.px[i] = 0xFF121216; return; }
    for (int x = 0; x < bw; x++) ap_col(((float)x * 4 + 0.5f) / fH, 0, &cols[x]);
    for (int y = 0; y < bh; y++) for (int x = 0; x < bw; x++) { float *b = bs + ((size_t)y * bw + x) * 3; ap_silk(((float)x * 4 + 0.5f) / fH, ((float)y * 4 + 0.5f) / fH, 46, &cols[x], PB, fH, b);
        for (int k = 0; k < 3; k++) b[k] = b[k] * 0.3f + 0.07f; }
    for (int x = 0; x < W; x++) ap_col((((float)x + 0.5f) / fH) * 1.25f + 0.4f, 3, &cols[x]);
    for (int y = 0; y < H; y++) { float fy = (float)y + 0.5f, hm = 1 - lg_ss(hy0, hy1, fy), gy = (float)y / 4; int iy = imin((int)gy, bh - 2); float ay = gy - (float)iy;
        for (int x = 0; x < W; x++) { float fx = (float)x + 0.5f, gx = (float)x / 4, ax, a[3], b[3]; int ix = imin((int)gx, bw - 2); ax = gx - (float)ix;
            const float *p00 = bs + ((size_t)iy * bw + ix) * 3, *p10 = p00 + 3, *p01 = p00 + (size_t)bw * 3, *p11 = p01 + 3;
            for (int k = 0; k < 3; k++) b[k] = (p00[k] * (1 - ax) + p10[k] * ax) * (1 - ay) + (p01[k] * (1 - ax) + p11[k] * ax) * ay;
            if (hm > 0.001f) { float dk = 0.5f + 0.5f * lg_ss(sb * 0.9f, sb + SF(520), fx); ap_silk((fx / fH) * 1.25f + 0.4f, (fy / fH) * 1.25f + 0.02f, 1, &cols[x], PH, fH, a);
                for (int k = 0; k < 3; k++) b[k] += (a[k] * dk - b[k]) * hm; }
            AW.px[(size_t)y * W + x] = px_f(b[0] * 255, b[1] * 255, b[2] * 255, x, y); } }
    free(bs); free(cols);
}
static void lg_build(int W, int H) {                                     /* what the glass looks through: the window's own picture, at half size - sharp, frosted, very soft */
    float t = g_glo.frost; unsigned key = (unsigned)g_glo.tint + 1;
    ap_wall(W, H);
    if (LG.sh && LG.kw == W && LG.kh == H && LG.kf == t && LG.kseq == key) return;
    int w = imax(2, (W + 1) / 2), h = imax(2, (H + 1) / 2); size_t n = (size_t)w * h;
    if (n > LG.n) { free(LG.sh); free(LG.fr); free(LG.wl); LG.sh = (uint32_t *)malloc(n * 4); LG.fr = (uint32_t *)malloc(n * 4); LG.wl = (uint32_t *)malloc(n * 4); LG.n = n;
        if (!LG.sh || !LG.fr || !LG.wl) { free(LG.sh); free(LG.fr); free(LG.wl); LG.sh = LG.fr = LG.wl = NULL; LG.n = 0; return; } }
    for (int y = 0; y < h; y++) for (int x = 0; x < w; x++) {
        if (!AW.px) { LG.sh[(size_t)y * w + x] = 0xFF121216; continue; }
        int x0 = imin(2 * x, W - 1), x1 = imin(2 * x + 1, W - 1), y0 = imin(2 * y, H - 1), y1 = imin(2 * y + 1, H - 1); uint32_t q[4] = { AW.px[(size_t)y0 * W + x0], AW.px[(size_t)y0 * W + x1], AW.px[(size_t)y1 * W + x0], AW.px[(size_t)y1 * W + x1] };
        unsigned r = 0, g = 0, b = 0; for (int k = 0; k < 4; k++) { r += (q[k] >> 16) & 255; g += (q[k] >> 8) & 255; b += q[k] & 255; }
        LG.sh[(size_t)y * w + x] = 0xFF000000u | ((r / 4) << 16) | ((g / 4) << 8) | (b / 4); }
    LG.w = w; LG.h = h; LG.cap = 1; LG.khave = 1; LG.kseq = key; LG.sc = 0.5f; LG.bx = LG.by = 0; LG.kx = LG.ky = 0; LG.kw = W; LG.kh = H; LG.kf = t;
    memcpy(LG.fr, LG.sh, n * 4); memcpy(LG.wl, LG.sh, n * 4);
    {   int rf = (int)(DP * (14.0f + lg_radius(t)) * 0.25f + 0.5f), rw = (int)(DP * (10.0f + 0.5f * lg_radius(t)) * 0.25f + 0.5f);
        gl_blur(LG.fr, w, h, imax(1, rf)); gl_blur(LG.wl, w, h, imax(1, rw)); }
}
static inline void lg_tap(const uint32_t *p, float X, float Y, float *o) {      /* the picture behind at a window pixel (bilinear), 0 .. 1 */
    float sx = X * LG.sc + LG.bx - 0.5f, sy = Y * LG.sc + LG.by - 0.5f, mxx = (float)LG.w - 1.001f, myy = (float)LG.h - 1.001f;
    sx = sx < 0 ? 0 : sx > mxx ? mxx : sx; sy = sy < 0 ? 0 : sy > myy ? myy : sy;
    int ix = (int)sx, iy = (int)sy; float ax = sx - (float)ix, ay = sy - (float)iy, w00 = (1 - ax) * (1 - ay), w10 = ax * (1 - ay), w01 = (1 - ax) * ay, w11 = ax * ay;
    const uint32_t *a = p + (size_t)iy * LG.w + ix, *b = a + LG.w; uint32_t c00 = a[0], c10 = a[1], c01 = b[0], c11 = b[1];
    o[0] = ((float)((c00 >> 16) & 255) * w00 + (float)((c10 >> 16) & 255) * w10 + (float)((c01 >> 16) & 255) * w01 + (float)((c11 >> 16) & 255) * w11) * (1.0f / 255.0f);
    o[1] = ((float)((c00 >> 8) & 255) * w00 + (float)((c10 >> 8) & 255) * w10 + (float)((c01 >> 8) & 255) * w01 + (float)((c11 >> 8) & 255) * w11) * (1.0f / 255.0f);
    o[2] = ((float)(c00 & 255) * w00 + (float)(c10 & 255) * w10 + (float)(c01 & 255) * w01 + (float)(c11 & 255) * w11) * (1.0f / 255.0f);
}
static void lg_pal(float u, float *o) {                                  /* the tint along a pane: dominant, mid, far end */
    const uint32_t *p = LG_TINT[g_glo.tint]; int i = u < 0.5f ? 0 : 1; float k = u < 0.5f ? u * 2 : u * 2 - 1;
    for (int c = 0; c < 3; c++) { int sh = 16 - 8 * c; float a = (float)((p[i] >> sh) & 255), b = (float)((p[i + 1] >> sh) & 255); o[c] = (a + (b - a) * k) / 255.0f; }
}
/* one pane of liquid glass. dark: more veil (the side bar, the Discord choice); a: how much of it there is (fading) */
static void lg_panel(Surf *s, float X, float Y, float Wd, float Ht, float rad, float dark, float a) {
    if (Wd < 4 || Ht < 4 || a <= 0.004f || !LG.sh) return;
    const float D = SF(1), t = g_glo.frost, hw = Wd * 0.5f, hh = Ht * 0.5f, cx = X + hw, cy = Y + hh;
    if (rad > fminf(hw, hh)) rad = fminf(hw, hh);
    float tintA = 0.008f + 0.06f * t + 0.447f * t * t * t, clar = 0.9f * powf(1 - t, 1.5f), rim = (1.15f - 0.5f * t) * g_glo.rim * 1.35f;
    if ((g_ph ? WALL_EMBER : g_wall) >= WALL_OBSIDIAN) rim *= .60f;
    float men = fminf(26 * D, 0.85f * fminf(hw, hh)), refr = (40 - 18 * t) * g_glo.refr * D * (men / (26 * D)), vib = 1.36f;
    float d0 = (0.62f - 0.50f * g_glo.see) * 0.7f + dark, veil0 = 0.26f * tintA, lift = 0.03f + 0.2f * tintA, tf = g_glo.tint ? 0.6f * g_glo.tinta : 0;
    const float VT[3] = { 0.050f, 0.054f, 0.068f }; float hl[3] = { 1, 1, 1 }, lum = 0;
    if (g_glo.tint) { float p0[3]; lg_pal(0, p0); for (int c = 0; c < 3; c++) hl[c] = 1 - 0.25f * g_glo.tinta * (1 - p0[c]); }
    for (int j = 0; j < 4; j++) for (int i = 0; i < 5; i++) { float o[3]; lg_tap(LG.fr, X + Wd * ((float)i + 0.5f) / 5, Y + Ht * ((float)j + 0.5f) / 4, o); lum += 0.2126f * o[0] + 0.7152f * o[1] + 0.0722f * o[2]; }
    lum /= 20;
    float lumA = lg_ss(0.35f, 0.95f, lum), csh = 0.45f * (1 - lg_ss(0.4f, 0.8f, lum)), defk = 0.10f * lg_ss(0.5f, 0.95f, lum);
    int bx0 = imax(s->x0, (int)floorf(X - 16 * D)), bx1 = imin(s->x1, (int)ceilf(X + Wd + 16 * D)), by0 = imax(s->y0, (int)floorf(Y - 8 * D)), by1 = imin(s->y1, (int)ceilf(Y + Ht + 26 * D));
    for (int yy = by0; yy < by1; yy++) { uint32_t *row = s->px + (size_t)yy * s->W; float fy = (float)yy + 0.5f, py = fy - cy;
        for (int xx = bx0; xx < bx1; xx++) { float fx = (float)xx + 0.5f, px = fx - cx, nx, ny;
            float d = lg_sdf(px, py, hw, hh, rad, &nx, &ny), al = 1 - lg_ss(-0.75f * D, 0.75f * D, d);
            if (al < 0.999f) {                                           /* the shadow: close and firm, then a wide soft one */
                float dc = lg_sdf(px, py - 2 * D, hw, hh, rad, NULL, NULL), dp = lg_sdf(px, py - 7 * D, hw, hh, rad, NULL, NULL);
                float sh = 0.22f * (1 - lg_ss(-1 * D, 5 * D, dc)), pn = 1 - lg_ss(-4 * D, 20 * D, dp); sh = (sh + 0.30f * pn * pn) * a * (1 - al);
                if (sh > 0.003f) px_over(row + xx, 0x000000, sh); }
            if (al <= 0.001f) continue;
            float s1 = lg_cl01(-d / men), hq = sqrtf(fmaxf(0, 1 - (1 - s1) * (1 - s1))), rimF = 1 - hq, bend = rimF > 0.0005f ? powf(rimF, 1.85f) : 0;
            float ux = fx - nx * bend * refr, uy = fy - ny * bend * refr, c[3], o[3];
            lg_tap(LG.fr, ux, uy, c);                                    /* the middle: frosted */
            float sm = clar * (csh + (1 - csh) * (rimF > 0.0005f ? powf(rimF, 0.8f) : 0));
            if (sm > 0.003f) { lg_tap(LG.sh, ux, uy, o); for (int k = 0; k < 3; k++) c[k] += (o[k] - c[k]) * sm; }      /* the rim: sharp, bent */
            {   float b2 = lg_ss(-2 * D, 0, d);                          /* a hair of colour split on the very edge */
                if (b2 > 0.01f) { float pr[3], pb[3], q = 2.2f * D; lg_tap(LG.sh, ux + nx * q, uy + ny * q, pr); lg_tap(LG.sh, ux - nx * q, uy - ny * q, pb); c[0] += (pr[0] - c[0]) * b2 * 0.85f; c[2] += (pb[2] - c[2]) * b2 * 0.85f; } }
            float lu = 0.2126f * c[0] + 0.7152f * c[1] + 0.0722f * c[2];
            for (int k = 0; k < 3; k++) c[k] = lg_cl01(lu + (c[k] - lu) * vib);
            {   float ll = 0.5f * lum + 0.5f * lu, dim = fminf(0.92f, d0 + 0.40f * lg_ss(0.25f, 1, ll)), veil = fminf(0.9f, veil0 + 0.07f * lumA + 0.04f * lg_ss(0.55f, 0.98f, lu));      /* clear: only dimmed where it is bright behind, so white words stay readable */
                for (int k = 0; k < 3; k++) { c[k] *= 1 - dim; c[k] += (VT[k] - c[k]) * veil; c[k] += (1 - c[k]) * lift; } }
            if (tf > 0) { float sw[3]; lg_pal(lg_cl01((px / hw) * 0.30f + (py / hh) * 0.20f + 0.5f), sw);
                for (int k = 0; k < 3; k++) { float m1 = c[k] * sw[k] * 1.7f, m2 = m1 + (sw[k] - m1) * 0.5f; c[k] += (m2 - c[k]) * tf; } }
            {   float inner = lg_ss(-16 * D, 0, d); if (inner > 0) { float k = 1 - 0.07f * inner * inner * (0.55f + 0.45f * fmaxf(ny, 0)); for (int q = 0; q < 3; q++) c[q] *= k; } }
            if (defk > 0.001f) { float e = (d + 2 * D) / (0.9f * D); if (fabsf(e) < 3) { float k = 1 - defk * expf(-e * e); for (int q = 0; q < 3; q++) c[q] *= k; } }
            {   float top = lg_ss(0, 0.95f, -ny), bot = lg_ss(0.25f, 0.9f, ny), hs = 0;      /* the lights */
                hs += lg_ss(-1 * D, 0, d) * (1 - lg_ss(0, 0.6f * D, d)) * rim * (0.18f + 0.34f * top + 0.12f * bot);
                if (rimF > 0.0005f) hs += powf(rimF, 1.3f) * top * 0.34f * rim + powf(rimF, 1.6f) * bot * 0.14f * rim;
                hs += lg_ss(0.05f, 1, -py / hh) * 0.07f * rim;
                {   float sl = px + 0.9f * hw + 1.3f * py, g1 = sl / (14 * D), g2 = (sl - 26 * D) / (4 * D);
                    if (fabsf(g1) < 3) hs += 0.07f * rim * expf(-g1 * g1); if (fabsf(g2) < 3) hs += 0.05f * rim * expf(-g2 * g2); }
                hs = lg_cl01(hs); for (int k = 0; k < 3; k++) c[k] += (hl[k] - c[k]) * hs; }
            {   uint32_t q = row[xx]; float k = al * a, r = (float)((q >> 16) & 255), g = (float)((q >> 8) & 255), b = (float)(q & 255);
                row[xx] = px_f(r + (c[0] * 255 - r) * k, g + (c[1] * 255 - g) * k, b + (c[2] * 255 - b) * k, xx, yy); } } }
}
/* the panes the light can run along (the one under the pointer gets it, see lo_glint) */
typedef struct { float x, y, w, h, r; } LgPan;
static LgPan lg_pb[12], lg_ps[8], lg_gp; static int lg_nb, lg_ns, lg_on; static float lg_gmx, lg_gmy;
static void lg_reg(LgPan *arr, int *n, int cap, float x, float y, float w, float h, float r) { if (*n < cap) { LgPan p = { x, y, w, h, r }; arr[(*n)++] = p; } }
static int lg_in(const LgPan *p, float x, float y, float m) { return x >= p->x - m && x < p->x + p->w + m && y >= p->y - m && y < p->y + p->h + m; }
static int lg_pick(int mx, int my) {                                     /* which pane the pointer is on (or right next to) */
    float x = (float)mx, y = (float)my, m = SF(6); const LgPan *f = NULL;
    if (g_dmenu && av_dm > 0.9f && in_rect(&L.dmenu, mx, my)) { static LgPan dm; dm.x = (float)L.dmenu.left; dm.y = (float)L.dmenu.top; dm.w = (float)(L.dmenu.right - L.dmenu.left); dm.h = (float)(L.dmenu.bottom - L.dmenu.top); dm.r = SF(14); f = &dm; }
    if (!f && lg_nb > 0 && lg_in(&lg_pb[0], x, y, m)) f = &lg_pb[0];      /* (the side bar, always there) */
    if (!f && g_settings) { if (av_set < 0.98f) return 0; for (int i = 0; i < lg_ns && !f; i++) if (lg_in(&lg_ps[i], x, y, m)) f = &lg_ps[i]; }
    else if (!f) { if (av_set > 0.02f) return 0; for (int i = 1; i < lg_nb && !f; i++) if (lg_in(&lg_pb[i], x, y, m)) f = &lg_pb[i]; }
    if (!f) return 0;
    lg_gp = *f; lg_gmx = x; lg_gmy = y; return 1;
}
static void lo_glint(Surf *s) {                                          /* the light that follows the pointer: along the pane's rim, and a faint pool inside */
    if (av_glint < 0.004f || lg_gp.w <= 0) return;
    const float D = SF(1), sg = 46 * D, R = 3 * sg, hw = lg_gp.w * 0.5f, hh = lg_gp.h * 0.5f, cx = lg_gp.x + hw, cy = lg_gp.y + hh, rad = fminf(lg_gp.r, fminf(hw, hh));
    float rim = (1.15f - 0.5f * g_glo.frost) * g_glo.rim * 1.35f * av_glint, pool = 0.05f * av_glint; uint32_t hc = 0xFFFFFF;
    if (rim < 0.004f && pool < 0.004f) return;
    if (g_glo.tint) { uint32_t p = LG_TINT[g_glo.tint][2]; hc = rgb_mix(0xFFFFFF, p, 0.25f * g_glo.tinta); }
    int x0 = imax(s->x0, imax((int)(lg_gmx - R), (int)(lg_gp.x - 2 * D))), x1 = imin(s->x1, imin((int)(lg_gmx + R), (int)(lg_gp.x + lg_gp.w + 2 * D)));
    int y0 = imax(s->y0, imax((int)(lg_gmy - R), (int)(lg_gp.y - 2 * D))), y1 = imin(s->y1, imin((int)(lg_gmy + R), (int)(lg_gp.y + lg_gp.h + 2 * D)));
    for (int yy = y0; yy < y1; yy++) { uint32_t *row = s->px + (size_t)yy * s->W; float fy = (float)yy + 0.5f, dy = fy - lg_gmy;
        for (int xx = x0; xx < x1; xx++) { float fx = (float)xx + 0.5f, dx = fx - lg_gmx, d = lg_sdf(fx - cx, fy - cy, hw, hh, rad, NULL, NULL);
            if (d > 0.8f * D || d < -sg * 3) continue;
            float r2 = dx * dx + dy * dy, e = d > -5 * D ? lg_ss(-5 * D, -0.5f * D, d) * (1 - lg_ss(0, 0.6f * D, d)) : 0, amt = 0;
            if (e > 0) amt += e * 0.60f * rim * expf(-r2 / (2 * sg * sg));
            if (d < 0) amt += pool * expf(-r2 / (2 * 1.1f * 1.1f * sg * sg)) * lg_ss(0, -3 * D, d);
            if (amt > 0.002f) px_over(row + xx, hc, fminf(amt, 1)); } }
}
/* a white pill made of solid glass: a lip of light along the top, a soft shade low inside */
static void lg_solid(Surf *s, float X, float Y, float Wd, float Ht, float rad) {
    const float D = SF(1), hw = Wd * 0.5f, hh = Ht * 0.5f, cx = X + hw, cy = Y + hh, men = fminf(14 * D, hh);
    for (int yy = imax(s->y0, (int)Y); yy < imin(s->y1, (int)ceilf(Y + Ht)); yy++) { uint32_t *row = s->px + (size_t)yy * s->W;
        for (int xx = imax(s->x0, (int)X); xx < imin(s->x1, (int)ceilf(X + Wd)); xx++) { float nx, ny, d = lg_sdf((float)xx + 0.5f - cx, (float)yy + 0.5f - cy, hw, hh, rad, &nx, &ny);
            if (d > 0.5f * D) continue;
            float cov = 1 - lg_ss(-0.75f * D, 0.75f * D, d), inner = lg_ss(-men, 0, d), s1 = lg_cl01(-d / men), rimF = 1 - sqrtf(fmaxf(0, 1 - (1 - s1) * (1 - s1)));
            float top = lg_ss(0, 0.95f, -ny), bot = lg_ss(0.25f, 0.9f, ny), shade = 0.085f * inner * inner * bot * cov, light = (rimF > 0.0005f ? powf(rimF, 1.3f) : 0) * top * 0.75f * cov;
            uint32_t q = row[xx]; float r = (float)((q >> 16) & 255) * (1 - shade), g = (float)((q >> 8) & 255) * (1 - shade), b = (float)(q & 255) * (1 - shade);
            row[xx] = px_f(r + (255 - r) * light, g + (255 - g) * light, b + (255 - b) * light, xx, yy); } }
}
/* a little glass bead: tinted, or clear (it magnifies what is behind it); milk: frosted white */
static uint32_t *lg_tmp; static size_t lg_tmpn;
static uint32_t *lg_grab(Surf *s, int x0, int y0, int w, int h) {        /* a copy of what is under a small thing, to look through it */
    size_t n = (size_t)w * h; if (n > lg_tmpn) { free(lg_tmp); lg_tmp = (uint32_t *)malloc(n * 4); lg_tmpn = lg_tmp ? n : 0; } if (!lg_tmp) return NULL;
    for (int y = 0; y < h; y++) for (int x = 0; x < w; x++) { int sx = imin(imax(x0 + x, 0), s->W - 1), sy = imin(imax(y0 + y, 0), s->H - 1); lg_tmp[(size_t)y * w + x] = s->px[(size_t)sy * s->W + sx]; }
    return lg_tmp;
}
static void lg_look(const uint32_t *p, int w, int h, float x, float y, float *o) {      /* bilinear in such a copy, 0 .. 255 */
    x -= 0.5f; y -= 0.5f; x = x < 0 ? 0 : x > (float)w - 1.001f ? (float)w - 1.001f : x; y = y < 0 ? 0 : y > (float)h - 1.001f ? (float)h - 1.001f : y;
    int ix = (int)x, iy = (int)y; float ax = x - (float)ix, ay = y - (float)iy; const uint32_t *a = p + (size_t)iy * w + ix, *b = a + w;
    for (int c = 0; c < 3; c++) { int sh = 16 - 8 * c; o[c] = ((float)((a[0] >> sh) & 255) * (1 - ax) + (float)((a[1] >> sh) & 255) * ax) * (1 - ay) + ((float)((b[0] >> sh) & 255) * (1 - ax) + (float)((b[1] >> sh) & 255) * ax) * ay; }
}
static void lg_orb(Surf *s, float cx, float cy, float r, int tint, float milk) {
    const float D = SF(1); int pad = (int)(r + 6 * D), x0 = (int)cx - pad, y0 = (int)cy - pad, w = 2 * pad + 1, h = 2 * pad + 4 * (int)D + 1;
    uint32_t *bk = lg_grab(s, x0, y0, w, h); if (!bk) return;
    const uint32_t *pl = LG_TINT[tint];
    for (int yy = imax(s->y0, y0); yy < imin(s->y1, y0 + h); yy++) { uint32_t *row = s->px + (size_t)yy * s->W;
        for (int xx = imax(s->x0, x0); xx < imin(s->x1, x0 + w); xx++) { float px = (float)xx + 0.5f - cx, py = (float)yy + 0.5f - cy, dist = sqrtf(px * px + py * py), d = dist - r;
            {   float ds = sqrtf(px * px + (py - 2 * D) * (py - 2 * D)) - r, sh = 0.45f * (1 - lg_ss(-2 * D, 5 * D, ds)); sh *= sh > 0 ? 1 - lg_cl01(1 - lg_ss(-0.75f * D, 0.75f * D, d)) : 0;
                if (sh > 0.003f) px_over(row + xx, 0x000000, sh); }
            float al = 1 - lg_ss(-0.75f * D, 0.75f * D, d); if (al <= 0.001f) continue;
            float u = lg_cl01(dist / r), nz = sqrtf(fmaxf(0, 1 - u * u)), nxx = px / r, nyy = py / r, c[3];
            if (!tint) {                                                 /* clear: it magnifies what is behind, bent strongest at the rim */
                float k = 0.55f + 0.30f * nz; lg_look(bk, w, h, cx + px * k - (float)x0, cy + py * k - (float)y0, c);
                for (int q = 0; q < 3; q++) { c[q] /= 255.0f; c[q] += (1 - c[q]) * (0.06f + 0.55f * milk); } }
            else { float g = lg_cl01((nxx + nyy) * 0.5f + 0.5f), lit = lg_cl01(0.55f + 0.55f * (-0.45f * nxx - 0.6f * nyy + 0.66f * nz));      /* tinted: a sphere lit from the top left */
                for (int q = 0; q < 3; q++) { int sh = 16 - 8 * q; float a0 = (float)((pl[2] >> sh) & 255), a1 = (float)((pl[0] >> sh) & 255), a2 = (float)((pl[1] >> sh) & 255);
                    float v = g < 0.5f ? a0 + (a1 - a0) * g * 2 : a1 + (a2 - a1) * (g * 2 - 1); c[q] = v / 255.0f * lit; } }
            {   float rx = -0.45f, ry = -0.6f, sp = (nxx * rx + nyy * ry) * 0.75f + nz * 0.66f, spec = powf(lg_cl01(sp), 28.0f) * 0.9f, fr = powf(1 - nz, 3.0f) * 0.45f;
                float hs = lg_cl01(spec + fr * (0.5f + 0.5f * lg_cl01(-nyy)) + lg_ss(0.4f, 0.95f, -nyy) * (1 - nz) * 0.25f);
                for (int q = 0; q < 3; q++) c[q] += (1 - c[q]) * hs; }
            uint32_t q0 = row[xx]; float rr = (float)((q0 >> 16) & 255), gg = (float)((q0 >> 8) & 255), bb = (float)(q0 & 255);
            row[xx] = px_f(rr + (c[0] * 255 - rr) * al, gg + (c[1] * 255 - gg) * al, bb + (c[2] * 255 - bb) * al, xx, yy); } }
}
/* a slider's knob: a white pill at rest; held, it grows and turns to clear glass that magnifies the track under it */
static void lg_knob(Surf *s, float cx, float cy, float act, float hot) {
    const float D = SF(1), k = 1 + 0.28f * act + 0.05f * hot * (1 - act), hw = 12 * D * k, hh = 8.5f * D * k, rad = hh;
    int pad = (int)(8 * D), x0 = (int)(cx - hw) - pad, y0 = (int)(cy - hh) - pad, w = (int)(2 * hw) + 2 * pad + 1, h = (int)(2 * hh) + 2 * pad + 1;
    uint32_t *bk = lg_grab(s, x0, y0, w, h); if (!bk) return;
    for (int yy = imax(s->y0, y0); yy < imin(s->y1, y0 + h); yy++) { uint32_t *row = s->px + (size_t)yy * s->W;
        for (int xx = imax(s->x0, x0); xx < imin(s->x1, x0 + w); xx++) { float px = (float)xx + 0.5f - cx, py = (float)yy + 0.5f - cy, nx, ny, d = lg_sdf(px, py, hw, hh, rad, &nx, &ny);
            float al = 1 - lg_ss(-0.75f * D, 0.75f * D, d);
            if (al < 0.999f) { float dp = lg_sdf(px, py - 2.5f * D, hw, hh, rad, NULL, NULL), sh = 1 - lg_ss(-2 * D, 7 * D, dp); sh = 0.42f * sh * sh * (1 - al) * (1 - 0.5f * act); if (sh > 0.003f) px_over(row + xx, 0x000000, sh); }
            if (al <= 0.001f) continue;
            float men = hh * 0.95f, s1 = lg_cl01(-d / men), rimF = 1 - sqrtf(fmaxf(0, 1 - (1 - s1) * (1 - s1))), bend = rimF > 0.0005f ? powf(rimF, 1.85f) : 0;
            float top = lg_ss(0, 0.95f, -ny), bot = lg_ss(0.25f, 0.9f, ny), c[3], sol;
            lg_look(bk, w, h, cx + px * 0.70f - nx * bend * 5 * D - (float)x0, cy + py * 0.70f - ny * bend * 5 * D - (float)y0, c);
            for (int q = 0; q < 3; q++) c[q] = c[q] / 255.0f + (1 - c[q] / 255.0f) * 0.07f;
            sol = 0.985f - 0.07f * lg_ss(-men, 0, d) * lg_ss(-men, 0, d) * bot;
            {   float hs = lg_ss(-1 * D, 0, d) * (1 - lg_ss(0, 0.6f * D, d)) * (0.25f + 0.45f * top) + (rimF > 0.0005f ? powf(rimF, 1.3f) * top * 0.45f + powf(rimF, 1.6f) * bot * 0.25f : 0);
                for (int q = 0; q < 3; q++) { c[q] += (1 - c[q]) * lg_cl01(hs); c[q] = sol + (c[q] - sol) * act; } }
            uint32_t q0 = row[xx]; float rr = (float)((q0 >> 16) & 255), gg = (float)((q0 >> 8) & 255), bb = (float)(q0 & 255);
            row[xx] = px_f(rr + (c[0] * 255 - rr) * al, gg + (c[1] * 255 - gg) * al, bb + (c[2] * 255 - bb) * al, xx, yy); } }
}

static void lo_seg2(HDC m, void *G, const RECT *rc, const wchar_t *const *nm, int sel, int id0);
/* ---- surfaces */
static void lo_hilite(Surf *s, float x, float y, float w, float a) {    /* the thin light along a card's top edge, brightest in the middle */
    int yy = (int)(y + 0.5f); if (yy < s->y0 || yy >= s->y1 || w < 8) return;
    uint32_t *row = s->px + (size_t)yy * s->W; int x0 = imax((int)(x + SF(12)), s->x0), x1 = imin((int)(x + w - SF(12)), s->x1);
    for (int xx = x0; xx < x1; xx++) { float t = ((float)xx - x) / w, k = 1.0f - fabsf(t * 2 - 1); px_over(row + xx, 0xFFFFFF, a * k * k); }
}
static void lo_panel(Surf *s, RECT r, float rad, LgPan *reg, int *nreg, int cap) {      /* a pane of liquid glass (build 46d), kept for the light that follows the pointer */
    float x = (float)r.left, y = (float)r.top, w = (float)(r.right - r.left), h = (float)(r.bottom - r.top);
    if (w <= 2 || h <= 2) return;
    lg_panel(s, x, y, w, h, rad, 0, 1); if (reg) lg_reg(reg, nreg, cap, x, y, w, h, rad);
}
/* the wall: the window's own picture (ap_wall) */
static void lo_wall(Surf *s) {
    lg_build(s->W, s->H); g_lg_gen++;
    for (int yy = s->y0; yy < s->y1; yy++) {
        if (AW.px && AW.w == s->W && AW.h == s->H) memcpy(s->px + (size_t)yy * s->W + s->x0, AW.px + (size_t)yy * s->W + s->x0, (size_t)(s->x1 - s->x0) * 4);
        else for (int xx = s->x0; xx < s->x1; xx++) s->px[(size_t)yy * s->W + xx] = 0xFF121216; }
}
static void lo_backdrop(HDC m, void *G, Surf *s, int phase) {
    (void)m; (void)G;
    if (!phase) { lo_wall(s); return; }
    lg_nb = 0;
    {   float x = SF(8), y = SF(8), w = (float)(S(LO_SB) - S(16)), h = (float)L.H - SF(16);      /* the side bar: a pane of glass floating off the window's edges */
        lg_panel(s, x, y, w, h, SF(18), 0.10f, 1); lg_reg(lg_pb, &lg_nb, 12, x, y, w, h, SF(18)); }
    {   RECT t = rc_grow(L.logo, S(7), S(7)); float x = (float)t.left, y = (float)t.top, w = (float)(t.right - t.left);      /* the logo's tile */
        sf_rr_soft(s, x, y + SF(3), w, w, SF(10), SF(10), 0x000000, 0.45f, 0, 1);
        sf_rr(s, x, y, w, w, SF(10), LO_DARK, 1.0f); sf_rr_line(s, x, y, w, w, SF(10), lo_px(), 0xFFFFFF, 0.24f, 0.12f); }
    sf_fill(s, L.steam.left + S(4), L.steam.top - S(4), L.steam.right - L.steam.left - S(8), (int)lo_px(), 0xFFFFFF, 0.07f);      /* the line over the Steam row */
    if (g_settings && g_drag) return;                                    /* (a Glass slider is held: the page under Settings is hidden, its panes wait) */
    if (g_page == 1) lo_panel(s, L.notes, SF(22), lg_pb, &lg_nb, 12);
    else if (g_page == 2) { lo_panel(s, L.eu2, SF(22), lg_pb, &lg_nb, 12); lo_panel(s, L.na, SF(22), lg_pb, &lg_nb, 12); lo_panel(s, L.srvrow, SF(22), lg_pb, &lg_nb, 12); }
    else { lo_panel(s, L.eu, SF(22), lg_pb, &lg_nb, 12); lo_panel(s, L.server, SF(22), lg_pb, &lg_nb, 12); lo_panel(s, L.friends, SF(22), lg_pb, &lg_nb, 12); lo_panel(s, L.you, SF(22), lg_pb, &lg_nb, 12);
        if (!IsRectEmpty(&L.nlink)) lo_panel(s, L.nlink, (float)(L.nlink.bottom - L.nlink.top) * 0.5f, lg_pb, &lg_nb, 12); }      /* (Patch notes: a glass pill) */
}

/* ---- small signs (thin white lines) */
static void lo_icon(void *G, int kind, float cx, float cy, DWORD c) {
    float lw = SF(1.6f);
    switch (kind) {
    case 0: { GpPointF t[3] = { { cx - SF(4), cy - SF(5.5f) }, { cx - SF(4), cy + SF(5.5f) }, { cx + SF(5.5f), cy } }; void *p; GdipCreatePath(0, &p); GdipAddPathPolygon(p, t, 3); g_line_path(G, p, c, lw); GdipDeletePath(p); break; }      /* play */
    case 1: { void *p = rrp(cx - SF(5.5f), cy - SF(7), SF(11), SF(14), SF(2)); g_line_path(G, p, c, lw); GdipDeletePath(p);      /* notes */
              for (int i = 0; i < 3; i++) g_seg(G, cx - SF(2.8f), cy - SF(3) + SF(3) * (float)i, cx + (i == 2 ? SF(0.5f) : SF(2.8f)), cy - SF(3) + SF(3) * (float)i, c, SF(1.3f), 1); break; }
    case 2: for (int i = 0; i < 2; i++) { float y = cy - SF(6) + SF(7) * (float)i; void *p = rrp(cx - SF(7), y, SF(14), SF(5.5f), SF(1.5f)); g_line_path(G, p, c, lw); GdipDeletePath(p);      /* servers */
                g_disc(G, cx + SF(3.6f), y + SF(2.75f), SF(1.1f), c); } break;
    case 3: { float q = SF(6.5f), o = SF(3.4f);                          /* settings: two sliders */
              g_seg(G, cx - q, cy - o, cx + q, cy - o, c, lw, 1); g_seg(G, cx - q, cy + o, cx + q, cy + o, c, lw, 1);
              g_disc(G, cx + SF(2.6f), cy - o, SF(2.5f), c); g_disc(G, cx - SF(2.6f), cy + o, SF(2.5f), c); break; }
    case 6: g_seg(G, cx - SF(3), cy + SF(3), cx + SF(3), cy - SF(3), c, SF(1.3f), 1); g_seg(G, cx - SF(0.5f), cy - SF(3), cx + SF(3), cy - SF(3), c, SF(1.3f), 1); g_seg(G, cx + SF(3), cy - SF(3), cx + SF(3), cy + SF(0.5f), c, SF(1.3f), 1); break;      /* goes out of the launcher */
    case 7: g_seg(G, cx - SF(5), cy, cx + SF(5), cy, c, SF(1.6f), 1); g_seg(G, cx + SF(1), cy - SF(4), cx + SF(5), cy, c, SF(1.6f), 1); g_seg(G, cx + SF(1), cy + SF(4), cx + SF(5), cy, c, SF(1.6f), 1); break;      /* an arrow */
    case 8: { float r = SF(7); g_ring(G, cx, cy, r, c, lw); g_seg(G, cx - r, cy, cx + r, cy, c, SF(1.3f), 1);      /* language: a globe */
              void *p; GdipCreatePath(0, &p); GdipAddPathEllipse(p, cx - r * 0.45f, cy - r, r * 0.9f, 2 * r); g_line_path(G, p, c, SF(1.3f)); GdipDeletePath(p); break; }
    case 9: { void *p = rrp(cx - SF(7.5f), cy - SF(6), SF(15), SF(12), SF(2)); g_line_path(G, p, c, lw); GdipDeletePath(p); g_seg(G, cx - SF(7.5f), cy - SF(2.5f), cx + SF(7.5f), cy - SF(2.5f), c, SF(1.3f), 0); break; }      /* a window */
    case 10: { GpPointF t[8]; for (int i = 0; i < 8; i++) { float a = (float)i * 0.785398f - 1.570796f, rr = (i & 1) ? SF(2.4f) : SF(7.5f); t[i].X = cx + cosf(a) * rr; t[i].Y = cy + sinf(a) * rr; }      /* a spark */
              void *p; GdipCreatePath(0, &p); GdipAddPathPolygon(p, t, 8); g_line_path(G, p, c, SF(1.4f)); GdipDeletePath(p); break; }
    case 11: { GpPointF t[6] = { { cx - SF(8), cy - SF(6) }, { cx - SF(2), cy - SF(6) }, { cx, cy - SF(4) }, { cx + SF(8), cy - SF(4) }, { cx + SF(8), cy + SF(6) }, { cx - SF(8), cy + SF(6) } };      /* a folder */
              void *p; GdipCreatePath(0, &p); GdipAddPathPolygon(p, t, 6); g_line_path(G, p, c, lw); GdipDeletePath(p); break; }
    case 12: { GpPointF t[6] = { { cx, cy - SF(8) }, { cx + SF(6.5f), cy - SF(5.5f) }, { cx + SF(6.5f), cy }, { cx, cy + SF(8) }, { cx - SF(6.5f), cy }, { cx - SF(6.5f), cy - SF(5.5f) } };      /* a shield with a tick */
              void *p; GdipCreatePath(0, &p); GdipAddPathPolygon(p, t, 6); g_line_path(G, p, c, lw); GdipDeletePath(p);
              g_seg(G, cx - SF(3), cy - SF(0.5f), cx - SF(0.8f), cy + SF(1.8f), c, SF(1.5f), 1); g_seg(G, cx - SF(0.8f), cy + SF(1.8f), cx + SF(3.2f), cy - SF(2.5f), c, SF(1.5f), 1); break; }
    case 13: g_seg(G, cx - SF(7), cy - SF(5), cx + SF(7), cy - SF(5), c, lw, 1); g_seg(G, cx - SF(2.5f), cy - SF(5), cx - SF(2.5f), cy - SF(7.5f), c, lw, 1); g_seg(G, cx - SF(2.5f), cy - SF(7.5f), cx + SF(2.5f), cy - SF(7.5f), c, lw, 1);      /* a bin */
             g_seg(G, cx + SF(2.5f), cy - SF(7.5f), cx + SF(2.5f), cy - SF(5), c, lw, 1);
             { GpPointF t[4] = { { cx - SF(5), cy - SF(5) }, { cx - SF(4), cy + SF(7.5f) }, { cx + SF(4), cy + SF(7.5f) }, { cx + SF(5), cy - SF(5) } }; void *p; GdipCreatePath(0, &p); GdipAddPathLine2(p, t, 4); g_line_path(G, p, c, lw); GdipDeletePath(p); } break;
    case 14: { GpPointF t[24]; for (int i = 0; i < 24; i++) { float a = (float)i * 6.283185f / 24.0f; t[i].X = cx + SF(6.2f) * sinf(a) * sinf(a * 0.5f); t[i].Y = cy + SF(1) - SF(7.5f) * cosf(a); }      /* frost: a drop */
               void *p; GdipCreatePath(0, &p); GdipAddPathPolygon(p, t, 24); g_line_path(G, p, c, lw); GdipDeletePath(p); break; }
    case 15: { void *p; GdipCreatePath(0, &p); GdipAddPathEllipse(p, cx - SF(3), cy - SF(7.5f), SF(6), SF(15)); g_line_path(G, p, c, lw); GdipDeletePath(p);      /* refraction: a lens and two rays meeting */
               g_seg(G, cx - SF(9), cy - SF(3), cx - SF(3), cy - SF(3), c, SF(1.3f), 1); g_seg(G, cx - SF(9), cy + SF(3), cx - SF(3), cy + SF(3), c, SF(1.3f), 1);
               g_seg(G, cx + SF(3), cy - SF(3), cx + SF(9), cy, c, SF(1.3f), 1); g_seg(G, cx + SF(3), cy + SF(3), cx + SF(9), cy, c, SF(1.3f), 1); break; }
    case 16: g_ring(G, cx, cy, SF(7), c, lw); g_disc(G, cx - SF(2.6f), cy - SF(1.8f), SF(1.7f), c); g_disc(G, cx + SF(2.6f), cy - SF(1.8f), SF(1.7f), c); g_disc(G, cx, cy + SF(2.8f), SF(1.7f), c); break;      /* tint: a palette */
    case 17: g_ring(G, cx, cy, SF(7), c, lw); g_seg(G, cx - SF(5.6f), cy + SF(1.5f), cx + SF(5.6f), cy + SF(1.5f), c, SF(1.3f), 1); g_seg(G, cx - SF(4.2f), cy + SF(4.3f), cx + SF(4.2f), cy + SF(4.3f), c, SF(1.3f), 1); break;      /* how much tint: half filled */
    case 18: { GpPointF t[7] = { { cx - SF(4), cy - SF(7.5f) }, { cx - SF(4), cy + SF(5) }, { cx - SF(1), cy + SF(2) }, { cx + SF(1.5f), cy + SF(7) }, { cx + SF(3.2f), cy + SF(6.2f) }, { cx + SF(0.7f), cy + SF(1.4f) }, { cx + SF(4.8f), cy + SF(1.4f) } };      /* a pointer */
               void *p; GdipCreatePath(0, &p); GdipAddPathPolygon(p, t, 7); g_line_path(G, p, c, SF(1.3f)); GdipDeletePath(p); break; }
    }
}
static void lo_focus(void *G, RECT r, float rad, float a) { if (a > 0.01f) g_rr_line(G, (float)r.left - SF(3), (float)r.top - SF(3), (float)(r.right - r.left) + SF(6), (float)(r.bottom - r.top) + SF(6), rad + SF(3), AC(0.75f * a, LO_SOFT), SF(1.5f)); }
/* a card's small heading: a short white stripe, then the words in spaced capitals */
static void lo_kick(HDC m, void *G, int x, int y, int w, const wchar_t *t) {
    (void)G; text(m, lo_f_kick, CR(LO_DIM), x, y, w, S(14), t, DT_SINGLELINE | DT_VCENTER | DT_END_ELLIPSIS);
}
static void lo_kick_c(HDC m, void *G, int x, int y, int w, const wchar_t *t) {      /* ... centred */
    int tw = text_w(m, lo_f_kick, t); lo_kick(m, G, x + (w - tw) / 2, y, tw + S(4), t);
}
/* Up / Off: a small soft pill with a glowing dot; right = its right edge. Returns its left edge */
static int lo_state_chip(HDC m, void *G, int right, int y, const wchar_t *t, uint32_t col, uint32_t soft) {
    int sp = S(1), tw = text_w_sp(m, lo_f_chip, t, sp), w = tw + S(30), h = S(22), x = right - w;
    g_rr(G, (float)x, (float)y, (float)w, (float)h, SF(7), AC(0.12f, col));
    g_disc(G, (float)x + SF(12), (float)y + h * 0.5f, SF(5.5f), AC(0.22f, col)); g_disc(G, (float)x + SF(12), (float)y + h * 0.5f, SF(3), AC(1, col));
    gflush(G); text_sp(m, lo_f_chip, CR(soft), x + S(21), y, tw + S(6), h, t, DT_SINGLELINE | DT_VCENTER, sp);
    return x;
}
/* the countdown: every digit in a cell of its own width, so the time doesn't shiver as it counts */
static int lo_clock_w(HDC m, HFONT f, const wchar_t *t, int *cell, int *colon) {
    int c = 0; wchar_t d[2] = { 0, 0 }; for (wchar_t k = L'0'; k <= L'9'; k++) { d[0] = k; c = imax(c, text_w(m, f, d)); }
    *cell = c; *colon = text_w(m, f, L":") + S(2); int w = 0; for (const wchar_t *q = t; *q; q++) w += *q == L':' ? *colon : c; return w;
}
static wchar_t lo_roll_old[16], lo_roll_cur[16]; static double lo_roll_t0 = -9;      /* build 46e: a digit that changes rolls, like Apple's numbers */
static void lo_clock(HDC m, HFONT f, uint32_t col, int x, int y, int h, const wchar_t *t, int center_w) {
    int cell, colon, w = lo_clock_w(m, f, t, &cell, &colon), n = 0; if (center_w > 0) x += (center_w - w) / 2;
    if (wcscmp(t, lo_roll_cur)) { if (lo_roll_cur[0] && wcslen(lo_roll_cur) == wcslen(t)) { wcscpy(lo_roll_old, lo_roll_cur); lo_roll_t0 = now_s(); } else lo_roll_old[0] = 0;
        wcsncpy(lo_roll_cur, t, 15); lo_roll_cur[15] = 0; }
    float p = g_motion && lo_roll_old[0] ? (float)((now_s() - lo_roll_t0) / 0.42) : 1; p = p < 0 ? 0 : p > 1 ? 1 : p; float e = ease_back(p);
    for (const wchar_t *q = t; *q; q++, n++) { wchar_t d[2] = { *q, 0 }; int cw = *q == L':' ? colon : cell;
        if (p < 1 && n < 15 && lo_roll_old[n] && lo_roll_old[n] != *q) { wchar_t o2[2] = { lo_roll_old[n], 0 }; int up = (int)((float)h * 0.62f * e), in = (int)((float)h * 0.62f * (1 - e));
            int sv = SaveDC(m); IntersectClipRect(m, x - S(1), y + S(3), x + cw + S(1), y + h - S(3));
            text(m, f, CR(col), x, y - up, cw, h, o2, DT_CENTER | DT_SINGLELINE | DT_VCENTER); text(m, f, CR(col), x, y + in, cw, h, d, DT_CENTER | DT_SINGLELINE | DT_VCENTER);
            RestoreDC(m, sv); }
        else text(m, f, CR(col), x, y, cw, h, d, DT_CENTER | DT_SINGLELINE | DT_VCENTER);
        x += cw; }
}

/* ---- the 24-hour clock face: midnight at the top, the hours EU is open as a band (in the player's own time), a hand at now */
static void lo_dial(HDC m, void *G, float cx, float cy, float r, float h0, float h1, float hn, int up, int sched, uint32_t col, int big) {      /* build 46e: an Activity ring - EU's hours as a thick arc on its own faint track, a white dot at now */
    float band = (g_ph ? WALL_EMBER : g_wall) >= WALL_OBSIDIAN ? (big ? SF(12) : SF(9)) : big ? SF(15) : SF(12), rb = r - band * 0.5f - SF(2), d = h1 - h0; (void)sched;
    if (d <= 0) d += 24.0f; if (d > 24.0f) d = 24.0f;
    g_ring(G, cx, cy, rb, AC(0.20f, col), band);                         /* the whole day: the track */
    {   float a0 = h0 / 24.0f * 360.0f - 90.0f, sw = d / 24.0f * 360.0f;
        g_arc(G, cx, cy, rb, a0, sw, AC((g_ph ? WALL_EMBER : g_wall) >= WALL_OBSIDIAN ? .065f : up ? 0.22f : 0.10f, col), band + SF(7), 1);      /* its glow */
        g_arc(G, cx, cy, rb, a0, sw, AC(up ? 1.0f : 0.70f, col), band, 1); }
    for (int i = 0; i < 4; i++) { float a = (float)i * 1.5707963f - 1.5707963f, ca = cosf(a), sa = sinf(a), ro = rb - band * 0.5f - SF(4), ri = ro - SF(4);      /* the quarters, inside */
        g_seg(G, cx + ca * ri, cy + sa * ri, cx + ca * ro, cy + sa * ro, AC(0.45f, 0xFFFFFF), SF(1.4f), 1); }
    if (big) { static const wchar_t *qn[4] = { L"00", L"06", L"12", L"18" }; float rn = rb - band * 0.5f - SF(17); gflush(G);
        for (int i = 0; i < 4; i++) { float a = (float)i * 1.5707963f - 1.5707963f; int tx = (int)(cx + cosf(a) * rn), ty = (int)(cy + sinf(a) * rn);
            text(m, lo_f_dial, CR(LO_DIM), tx - S(12), ty - S(7), S(24), S(14), qn[i], DT_CENTER | DT_VCENTER | DT_SINGLELINE); } }
    {   float a = hn / 24.0f * 6.2831853f - 1.5707963f, px = cx + cosf(a) * rb, py = cy + sinf(a) * rb;      /* now: a white dot riding the ring */
        g_disc(G, px, py + SF(1), band * 0.5f + SF(1), AC(0.35f, 0x000000)); g_disc(G, px, py, band * 0.5f - SF(1.5f), AC(1, 0xFFFFFF)); }
}

/* ---- the side bar and the header */
static void lo_navitem(HDC m, void *G, RECT r, int id, int icon, const wchar_t *label, int sel, int ext) {      /* build 46e: a Mac side bar row - blue sign, white name */
    float hot = av_hot[id], dn = av_dn[id], x = (float)r.left, y = (float)r.top, w = (float)(r.right - r.left), h = (float)(r.bottom - r.top), ix = x + SF(18), iy = y + h * 0.5f;
    uint32_t ink = 0xFFFFFF;
    if (icon == 4) { float on = fmaxf(hot, av_dm); if (on > 0.01f || dn > 0.01f) g_rr(G, x, y, w, h, SF(10), AC(0.10f * on + 0.05f * dn, LO_BLURPLE)); }
    else if (!sel && (hot > 0.01f || dn > 0.01f)) g_rr(G, x, y, w, h, SF(10), AC(0.06f * hot + 0.04f * dn, 0xFFFFFF));
    if (icon == 4) lo_discord(G, ix, iy, SF(17), AC(1, (g_ph ? WALL_EMBER : g_wall) >= WALL_OBSIDIAN ? 0xB6B6BE : LO_BLURPLE));
    else lo_icon(G, icon, ix, iy, AC(1, (g_ph ? WALL_EMBER : g_wall) >= WALL_OBSIDIAN ? (sel ? 0xFFFFFF : 0xB6B6BE) : AP_BLUE));
    if (ext == 2) { float cx = x + w - SF(14), cy = iy, k = SF(3.4f), o = (1 - 2 * av_dm) * SF(1.7f); DWORD c = AC(0.45f + 0.4f * fmaxf(hot, av_dm), ink);      /* a chevron: to the right, back when the choice is open */
        g_seg(G, cx - o, cy - k, cx + o, cy, c, SF(1.5f), 1); g_seg(G, cx + o, cy, cx - o, cy + k, c, SF(1.5f), 1); }
    gflush(G); text(m, lo_f_nav, CR(ink), r.left + S(36), r.top, r.right - r.left - S(52), r.bottom - r.top, label, DT_SINGLELINE | DT_VCENTER | DT_END_ELLIPSIS);
    lo_focus(G, r, SF(10), av_foc[id]);
}
static void lo_winbtn(void *G, RECT r, int id, int kind) {              /* build 46e: the Mac window buttons - 1 minimise (yellow), 2 close (red); the sign shows on hover */
    float hot = av_hot[id], dn = av_dn[id], cx = (float)(r.left + r.right) * 0.5f, cy = (float)(r.top + r.bottom) * 0.5f, rr = SF(6.5f), k = SF(2.7f), lw = SF(1.3f);
    uint32_t c = kind == 2 ? 0xFF5F57 : 0xFEBC2E, gc = kind == 2 ? 0x5A0A06 : 0x8A5400;
    g_disc(G, cx, cy, rr, AC(1, rgb_mix(c, 0x000000, 0.2f * dn))); g_ring(G, cx, cy, rr - SF(0.3f), AC(0.16f, 0x000000), SF(0.6f));
    if (hot > 0.01f) { DWORD q = AC(0.9f * hot, gc); if (kind == 1) g_seg(G, cx - k, cy, cx + k, cy, q, lw, 1); else { g_seg(G, cx - k, cy - k, cx + k, cy + k, q, lw, 1); g_seg(G, cx - k, cy + k, cx + k, cy - k, q, lw, 1); } }
    lo_focus(G, r, SF(10), av_foc[id]);
}
static float av_sely = -1, av_selv;                                       /* build 46e: the side bar's highlight glides on a spring (anim_step) */
static void lo_sidebar(HDC m, void *G, Surf *s, const View *v) {
    static const wchar_t *names[4] = { L"Play", L"Patch notes", L"Servers", L"Settings" };
    lo_winbtn(G, L.bclose, HOT_CLOSE, 2); lo_winbtn(G, L.bmin, HOT_MIN, 1);
    {   float zx = (float)L.bmin.right + (float)(L.bmin.right - L.bmin.left) * 0.5f, zy = (float)(L.bmin.top + L.bmin.bottom) * 0.5f;      /* (zoom: greyed - the window keeps its size) */
        g_disc(G, zx, zy, SF(6.5f), AC(0.22f, 0xFFFFFF)); g_ring(G, zx, zy, SF(6.2f), AC(0.14f, 0x000000), SF(0.6f)); }
    EnterCriticalSection(&g_imgcs); if (g_logo) img_alpha(G, g_ph && ph_icon ? ph_icon : g_logo, L.logo.left, L.logo.top, L.logo.right - L.logo.left, L.logo.bottom - L.logo.top, 1.0f); LeaveCriticalSection(&g_imgcs);
    gflush(G);
    text(m, lo_f_brand, CR(0xFFFFFF), S(62), S(46), S(130), S(18), g_ph ? L"PSO Phoenix" : L"PSO UE4", DT_SINGLELINE | DT_VCENTER);
    text(m, lo_f_brand2, CR(LO_DIM), S(62), S(64), S(130), S(14), TR(L"Launcher"), DT_SINGLELINE | DT_VCENTER);
    if (g_page >= 0 && g_page < 4) {                                     /* the highlight: grey; while it glides it lifts into clear glass, a little bigger */
        RECT tb = L.tab[g_page]; float ty = av_sely < 0 ? (float)tb.top : av_sely, sp = fabsf(av_selv), lift = lg_cl01(sp / SF(420)), st = fminf(sp * 0.02f, SF(10));
        float x = (float)tb.left - lift * SF(3), y = ty - st * 0.5f - lift * SF(2), w = (float)(tb.right - tb.left) + lift * SF(6), h = (float)(tb.bottom - tb.top) + st + lift * SF(4);
        g_rr(G, x, y, w, h, SF(10), AC(0.13f * (1 - 0.7f * lift), 0xFFFFFF)); gflush(G);
        if (lift > 0.02f) lg_panel(s, x, y, w, h, SF(10) + lift * SF(4), -0.05f, lift); }
    for (int i = 0; i < 4; i++) lo_navitem(m, G, L.tab[i], HOT_TAB0 + i, i, TR(names[i]), g_page == i, 0);
    lo_navitem(m, G, L.bdisc, HOT_DISC, 4, L"Discord", 0, 2);
    {   RECT c = L.steam; int av = S(32), ax = c.left + S(6), ay = (c.top + c.bottom - av) / 2, tx = ax + av + S(12), tw = c.right - S(6) - tx, mid = (c.top + c.bottom) / 2;
        float acx = (float)ax + av * 0.5f, acy = (float)ay + av * 0.5f;
        if (v->steam) {
            int game = v->st == ST_RUNNING; uint32_t sc = game ? LO_ST_GAME : LO_ST_ON;
            void *clip; GdipCreatePath(0, &clip); GdipAddPathEllipse(clip, (float)ax, (float)ay, (float)av, (float)av);
            g_fill(G, clip, 0xFF26262B);
            if (!g_avatar) { wchar_t ini[2] = { (wchar_t)towupper(v->name[0]), 0 }; gflush(G); text(m, lo_f_val, CR(0x9A9AA2), ax, ay, av, av, ini, DT_CENTER | DT_VCENTER | DT_SINGLELINE); }
            GdipSetClipPath(G, clip, 0); avatar_draw(G, ax, ay, av); GdipResetClip(G); GdipDeletePath(clip);
            g_ring(G, acx, acy, (float)av * 0.5f, AC(0.25f, 0xFFFFFF), lo_px());
            g_disc(G, (float)(ax + av) - SF(4), (float)(ay + av) - SF(4), SF(5.5f), AC(1, 0x0B0B0E));      /* the status dot on the picture, like Steam's */
            g_disc(G, (float)(ax + av) - SF(4), (float)(ay + av) - SF(4), SF(3.6f), AC(1, sc));
            gflush(G);
            text(m, lo_f_row, CR(0xFFFFFF), tx, mid - S(18), tw, S(18), v->name[0] ? v->name : L"Steam", DT_SINGLELINE | DT_VCENTER | DT_END_ELLIPSIS);
            text(m, lo_f_small, CR(sc), tx, mid + S(1), tw, S(16), TR(game ? L"Playing PSO" : L"Online"), DT_SINGLELINE | DT_VCENTER | DT_END_ELLIPSIS);
        } else {
            g_ring(G, acx, acy, (float)av * 0.5f - SF(0.5f), AC(0.18f, 0xFFFFFF), lo_px());
            g_disc(G, acx, acy, SF(3), AC(0.25f, 0xFFFFFF));
            gflush(G);
            text(m, lo_f_row, CR(LO_SOFT), tx, mid - S(18), tw, S(18), L"Steam", DT_SINGLELINE | DT_VCENTER | DT_END_ELLIPSIS);
            text(m, lo_f_small, CR(LO_DIM), tx, mid + S(1), tw, S(16), TR(L"Not running"), DT_SINGLELINE | DT_VCENTER | DT_END_ELLIPSIS);
        }
    }
}
static void lo_header(HDC m, void *G, const View *v) {                 /* build 46e: the page's name in the toolbar, like a Mac window's title */
    static const wchar_t *titles[4] = { L"Play", L"Patch notes", L"Servers", L"Settings" };
    (void)v; gflush(G);
    text(m, lo_f_title, CR(0xFFFFFF), L.title.left, L.title.top, L.title.right - L.title.left, L.title.bottom - L.title.top, TR(titles[g_page & 3]), DT_SINGLELINE | DT_VCENTER);
    if (g_page == 3) { const wchar_t *nm[2] = { TR(L"General"), TR(L"Glass") }; lo_seg2(m, G, L.secseg, nm, g_setsec ? 1 : 0, HOT_SEC0); }      /* build 46d */
}
static void lo_kv(HDC m, int x, int y, int w, const wchar_t *k, const wchar_t *v) {
    text(m, lo_f_small, CR(LO_DIM), x, y, w, S(20), k, DT_SINGLELINE | DT_VCENTER);
    text(m, lo_f_val, CR(LO_INK), x, y, w, S(20), v, DT_SINGLELINE | DT_VCENTER | DT_RIGHT);
}
/* the EU card's words: what it is doing (a countdown when it keeps to its hours) and the hours in the player's own time */
static const wchar_t *lo_eu_odd(const EuNow *e) { return e->sched && !e->up ? L"Not answering right now" : !e->sched && e->up ? L"Open now, outside its usual hours" : NULL; }

/* ---- the Play page */
static int lo_busy_on; static float lo_ic_x, lo_ic_y; static DWORD lo_ic_col; static RECT lo_bar; static int lo_bar_on;
static void lo_playbtn(HDC m, void *G, Surf *s, const View *v) {
    if (ph_blocked(g_ph)) {
        RECT r=L.play; int w=r.right-r.left,h=r.bottom-r.top; lo_busy_on=0;
        g_rr(G,r.left,r.top,w,h,h*.5f,AC(.12f,0x17171A));
        g_rr_line(G,r.left,r.top,w,h,h*.5f,AC(.17f,0xFFFFFF),lo_px());
        gflush(G);
        text(m,lo_f_btn,CR(0xE4E4EA),r.left,r.top,w,h,v->btn,DT_CENTER|DT_VCENTER|DT_SINGLELINE);
        return;
    }
    RECT r = L.play; int armed = g_play_after != 0, dl = v->st == ST_DOWNLOADING, live = v->en || dl;
    float hot = live ? av_hot[HOT_PLAY] : 0, dn = live ? av_dn[HOT_PLAY] : 0, gr = SF(1) * hot + SF(2.5f) * dn, x = (float)r.left - gr, y = (float)r.top - gr, w = (float)(r.right - r.left) + 2 * gr, h = (float)(r.bottom - r.top) + 2 * gr, rad = h * 0.5f;      /* build 46e: a pill; pressed, it grows (Apple) */
    int go = v->kind == 0 || v->kind == 1; uint32_t ink; const wchar_t *lbl = v->btn; wchar_t sc_[96]; (void)s;
    if (dl) lbl = TR(armed ? L"GAME STARTS AFTER THE UPDATE" : L"PLAY WHEN READY");
    if (!g_lang && lbl) { int k = 0; for (; lbl[k] && k < 95; k++) sc_[k] = k && iswalpha(lbl[k - 1]) ? towlower(lbl[k]) : lbl[k]; sc_[k] = 0; if (k) sc_[0] = towupper(sc_[0]); lbl = sc_; }      /* (English: "Play when ready", as Apple writes it) */
    if (go) { g_rr(G, x, y, w, h, rad, AC(1, (g_ph ? WALL_EMBER : g_wall) >= WALL_OBSIDIAN ? rgb_mix(fallback_accent(), 0xFFFFFF, .12f*fmaxf(hot,dn)) : rgb_mix(0xF2F2F5, 0xFFFFFF, fmaxf(hot, dn))));
        gflush(G); lg_solid(s, x, y, w, h, rad);                         /* build 46d: a lip of light on top, a soft shade low down */
        ink = (g_ph ? WALL_EMBER : g_wall) >= WALL_OBSIDIAN ? 0xFFFFFF : LO_DARK; }
    else { g_rr(G, x, y, w, h, rad, AC(0.075f + 0.05f * hot + (armed ? 0.06f : 0), 0xFFFFFF)); g_rr_line(G, x, y, w, h, rad, AC((live ? 0.16f + 0.24f * hot : 0.08f) + (armed ? 0.25f : 0), 0xFFFFFF), lo_px());
        ink = live ? 0xFFFFFF : v->st == ST_RUNNING ? 0xE4E4EA : 0xA8A8B0; }
    {   int sp = 0, tw = text_w_sp(m, lo_f_btn, lbl, sp), isz = S(14), gx = r.left + (r.right - r.left - (isz + S(10) + tw)) / 2; float cy = y + h * 0.5f;
        lo_ic_x = (float)gx + isz * 0.5f; lo_ic_y = cy; lo_ic_col = AC(1, ink); lo_busy_on = 0;
        if (v->icon == IC_BUSY && !dl) lo_busy_on = 1;
        else if (v->icon == IC_RUNNING) { g_disc(G, lo_ic_x, cy, SF(7), AC(0.18f, ink)); g_disc(G, lo_ic_x, cy, SF(3.6f), AC(1, ink)); }
        else if (v->icon == IC_INSTALL) { DWORD c = AC(1, ink); g_seg(G, lo_ic_x, cy - SF(7), lo_ic_x, cy + SF(2), c, SF(2), 1); g_seg(G, lo_ic_x - SF(4), cy - SF(2), lo_ic_x, cy + SF(2), c, SF(2), 1); g_seg(G, lo_ic_x + SF(4), cy - SF(2), lo_ic_x, cy + SF(2), c, SF(2), 1); g_seg(G, lo_ic_x - SF(6), cy + SF(6.5f), lo_ic_x + SF(6), cy + SF(6.5f), c, SF(2), 1); }
        else if (v->icon == IC_ARROW && !dl) draw_update_arrow(G, lo_ic_x, cy, SF(7), 0, AC(1, ink));
        else { GpPointF t[3] = { { lo_ic_x - SF(4), cy - SF(6) }, { lo_ic_x - SF(4), cy + SF(6) }, { lo_ic_x + SF(6), cy } }; void *p; GdipCreatePath(0, &p); GdipAddPathPolygon(p, t, 3); g_fill(G, p, AC(1, ink)); GdipDeletePath(p); }
        gflush(G); text_sp(m, lo_f_btn, CR(ink), gx + isz + S(10), (int)y, tw + S(10), (int)h, lbl, DT_SINGLELINE | DT_VCENTER, sp); }
    lo_focus(G, r, rad, av_foc[HOT_PLAY]);
}
static void lo_status(HDC m, void *G, const View *v) {
    RECT r = L.status; int w = r.right - r.left; lo_bar_on = 0;
    if (v->mode == 2) {                                                  /* before the first install: where it goes */
        int tw = L.change.left - S(14) - r.left; wchar_t t[400]; if (v->free_gb >= 0) swprintf(t, 400, TR(L"Installs to %ls  \x2022  %.0f GB free"), g_game, v->free_gb); else swprintf(t, 400, TR(L"Installs to %ls"), g_game);
        text(m, lo_f_small, CR(LO_SOFT), r.left, r.top + S(2), tw, S(28), t, DT_SINGLELINE | DT_VCENTER | DT_PATH_ELLIPSIS);
        {   RECT b = L.change; float hot = v->can_change ? av_hot[HOT_CHANGE] : 0;
            g_rr(G, (float)b.left, (float)b.top, (float)(b.right - b.left), (float)(b.bottom - b.top), SF(7), AC(0.06f + 0.08f * hot, 0xFFFFFF));
            g_rr_line(G, (float)b.left, (float)b.top, (float)(b.right - b.left), (float)(b.bottom - b.top), SF(7), AC(v->can_change ? 0.16f + 0.24f * hot : 0.07f, 0xFFFFFF), lo_px());
            gflush(G); text(m, lo_f_small, CR(v->can_change ? 0xFFFFFF : LO_FAINT), b.left, b.top, b.right - b.left, b.bottom - b.top, TR(L"Change"), DT_CENTER | DT_VCENTER | DT_SINGLELINE);
            lo_focus(G, b, SF(7), av_foc[HOT_CHANGE]); }
        return; }
    {   wchar_t left[300], right[120]; uint32_t lc = v->st == ST_ERROR || v->st == ST_OFFLINE ? LO_OFF2 : LO_SOFT;
        if (v->mode == 1) { swprintf(left, 300, L"%ls  \x2022  %ls", v->pct, v->amt); wcsncpy(right, v->sp[0] ? v->sp : (v->st == ST_DOWNLOADING ? L"" : TR(L"Paused")), 119); right[119] = 0; }
        else { wcsncpy(left, v->status, 299); left[299] = 0; if (v->ver) swprintf(right, 120, TR(L"Game 1.6.4  \x2022  version %d"), v->ver); else right[0] = 0; }
        int rw = right[0] ? text_w(m, lo_f_small, right) + S(4) : 0;
        text(m, lo_f_small, CR(lc), r.left, r.top + S(4), w - rw - S(16), S(18), left, DT_SINGLELINE | DT_END_ELLIPSIS);
        if (rw) text(m, lo_f_small, CR(LO_DIM), r.right - rw, r.top + S(4), rw, S(18), right, DT_SINGLELINE | DT_RIGHT); }
    {   int by = r.bottom - S(10), bh = S(4);                            /* build 46e: Apple's progress bar - only while something downloads */
        if (v->mode == 1) { g_rr(G, (float)r.left, (float)by, (float)w, (float)bh, (float)bh * 0.5f, AC(0.14f, 0xFFFFFF)); SetRect(&lo_bar, r.left, by, r.right, by + bh); lo_bar_on = 1; } }
}
static void lo_play_page(HDC m, void *G, Surf *s, const View *v, const RECT *clip) {
    EuNow e; eu_now(&e);
    if (hits(&L.eu, clip)) {                                             /* the EU card: the clock face, Up or Off, the countdown, the hours */
        RECT c = L.eu; float r = SF(52), cx = (float)c.left + SF(20) + r, cy = (float)(c.top + c.bottom) * 0.5f; uint32_t col = e.up ? LO_GREEN : LO_OFF;
        lo_dial(m, G, cx, cy, r, e.hopen, e.hclose, e.hnow, e.up, e.sched, col, 0);
        int tx = (int)(cx + r) + S(22), right = c.right - S(14), tw = right - tx; wchar_t t[128]; const wchar_t *odd = lo_eu_odd(&e);
        int chx = lo_state_chip(m, G, right, c.top + S(14), TR(e.up ? L"UP" : L"OFF"), col, e.up ? LO_GREEN2 : LO_OFF2);
        lo_kick(m, G, tx, c.top + S(18), chx - S(8) - tx, TR(L"EU  \x2022  MILAN"));
        if (!odd) { lo_clock(m, lo_f_cd, e.up ? ((g_ph ? WALL_EMBER : g_wall) >= WALL_OBSIDIAN ? LO_GREEN2 : LO_INK) : LO_OFF2, tx, c.top + S(42), S(34), e.count, 0);
            text(m, lo_f_small, CR(LO_DIM), tx, c.top + S(76), tw, S(16), TR(e.up ? L"until it closes" : L"until it opens"), DT_SINGLELINE | DT_END_ELLIPSIS); }
        else text(m, lo_f_row, CR(e.sched ? LO_OFF2 : LO_GREEN2), tx, c.top + S(44), tw, S(44), TR(odd), DT_WORDBREAK | DT_END_ELLIPSIS);
        swprintf(t, 128, TR(L"Open %ls to %ls your time"), e.topen, e.tclose);
        text(m, lo_f_small, CR(LO_SOFT), tx, c.top + S(102), tw, S(16), t, DT_SINGLELINE | DT_END_ELLIPSIS); }
    if (hits(&L.server, clip)) {                                         /* online now: two numbers like a scoreboard */
        RECT c = L.server; int x = c.left + S(16), w = c.right - c.left - S(32), half = w / 2, ny = c.top + S(40);
        lo_kick(m, G, x, c.top + S(18), w, TR(L"ONLINE NOW"));
        {   void *p = rrp((float)(x + half), (float)ny + SF(2), lo_px(), SF(44), 0); g_fill_v(G, p, (float)ny, (float)ny + SF(46), AC(0.22f, 0xFFFFFF), AC(0.02f, 0xFFFFFF)); GdipDeletePath(p); }
        gflush(G);
        for (int i = 0; i < 2; i++) { int hx = x + i * half;
            text(m, lo_f_num, CR(LO_INK), hx, ny, half, S(34), v->num[i], DT_CENTER | DT_SINGLELINE | DT_VCENTER);
            text(m, lo_f_small, CR(LO_DIM), hx, ny + S(34), half, S(16), TR(i ? INM_LBL : L"Lobbies"), DT_CENTER | DT_SINGLELINE); }
        {   const wchar_t *st = TR(v->on ? L"Server online" : v->conn ? L"Connecting..." : L"Server offline"); uint32_t sc = v->on ? LO_GREEN : v->conn ? LO_DIM : LO_OFF;
            int tw2 = text_w(m, lo_f_small, st), gx = c.left + (c.right - c.left - tw2 - S(12)) / 2, gy = c.bottom - S(26);
            g_disc(G, (float)gx + SF(3), (float)gy + SF(8), SF(5.5f), AC(0.20f, sc)); g_disc(G, (float)gx + SF(3), (float)gy + SF(8), SF(3), AC(1, sc)); gflush(G);
            text(m, lo_f_small, CR(v->on ? LO_GREEN2 : v->conn ? LO_DIM : LO_OFF2), gx + S(12), gy, tw2 + S(4), S(16), st, DT_SINGLELINE | DT_VCENTER); } }
    if (hits(&L.friends, clip)) {                                        /* friends playing PSO now (read from Steam on this PC): a little lineup */
        RECT c = L.friends; wchar_t head[64], names[8][48]; int n, more, st, cnt, x = c.left + S(16), w = c.right - c.left - S(32);
        EnterCriticalSection(&g_frcs); n = imin(g_fr_n, 8); more = g_fr_more; st = g_fr_state; for (int i = 0; i < n; i++) wcscpy(names[i], g_fr_names[i]); LeaveCriticalSection(&g_frcs);
        cnt = n + more; if (st == 1 && cnt > 0) swprintf(head, 64, TR(L"FRIENDS IN PSO  \x2022  %d"), cnt); else wcscpy(head, TR(L"FRIENDS IN PSO"));
        lo_kick(m, G, x, c.top + S(16), w, head);
        if (st != 1 || n <= 0) { const wchar_t *msg = st == 2 ? L"Open Steam to see your friends" : st == 3 ? L"Install the game to see your friends" : st == 4 ? L"Your friends show here when the game is closed" : st == 0 ? L"Looking..." : L"None of your friends are playing right now";
            gflush(G); text(m, lo_f_small, CR(LO_SOFT), x, c.top + S(44), w, S(34), TR(msg), DT_WORDBREAK | DT_END_ELLIPSIS); }
        else {
            static const uint32_t tint[4] = { 0x22382D, 0x2D2745, 0x432C23, 0x233244 }; int ds = S(30), k = imin(n, 4), y = c.top + S(44), ax = x;
            for (int i = 0; i < k; i++) { float dx = (float)(x + i * (ds - S(9))) + ds * 0.5f, dy = (float)y + ds * 0.5f; wchar_t ini[2] = { (wchar_t)towupper(names[i][0]), 0 };
                g_disc(G, dx, dy, ds * 0.5f + SF(2), AC(1, 0x0D0D10)); g_disc(G, dx, dy, ds * 0.5f, AC(1, (g_ph ? WALL_EMBER : g_wall) >= WALL_OBSIDIAN ? 0x34353E : tint[i & 3])); g_ring(G, dx, dy, ds * 0.5f - SF(0.5f), AC(0.14f, 0xFFFFFF), lo_px());
                gflush(G); text(m, lo_f_ini, CR(0xE8E8EE), (int)(dx - ds * 0.5f), y, ds, ds, ini, DT_CENTER | DT_VCENTER | DT_SINGLELINE); }
            ax = x + k * (ds - S(9)) + S(9) + S(12);
            {   wchar_t all[300] = L""; for (int i = 0; i < n; i++) { if (i) wcscat(all, L", "); wcscat(all, names[i]); }
                if (more > 0) { wchar_t t2[32]; swprintf(t2, 32, TR(L"+%d more"), more); wcscat(all, L"  "); wcscat(all, t2); }
                text(m, lo_f_row, CR(LO_INK), ax, y - S(1), x + w - ax, S(18), all, DT_SINGLELINE | DT_END_ELLIPSIS);
                text(m, lo_f_small, CR(LO_DIM), ax, y + S(17), x + w - ax, S(15), TR(L"Playing PSO now"), DT_SINGLELINE | DT_END_ELLIPSIS); } } }
    if (hits(&L.you, clip)) {
        RECT c = L.you; int x = c.left + S(16), w = c.right - c.left - S(32);
        lo_kick(m, G, x, c.top + S(16), w, TR(L"YOU"));
        lo_kv(m, x, c.top + S(42), w, TR(L"Last played"), v->last);
        lo_kv(m, x, c.top + S(66), w, TR(L"Play time"), v->hours); }
    {   RECT hr = rc_make(L.M, S(58), L.W - S(24) - L.M, S(86));       /* build 46e: the hero - the newest update's name, big, on the silk */
        if (hits(&hr, clip)) { wchar_t t[200] = L"", sub[96];
            EnterCriticalSection(&g_cs); if (g_notes) { const wchar_t *q = g_notes; int k = 0; while (*q && *q != L'\n' && *q != L'\r' && k < 199) t[k++] = *q++; t[k] = 0; } LeaveCriticalSection(&g_cs);
            if (v->ver) swprintf(sub, 96, TR(L"Game 1.6.4  \x2022  version %d"), v->ver); else wcscpy(sub, L"Pro Soccer Online 1.6.4");
            gflush(G);
            text(m, lo_f_kick, CR(0xDADAE0), hr.left, S(60), hr.right - hr.left, S(16), TR(L"LATEST UPDATE"), DT_SINGLELINE | DT_VCENTER);
            text(m, lo_f_hero, CR(0xFFFFFF), hr.left, S(76), hr.right - hr.left, S(42), g_ph ? L"PSO Phoenix" : t[0] ? t : L"Pro Soccer Online", DT_SINGLELINE | DT_VCENTER | DT_END_ELLIPSIS);
            text(m, lo_f_hsub, CR(0xE4E4EA), hr.left, S(119), hr.right - hr.left, S(22), sub, DT_SINGLELINE | DT_VCENTER | DT_END_ELLIPSIS); } }
    if (!IsRectEmpty(&L.nlink) && hits(&L.nlink,clip)) {
        for (int i=0; i<2; i++) {
            RECT c=L.nlink; int id=i?HOT_PHOENIX:HOT_ORIGINAL;
            if (i) c.left+=S(92); else c.right=c.left+S(92);
            InflateRect(&c,-S(4),-S(4));
            if (i==g_ph || av_hot[id]>.01f)
                g_rr(G,c.left,c.top,c.right-c.left,c.bottom-c.top,SF(18),AC(i==g_ph ? 1.f : .12f*av_hot[id],i && g_ph?0xDB321F:0xF4F5FA));
            gflush(G);
            text(m,lo_f_btn,CR(!i && !g_ph ? 0x151519 : 0xFFFFFF),c.left,c.top,c.right-c.left,c.bottom-c.top,
                 i ? L"Phoenix" : L"PSO",DT_CENTER|DT_VCENTER|DT_SINGLELINE);
            lo_focus(G,c,SF(18),av_foc[id]);
        }
    }
    {   RECT tr = rc_make(L.M, L.eu.top - S(32), S(240), S(26)); if (hits(&tr, clip)) { gflush(G); text(m, lo_f_h2, CR(0xFFFFFF), tr.left, tr.top, tr.right - tr.left, tr.bottom - tr.top, TR(L"Today"), DT_SINGLELINE | DT_VCENTER); } }
    RECT api={L.play.left,L.play_dx[0].top,L.play.right,L.play_dx[0].bottom};
    if (hits(&api,clip)) {
        int width=api.right-api.left, height=api.bottom-api.top;
        g_rr(G,api.left,api.top,width,height,SF(19),AC(.65f,0x090A10));
        g_rr_line(G,api.left,api.top,width,height,SF(19),AC(.29f,0xFFFFFF),lo_px());
        for(int i=0;i<2;i++){
            RECT c=L.play_dx[i]; int id=HOT_DX11+i, active=i==dx_index();
            uint32_t ink=active && !g_ph ? 0x151519 : 0xFFFFFF;
            if(i)c.right-=S(4); else c.left+=S(4);
            InflateRect(&c,0,-S(4));
            g_rr(G,c.left,c.top,c.right-c.left,c.bottom-c.top,SF(15),AC(active?1.f:.15f*av_hot[id],active && g_ph ? 0xDF321E:0xF4F5FA));
            if(active){
                float x=(c.left+c.right)*.5f-SF(29), y=(c.top+c.bottom)*.5f;
                g_seg(G,x,y,x+SF(3),y+SF(3),AC(1,ink),SF(2),1);
                g_seg(G,x+SF(3),y+SF(3),x+SF(10),y-SF(4),AC(1,ink),SF(2),1);
            }
            gflush(G);
            text(m,lo_f_row,CR(ink),c.left+(active?S(8):0),c.top,c.right-c.left,c.bottom-c.top,dx_names[i],DT_CENTER|DT_VCENTER|DT_SINGLELINE);
            lo_focus(G,c,SF(15),av_foc[id]);
        }
    }
    if (hits(&L.status, clip) || hits(&L.play, clip)) { lo_status(m, G, v); lo_playbtn(m, G, s, v); }
}

/* ---- the Patch notes page */
static void lo_bullet(void *G, int x, int y, int lh) { g_disc(G, (float)x + SF(4), (float)y + (float)lh * 0.5f, SF(2.2f), AC(0.9f, LO_INK)); }
static void lo_notes_page(HDC m, void *G, Surf *s, const View *v) {
    RECT n = L.notes, b = L.ntext; int bw = b.right - b.left, bh = b.bottom - b.top;
    lo_kick(m, G, n.left + S(22), n.top + S(19), S(320), TR(L"WHAT'S NEW IN PSO UE4"));
    if (v->ver) { wchar_t t[32]; swprintf(t, 32, TR(L"Version %d"), v->ver); int tw = text_w(m, lo_f_lbl, t) + S(18), x = n.right - S(20) - tw;
        g_rr(G, (float)x, (float)(n.top + S(14)), (float)tw, SF(22), SF(7), AC(0.06f, 0xFFFFFF)); g_rr_line(G, (float)x, (float)(n.top + S(14)), (float)tw, SF(22), SF(7), AC(0.14f, 0xFFFFFF), lo_px()); gflush(G);
        text(m, lo_f_lbl, CR(LO_SOFT), x, n.top + S(14), tw, S(22), t, DT_CENTER | DT_VCENTER | DT_SINGLELINE); }
    g_rect(G, (float)(n.left + S(20)), (float)(n.top + S(44)), (float)(n.right - n.left - S(40)), lo_px(), AC(0.07f, 0xFFFFFF));
    if (bh < S(30) || bw < S(80)) return;
    if (v->empty) { gflush(G);
        text(m, lo_f_row, CR(LO_SOFT), b.left, b.top + bh / 2 - S(20), bw, S(20), TR(v->loading ? L"Loading..." : L"No patch notes yet"), DT_CENTER | DT_SINGLELINE);
        if (!v->loading) text(m, lo_f_small, CR(LO_DIM), b.left, b.top + bh / 2 + S(4), bw, S(18), TR(L"They show up here with the next update."), DT_CENTER | DT_SINGLELINE);
        return; }
    {   NoteStyle ns = { lo_f_h2, lo_f_body, CR(0xFFFFFF), CR(LO_SOFT), S(10), S(6), S(16), S(16), lo_bullet }; int maxs = notes_box(m, G, &ns, b), pos, len;
        gflush(G); notes_fades(s, b, maxs, S(26));
        if (notes_thumb(maxs, b.top, bh, S(28), &pos, &len)) sf_rr(s, (float)(n.right - S(11)), (float)pos, SF(3), (float)len, SF(1.5f), 0xFFFFFF, 0.13f + 0.30f * av_thumb); }
}

/* ---- the Servers page: EU and NA, each a clock face; the numbers under them */
static void lo_servers_page(HDC m, void *G, const View *v, const RECT *clip) {
    EuNow e; eu_now(&e);
    if (hits(&L.eu2, clip)) {
        RECT c = L.eu2; int w = c.right - c.left; float r = fminf(SF(68), (float)(c.bottom - c.top) * 0.24f), cx = (float)(c.left + c.right) * 0.5f, cy = (float)c.top + SF(24) + r;
        uint32_t col = e.up ? LO_GREEN : LO_OFF; const wchar_t *odd = lo_eu_odd(&e); wchar_t t[128];
        lo_dial(m, G, cx, cy, r, e.hopen, e.hclose, e.hnow, e.up, e.sched, col, 1);
        lo_state_chip(m, G, c.right - S(14), c.top + S(14), TR(e.up ? L"UP" : L"OFF"), col, e.up ? LO_GREEN2 : LO_OFF2);
        {   int y = (int)(cy + r) + S(16);
            lo_kick_c(m, G, c.left, y, w, TR(L"EU  \x2022  MILAN"));
            if (!odd) { lo_clock(m, lo_f_cdb, e.up ? ((g_ph ? WALL_EMBER : g_wall) >= WALL_OBSIDIAN ? LO_GREEN2 : LO_INK) : LO_OFF2, c.left, y + S(20), S(40), e.count, w);
                text(m, lo_f_small, CR(LO_DIM), c.left + S(16), y + S(60), w - S(32), S(16), TR(e.up ? L"until it closes" : L"until it opens"), DT_CENTER | DT_SINGLELINE); }
            else text(m, lo_f_row, CR(e.sched ? LO_OFF2 : LO_GREEN2), c.left + S(16), y + S(30), w - S(32), S(40), TR(odd), DT_CENTER | DT_WORDBREAK);
            swprintf(t, 128, TR(L"Open %ls to %ls your time"), e.topen, e.tclose);
            text(m, lo_f_small, CR(LO_SOFT), c.left + S(16), y + S(80), w - S(32), S(16), t, DT_CENTER | DT_SINGLELINE | DT_END_ELLIPSIS); } }
    if (hits(&L.na, clip)) {
        RECT c = L.na; int w = c.right - c.left; float r = fminf(SF(68), (float)(c.bottom - c.top) * 0.24f), cx = (float)(c.left + c.right) * 0.5f, cy = (float)c.top + SF(24) + r;
        uint32_t col = v->on ? LO_GREEN : v->conn ? LO_DIM : LO_OFF;
        lo_dial(m, G, cx, cy, r, 0, 24, e.hnow, v->on, 0, col, 1);
        if (!v->conn) lo_state_chip(m, G, c.right - S(14), c.top + S(14), TR(v->on ? L"UP" : L"OFF"), col, v->on ? LO_GREEN2 : LO_OFF2);
        {   int y = (int)(cy + r) + S(16);
            lo_kick_c(m, G, c.left, y, w, TR(L"NA  \x2022  VIRGINIA"));
            gflush(G);
            text(m, lo_f_h2, CR(v->on ? LO_GREEN2 : v->conn ? LO_SOFT : LO_OFF2), c.left + S(16), y + S(24), w - S(32), S(32), TR(v->on ? L"Online" : v->conn ? L"Connecting..." : L"Can't reach the server"), DT_CENTER | DT_SINGLELINE | DT_VCENTER | DT_END_ELLIPSIS);
            text(m, lo_f_small, CR(LO_DIM), c.left + S(16), y + S(60), w - S(32), S(16), TR(L"Open all day"), DT_CENTER | DT_SINGLELINE); } }
    if (hits(&L.srvrow, clip)) {
        RECT c = L.srvrow; int w3 = (c.right - c.left) / 3;
        const wchar_t *k[3] = { L"Lobbies open", INM_LBL, L"Game files" }; wchar_t vv[3][32];
        wcscpy(vv[0], v->num[0]); wcscpy(vv[1], v->num[1]); if (v->ver) swprintf(vv[2], 32, TR(L"Version %d"), v->ver); else wcscpy(vv[2], L"\x2014");
        for (int i = 0; i < 3; i++) { int x = c.left + i * w3 + S(18);
            if (i) { void *p = rrp((float)(c.left + i * w3), (float)(c.top + S(16)), lo_px(), (float)(c.bottom - c.top - S(32)), 0); g_fill_v(G, p, (float)(c.top + S(16)), (float)(c.bottom - S(16)), AC(0.02f, 0xFFFFFF), AC(0.16f, 0xFFFFFF)); GdipDeletePath(p); }
            gflush(G);
            text(m, lo_f_small, CR(LO_DIM), x, c.top + S(18), w3 - S(30), S(16), TR(k[i]), DT_SINGLELINE);
            text(m, i < 2 ? lo_f_num : lo_f_h2, CR(LO_INK), x, c.top + S(36), w3 - S(30), S(32), vv[i], DT_SINGLELINE | DT_VCENTER | DT_END_ELLIPSIS); } }
}

/* ---- the Discord choice: its own small glass panel beside the side bar */
static void lo_dmenu(HDC m, void *G, Surf *s) {
    static const wchar_t *nm[2] = { L"PSO UE4", L"Ballers League" }, *sub[2] = { L"Official community", L"League community" };
    float a = av_dm; if (a <= 0.01f) return;
    int dx = 0; RECT r = L.dmenu;
    float e = ease_back(a), A0 = (float)L.bdisc.left, A1 = (float)L.bdisc.top, A2 = (float)L.bdisc.right, A3 = (float)L.bdisc.bottom;      /* build 46e: it grows out of its row, like Liquid Glass */
    float x = A0 + ((float)r.left - A0) * e, y = A1 + ((float)r.top - A1) * e, w = (A2 - A0) + ((float)(r.right - r.left) - (A2 - A0)) * e, h = (A3 - A1) + ((float)(r.bottom - r.top) - (A3 - A1)) * e, rad = SF(10) + SF(4) * e;
    gflush(G);
    sf_rr_soft(s, x, y + SF(12), w, h, rad, SF(26), 0x000000, 0.40f * a, 0, 1);
    lg_panel(s, x, y, w, h, rad, 0.38f, fminf(1, a * 1.8f));
    a = lg_ss(0.55f, 1.0f, a); if (a <= 0.01f) return;                   /* (what is in it comes once it has its shape) */
    {   int kx = r.left + S(18), ky = r.top + S(14); gflush(G);
        text(m, lo_f_kick, CR(rgb_mix(LO_MENU, LO_DIM, a)), kx, ky, r.right - kx - S(30), S(14), TR(L"JOIN A DISCORD"), DT_SINGLELINE | DT_VCENTER); }
    g_rect(G, (float)L.drow[0].left + dx + SF(10), (float)L.drow[0].bottom + SF(2), (float)(L.drow[0].right - L.drow[0].left) - SF(20), lo_px(), AC(0.06f * a, 0xFFFFFF));
    for (int i = 0; i < 2; i++) { RECT q = L.drow[i]; OffsetRect(&q, dx, 0); int id = i ? HOT_LEAG : HOT_DUE4; float hot = av_hot[id], qx = (float)q.left, qy = (float)q.top, qw = (float)(q.right - q.left), qh = (float)(q.bottom - q.top), cy = qy + qh * 0.5f, ts = SF(38), tx = qx + SF(8), ty = cy - ts * 0.5f;
        if (hot > 0.01f) g_rr(G, qx, qy, qw, qh, SF(10), AC(0.05f * hot * a, 0xFFFFFF));
        if (!i) { g_rr(G, tx - SF(2), ty + SF(2), ts + SF(4), ts + SF(4), SF(12), AC(0.16f * a, LO_BLURPLE));      /* PSO UE4: Discord's own blue tile, the white mark */
            g_rr(G, tx, ty, ts, ts, SF(10), AC(a, LO_BLURPLE)); lo_discord(G, tx + ts * 0.5f, ty + ts * 0.5f + SF(0.5f), SF(22), AC(a, 0xFFFFFF)); }
        else {                                                           /* Ballers League: their own badge */
            void *p = rrp(tx, ty, ts, ts, SF(10)); g_fill(G, p, AC(a, 0x000000));
            EnterCriticalSection(&g_imgcs); if (g_bl) { GdipSetClipPath(G, p, 0); img_alpha(G, g_bl, (int)tx, (int)ty, (int)ts, (int)ts, a); GdipResetClip(G); } LeaveCriticalSection(&g_imgcs);
            GdipDeletePath(p); g_rr_line(G, tx, ty, ts, ts, SF(10), AC(0.16f * a, LO_GOLD), lo_px()); }
        lo_icon(G, 7, qx + qw - SF(20) + SF(3) * hot, cy, AC(a * (0.35f + 0.65f * hot), 0xFFFFFF));
        gflush(G);
        text(m, lo_f_row, CR(rgb_mix(LO_MENU, 0xFFFFFF, a)), q.left + S(58), q.top + S(9), q.right - q.left - S(90), S(19), nm[i], DT_SINGLELINE | DT_END_ELLIPSIS);
        text(m, lo_f_small, CR(rgb_mix(LO_MENU, LO_DIM, a)), q.left + S(58), q.top + S(28), q.right - q.left - S(90), S(16), TR(sub[i]), DT_SINGLELINE | DT_END_ELLIPSIS);
        lo_focus(G, q, SF(10), av_foc[id] * a); }
}
static void lo_paint(HDC m, void *G, Surf *s, const RECT *clip) {
    View v; view_get(&v);
    if (hits(&L.part[0], clip)) lo_sidebar(m, G, s, &v);
    if (hits(&L.part[1], clip)) lo_header(m, G, &v);
    if (g_page == 1) lo_notes_page(m, G, s, &v);
    else if (g_page == 2) lo_servers_page(m, G, &v, clip);
    else lo_play_page(m, G, s, &v, clip);
    {   RECT g = rc_grow(L.dmenu, S(24), S(24)); if (hits(&g, clip)) lo_dmenu(m, G, s); }      /* (on top of everything) */
}

/* ---- Settings: the page's own cards, laid over the page under it */
static void lo_toggle(void *G, RECT r, float on, int id) {              /* build 46e: Apple's switch - green when on; the white knob stretches as it moves */
    float hot = av_hot[id], dn = av_dn[id], x = (float)r.left, y = (float)r.top, w = (float)(r.right - r.left), h = (float)(r.bottom - r.top), k = h - SF(4), st = SF(7) * 4 * on * (1 - on) + SF(4) * dn;
    g_rr(G, x, y, w, h, h * 0.5f, AC(1, rgb_mix(0x3A3A3E, 0x30D158, on)));
    if (hot > 0.01f) g_rr(G, x, y, w, h, h * 0.5f, AC(0.06f * hot, 0xFFFFFF));
    {   float kx = x + SF(2) + (w - k - SF(4) - st) * on;
        g_rr(G, kx, y + SF(3), k + st, k, k * 0.5f, AC(0.28f, 0x000000)); g_rr(G, kx, y + SF(2), k + st, k, k * 0.5f, AC(1, 0xFFFFFF)); }
    lo_focus(G, r, h * 0.5f, av_foc[id]);
}
static void lo_button(HDC m, void *G, RECT b, const wchar_t *label, int en, int id, int danger) {      /* build 46e: an Apple pill button */
    float hot = en ? av_hot[id] : 0, dn = en ? av_dn[id] : 0, gr = SF(1.5f) * dn, x = (float)b.left - gr, y = (float)b.top - gr, w = (float)(b.right - b.left) + 2 * gr, h = (float)(b.bottom - b.top) + 2 * gr;
    g_rr(G, x, y, w, h, h * 0.5f, AC(en ? 0.12f + 0.08f * hot + 0.06f * dn : 0.05f, danger ? LO_OFF : 0xFFFFFF));
    gflush(G); text(m, lo_f_small, CR(!en ? LO_FAINT : danger ? LO_OFF2 : 0xFFFFFF), b.left, b.top, b.right - b.left, b.bottom - b.top, label, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
    lo_focus(G, b, h * 0.5f, av_foc[id]);
}
static void lo_seg2(HDC m, void *G, const RECT *rc, const wchar_t *const *nm, int sel, int id0) {      /* build 46e: Apple's segmented control */
    RECT a = rc[0], b = rc[1]; float x = (float)a.left, y = (float)a.top, w = (float)(b.right - a.left), h = (float)(a.bottom - a.top);
    g_rr(G, x, y, w, h, SF(9), AC(0.11f, 0xFFFFFF));
    for (int i = 0; i < 2; i++) { RECT q = rc[i]; int id = id0 + i, on = sel == i; float hot = av_hot[id], qx = (float)q.left + SF(2), qy = (float)q.top + SF(2), qw = (float)(q.right - q.left) - SF(4), qh = (float)(q.bottom - q.top) - SF(4);
        if (on) { g_rr(G, qx, qy + SF(1), qw, qh, SF(7), AC(0.30f, 0x000000)); g_rr(G, qx, qy, qw, qh, SF(7), AC(1, 0x636366)); }
        else if (hot > 0.01f) g_rr(G, qx, qy, qw, qh, SF(7), AC(0.06f * hot, 0xFFFFFF));
        gflush(G); text(m, lo_f_seg, CR(on ? 0xFFFFFF : rgb_mix(LO_DIM, 0xFFFFFF, hot)), q.left, q.top, q.right - q.left, q.bottom - q.top, nm[i], DT_CENTER | DT_VCENTER | DT_SINGLELINE);
        lo_focus(G, q, SF(8), av_foc[id]); }
}
static void lo_seg(HDC m, void *G) { static const wchar_t *nm[2] = { L"English", L"T\x00FCrk\x00E7" L"e" }; lo_seg2(m, G, L.lang, nm, g_lang, HOT_LANG0); }      /* the language */
static void lo_srow(HDC m, void *G, int y, int row, int icon, uint32_t ic, int right, const wchar_t *t, const wchar_t *sub, int path) {
    RECT c = L.set; int lx = c.left + S(52), tw = right - S(16) - lx;
    lo_icon(G, icon, (float)c.left + SF(26), (float)y + row * 0.5f, AC(1, ic)); gflush(G);
    text(m, lo_f_row, CR(0xFFFFFF), lx, y + S(9), tw, S(20), t, DT_SINGLELINE | DT_END_ELLIPSIS);
    text(m, lo_f_small, CR(LO_DIM), lx, y + S(29), tw, S(17), sub, DT_SINGLELINE | (path ? DT_PATH_ELLIPSIS : DT_END_ELLIPSIS));
}
/* the Settings page under its words - the wall and its glass cards - made once and kept (hovering only draws the words again) */
static uint32_t *lg_sbg; static size_t lg_sbgn; static unsigned lg_sbg_key; static int lg_sbg_w, lg_sbg_h, lg_sbg_sec = -1;
static void lo_set_glass(Surf *s) {
    RECT c = L.set, r = rc_grow(c, L.setpad, L.setpad); r.left = imax(r.left, 0); r.top = imax(r.top, 0); r.right = imin(r.right, L.W); r.bottom = imin(r.bottom, L.H);
    int row = L.srow; size_t n = (size_t)L.W * L.H;
    if (r.right <= r.left || r.bottom <= r.top) return;
    if (lg_sbg && lg_sbg_key == g_lg_gen && lg_sbg_w == L.W && lg_sbg_h == L.H && lg_sbg_sec == g_setsec) {
        for (int y = r.top; y < r.bottom; y++) memcpy(s->px + (size_t)y * s->W + r.left, lg_sbg + (size_t)y * L.W + r.left, (size_t)(r.right - r.left) * 4);
        return; }
    if (g_wallpx_ro) sf_from(s, g_wallpx_ro, r, 0, 0, 1.0f);             /* the bare wall: the page under the cards doesn't show through */
    lg_ns = 0;
    if (!g_setsec) { RECT p1 = { c.left, lo_s1, c.right, lo_s1 + 4 * row }, p2 = { c.left, lo_s2, c.right, lo_s2 + 3 * row };
        lo_panel(s, p1, SF(14), lg_ps, &lg_ns, 8); lo_panel(s, p2, SF(14), lg_ps, &lg_ns, 8); }
    else { RECT p = { c.left, lo_g1, c.right, lo_g1 + 7 * lo_grh }; lo_panel(s, p, SF(14), lg_ps, &lg_ns, 8);
        for (int i = 0; i < LG_NSTY; i++) lo_panel(s, L.gsty[i], SF(14), lg_ps, &lg_ns, 8); }
    if (n > lg_sbgn) { free(lg_sbg); lg_sbg = (uint32_t *)malloc(n * 4); lg_sbgn = lg_sbg ? n : 0; }
    if (lg_sbg) { for (int y = r.top; y < r.bottom; y++) memcpy(lg_sbg + (size_t)y * L.W + r.left, s->px + (size_t)y * s->W + r.left, (size_t)(r.right - r.left) * 4);
        lg_sbg_key = g_lg_gen; lg_sbg_w = L.W; lg_sbg_h = L.H; lg_sbg_sec = g_setsec; }
}
static void lo_grow_txt(HDC m, void *G, int y, int row, int icon, int right, const wchar_t *t, const wchar_t *sub) {      /* a Glass row's sign, name and line under it */
    RECT c = L.set; int lx = c.left + S(52), tw = right - S(16) - lx, top = y + (row - S(37)) / 2;
    lo_icon(G, icon, (float)c.left + SF(26), (float)y + (float)row * 0.5f, AC(1, LO_SOFT)); gflush(G);
    text(m, lo_f_row, CR(0xFFFFFF), lx, top, tw, S(20), t, DT_SINGLELINE | DT_END_ELLIPSIS);
    text(m, lo_f_small, CR(LO_DIM), lx, top + S(20), tw, S(17), sub, DT_SINGLELINE | DT_END_ELLIPSIS);
}
static void lo_slider(HDC m, void *G, Surf *s, int i, int en) {         /* a track, filled up to its glass knob, and the number */
    RECT r = L.gsl[i]; int id = HOT_GSL0 + i; wchar_t buf[16];
    float v = av_gsl[i] < 0 ? lg_norm(i) : av_gsl[i], hot = en ? av_hot[id] : 0, act = !en ? 0 : g_drag == id ? 1.0f : av_dn[id], ea = en ? 1.0f : 0.4f;
    float x0 = (float)r.left + SF(12), x1 = (float)r.right - SF(12), cy = (float)(r.top + r.bottom) * 0.5f, th = SF(4), kx = x0 + (x1 - x0) * v;
    g_rr(G, x0, cy - th * 0.5f, x1 - x0, th, th * 0.5f, AC(0.13f * ea, 0xFFFFFF));
    if (kx > x0 + 0.5f) g_rr(G, x0, cy - th * 0.5f, kx - x0, th, th * 0.5f, AC((0.80f + 0.12f * hot) * ea, 0xFFFFFF));
    if (i == 1 || i == 2) { float mx = x0 + (x1 - x0) * (1.0f - LG_LO[i]) / (LG_HI[i] - LG_LO[i]); g_rect(G, mx - SF(0.5f), cy + SF(6), SF(1), SF(4), AC(0.30f * ea, 0xFFFFFF)); }      /* (where 100% is) */
    gflush(G);
    if (en) lg_knob(s, kx, cy, act, hot); else g_disc(G, kx, cy, SF(6), AC(0.35f, 0xFFFFFF));
    swprintf(buf, 16, L"%d%%", (int)floorf(*lg_val(i) * 100.0f + 0.5f)); gflush(G);
    text(m, lo_f_seg, CR(en ? 0xFFFFFF : LO_FAINT), r.right + S(2), r.top, S(46), r.bottom - r.top, buf, DT_RIGHT | DT_VCENTER | DT_SINGLELINE);
    lo_focus(G, r, SF(10), av_foc[id]);
}
static void lo_settings_glass(HDC m, void *G, Surf *s) {
    RECT c = L.set; int gr = lo_grh, act = lg_style_on();
    lo_kick(m, G, c.left + S(2), lo_gk1 + S(4), S(300), TR(L"STYLES"));
    lo_button(m, G, L.greset, TR(L"Reset"), 1, HOT_GRESET, 0);
    for (int i = 0; i < LG_NSTY; i++) { RECT q = L.gsty[i]; int id = HOT_GSTY0 + i; float hot = av_hot[id], x = (float)q.left, y = (float)q.top, w = (float)(q.right - q.left), h = (float)(q.bottom - q.top);
        if (hot > 0.01f || av_dn[id] > 0.01f) g_rr(G, x, y, w, h, SF(14), AC(0.06f * hot + 0.04f * av_dn[id], 0xFFFFFF));
        gflush(G); lg_orb(s, x + w * 0.5f, y + SF(20), SF(10), LG_STY[i].tint, LG_STY[i].frost > 0.7f ? 0.55f : LG_STY[i].frost < 0.05f ? 0.0f : 0.12f);
        if (act == i) g_rr_line(G, x + SF(1), y + SF(1), w - SF(2), h - SF(2), SF(13), AC(0.92f, 0xFFFFFF), SF(1.6f));
        gflush(G); text(m, lo_f_small, CR(act == i ? 0xFFFFFF : rgb_mix(LO_SOFT, 0xFFFFFF, hot)), q.left + S(4), q.top + S(34), q.right - q.left - S(8), S(16), TR(LG_STY[i].nm), DT_CENTER | DT_SINGLELINE | DT_END_ELLIPSIS);
        lo_focus(G, q, SF(14), av_foc[id]); }
    lo_kick(m, G, c.left + S(2), lo_gk2 + S(2), S(300), TR(L"GLASS"));
    for (int i = 1; i < 7; i++) g_rect(G, (float)(c.left + S(16)), (float)(lo_g1 + i * gr), (float)(c.right - c.left - S(32)), lo_px(), AC(0.06f, 0xFFFFFF));
    {   float t = g_glo.frost; const wchar_t *fn = t < 0.12f ? L"Optical clear" : t < 0.42f ? L"Clear glass" : t < 0.72f ? L"Soft frost" : L"Deep frost";
        lo_grow_txt(m, G, lo_g1, gr, 14, L.gsl[0].left, TR(L"Frost"), TR(fn)); lo_slider(m, G, s, 0, 1); }
    lo_grow_txt(m, G, lo_g1 + gr, gr, 15, L.gsl[1].left, TR(L"Refraction"), TR(L"How much the rim bends what's behind")); lo_slider(m, G, s, 1, 1);
    lo_grow_txt(m, G, lo_g1 + 2 * gr, gr, 10, L.gsl[2].left, TR(L"Highlights"), TR(L"Light along the glass edges")); lo_slider(m, G, s, 2, 1);
    lo_grow_txt(m, G, lo_g1 + 3 * gr, gr, 9, L.gsl[3].left, TR(L"See-through"), TR(L"How much of your desktop shows through")); lo_slider(m, G, s, 3, 1);
    lo_grow_txt(m, G, lo_g1 + 4 * gr, gr, 16, L.gtn[0].left, TR(L"Tint"), TR(LG_TINT_NM[g_glo.tint]));
    for (int j = 0; j < LG_NTINT; j++) { RECT q = L.gtn[j]; int id = HOT_GTN0 + j; float hot = av_hot[id], cx = (float)(q.left + q.right) * 0.5f, cy = (float)(q.top + q.bottom) * 0.5f;
        gflush(G); lg_orb(s, cx, cy, SF(9.5f), j, 0);
        if (g_glo.tint == j) g_ring(G, cx, cy, SF(13), AC(0.95f, 0xFFFFFF), SF(1.6f)); else if (hot > 0.01f) g_ring(G, cx, cy, SF(13), AC(0.35f * hot, 0xFFFFFF), SF(1.2f));
        lo_focus(G, q, SF(12), av_foc[id]); }
    lo_grow_txt(m, G, lo_g1 + 5 * gr, gr, 17, L.gsl[4].left, TR(L"Tint strength"), TR(g_glo.tint ? L"How much colour fills the glass" : L"Pick a colour first")); lo_slider(m, G, s, 4, g_glo.tint != 0);
    lo_grow_txt(m, G, lo_g1 + 6 * gr, gr, 18, L.gtog.left, TR(L"Light follows the mouse"), TR(L"A glint runs along the edge under the pointer"));
    lo_toggle(G, L.gtog, av_gtog < 0 ? (float)g_glo.glint : av_gtog, HOT_GGLINT); gflush(G);
    lo_dmenu(m, G, s);                                                   /* the Discord choice stays on top */
}
static void lo_settings(HDC m, void *G, Surf *s) {
    RECT c = L.set; View v; view_get(&v); int row = L.srow, kh = S(24);
    lo_set_glass(s);
    if (g_setsec) { lo_settings_glass(m, G, s); return; }
    for (int k = 0; k < 2; k++) { int t0 = k ? lo_s2 : lo_s1; for (int i = 1; i < (k ? 3 : 4); i++) g_rect(G, (float)(c.left + S(16)), (float)(t0 + i * row), (float)(c.right - c.left - S(32)), lo_px(), AC(0.06f, 0xFFFFFF)); }
    lo_kick(m, G, c.left + S(2), lo_s1 - kh + S(2), S(300), TR(L"GENERAL"));
    lo_kick(m, G, c.left + S(2), lo_s2 - kh + S(2), S(300), TR(L"GAME FILES"));
    lo_srow(m, G, lo_s1, row, 8, AC(1, LO_SOFT), L.lang[0].left, TR(L"Language"), TR(L"The launcher's language"), 0); lo_seg(m, G);
    lo_srow(m, G, lo_s1 + row, row, 16, AC(1, LO_SOFT), L.dx[0].left, TR(L"Graphics API"), TR(L"Applies the next time you start Phoenix"), 0);
    lo_seg2(m, G, L.dx, dx_names, dx_index(), HOT_DX11);
    for (int i = 0; i < 2; i++) { lo_srow(m, G, lo_s1 + (i + 2) * row, row, i ? 10 : 9, AC(1, LO_SOFT), L.tog[i].left, TR(SET_T[i]), TR(SET_S[i]), 0);
        lo_toggle(G, L.tog[i], av_tog[i], i ? HOT_TOG2 : HOT_TOG1); gflush(G); }
    lo_srow(m, G, lo_s2, row, 11, AC(1, LO_SOFT), L.sfolder.left, TR(L"Game folder"), g_game, 1);
    lo_button(m, G, L.sfolder, TR(L"Open"), v.have_dir, HOT_SFOLDER, 0);
    {   int en = item_live(HOT_REPAIR);
        lo_srow(m, G, lo_s2 + row, row, 12, AC(1, LO_SOFT), L.brepair.left, TR(L"Repair game files"), TR(en ? L"Checks every game file and downloads what's wrong. Takes a few minutes." : L"When the game is up to date and closed."), 0);
        lo_button(m, G, L.brepair, TR(L"Repair"), en, HOT_REPAIR, 0); }
    lo_srow(m, G, lo_s2 + 2 * row, row, 13, AC(1, LO_OFF2), L.sunin.left, TR(L"Uninstall the game"), v.unin_sub, 0);
    lo_button(m, G, L.sunin, TR(L"Uninstall"), v.can_unin, HOT_SUNIN, 1);
    text(m, lo_f_small, CR(LO_FAINT), c.left + S(4), lo_s2 + 3 * row + S(12), c.right - c.left - S(8), S(18), v.foot, DT_SINGLELINE | DT_END_ELLIPSIS);
    lo_dmenu(m, G, s);                                                   /* the Discord choice stays on top */
}

/* ---- per frame: the glow in the logo's tile breathes, a light sweeps over the white button now and then, the download bar fills, the busy sign turns */
static void lo_fx(HDC m, Surf *s, float fade) {
    void *G = NULL; (void)fade;
    {   float cx = (float)(L.logo.left + L.logo.right) * 0.5f, cy = (float)(L.logo.top + L.logo.bottom) * 0.5f, br = 0.5f + 0.5f * sinf((float)g_amb_t * 1.9f);
        if (!g_motion) br = 0.6f;
        glow_px(s->px, s->W, s->H, cx, cy, SF(16), 22.0f + 20.0f * br); }
    if (!g_fx_dyn) return;
    if (g_page == 0 && !g_settings) {
        if (lo_bar_on && av_prog > 0.0005f) { int fw = (int)((float)(lo_bar.right - lo_bar.left) * av_prog + 0.5f); if (fw < 1) fw = 1;
            sf_rr(s, (float)lo_bar.left, (float)lo_bar.top, (float)imax(fw, S(4)), (float)(lo_bar.bottom - lo_bar.top), (float)(lo_bar.bottom - lo_bar.top) * 0.5f, (g_ph ? WALL_EMBER : g_wall) >= WALL_OBSIDIAN ? fallback_accent() : AP_BLUE, 1.0f); }
        if (lo_busy_on) { G = graphics_on(m);
            if (spinning()) { g_ring(G, lo_ic_x, lo_ic_y, SF(7.5f), (lo_ic_col & 0xFFFFFF) | 0x40000000, SF(2.4f)); g_arc(G, lo_ic_x, lo_ic_y, SF(7.5f), g_spin, 100, lo_ic_col, SF(2.4f), 0); }
            else draw_update_arrow(G, lo_ic_x, lo_ic_y, SF(7), 0, lo_ic_col); } }
    if (G) { gflush(G); GdipDeleteGraphics(G); }
}
static void lo_chip(void *G, RECT r) { g_rect(G, (float)r.left, (float)r.top, (float)(r.right - r.left), (float)(r.bottom - r.top), AC(1, LO_DARK)); }
static const Skin SK_LOADER = { lo_fonts, lo_layout, lo_backdrop, lo_paint, lo_settings, lo_fx, lo_chip, 24.0f, 1 };      /* (build 46e: Settings grows in, like an Apple sheet) */
