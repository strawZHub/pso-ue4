/* gpu_scene.h - build 46g: the loader look as the approved concept builds and moves it, on the graphics card.
   Every pane (item) and every picture of words (sprite) of the concept, with its springs; the real launcher's data;
   the mouse; the window's opening, closing and minimising. Clicks go to the launcher's own activate(). */

#define GCL 228.f
#define GCR 936.f
#define GY0 320.f
#define MEAS(e) (dg_sig ? 0.f : (e))
#define C_S gc(0xEBEBF5, (ph_style() || g_wall >= WALL_OBSIDIAN) ? .80f : .62f)
#define C_T gc(0xEBEBF5, (ph_style() || g_wall >= WALL_OBSIDIAN) ? .67f : .38f)
#define C_W(a) gc(0xFFFFFF, (a))
enum { PG_PLAY = 1, PG_NOTES = 2, PG_SRV = 4, PG_GEN = 8, PG_GLS = 16, PG_WAL = 32, PG_SET = 56 };
enum { K_GLASS, K_WHITE, K_SEL, K_SOLID, K_KNOB, K_DOME };

/* ---- springs (an Apple spring: response, damping), stepped four times a frame */
typedef struct { float x, v, t, k, c; } Sp;
static void sp_set(Sp *s, float resp, float damp) { float w = 2 * GPI / resp; s->k = w * w; s->c = 2 * damp * w; }
static Sp sp_mk(float x, float resp, float damp) { Sp s; s.x = s.t = x; s.v = 0; sp_set(&s, resp, damp); return s; }
static void sp_step(Sp *s, float h) { if (s->x == s->t && s->v == 0) return; s->v += (-s->k * (s->x - s->t) - s->c * s->v) * h; s->x += s->v * h; }
static int sp_moving(Sp *s) { if (s->x == s->t && s->v == 0) return 0; if (fabsf(s->x - s->t) < 1e-3f && fabsf(s->v) < 1e-2f) { s->x = s->t; s->v = 0; return 0; } return 1; }
static void sp_snap(Sp *s) { s->x = s->t; s->v = 0; }
static float q_cl(float x, float a, float b) { return x < a ? a : x > b ? b : x; }
static float q_c1(float x) { return q_cl(x, 0, 1); }
static float q_ss(float a, float b, float x) { float t = q_c1((x - a) / (b - a)); return t * t * (3 - 2 * t); }
static float q_lp(float a, float b, float t) { return a + (b - a) * t; }
static int q_in(float x, float y, const float *r, float pad) { return x >= r[0] - pad && y >= r[1] - pad && x < r[0] + r[2] + pad && y < r[1] + r[3] + pad; }
static float q_rowcy(int i) { return 277 + i * 46.f; }

/* ---- the scene's state */
static double sc_clk, sc_amb, sc_ambq, gg_ambd = -1, sc_introT = -9, sc_tl, gg_last, sc_outro_t, sc_wheel_t = -9, sc_toast_t0 = -9;
static int sc_ambon;                                                   /* build 46g: the background is moving (the title's light runs only then) */
static int sc_page = -1, sc_menu, sc_tlhov, sc_outro, sc_mini, sc_wasmin, sc_wake, sc_cursor, gg_lost;
static Sp sp_ph;
static float ph_phase(void) { return q_c1(sp_ph.x); }
static float ph_cut=.46f;
static int ph_style(void) { return sp_ph.x >= ph_cut; }
static Sp sw_S, sw_A, sw_Y, sp_drop, sp_seg, sp_lang, sp_dx, sp_menu, sp_playW, sp_notesW, sp_scr, sp_toast, sp_dlA, sp_dlP, sp_wal, sc_gv[9];
/* build 46g: the wallpapers - the concept's silk in Tahoe, Sunset, Pitch and Graphite; PSO (the standard) = the game's stadium picture over Tahoe. A new one fades in */
#define WP_N WALL_COUNT
static const float WP_PAL[4][12] = { { .03f, .09f, .25f, .10f, .30f, .85f, .25f, .62f, 1, .78f, .9f, 1 }, { .16f, .05f, .18f, .7f, .2f, .48f, 1, .48f, .35f, 1, .84f, .62f },
                                     { .01f, .12f, .09f, .05f, .48f, .33f, .18f, .83f, .6f, .8f, 1, .92f }, { .05f, .05f, .06f, .22f, .23f, .27f, .48f, .5f, .56f, .9f, .91f, .94f } };
static const int WP_ART[4] = { 1, 0, 0, 1 };                             /* the silk in the top band: Tahoe - Sunset, Sunset - Tahoe, Pitch - Tahoe, Graphite - Sunset */
static const wchar_t *const WP_NM[WP_N] = { L"PSO", L"Tahoe", L"Sunset", L"Pitch", L"Graphite", L"Obsidian Red", L"Glacier", L"Ember", L"Crimson" };
/* Liquid Glass keeps the same scene and interaction across all three palettes. */
static int liquid_on(void) { return ph_style() || (g_wall >= WALL_GLACIER && g_wall < WALL_COUNT); }
static const uint32_t liquid_accents[] = { 0x1769DD, 0xDA241E, 0xE8213D };
static uint32_t action_rgb(void) { return ph_style() ? 0xE12B1B : liquid_on() ? liquid_accents[g_wall-WALL_GLACIER] : 0xF52F43; }
static double liquid_press = -4;
static float ripple_x, ripple_y;
static float liquid_age(void) { return g_motion && !gd_warp && liquid_on() ? fminf(1.f,(float)(sc_clk-liquid_press)/1.1f) : 1.f; }
/* 24 silk components, PSO and Obsidian image weights, then the three glass palettes.
   Interpolate all weights so a switch mid-fade starts at the visible frame. */
static float wp_from[29], wp_to[29], wp_cur[29]; static int sc_wall = -1;
static void wp_fill(float *d, int w) { int b = w > 0 && w < WALL_OBSIDIAN ? w - 1 : 0; memcpy(d, WP_PAL[b], sizeof WP_PAL[b]); memcpy(d + 12, WP_PAL[WP_ART[b]], sizeof WP_PAL[0]); d[24] = w == 0 ? 1.f : 0.f; d[25] = w >= WALL_OBSIDIAN ? 1.f : 0.f;
    for (int i=0;i<3;++i) d[26+i] = w == WALL_GLACIER+i ? 1.f : 0.f;
}
static float sc_scrT, sc_toastW = 300; static wchar_t sc_toast[160];
typedef struct { Sp v, g; int tr, kn; float x, cy; unsigned pg; } ScTog;
typedef struct { Sp g; int kn; float cy; } ScSl;
static ScTog sc_tg[3]; static ScSl sc_sl[5];
typedef struct { wchar_t c, o; Sp p; } RCell;
typedef struct { RCell cl[20]; int n; wchar_t s[20]; float w, sz; int al; } ScRoll;
static ScRoll sc_ro[6];
static View sc_v; static EuNow sc_e; static const wchar_t *sc_odd;
static int sd_dl, sd_armed, sd_go, sd_live, sd_glyph, sd_frn, sd_frmore, sd_frst, sd_lang = -1; static wchar_t sd_label[128], sd_hero[200], sd_fr[8][48], sd_lob[16], sd_inm[16];
typedef struct { short kind, lines; float y; wchar_t *t; } NPara;
static wchar_t *nt_buf; static NPara nt_p[600]; static int nt_n; static float nt_H = 418; static unsigned nt_gen; static const wchar_t *nt_src; static size_t nt_len; static int nt_empty = -1;
typedef struct { ID3D11Texture2D *tex; ID3D11ShaderResourceView *srv; int cw, ch, wtry; unsigned sig, ver; } NChunk;
#define NT_CH 512.f
static NChunk nt_c[64];

typedef struct {
    short id, sub, spr, lv, kind, par, grp, sec, nosc, elas, ring, big, full, hasp, wtry, wpv;
    unsigned pg; float rad, lens, frost, sh, rim, delay, sc0, ox, rise, psc, fe;
    Sp ap, s, pr, dx, dy, sw; float want, hv, hvT, px, py; double when, pt; int prs, wasP;
    ID3D11Texture2D *tex; ID3D11ShaderResourceView *srv; ID3D11RenderTargetView *rtv; int cw, ch; unsigned sig, nsig, ver;
} ScObj;
#define SC_MAX 240
static ScObj sc_o[SC_MAX]; static int sc_n; static ScObj *sc_c;
static int o_rowhl[4], o_dischl, o_heroic, o_play, o_nbtn, o_eu, o_on, o_fr, o_vchip, o_eub, o_nab, o_stb, o_styhl[6], o_mhl[2], o_chg, o_btn[4], o_walhl[WP_N];
enum { O_SBG, O_ROWHL, O_DISCHL, O_SBGLOW, O_TL, O_LOGO, O_NAV, O_DISC, O_STEAM, O_DROP,
       O_HEROGLOW, O_HEROIC, O_HEROICO, O_HERO, O_PLAY, O_PLAYLBL, O_NBTN, O_NBTNLBL, O_PLAYDX, O_STAT, O_CHG, O_CHGLBL, O_DLBG, O_DLFG, O_TODAY,
       O_EU, O_ON, O_FR, O_EUTXT, O_EURING, O_RCD, O_ONTXT, O_RLOB, O_RINM, O_DOT, O_PULSE, O_FRTXT,
       O_NTITLE, O_VCHIP, O_VCHIPLBL, O_NCARD, O_NHEAD, O_NBODY, O_NSCROLL,
       O_STITLE, O_EUB, O_NAB, O_STB, O_EUBTXT, O_EUBRING, O_RCDB, O_NATXT, O_NARING, O_STTXT, O_RLOB2, O_RINM2,
       O_SETTITLE, O_SEG, O_SEGLBL, O_SEGSEL, O_KGEN, O_GC1, O_GC1TXT, O_LANGBG, O_LANG, O_LANGSEL, O_TOGTR, O_TOGKN, O_KFILES, O_GC2, O_GC2TXT, O_BTN, O_BTNLBL, O_FOOT,
       O_KSTY, O_SC, O_STYHL, O_STYLES, O_KGLS, O_GC, O_GROWS, O_SLTR, O_SLFILL, O_SLKN, O_SLVAL, O_SWATCH, O_KWAL, O_WC, O_WALHL, O_WALPIC,
       O_MENU, O_MENU2, O_MHL, O_MKICK, O_MROW, O_TOAST, O_TOASTLBL };

static float q_ph(void) { return (float)fmod(sc_ambq * 0.8, 1.0); }      /* the online dot's pulse */
static int q_slen(int j) { return j != 4 || g_glo.tint != 0; }
static float q_slv(int j) { return q_c1((sc_gv[j].x - LG_LO[j]) / (LG_HI[j] - LG_LO[j])); }
static int sd_rep;                                                       /* Repair can start: item_live(HOT_REPAIR), with the game's process as gg_probe last saw it */
static volatile LONG gg_game_seen;
static DWORD WINAPI gg_probe(LPVOID u) {                                 /* looking for the game's process takes ~7 ms (a scan of every process): never on the */
    (void)u;                                                             /* drawing thread; here, once a second, only while Settings > General shows */
    for (;;) { HWND w = g_wnd; int look = g_gpu && sc_page == 3 && w && IsWindowVisible(w) && !IsIconic(w);
        if (look) InterlockedExchange(&gg_game_seen, game_running());
        Sleep(look ? 1000 : 250); }
    return 0;
}
static int q_btn_en(int i) { return i == 0 ? sc_v.have_dir : i == 1 ? sd_rep : i == 2 ? sc_v.can_unin : 1; }
static int q_tog_get(int i) { return i == 0 ? g_stay_open : i == 1 ? g_anim_pref : g_glo.glint; }

static int ob_add(int id, int sub, int spr, int lv, unsigned pg, int kind, float delay, int par) {
    ScObj *o; if (sc_n >= SC_MAX) return SC_MAX - 1;
    o = &sc_o[sc_n]; memset(o, 0, sizeof *o); sc_c = o;
    o->id = (short)id; o->sub = (short)sub; o->spr = (short)spr; o->lv = (short)lv; o->pg = pg; o->kind = (short)kind; o->delay = delay; o->par = (short)par;
    o->lens = 1; o->frost = .3f; o->rim = 1; o->sc0 = .94f; o->rise = 10; o->psc = 1; o->fe = 24;
    o->ap = sp_mk(0, .5f, .84f); o->s = sp_mk(1, .34f, .62f); o->pr = sp_mk(0, .2f, 1); o->dx = sp_mk(0, .3f, .7f); o->dy = sp_mk(0, .3f, .7f); o->sw = sp_mk(0, .95f, .92f);
    return sc_n++;
}
#define IT(id, sub, lv, pg, kind, dl, par) ob_add(id, sub, 0, lv, pg, kind, dl, par)
#define SPR(id, sub, lv, pg, dl, par) ob_add(id, sub, 1, lv, pg, 0, dl, par)
static void og(float rad, float lens, float frost, float sh) { sc_c->rad = rad; sc_c->lens = lens; sc_c->frost = frost; sc_c->sh = sh; }
static void oflat(void) { sc_c->nosc = 1; sc_c->rise = 0; }

static void sc_build(void) {
    int p, i;
    sc_n = 0;
    sw_S = sp_mk(.94f, .55f, .8f); sw_A = sp_mk(0, .35f, 1); sw_Y = sp_mk(0, .5f, .85f);
    sp_drop = sp_mk(108, .42f, .78f); sp_seg = sp_mk(GCR - 309, .42f, .74f); sp_lang = sp_mk(GCR - 204, .42f, .74f);
    sp_dx = sp_mk(GCR - 204 + dx_index() * 94, .42f, .74f); sp_menu = sp_mk(0, .5f, .72f);
    sp_playW = sp_mk(140, .42f, .78f); sp_notesW = sp_mk(212, .42f, .78f); sp_scr = sp_mk(0, .32f, 1); sp_toast = sp_mk(0, .42f, .78f); sp_dlA = sp_mk(0, .4f, .9f); sp_dlP = sp_mk(0, .5f, 1);
    {   float g0[9] = { .30f, 1, 1, .85f, .55f, 0, .95f, .95f, .96f }; for (i = 0; i < 9; i++) sc_gv[i] = sp_mk(g0[i], .5f, .9f); }
    {   float rw[6] = { 650, 650, 680, 680, 680, 680 }, rs[6] = { 30, 34, 34, 34, 34, 34 }; int ra[6] = { 0, 1, 1, 1, 0, 0 };
        for (i = 0; i < 6; i++) { memset(&sc_ro[i], 0, sizeof sc_ro[i]); sc_ro[i].w = rw[i]; sc_ro[i].sz = rs[i]; sc_ro[i].al = ra[i]; } }
    /* side bar */
    IT(O_SBG, 0, 2, 0, K_GLASS, .04f, -1); og(16, 1.15f, .55f, .38f); sc_c->sc0 = .985f; sc_c->ox = -16; sc_c->rise = 0;
    for (i = 0; i < 4; i++) { o_rowhl[i] = IT(O_ROWHL, i, 2, 0, K_SOLID, .2f, -1); sc_c->rad = 10; oflat(); }
    o_dischl = IT(O_DISCHL, 0, 2, 0, K_SOLID, .34f, -1); sc_c->rad = 10; oflat();
    SPR(O_SBGLOW, 0, 2, 0, .14f, -1); oflat();
    SPR(O_TL, 0, 2, 0, .08f, -1); oflat();
    SPR(O_LOGO, 0, 2, 0, .14f, -1); oflat();
    SPR(O_NAV, 0, 2, 0, .2f, -1); oflat();
    SPR(O_DISC, 0, 2, 0, .34f, -1); oflat();
    SPR(O_STEAM, 0, 2, 0, .38f, -1); oflat();
    IT(O_DROP, 0, 3, 0, K_SEL, .3f, -1); sc_c->lens = .7f; sc_c->frost = .04f; sc_c->rim = 1.15f; sc_c->sc0 = .86f; sc_c->rise = 0;
    /* Play */
    SPR(O_HEROGLOW, 0, 1, PG_PLAY, .28f, -1); oflat();
    o_heroic = IT(O_HEROIC, 0, 2, PG_PLAY, K_DOME, .24f, -1); og(60, 1.15f, 0, .5f); sc_c->rim = 1.25f; sc_c->psc = 1.05f; sc_c->elas = 1; sc_c->sc0 = .7f;
    SPR(O_HEROICO, 0, 1, PG_PLAY, .24f, o_heroic); oflat();
    SPR(O_HEROICO, 1, 1, PG_PLAY, .24f, o_heroic); oflat();
    SPR(O_HERO, 0, 1, PG_PLAY, .2f, -1);
    SPR(O_HERO, 1, 1, PG_PLAY, .2f, -1);
    o_play = IT(O_PLAY, 0, 1, PG_PLAY, K_WHITE, .3f, -1); og(22, .9f, 0, .42f); sc_c->psc = 1.06f; sc_c->elas = 1; sc_c->sc0 = .86f;
    SPR(O_PLAYLBL, 0, 1, PG_PLAY, .34f, o_play); oflat();
    o_nbtn = IT(O_NBTN, 0, 1, PG_PLAY, K_GLASS, .34f, -1); og(22, 1, .25f, .32f); sc_c->psc = 1.06f; sc_c->elas = 1; sc_c->sc0 = .86f;
    SPR(O_NBTNLBL, 0, 1, PG_PLAY, .38f, o_nbtn); oflat();
    SPR(O_PLAYDX, 0, 1, PG_PLAY, .39f, -1);
    SPR(O_STAT, 0, 1, PG_PLAY, .42f, -1);
    o_chg = IT(O_CHG, 0, 1, PG_PLAY, K_GLASS, .44f, -1); og(13, .7f, .35f, .22f); sc_c->psc = 1.07f; sc_c->sc0 = .8f; sc_c->rise = 0;
    SPR(O_CHGLBL, 0, 1, PG_PLAY, .47f, o_chg); oflat();
    IT(O_DLBG, 0, 1, PG_PLAY, K_SOLID, .42f, -1); sc_c->rad = 2; oflat();
    IT(O_DLFG, 0, 1, PG_PLAY, K_SOLID, .42f, -1); sc_c->rad = 2; oflat();
    SPR(O_TODAY, 0, 1, PG_PLAY, .46f, -1);
    o_eu = IT(O_EU, 0, 1, PG_PLAY, K_GLASS, .5f, -1); og(22, 1, .38f, .32f); sc_c->psc = 1.02f; sc_c->elas = 1;
    o_on = IT(O_ON, 0, 1, PG_PLAY, K_GLASS, .56f, -1); og(22, 1, .38f, .32f); sc_c->psc = 1.025f; sc_c->elas = 1;
    o_fr = IT(O_FR, 0, 1, PG_PLAY, K_GLASS, .62f, -1); og(22, 1, .38f, .32f); sc_c->psc = 1.025f; sc_c->elas = 1;
    SPR(O_EUTXT, 0, 1, PG_PLAY, .58f, o_eu); sc_c->rise = 4;
    SPR(O_EURING, 0, 1, PG_PLAY, .62f, o_eu); oflat(); sc_c->ring = 1;
    SPR(O_RCD, 0, 1, PG_PLAY, .6f, o_eu); sc_c->nosc = 1; sc_c->rise = 4;
    SPR(O_ONTXT, 0, 1, PG_PLAY, .62f, o_on); sc_c->rise = 4;
    SPR(O_RLOB, 0, 1, PG_PLAY, .66f, o_on); sc_c->nosc = 1; sc_c->rise = 4;
    SPR(O_RINM, 0, 1, PG_PLAY, .68f, o_on); sc_c->nosc = 1; sc_c->rise = 4;
    IT(O_DOT, 0, 1, PG_PLAY, K_SOLID, .62f, o_on); sc_c->rad = 3.5f; oflat();
    IT(O_PULSE, 0, 1, PG_PLAY, K_SOLID, .62f, o_on); oflat();
    SPR(O_FRTXT, 0, 1, PG_PLAY, .68f, o_fr); sc_c->rise = 4;
    /* Patch notes */
    SPR(O_NTITLE, 0, 1, PG_NOTES, .06f, -1);
    o_vchip = IT(O_VCHIP, 0, 1, PG_NOTES, K_GLASS, .1f, -1); og(14, .8f, .3f, .22f); sc_c->psc = 1.06f; sc_c->sc0 = .86f;
    SPR(O_VCHIPLBL, 0, 1, PG_NOTES, .14f, o_vchip); oflat();
    p = IT(O_NCARD, 0, 1, PG_NOTES, K_GLASS, .14f, -1); og(22, 1, .5f, .32f);
    SPR(O_NHEAD, 0, 1, PG_NOTES, .2f, p); oflat();
    SPR(O_NBODY, 0, 1, PG_NOTES, .24f, p); oflat(); sc_c->fe = 30;
    IT(O_NSCROLL, 0, 1, PG_NOTES, K_SOLID, .3f, p); sc_c->rad = 1.75f; oflat();
    /* Servers */
    SPR(O_STITLE, 0, 1, PG_SRV, .06f, -1);
    o_eub = IT(O_EUB, 0, 1, PG_SRV, K_GLASS, .12f, -1); og(24, 1, .38f, .34f); sc_c->psc = 1.02f; sc_c->elas = 1;
    o_nab = IT(O_NAB, 0, 1, PG_SRV, K_GLASS, .18f, -1); og(24, 1, .38f, .34f); sc_c->psc = 1.02f; sc_c->elas = 1;
    o_stb = IT(O_STB, 0, 1, PG_SRV, K_GLASS, .24f, -1); og(24, 1, .38f, .34f); sc_c->psc = 1.015f; sc_c->elas = 1;
    SPR(O_EUBTXT, 0, 1, PG_SRV, .2f, o_eub); sc_c->rise = 4;
    SPR(O_EUBRING, 0, 1, PG_SRV, .24f, o_eub); oflat(); sc_c->ring = 1; sc_c->big = 1;
    SPR(O_RCDB, 0, 1, PG_SRV, .26f, o_eub); sc_c->nosc = 1; sc_c->rise = 4;
    SPR(O_NATXT, 0, 1, PG_SRV, .26f, o_nab); sc_c->rise = 4;
    SPR(O_NARING, 0, 1, PG_SRV, .3f, o_nab); oflat(); sc_c->ring = 1; sc_c->big = 1; sc_c->full = 1;
    SPR(O_STTXT, 0, 1, PG_SRV, .3f, o_stb); sc_c->rise = 4;
    SPR(O_RLOB2, 0, 1, PG_SRV, .32f, o_stb); sc_c->nosc = 1; sc_c->rise = 4;
    SPR(O_RINM2, 0, 1, PG_SRV, .34f, o_stb); sc_c->nosc = 1; sc_c->rise = 4;
    /* Settings */
    SPR(O_SETTITLE, 0, 1, PG_SET, .06f, -1);
    p = IT(O_SEG, 0, 1, PG_SET, K_GLASS, .1f, -1); og(17, .9f, .35f, .25f); sc_c->sc0 = .86f;
    SPR(O_SEGLBL, 0, 1, PG_SET, .14f, p); oflat();
    IT(O_SEGSEL, 0, 3, PG_SET, K_SEL, .16f, p); og(14, .8f, .04f, 0); sc_c->rim = 1.1f; sc_c->sc0 = .8f; sc_c->rise = 0;
    SPR(O_KGEN, 0, 1, PG_GEN, .12f, -1);
    p = IT(O_GC1, 0, 1, PG_GEN, K_GLASS, .14f, -1); og(16, .9f, .5f, .3f);
    SPR(O_GC1TXT, 0, 1, PG_GEN, .2f, p); oflat();
    for (i = 0; i < 2; i++) {  /* language, then graphics API */
        IT(O_LANGBG, i, 1, PG_GEN, K_SOLID, .2f, p); sc_c->rad = 8; oflat();
        SPR(O_LANG, i, 1, PG_GEN, .22f, p); oflat();
        IT(O_LANGSEL, i, 3, PG_GEN, K_SEL, .24f, p); og(7.5f, .8f, .03f, 0); sc_c->sc0 = .8f; sc_c->rise = 0;
    }
    {   float tx[3] = { GCR - 64, GCR - 64, GCR - 64 }, ty[3] = { 254, 310, 0 }, td[3] = { .22f, .24f, .32f }; unsigned tp[3] = { PG_GEN, PG_GEN, PG_GLS }; int tpar[3];
        ty[2] = q_rowcy(6); tpar[0] = tpar[1] = p; tpar[2] = -1;
        for (i = 0; i < 3; i++) { ScTog *t = &sc_tg[i]; t->x = tx[i]; t->cy = ty[i]; t->pg = tp[i]; t->v = sp_mk(0, .36f, .7f); t->g = sp_mk(0, .3f, .8f);
            if (i == 2) continue;
            t->tr = IT(O_TOGTR, i, 1, tp[i], K_SOLID, td[i], tpar[i]); sc_c->rad = 14; oflat();
            t->kn = IT(O_TOGKN, i, 3, tp[i], K_KNOB, td[i] + .04f, tpar[i]); og(0, 1.35f, 0, .28f); oflat(); } }
    SPR(O_KFILES, 0, 1, PG_GEN, .2f, -1);
    p = IT(O_GC2, 0, 1, PG_GEN, K_GLASS, .22f, -1); og(16, .9f, .5f, .3f);
    SPR(O_GC2TXT, 0, 1, PG_GEN, .28f, p); oflat();
    for (i = 0; i < 3; i++) { o_btn[i] = IT(O_BTN, i, 1, PG_GEN, K_GLASS, .3f + i * .02f, p); og(13, .7f, .35f, .22f); sc_c->psc = 1.07f; sc_c->sc0 = .8f; sc_c->rise = 0;
        SPR(O_BTNLBL, i, 1, PG_GEN, .33f + i * .02f, o_btn[i]); oflat(); }
    SPR(O_FOOT, 0, 1, PG_GEN, .34f, -1);
    SPR(O_KSTY, 0, 1, PG_GLS, .12f, -1);
    o_btn[3] = IT(O_BTN, 3, 1, PG_GLS, K_GLASS, .14f, -1); og(13, .7f, .35f, .22f); sc_c->psc = 1.07f; sc_c->sc0 = .8f; sc_c->rise = 0;
    SPR(O_BTNLBL, 3, 1, PG_GLS, .17f, o_btn[3]); oflat();
    p = IT(O_SC, 0, 1, PG_GLS, K_GLASS, .14f, -1); og(16, .9f, .5f, .3f);
    for (i = 0; i < 6; i++) { o_styhl[i] = IT(O_STYHL, i, 1, PG_GLS, K_SOLID, .2f, p); sc_c->rad = 14; oflat(); }
    SPR(O_STYLES, 0, 1, PG_GLS, .2f, p); oflat();
    SPR(O_KGLS, 0, 1, PG_GLS, .18f, -1);
    p = IT(O_GC, 0, 1, PG_GLS, K_GLASS, .2f, -1); og(16, .9f, .5f, .3f);
    SPR(O_GROWS, 0, 1, PG_GLS, .26f, p); oflat();
    {   static const int row[5] = { 0, 1, 2, 3, 5 };
        for (i = 0; i < 5; i++) { ScSl *s = &sc_sl[i]; s->cy = q_rowcy(row[i]); s->g = sp_mk(0, .3f, .8f);
            IT(O_SLTR, i, 1, PG_GLS, K_SOLID, .26f + i * .02f, p); sc_c->rad = 2; oflat();
            IT(O_SLFILL, i, 1, PG_GLS, K_SOLID, .26f + i * .02f, p); sc_c->rad = 2; oflat();
            s->kn = IT(O_SLKN, i, 3, PG_GLS, K_KNOB, .3f + i * .02f, p); og(0, 1.4f, 0, .28f); oflat();
            SPR(O_SLVAL, i, 1, PG_GLS, .3f + i * .02f, p); oflat(); } }
    SPR(O_SWATCH, 0, 1, PG_GLS, .3f, p); oflat();
    {   ScTog *t = &sc_tg[2];
        t->tr = IT(O_TOGTR, 2, 1, PG_GLS, K_SOLID, .32f, p); sc_c->rad = 14; oflat();
        t->kn = IT(O_TOGKN, 2, 3, PG_GLS, K_KNOB, .36f, p); og(0, 1.35f, 0, .28f); oflat(); }
    SPR(O_KWAL, 0, 1, PG_WAL, .12f, -1);                                 /* build 46g: Settings > Wallpaper */
    p = IT(O_WC, 0, 1, PG_WAL, K_GLASS, .14f, -1); og(16, .9f, .5f, .3f);
    for (i = 0; i < WP_N; i++) { o_walhl[i] = IT(O_WALHL, i, 1, PG_WAL, K_SOLID, .2f + i * .02f, p); sc_c->rad = 14; oflat(); }
    for (i = 0; i < WP_N; i++) { SPR(O_WALPIC, i, 1, PG_WAL, .2f + i * .02f, p); oflat(); sc_c->wpv = 1; }
    /* the Discord menu, the toast */
    IT(O_MENU, 0, 3, 0, K_GLASS, .3f, -1); og(10, 1.15f, 1, .45f); sc_c->grp = 1; oflat();
    IT(O_MENU2, 0, 3, 0, K_GLASS, .3f, -1); sc_c->rad = 10; sc_c->grp = 1; sc_c->sec = 1; oflat();
    for (i = 0; i < 2; i++) { o_mhl[i] = IT(O_MHL, i, 3, 0, K_SOLID, .3f, -1); sc_c->rad = 12; oflat(); }
    SPR(O_MKICK, 0, 3, 0, .3f, -1); oflat();
    for (i = 0; i < 2; i++) { SPR(O_MROW, i, 3, 0, .3f, -1); oflat(); }
    p = IT(O_TOAST, 0, 3, 0, K_GLASS, 0, -1); og(18, 1.1f, .6f, .42f); oflat();
    SPR(O_TOASTLBL, 0, 3, 0, 0, p); oflat();
}

/* ---- where each thing is (the 960 x 600 layout of the concept) */
#define R4(a, b, c, d) do { r[0] = (a); r[1] = (b); r[2] = (c); r[3] = (d); } while (0)
static void ob_rect(const ScObj *o, float *r) {
    switch (o->id) {
    case O_SBG: R4(8, 8, 192, 584); break;
    case O_ROWHL: R4(16, 108 + o->sub * 36.f, 168, 32); break;
    case O_DISCHL: case O_DISC: R4(16, 484, 168, 32); break;
    case O_SBGLOW: R4(-8, 24, 92, 92); break;
    case O_TL: R4(16, 18, 62, 16); break;
    case O_LOGO: R4(16, 48, 180, 44); break;
    case O_NAV: R4(16, 108, 168, 140); break;
    case O_STEAM: R4(16, 526, 176, 58); break;
    case O_DROP: { float q = fminf(fabsf(sp_drop.v) / 900, 1), hh = 32 + q * 8, ww = 168 + q * 6, cy = sp_drop.x + 16; R4(100 - ww / 2, cy - hh / 2, ww, hh); } break;
    case O_HEROGLOW: R4(GCR - 190, -8, 260, 260); break;
    case O_HEROIC: case O_HEROICO: R4(GCR - 120, 62, 120, 120); break;
    case O_HERO: R4(GCL - 24, 70, 608, 80); break;      /* (room round the title for its glow, same middle) */
    case O_PLAY: R4(GCL, 151, sp_playW.x, 44); break;
    case O_PLAYLBL: R4(GCL + sp_playW.x / 2 - 160, 151, 320, 44); break;
    case O_NBTN: R4(GCL + sp_playW.x + 12, 151, sp_notesW.x, 44); break;
    case O_NBTNLBL: R4(GCL + sp_playW.x + 12, 151, 212, 44); break;
    case O_PLAYDX: R4(GCL, 205, 252, 38); break;
    case O_STAT: R4(GCL, 249, 708, 20); break;
    case O_CHG: case O_CHGLBL: R4(GCR - 84, 246, 84, 26); break;
    case O_DLBG: R4(GCL, 273, 708, 4); break;
    case O_DLFG: R4(GCL, 273, fmaxf(4, 708 * sp_dlP.x), 4); break;
    case O_TODAY: R4(GCL, 282, 300, 28); break;
    case O_EU: case O_EUTXT: R4(GCL, GY0, 324, 256); break;
    case O_ON: case O_ONTXT: R4(GCL + 336, GY0, 180, 256); break;
    case O_FR: case O_FRTXT: R4(GCL + 528, GY0, 180, 256); break;
    case O_EURING: R4(GCL + 20, GY0 + 58, 128, 128); break;
    case O_RCD: R4(GCL + 168, GY0 + 86, 150, 44); break;
    case O_RLOB: R4(GCL + 346, GY0 + 90, 80, 44); break;
    case O_RINM: R4(GCL + 426, GY0 + 90, 80, 44); break;
    case O_DOT: R4(GCL + 354, GY0 + 25, 7, 7); break;
    case O_PULSE: { float s = 7 + 12 * q_ph(); R4(GCL + 357.5f - s / 2, GY0 + 28.5f - s / 2, s, s); } break;
    case O_NTITLE: case O_STITLE: R4(GCL, 44, 400, 44); break;
    case O_VCHIP: case O_VCHIPLBL: R4(GCR - 106, 56, 106, 28); break;
    case O_NCARD: R4(GCL, 98, 708, 478); break;
    case O_NHEAD: R4(GCL, 98, 708, 50); break;
    case O_NBODY: R4(GCL + 24, 158 - sp_scr.x, 660, nt_H); break;
    case O_NSCROLL: { float mx = fmaxf(1, nt_H - 410), len = fmaxf(40, 410 * 410 / fmaxf(nt_H, 1)), y = 158 + q_c1(sp_scr.x / mx) * (410 - len); R4(GCR - 11, y, 3.5f, len); } break;
    case O_EUB: case O_EUBTXT: R4(GCL, 98, 348, 318); break;
    case O_NAB: case O_NATXT: R4(GCL + 360, 98, 348, 318); break;
    case O_STB: case O_STTXT: R4(GCL, 428, 708, 148); break;
    case O_EUBRING: R4(GCL + 88, 120, 172, 172); break;
    case O_RCDB: R4(GCL + 64, 330, 220, 46); break;
    case O_NARING: R4(GCL + 448, 120, 172, 172); break;
    case O_RLOB2: R4(GCL + 24, 484, 180, 50); break;
    case O_RINM2: R4(GCL + 260, 484, 180, 50); break;
    case O_SETTITLE: R4(GCL, 44, 300, 44); break;
    case O_SEG: case O_SEGLBL: R4(GCR - 312, 52, 312, 34); break;
    case O_SEGSEL: { float q = fminf(fabsf(sp_seg.v) / 600, 1) * 14; R4(sp_seg.x - q / 2, 55, 102 + q, 28); } break;
    case O_KGEN: case O_KSTY: case O_KWAL: R4(GCL + 16, 96, 400, 16); break;
    case O_GC1: case O_GC1TXT: R4(GCL, 114, 708, 224); break;
    case O_LANGBG: case O_LANG: R4(GCR - 204, 128 + 56 * o->sub, 188, 28); break;
    case O_LANGSEL: { const Sp *pos = o->sub ? &sp_dx : &sp_lang;
        float q = fminf(fabsf(pos->v) / 500, 1) * 10;
        R4(pos->x + 2 - q / 2, 130 + 56 * o->sub, 90 + q, 24); } break;
    case O_TOGTR: { const ScTog *t = &sc_tg[o->sub]; R4(t->x, t->cy - 14, 48, 28); } break;
    case O_TOGKN: { const ScTog *t = &sc_tg[o->sub]; float gk = t->g.x, sz = 24 + gk * 12, st = fminf(fabsf(t->v.v) * 5, 8), kx = t->x + 14 + q_cl(t->v.x, -.1f, 1.1f) * 20;
        R4(kx - sz / 2 - st / 2, t->cy - sz / 2, sz + st, sz); } break;
    case O_KFILES: R4(GCL + 16, 358, 400, 16); break;
    case O_GC2: case O_GC2TXT: R4(GCL, 376, 708, 168); break;
    case O_BTN: case O_BTNLBL: if (o->sub == 3) R4(GCR - 84, 88, 84, 26); else R4(GCR - 104, 390 + o->sub * 56.f, 88, 28); break;
    case O_FOOT: R4(GCL + 16, 556, 690, 16); break;
    case O_SC: case O_STYLES: R4(GCL, 118, 708, 104); break;
    case O_STYHL: R4(GCL + o->sub * 118.f + 8, 126, 102, 88); break;
    case O_KGLS: R4(GCL + 16, 236, 400, 16); break;
    case O_GC: case O_GROWS: R4(GCL, 254, 708, 322); break;
    case O_SLTR: R4(GCR - 276, sc_sl[o->sub].cy - 2, 210, 4); break;
    case O_SLFILL: R4(GCR - 276, sc_sl[o->sub].cy - 2, fmaxf(4, 210 * q_slv(o->sub)), 4); break;
    case O_SLKN: { const ScSl *s = &sc_sl[o->sub]; float gk = s->g.x, w = 30 + gk * 16, hh = 20 + gk * 12, cx = GCR - 276 + q_slv(o->sub) * 210; R4(cx - w / 2, s->cy - hh / 2, w, hh); } break;
    case O_SLVAL: R4(GCR - 58, sc_sl[o->sub].cy - 10, 42, 20); break;
    case O_SWATCH: R4(GCR - 224, q_rowcy(4) - 14, 208, 28); break;
    case O_WC: R4(GCL, 118, 708, 458); break;
    case O_WALHL: case O_WALPIC: R4(GCL + (o->sub % 3) * 236.f + 6, 126 + (o->sub / 3) * 149.f, 224, 144); break;
    case O_MENU: { float m = sp_menu.x; R4(q_lp(16, 212, m), q_lp(484, 374, m), q_lp(168, 256, m), q_lp(32, 154, m)); } break;
    case O_MENU2: { float s = 1 - q_ss(0, .75f, sp_menu.x); R4(100 - 84 * s, 500 - 16 * s, 168 * s, 32 * s); } break;
    case O_MHL: case O_MROW: R4(220, 408 + o->sub * 56.f, 240, 52); break;
    case O_MKICK: R4(212, 374, 256, 34); break;
    case O_TOAST: { float a = q_c1(sp_toast.x), w = sc_toastW * (.86f + .14f * a); R4(584 - w / 2, 540 + (1 - sp_toast.x) * 24, w, 36); } break;
    case O_TOASTLBL: R4(584 - sc_toastW / 2, 540 + (1 - sp_toast.x) * 24, sc_toastW, 36); break;
    default: R4(0, 0, 1, 1); break;
    }
}
static int ob_vis(const ScObj *o) {
    float m = sp_menu.x;
    switch (o->id) {
    case O_MENU: return m > .002f || sp_menu.t > 0;
    case O_MENU2: return m > .002f && m < .75f;
    case O_MHL: case O_MKICK: case O_MROW: return m > .5f;
    case O_TOAST: return sp_toast.x > .003f || sp_toast.t > 0;
    case O_TOASTLBL: return sp_toast.x > .003f;
    case O_RCD: case O_RCDB: return !sc_odd;
    case O_VCHIP: case O_VCHIPLBL: return sc_v.ver != 0;
    case O_CHG: case O_CHGLBL: return sc_v.mode == 2;
    case O_PULSE: return sc_v.on;
    }
    return 1;
}
#define T4(a, b, c, d) do { t[0] = (a); t[1] = (b); t[2] = (c); t[3] = (d); } while (0)
static void ob_tint(const ScObj *o, float *t) {
    t[0] = t[1] = t[2] = t[3] = 0;
    switch (o->id) {
    case O_ROWHL: T4(1, 1, 1, .07f * o->hv); break;
    case O_DISCHL: T4(1, 1, 1, .07f * fmaxf(o->hv, q_c1(sp_menu.x))); break;
    case O_PLAY:
        if ((ph_style() || g_wall >= WALL_OBSIDIAN)) {
            if (sd_go && sd_live) { uint32_t c=action_rgb(); T4((c>>16)/255.f, ((c>>8)&255)/255.f, (c&255)/255.f, 1); }
            else T4(.19f, .19f, .215f, 1);
        } else if (!(sd_go && sd_live)) T4(.62f, .62f, .66f, .45f);
        break;
    case O_DROP: if (liquid_on()) { uint32_t c = action_rgb(); T4((c>>16)/255.f, ((c>>8)&255)/255.f, (c&255)/255.f, .38f); } break;
    case O_SBG: case O_EU: case O_ON: case O_FR: case O_NBTN:
    case O_NCARD: case O_EUB: case O_NAB: case O_STB:
    case O_GC1: case O_GC2: case O_GC: case O_SC: case O_WC: case O_SEG:
        if (liquid_on()) T4(.12f,.14f,.19f, o->id == O_SBG ? .18f : .26f);
        else if ((ph_style() || g_wall >= WALL_OBSIDIAN)) T4(.26f, .27f, .30f, o->id == O_SBG ? .32f : .42f);
        break;
    case O_DLBG: T4(1, 1, 1, .14f * sp_dlA.x); break;
    case O_DLFG: if ((ph_style() || g_wall >= WALL_OBSIDIAN)) { uint32_t c=action_rgb(); T4((c>>16)/255.f, ((c>>8)&255)/255.f, (c&255)/255.f, sp_dlA.x); } else T4(.04f, .52f, 1, sp_dlA.x); break;
    case O_DOT: if (sc_v.on) T4(.19f, .82f, .35f, 1); else if (sc_v.conn) T4(.56f, .56f, .58f, 1); else T4(1, .27f, .23f, 1); break;
    case O_PULSE: T4(.19f, .82f, .35f, .5f * (1 - q_ph())); break;
    case O_NSCROLL: T4(1, 1, 1, .42f * q_ss(1.4f, .9f, (float)(sc_clk - sc_wheel_t))); break;
    case O_LANGBG: T4(.46f, .46f, .5f, .3f); break;
    case O_TOGTR: { float k = q_c1(sc_tg[o->sub].v.x); T4(q_lp(.2235f, .1882f, k), q_lp(.2235f, .8196f, k), q_lp(.2392f, .3451f, k), 1); } break;
    case O_BTN: if (o->sub == 2) T4(1, .27f, .23f, .32f); break;
    case O_STYHL: case O_WALHL: T4(1, 1, 1, .06f * o->hv + .03f * o->pr.x); break;
    case O_SLTR: T4(1, 1, 1, .16f); break;
    case O_SLFILL: T4(1, 1, 1, q_slen(o->sub) ? .92f : .3f); break;
    case O_MENU: T4(.05f, .05f, .07f, .3f); break;
    case O_MHL: T4(1, 1, 1, (.075f * o->hv + .05f * o->pr.x) * q_ss(.8f, 1, sp_menu.x)); break;
    }
}
static float ob_alpha(const ScObj *o) {
    switch (o->id) {
    case O_MENU: return q_ss(0, .1f, sp_menu.x);
    case O_TOAST: return q_c1(sp_toast.x * 1.4f);
    case O_SLKN: return q_slen(o->sub) ? 1 : .55f;
    case O_CHG: return sc_v.can_change ? 1 : .55f;
    case O_BTN: return q_btn_en(o->sub) ? 1 : .55f;
    }
    return 1;
}
static float ob_radius(const ScObj *o) {
    switch (o->id) {
    case O_DROP: return 10 + fminf(fabsf(sp_drop.v) / 900, 1) * 4;
    case O_MENU: return q_lp(10, 20, q_c1(sp_menu.x));
    case O_PULSE: return (7 + 12 * q_ph()) / 2;
    case O_TOGKN: return (24 + sc_tg[o->sub].g.x * 12) / 2;
    case O_SLKN: return (20 + sc_sl[o->sub].g.x * 12) / 2;
    }
    return o->rad;
}
static float ob_mag(const ScObj *o) {
    switch (o->id) {
    case O_DROP: return 1 + fminf(fabsf(sp_drop.v) / 1500, .22f);
    case O_SEGSEL: return 1 + fminf(fabsf(sp_seg.v) / 1400, .2f);
    case O_LANGSEL: return 1 + fminf(fabsf(o->sub ? sp_dx.v : sp_lang.v) / 1400, .18f);
    case O_TOGKN: return 1 + .3f * q_c1(sc_tg[o->sub].g.x);
    case O_SLKN: return 1 + .35f * q_c1(sc_sl[o->sub].g.x);
    }
    return 1;
}
static float ob_kg(const ScObj *o) { return o->id == O_TOGKN ? q_c1(sc_tg[o->sub].g.x) : o->id == O_SLKN ? q_c1(sc_sl[o->sub].g.x) : 0; }
static float ob_op(const ScObj *o) {
    switch (o->id) {
    case O_SBGLOW: { if ((ph_style() || g_wall >= WALL_OBSIDIAN)) return .18f; float b = expf(-fmaxf(0, (float)(sc_clk - sc_introT) - .3f) * 2.2f); return q_cl(.55f + .16f * sinf((float)sc_ambq * 1.7f) + .9f * b, 0, 1.6f); }
    case O_HEROGLOW: { if ((ph_style() || g_wall >= WALL_OBSIDIAN)) return .34f; float b = expf(-fmaxf(0, (float)(sc_clk - sc_introT) - .5f) * 2); return q_cl(.62f + .2f * sinf((float)sc_ambq * 1.5f) + .8f * b, 0, 1.5f); }
    case O_MKICK: case O_MROW: return q_ss(.55f, 1, sp_menu.x);
    case O_TOASTLBL: return q_ss(.3f, 1, sp_toast.x);
    }
    return 1;
}
static float ob_lod(const ScObj *o) { return o->id == O_MKICK || o->id == O_MROW ? (1 - q_ss(.55f, 1, sp_menu.x)) * 2.2f : 0; }
static int ob_on(const ScObj *o) { return !o->pg || ((o->pg >> sc_page) & 1u); }

typedef struct { float cx, cy, sc, a; } XF;
static XF ob_xf(const ScObj *o) {
    float r[4], a = o->ap.x, ac = q_c1(a); int out = o->want == 0; XF X;
    ob_rect(o, r);
    X.sc = (o->nosc ? 1 : (out ? .97f + .03f * ac : o->sc0 + (1 - o->sc0) * a)) * (o->spr ? 1 : o->s.x);
    X.cx = r[0] + r[2] / 2 + o->ox * (1 - ac) + (o->spr ? 0 : o->dx.x);
    X.cy = r[1] + r[3] / 2 + (out ? 0 : (1 - ac) * o->rise) + (o->spr ? 0 : o->dy.x); X.a = ac;
    if (o->par >= 0) { const ScObj *p = &sc_o[o->par]; XF P = ob_xf(p); float pr[4]; ob_rect(p, pr);
        X.cx = P.cx + (X.cx - (pr[0] + pr[2] / 2)) * P.sc; X.cy = P.cy + (X.cy - (pr[1] + pr[3] / 2)) * P.sc; X.sc *= P.sc; X.a *= P.a; }
    return X;
}

/* ---- drawing helpers (the concept's canvas helpers) */
static void dg_kick(const wchar_t *s, float x, float y, float mw, int al) { dg_tx(s, x, y, 650, 11, C_S, al, .55f, mw); }
static void dg_hair(float x0, float y, float x1) { GgB b = gb_s(C_W(.09f)); dg_re(x0, y, x1 - x0, 1, &b); }
static void dg_chip(float right, float y, const wchar_t *s, uint32_t col) {
    float w = MEAS(gw_w(s, 700, 10.5f, .5f)) + 16; GgB b = gb_s(gc(col, .18f));
    dg_rr(right - w, y, w, 19, 9.5f, &b); dg_tx(s, right - 8, y + 13.4f, 700, 10.5f, gc_mix(col, 0xFFFFFF, .25f, 1), 2, .5f, 0);
}
static void dg_avatar(float cx, float cy, float r, uint32_t a, uint32_t b, const wchar_t *ini) {
    GgB g = gb_v(cy - r, cy + r, gc(a, 1), gc(b, 1)), s = gb_s(C_W(.22f));
    dg_ci(cx, cy, r, &g); dg_cis(cx, cy, r, 1, &s); dg_tx(ini, cx, cy + r * .3f, 650, r * .82f, C_W(1), 1, 0, 0);
}
static void dg_icon(int k, float x, float y, float sz, GgC col, float lw, int fill) { GgB b = gb_s(col); if (k >= 0 && k < GI_N) dg_geo(k + 10, gi_geo[k], x - sz / 2, y - sz / 2, sz / 24, fill ? 0 : lw, &b); }
static void dg_glyph(int k, float cx, float cy, float sz, GgC col, const float *ko, GgC k0, GgC k1) {
    float s = sz / 24, ox = cx - sz / 2, oy = cy - sz / 2; GgB f = gb_s(col), c = ko ? gb_v((ko[0] - oy) / s, (ko[1] - oy) / s, k0, k1) : gb_s(gc(0, 0));
    static const float Y[3] = { 4.3f, 10, 15.7f };
    switch (k) {
    case GL_PLAY: dg_geo(GL_PLAY, gl_play, ox, oy, s, 0, &f); break;
    case GL_DOC: dg_geo(GL_DOC, gl_doc, ox, oy, s, 0, &f); if (ko) { dg_geo(GL_DOC + 10, gl_doc1, ox, oy, s, 1.45f, &c); dg_geo(GL_DOC + 20, gl_doc2, ox, oy, s, 1.75f, &c); } break;
    case GL_SERVERS: dg_tf(ox, oy, s); for (int i = 0; i < 3; i++) dg_rr(3.4f, Y[i], 17.2f, 4.1f, 1.6f, &f);
        if (ko) for (int i = 0; i < 3; i++) { dg_ci(6.5f, Y[i] + 2.05f, 1.1f, &c); dg_ln(10.4f, Y[i] + 2.05f, 17.3f, Y[i] + 2.05f, 1.3f, &c); }
        dg_tf0(); break;
    case GL_GEAR: dg_geo(GL_GEAR, gl_gear, ox, oy, s, 0, &f); if (ko) { dg_tf(ox, oy, s); dg_ci(12, 12, 3.5f, &c); dg_tf0(); } break;
    }
}
static void dg_tile(float x, float y, float sz, uint32_t bg, int k) {
    GgC c0 = gc_mix(bg, 0xFFFFFF, .18f, 1), c1 = gc(bg, 1); GgB g = gb_v(y, y + sz, c0, c1), s = gb_s(C_W(.2f)); float ko[2]; ko[0] = y; ko[1] = y + sz;
    dg_rr(x, y, sz, sz, sz * .27f, &g); dg_rrs(x + .4f, y + .4f, sz - .8f, sz - .8f, sz * .27f - .4f, .8f, &s);
    if (k >= GL_PLAY) dg_glyph(k, x + sz / 2, y + sz / 2, sz * .66f, C_W(1), ko, c0, c1);
    else dg_icon(k, x + sz / 2, y + sz / 2, sz * .64f, C_W(1), 2.1f, k == GI_BOLT || k == GI_CURSOR);
}
static void dg_orb(float cx, float cy, float r, uint32_t col, float frost) {
    GgB g = gb_r(cx, cy, r, -r * .35f, -r * .45f, gc_mix(col, 0xFFFFFF, .65f, .95f), .55f, gc(col, .55f + .3f * frost), gc_mix(col, 0, .35f, .85f));
    GgB s = gb_s(C_W(.35f)), hl = gb_s(C_W(.55f)), a = gb_s(C_W(.32f));
    dg_ci(cx, cy, r, &g); dg_cis(cx, cy, r, 1, &s); dg_el(cx - r * .25f, cy - r * .5f, r * .45f, r * .2f, -.4f, &hl); dg_arc(cx, cy, r * .74f, .18f * GPI, .82f * GPI, r * .13f, &a);
}
static void dg_rowtxt(float y, float h, uint32_t bg, int ic, const wchar_t *t, const wchar_t *sub, float mw) {
    int n = sub && *sub ? (dg_sig ? 2 : gw_lines(sub, 450, 12, mw)) : 0; float top;
    if (n > 2) n = 2; top = y + (h - (18 + n * 15)) / 2;
    dg_tile(16, y + (h - 26) / 2, 26, bg, ic); dg_tx(t, 54, top + 13.5f, 550, 13.5f, C_W(1), 0, 0, mw);
    if (n) dg_txw(sub, 54, top + 30, 450, 12, C_S, mw, 15, 2, 0);
}

/* ---- numbers that roll when they change */
static void ro_set(ScRoll *R, const wchar_t *s) {
    int n = (int)wcslen(s), i; if (n > 19) n = 19;
    if (n == R->n && !wcsncmp(R->s, s, (size_t)n)) return;
    if (n != R->n || !g_motion) for (i = 0; i < n; i++) { R->cl[i].c = s[i]; R->cl[i].o = 0; R->cl[i].p = sp_mk(1, .46f, .78f); }
    else for (i = 0; i < n; i++) if (R->cl[i].c != s[i]) { R->cl[i].o = R->cl[i].c; R->cl[i].c = s[i]; R->cl[i].p = sp_mk(0, .46f, .78f); R->cl[i].p.t = 1; }
    R->n = n; wcsncpy(R->s, s, (size_t)n); R->s[n] = 0;
}
static float ro_dw(float wgt, float sz) {
    static float kw[4], ks[4], kd[4]; static int kn; float d = 0; wchar_t c[2] = { 0, 0 };
    for (int i = 0; i < kn; i++) if (kw[i] == wgt && ks[i] == sz) return kd[i];
    for (int k = 0; k < 10; k++) { c[0] = (wchar_t)(L'0' + k); d = fmaxf(d, gw_w(c, wgt, sz, 0)); }
    if (kn < 4 && d > 0) { kw[kn] = wgt; ks[kn] = sz; kd[kn++] = d; }
    return d;
}
static void ro_draw(const ScRoll *R, float w, float h, GgC col) {
    float cw[20], tot = 0, x, base = h * .5f + R->sz * .36f, dw; int i;
    if (dg_sig) { dg_hi(40); for (i = 0; i < R->n; i++) { dg_hi(R->cl[i].c); dg_hi(R->cl[i].o); dg_hf(R->cl[i].o ? R->cl[i].p.x : 1); } dg_hf(w); dg_hf(h); dg_hc(col); return; }
    dw = ro_dw(R->w, R->sz);
    for (i = 0; i < R->n; i++) { wchar_t s1[2] = { R->cl[i].c, 0 }; cw[i] = iswdigit(s1[0]) ? dw * .96f : gw_w(s1, R->w, R->sz, 0) + 1; tot += cw[i]; }
    x = R->al == 1 ? (w - tot) / 2 : R->al == 2 ? w - tot : 0;
    for (i = 0; i < R->n; i++) { const RCell *c = &R->cl[i]; wchar_t s1[2] = { c->c, 0 };
        if (c->o) { float p = q_cl(c->p.x, 0, 1.15f), d = R->sz * .95f; wchar_t s0[2] = { c->o, 0 }; GgC c0 = col, c1 = col; c0.a *= q_c1(1 - p); c1.a *= q_c1(p);
            dg_clip(x - 3, 0, cw[i] + 6, h); dg_tx(s0, x + cw[i] / 2, base - p * d, R->w, R->sz, c0, 1, 0, 0); dg_tx(s1, x + cw[i] / 2, base + (1 - p) * d, R->w, R->sz, c1, 1, 0, 0); dg_unclip(); }
        else dg_tx(s1, x + cw[i] / 2, base, R->w, R->sz, col, 1, 0, 0);
        x += cw[i]; }
}

/* ---- the clock rings: the face's marks and hours by Direct2D, the arc, its glow and the knob by the ring shader */
static float ring_width(const ScObj *o) {
    if ((ph_style() || g_wall >= WALL_OBSIDIAN)) return o->big ? 13.f : 11.f;
    return o->big ? 18.f : 15.f;
}
static void ring_params(const ScObj *o, float S, float *p) {
    float sw = ring_width(o), R = S / 2 - sw / 2 - 4, prog = o->sw.x, h0 = o->full ? 0 : sc_e.hopen, h1 = o->full ? 24 : sc_e.hclose, span;
    uint32_t col = o->full ? (sc_v.on ? 0x30D158 : sc_v.conn ? 0x8E8E93 : 0xFF453A) : (sc_e.up ? 0x30D158 : 0xFF453A);
    span = o->full ? 24 : fmodf(fmodf(h1 - h0, 24) + 24, 24); if (span <= 0) span = 24;
    p[0] = S; p[1] = R; p[2] = sw; p[3] = h0 / 24 * 2 * GPI - GPI / 2; p[4] = span / 24 * 2 * GPI * q_cl(prog, 0, 1.02f);
    p[5] = sc_e.hnow / 24 * 2 * GPI - GPI / 2; p[6] = q_ss(.9f, 1, prog); p[7] = (float)col;
}

/* ---- the patch notes: read once each time they change, laid out like the concept's notes */
static void nt_parse(void) {
    wchar_t *b = NULL, *p; size_t n; float y = 4; int first = 1, blank = 0, head = 0;
    EnterCriticalSection(&g_cs);
    {   const wchar_t *s = g_notes ? g_notes : L""; n = wcslen(s); b = (wchar_t *)malloc((n + 1) * sizeof *b); if (b) memcpy(b, s, (n + 1) * sizeof *b); nt_src = g_notes; nt_len = n; }
    LeaveCriticalSection(&g_cs);
    free(nt_buf); nt_buf = b; nt_n = 0; nt_gen++;
    for (int k = 0; k < 64; k++) { nt_c[k].sig = 0; nt_c[k].wtry = 0; }
    sd_hero[0] = 0;
    if (b) for (p = b; *p && nt_n < 600; ) {
        wchar_t *e = p, *nx, *t; size_t L; int bullet; NPara *q = &nt_p[nt_n];
        while (*e && *e != L'\r' && *e != L'\n') e++;
        nx = e; if (*nx == L'\r') nx++; if (*nx == L'\n') nx++;
        *e = 0; t = p; p = nx;
        while (*t == L' ' || *t == L'\t') t++;
        L = wcslen(t); while (L && (t[L - 1] == L' ' || t[L - 1] == L'\t')) t[--L] = 0;
        if (!L) { blank = 1; head = 0; continue; }
        if (!sd_hero[0]) { wcsncpy(sd_hero, t, 199); sd_hero[199] = 0; }
        bullet = (t[0] == L'-' || t[0] == L'*' || t[0] == 0x2022) && t[1] == L' ';
        if (first || (!bullet && blank && L <= 70 && t[L - 1] != L'.')) { if (!first) y += 24; q->kind = 0; q->t = t; q->y = y; q->lines = 1; y += 34; head = 1; }
        else if (head && !bullet && L <= 40 && wcspbrk(t, L"0123456789")) { q->kind = 1; q->t = t; q->y = y - 34; q->lines = 1; y = q->y + 58; head = 0; }
        else { if (bullet) { t += 2; while (*t == L' ') t++; } q->kind = (short)(bullet ? 2 : 3); q->t = t; q->y = y;
            q->lines = (short)gw_lines(t, 420, 13.5f, bullet ? 612.f : 630.f); if (q->lines < 1) q->lines = 1; y += q->lines * 21 + 7; head = 0; }
        first = 0; blank = 0; nt_n++;
    }
    nt_H = nt_n ? y + 8 : 418; if (nt_H < 60) nt_H = 60;
    if (!sd_hero[0]) wcscpy(sd_hero, L"Pro Soccer Online");
}
static void nt_draw(float y0, float y1) {
    if (sc_v.empty || !nt_n) {
        dg_tx(TR(sc_v.loading ? L"Loading..." : L"No patch notes yet"), 330, 190, 500, 14, C_S, 1, 0, 600);
        if (!sc_v.loading) dg_tx(TR(L"They show up here with the next update."), 330, 214, 450, 12, C_T, 1, 0, 600);
        return; }
    for (int i = 0; i < nt_n; i++) { const NPara *q = &nt_p[i]; float bot = q->y + (q->kind >= 2 ? q->lines * 21 + 7 : 60.f);
        if (bot < y0 - 30 || q->y > y1 + 30) continue;
        if (q->kind == 0) dg_tx(q->t, 0, q->y + 20, 650, 17, C_W(1), 0, -.25f, 660);
        else if (q->kind == 1) dg_tx(q->t, 0, q->y + 40, 450, 12, C_S, 0, 0, 660);
        else if (q->kind == 2) { GgB d = gb_s(C_W(.85f)); dg_ci(5, q->y + 9, 2.2f, &d); dg_txw(q->t, 18, q->y + 14, 420, 13.5f, C_W(.86f), 612, 21, 0, 0); }
        else dg_txw(q->t, 0, q->y + 14, 420, 13.5f, C_W(.86f), 630, 21, 0, 0); }
}

/* ---- what each picture shows */
typedef struct { float r[4]; int it, act, arg; } ScHit;
enum { HA_NONE, HA_TLC, HA_TLM, HA_TLX, HA_NAV, HA_DISC, HA_MROW, HA_ABS, HA_CARD, HA_PLAY, HA_EDITION, HA_CHG, HA_SEG, HA_BTN, HA_TOG, HA_LANG, HA_DX, HA_STY, HA_SL, HA_TINT, HA_WAL };
static float sc_mx = -999, sc_my = -999, sc_dx0, sc_dy0; static int sc_acting, sc_moved, sc_navdrag; static ScHit sc_act;
static void ob_paint(ScObj *o, float w, float h) {
    wchar_t t[400];
    switch (o->id) {
    case O_SBGLOW: case O_HEROGLOW: { int hg = o->id == O_HEROGLOW; GgB b = gb_r(w / 2, h / 2, w / 2, 0, 0, C_W(.42f), hg ? .32f : .35f, hg ? gc((ph_style() || g_wall >= WALL_OBSIDIAN) ? 0xE1E6EF : 0xA0C3FF, .16f) : C_W(.15f), C_W(0)); dg_re(0, 0, w, h, &b); } break;
    case O_TL: { static const uint32_t cc[3] = { 0xFF5F57, 0xFEBC2E, 0x4A4A4E }, gg[3] = { 0x8A1F17, 0x8F5A00, 0 };
        for (int i = 0; i < 3; i++) { float x = 6 + i * 20.f; GgB f = gb_s(gc(cc[i], 1)), s = gb_s(gc(0, .28f)); dg_ci(x, 8, 6, &f); dg_cis(x, 8, 6, .6f, &s);
            if (sc_tlhov && gg[i]) { GgB g = gb_s(gc(gg[i], 1)); if (!i) { dg_ln(x - 2.3f, 5.7f, x + 2.3f, 10.3f, 1.25f, &g); dg_ln(x + 2.3f, 5.7f, x - 2.3f, 10.3f, 1.25f, &g); } else dg_ln(x - 2.8f, 8, x + 2.8f, 8, 1.25f, &g); } } } break;
    case O_LOGO: { GgB s = gb_s(C_W(.3f)); if (ph_style() && ph_icon) dg_img(&ph_icon, 3, 3, 38, 38, 0);
        else { dg_img(&gg_icon, 4, 4, 36, 36, 0); dg_cis(22, 22, 17.6f, 1, &s); }
        dg_tx(ph_style() ? L"PSO Phoenix" : L"PSO UE4", 50, 21, 650, 14, C_W(1), 0, -.15f, 0); dg_tx(TR(L"Launcher"), 50, 37.5f, 500, 11.5f, C_S, 0, 0, 0); } break;
    case O_NAV: { static const wchar_t *nm[4] = { L"Play", L"Patch notes", L"Servers", L"Settings" }; static const uint32_t col[4] = { 0x0A84FF, 0xFF9F0A, 0x30D158, 0x8E8E93 };
        for (int i = 0; i < 4; i++) { float y = i * 36.f; int selected = i == (g_settings ? 3 : g_page);
            GgC ink = C_W(1);
            if ((ph_style() || g_wall >= WALL_OBSIDIAN)) {
                float ko[2] = { y+5, y+27 };
                GgC cut = gc(0x202126, 1);
                ink = selected ? C_W(1) : C_W(.78f);
                dg_glyph(GL_PLAY+i, 18, y+16, 18, ink, ko, cut, cut);
            } else dg_tile(7, y+5, 22, col[i], GL_PLAY+i);
            dg_tx(TR(nm[i]), 36, y + 20.6f, 500, 13, ink, 0, 0, 126); } } break;
    case O_DISC: { float m = q_c1(sp_menu.x); GgB g = gb_v(5, 27, gc(0x7480FF, 1), gc(0x5865F2, 1)), wt = gb_s(C_W((ph_style() || g_wall >= WALL_OBSIDIAN) ? .78f : 1));
        if ((!ph_style() && g_wall < WALL_OBSIDIAN)) dg_rr(7, 5, 22, 22, 6.5f, &g);
        dg_geo(1, gl_dc, 18, 16.3f, (ph_style() || g_wall >= WALL_OBSIDIAN) ? 16 : 14, 0, &wt);
        dg_tx(L"Discord", 36, 20.6f, 500, 13, C_W(1), 0, 0, 0); dg_icon(GI_CHEV, 152 + 2 * m, 16, 12, gc(0xEBEBF5, .38f + .6f * m), 2.2f, 0); } break;
    case O_STEAM: { int run = sc_v.st == ST_RUNNING; uint32_t sc = !sc_v.steam ? 0x6E6E73 : run ? 0x8FBF4A : 0x5DB8D6; GgB ln = gb_s(C_W(.08f)), d1 = gb_s(gc(0x16171B, 1)), d2 = gb_s(gc(sc, 1));
        dg_re(6, 0, 162, 1, &ln);
        if (sc_v.steam && g_avatar) { GgB s = gb_s(C_W(.22f)); dg_img(&g_avatar, 6, 16, 32, 32, 16); dg_cis(22, 32, 16, 1, &s); }
        else { wchar_t ini[2]; ini[0] = sc_v.steam && sc_v.name[0] ? (wchar_t)towupper(sc_v.name[0]) : L'S'; ini[1] = 0; dg_avatar(22, 32, 16, 0x6A7B8C, 0x2B3139, ini); }
        dg_ci(34, 44, 5.6f, &d1); dg_ci(34, 44, 3.7f, &d2);
        dg_tx(sc_v.steam && sc_v.name[0] ? sc_v.name : L"Steam", 48, 29, 600, 13, C_W(1), 0, 0, 118);
        if (!sc_v.steam) wcscpy(t, TR(L"Not running")); else if (run) wcscpy(t, TR(L"In PSO now"));
        else if (g_steam.minutes >= 60) swprintf(t, 400, TR(L"Online  \x2022  %d h"), g_steam.minutes / 60); else wcscpy(t, TR(L"Online"));
        dg_tx(t, 48, 46, 500, 11.5f, sc_v.steam ? gc(sc, 1) : C_T, 0, 0, 120); } break;
    /* Fixed art at native scale. Animate the cached quads, never resample the source PNG on the CPU. */
    case O_HEROICO:
        if (o->sub && ph_icon) dg_img(&ph_icon,3,3,114,114,0);
        else dg_img(&gg_icon,0,0,120,120,0);
        break;
    case O_HERO:
        if (!o->sub) dg_tx(L"Pro Soccer Online UE4",24,55.5f,700,38,C_W(1),0,-.9f,560);
        else {
            dg_tx(L"PSO",24,56,820,42,C_W(1),0,-1.3f,140);
            dg_tx(L"PHOENIX",35+gw_w(L"PSO",820,42,-1.3f),56,820,42,gc(0xFF593C,1),0,-1.f,380);
        }
        break;
    case O_PLAYLBL: { GgC col = (ph_style() || g_wall >= WALL_OBSIDIAN) ? C_W(sd_go && sd_live ? 1 : .68f) : sd_go && sd_live ? gc(0, 1) : gc(0, .5f); float lw = MEAS(gw_w(sd_label, 650, 15, -.1f)), tot = (sd_glyph ? 20 : 0) + lw, x = (w - tot) / 2;
        if (sd_glyph == 1) dg_glyph(GL_PLAY, x + 7, h / 2, 17, col, NULL, col, col); else if (sd_glyph) dg_icon(sd_glyph == 2 ? GI_CHECK : GI_DOWN, x + 7, h / 2, 16, col, 2.6f, 0);
        dg_tx(sd_label, x + (sd_glyph ? 20 : 0), h / 2 + 5.4f, 650, 15, col, 0, -.1f, 0); } break;
    case O_NBTNLBL: {
        float k=q_ss(0,.93f,ph_phase());
        float x=4+88*k, width=88+28*k;
        GgB bed=gb_s(gc(0x0B0A10,.38f)), rim=gb_s(C_W(.32f));
        GgB sel=gb_v(4,40,gc_mix(0xFFFFFF,0xFF5535,q_ss(.02f,.50f,k),1),gc_mix(0xE3E6ED,0xC91B16,q_ss(.02f,.50f,k),1));
        dg_rr(1,1,210,42,21,&bed);
        dg_rr(x,4,width,36,18,&sel); dg_rrs(x+.5f,4.5f,width-1,35,17.5f,1,&rim);
        dg_img(&gg_icon,20,12,20,20,10);
        if (ph_icon) dg_img(&ph_icon,108,11,22,22,0);
        dg_tx(L"PSO",46,27,680,14,gc_mix(0x131319,0xFFFFFF,q_ss(.17f,.42f,k),1),0,-.2f,45);
        dg_tx(L"Phoenix",136,27,680,14,C_W(1),0,-.2f,70);
    } break;
    case O_PLAYDX: {
        // General and Play share one animation, even across a page transition.
        float k = q_c1((sp_dx.x - (GCR - 204)) / 94.f);
        float segment = (w - 8.f) * .5f, x = 4 + segment * k;
        int ph = ph_style();
        GgB bed = gb_s(gc(0x090A10,.65f)), rim = gb_s(C_W(.29f));
        GgB sel = gb_v(4,34, gc(ph ? 0xFF5737 : 0xFFFFFF,1), gc(ph ? 0xCD2117 : 0xE1E4EB,1));
        dg_rr(0,0,w,38,19,&bed); dg_rrs(.5f,.5f,w-1,37,18.5f,1,&rim);
        dg_rr(x,4,segment,30,15,&sel); dg_rrs(x+.5f,4.5f,segment-1,29,14.5f,1,&rim);
        for (int j=0;j<2;j++) {
            float mid=4+segment*(j+.5f);
            float a=q_ss(.26f,.70f,j ? k : 1-k);
            GgC color=gc_mix(0xFFFFFF,ph?0xFFFFFF:0x151519,a,1);
            if (a>.01f) dg_icon(GI_CHECK,mid-24,19,14,gc(ph ? 0xFFFFFF : 0x151519,a),2.8f,0);
            dg_tx(dx_names[j],mid+9*a,24.f,680,14.f,color,1,-.1f,70);
            if (g_kbd && g_focus==HOT_DX11+j) dg_rrs(mid-segment*.5f,3,segment,32,16,1.5f,&rim);
        }
    } break;
    case O_STAT: { wchar_t r[128]; GgC lc = C_S; float lx = 0, rw; t[0] = r[0] = 0;
        if (sc_v.mode == 1) { swprintf(t, 400, L"%ls  \x2022  %ls", sc_v.pct, sc_v.amt); wcsncpy(r, sc_v.sp[0] ? sc_v.sp : sc_v.st == ST_DOWNLOADING ? L"" : TR(L"Paused"), 127); r[127] = 0; }
        else if (sc_v.mode == 2) { if (sc_v.free_gb >= 0) swprintf(t, 400, TR(L"Installs to %ls  \x2022  %.0f GB free"), g_game, sc_v.free_gb); else swprintf(t, 400, TR(L"Installs to %ls"), g_game); }
        else { wcsncpy(t, sc_v.status, 399); t[399] = 0; if (sc_v.ver) swprintf(r, 128, TR(L"Game 1.6.4  \x2022  version %d"), sc_v.ver);
            if (sc_v.st == ST_READY) { dg_icon(GI_CHECK, 7, 10, 15, gc(0x30D158, 1), 2.6f, 0); lx = 20; }
            else if (sc_v.st == ST_RUNNING) { GgB d = gb_s(gc(0x30D158, 1)); dg_ci(5, 10, 3.6f, &d); lx = 16; }
            else if (sc_v.st == ST_ERROR || sc_v.st == ST_OFFLINE) lc = gc(0xFF8C82, 1); }
        rw = r[0] ? MEAS(gw_w(r, 450, 12.5f, 0)) : 0;
        dg_tx(t, lx, 14.5f, 500, 12.5f, lc, 0, 0, sc_v.mode == 2 ? 590 : r[0] ? fmaxf(120, w - lx - 24 - rw) : w - lx);
        if (r[0]) dg_tx(r, w, 14.5f, 450, 12.5f, (ph_style() || g_wall >= WALL_OBSIDIAN) ? C_S : C_T, 2, 0, 0); } break;
    case O_CHGLBL: dg_tx(TR(L"Change"), w / 2, h / 2 + 4.6f, 600, 12.5f, sc_v.can_change ? C_W(1) : C_T, 1, 0, 0); break;
    case O_TODAY: dg_tx(TR(L"Today"), 0, 21, 650, 17, C_W(1), 0, -.25f, 0); break;
    case O_EUTXT: dg_kick(TR(L"EU  \x2022  MILAN"), 20, 32, 200, 0); dg_chip(304, 19, TR(sc_e.up ? L"UP" : L"OFF"), sc_e.up ? 0x30D158 : 0xFF453A);
        if (!sc_odd) dg_tx(TR(sc_e.up ? L"until it closes" : L"until it opens"), 170, 141, 450, 12.5f, C_S, 0, 0, 136);
        else dg_txw(TR(sc_odd), 170, 104, 600, 13, gc(sc_e.sched ? 0xFF8C82 : 0x7CE495, 1), 136, 17, 4, 0);
        dg_hair(20, 206, 304); dg_icon(GI_CLOCK, 27, 227.5f, 13, C_T, 2, 0);
        swprintf(t, 400, TR(L"Open %ls to %ls your time"), sc_e.topen, sc_e.tclose); dg_tx(t, 40, 232, 450, 12, C_S, 0, 0, 264); break;
    case O_EURING: case O_EUBRING: case O_NARING: { float S = w, sw = ring_width(o), R = S / 2 - sw / 2 - 4; GgB tk = gb_s(C_W(.4f));
        for (int i = 0; i < 4; i++) { float a = i * GPI / 2 - GPI / 2, r1 = R - sw / 2 - 4, r2 = r1 - (o->big ? 6 : 4);
            dg_ln(S / 2 + cosf(a) * r1, S / 2 + sinf(a) * r1, S / 2 + cosf(a) * r2, S / 2 + sinf(a) * r2, 1.5f, &tk); }
        if (o->big) { static const wchar_t *hh[4] = { L"00", L"06", L"12", L"18" };
            for (int i = 0; i < 4; i++) { float a = i * GPI / 2 - GPI / 2, rn = R - sw / 2 - 20; dg_tx(hh[i], S / 2 + cosf(a) * rn, S / 2 + sinf(a) * rn + 3.6f, 600, 10, C_T, 1, 0, 0); } }
        if (dg_sig) { float p[8]; ring_params(o, S, p); for (int i = 0; i < 8; i++) dg_hf(p[i]); } } break;
    case O_RCD: ro_draw(&sc_ro[0], w, h, sc_e.up ? ((ph_style() || g_wall >= WALL_OBSIDIAN) ? gc(0x7CE495, 1) : C_W(1)) : gc(0xFF8C82, 1)); break;
    case O_RCDB: ro_draw(&sc_ro[1], w, h, sc_e.up ? ((ph_style() || g_wall >= WALL_OBSIDIAN) ? gc(0x7CE495, 1) : C_W(1)) : gc(0xFF8C82, 1)); break;
    case O_RLOB: ro_draw(&sc_ro[2], w, h, C_W(1)); break;
    case O_RINM: ro_draw(&sc_ro[3], w, h, C_W(1)); break;
    case O_RLOB2: ro_draw(&sc_ro[4], w, h, C_W(1)); break;
    case O_RINM2: ro_draw(&sc_ro[5], w, h, C_W(1)); break;
    case O_ONTXT: { const wchar_t *s = TR(sc_v.on ? L"Server online" : sc_v.conn ? L"Connecting..." : L"Server offline"); uint32_t dc = sc_v.on ? 0x30D158 : sc_v.conn ? 0x8E8E93 : 0xFF453A;
        GgC tc = sc_v.on ? gc(0x7CE495, 1) : sc_v.conn ? C_S : gc(0xFF8C82, 1); GgB dv = gb_v3(82, 154, C_W(0), .5f, C_W(.18f), C_W(0)), d = gb_s(gc(dc, 1));
        float sw = MEAS(gw_w(s, 600, 12.5f, 0)), x = (180 - sw - 12) / 2;
        dg_kick(TR(L"ONLINE NOW"), 32, 32, 136, 0); dg_re(90, 82, 1, 72, &dv);
        dg_tx(TR(L"Lobbies"), 50, 152, 450, 12, C_S, 1, 0, 78); dg_tx(TR(INM_LBL), 130, 152, 450, 12, C_S, 1, 0, 78);
        dg_ci(x + 3.5f, 227.5f, 3.6f, &d); dg_tx(s, x + 12, 232, 600, 12.5f, tc, 0, 0, 0); } break;
    case O_FRTXT: { static const uint32_t fa[3] = { 0xFFB340, 0xC77DFF, 0x7FDBFF }, fb[3] = { 0xFF7A00, 0x7D3CF0, 0x0A84FF }; int cnt = sd_frn + sd_frmore;
        if (sd_frst == 1 && cnt > 0) swprintf(t, 400, TR(L"FRIENDS IN PSO  \x2022  %d"), cnt); else wcscpy(t, TR(L"FRIENDS IN PSO"));
        dg_kick(t, 18, 32, 150, 0);
        if (sd_frst == 1 && sd_frn > 0) { int n = sd_frn < 3 ? sd_frn : 3, more = cnt - n;
            for (int i = 0; i < n; i++) { float y = 50 + i * 44.f; wchar_t ini[2]; ini[0] = (wchar_t)towupper(sd_fr[i][0]); ini[1] = 0;
                if ((ph_style() || g_wall >= WALL_OBSIDIAN)) dg_avatar(33, y + 15, 15, 0x44454E, 0x303138, ini);
                else dg_avatar(33, y + 15, 15, fa[i], fb[i], ini);
                dg_tx(sd_fr[i], 58, y + 20, 600, 13.5f, C_W(1), 0, 0, 104); }
            if (more > 0) { swprintf(t, 400, TR(L"+%d more"), more); dg_tx(t, 18, 200, 550, 12.5f, C_S, 0, 0, 150); }
            dg_tx(TR(L"Playing PSO now"), 18, 232, 450, 12, C_T, 0, 0, 146); }
        else { const wchar_t *m = sd_frst == 2 ? L"Open Steam to see your friends" : sd_frst == 3 ? L"Install the game to see your friends" : sd_frst == 4 ? L"Your friends show here when the game is closed" : sd_frst == 0 ? L"Looking..." : L"None of your friends are playing right now";
            dg_txw(TR(m), 18, 66, 450, 12.5f, C_S, 146, 17, 5, 0); } } break;
    case O_NTITLE: dg_tx(TR(L"Patch notes"), 0, 33, 700, 26, C_W(1), 0, -.6f, 0); break;
    case O_VCHIPLBL: swprintf(t, 400, TR(L"Version %d"), sc_v.ver); dg_tx(t, w / 2, 18.6f, 600, 12.5f, C_W(1), 1, 0, 0); break;
    case O_NHEAD: dg_kick(TR(L"WHAT'S NEW IN PSO UE4"), 24, 31, 0, 0); dg_hair(20, 47, 688); break;
    case O_STITLE: dg_tx(TR(L"Servers"), 0, 33, 700, 26, C_W(1), 0, -.6f, 0); break;
    case O_EUBTXT: dg_chip(328, 18, TR(sc_e.up ? L"UP" : L"OFF"), sc_e.up ? 0x30D158 : 0xFF453A); dg_kick(TR(L"EU  \x2022  MILAN"), 174, 224, 0, 1);
        if (!sc_odd) dg_tx(TR(sc_e.up ? L"until it closes" : L"until it opens"), 174, 284, 450, 12.5f, C_S, 1, 0, 0);
        else dg_txw(TR(sc_odd), 24, 252, 600, 13, gc(sc_e.sched ? 0xFF8C82 : 0x7CE495, 1), 300, 17, 3, 1);
        swprintf(t, 400, TR(L"Open %ls to %ls your time"), sc_e.topen, sc_e.tclose); dg_tx(t, 174, 305, 450, 12, C_T, 1, 0, 310); break;
    case O_NATXT: if (!sc_v.conn) dg_chip(328, 18, TR(sc_v.on ? L"UP" : L"OFF"), sc_v.on ? 0x30D158 : 0xFF453A);
        dg_kick(TR(L"NA  \x2022  VIRGINIA"), 174, 224, 0, 1);
        dg_tx(TR(sc_v.on ? L"Online" : sc_v.conn ? L"Connecting..." : L"Can't reach the server"), 174, 264, 650, 22, sc_v.on ? gc(0x7CE495, 1) : sc_v.conn ? C_S : gc(0xFF8C82, 1), 1, -.3f, 320);
        dg_tx(TR(L"Open all day"), 174, 286, 450, 12.5f, C_S, 1, 0, 0); break;
    case O_STTXT: { const wchar_t *k[3] = { L"Lobbies open", INM_LBL, L"Game files" };
        for (int i = 0; i < 3; i++) dg_tx(TR(k[i]), 24 + i * 236.f, 40, 500, 12.5f, C_S, 0, 0, 200);
        if (sc_v.ver) swprintf(t, 400, TR(L"Version %d"), sc_v.ver); else wcscpy(t, L"\x2014");
        dg_tx(t, 496, 98, 650, 24, C_W(1), 0, -.4f, 200);
        for (int i = 1; i <= 2; i++) { GgB g = gb_v3(24, 124, C_W(0), .5f, C_W(.16f), C_W(0)); dg_re(i * 236.f, 24, 1, 100, &g); } } break;
    case O_SETTITLE: dg_tx(TR(L"Settings"), 0, 33, 700, 26, C_W(1), 0, -.6f, 0); break;
    case O_SEGLBL: { static const wchar_t *nm[3] = { L"General", L"Glass", L"Wallpaper" };
        for (int i = 0; i < 3; i++) dg_tx(TR(nm[i]), 54 + i * 102.f, 22.4f, 600, 13, sc_page - 3 == i ? C_W(1) : gc(0xEBEBF5, .72f), 1, 0, 92); } break;
    case O_KGEN: dg_kick(TR(L"GENERAL"), 0, 12, 0, 0); break;
    case O_GC1TXT: dg_rowtxt(0, 56, (ph_style() || g_wall >= WALL_OBSIDIAN) ? 0x66666F : 0x0A84FF, GI_GLOBE, TR(L"Language"), TR(L"The launcher's language"), 400); dg_hair(54, 56, 708);
        dg_rowtxt(56, 56, (ph_style() || g_wall >= WALL_OBSIDIAN) ? 0x66666F : 0xAF52DE, GI_PALETTE, TR(L"Graphics API"), TR(L"Applies the next time you start Phoenix"), 400); dg_hair(54, 112, 708);
        dg_rowtxt(112, 56, (ph_style() || g_wall >= WALL_OBSIDIAN) ? 0x66666F : 0x5E5CE6, GI_WINDOW, TR(SET_T[0]), TR(SET_S[0]), 560); dg_hair(54, 168, 708);
        dg_rowtxt(168, 56, (ph_style() || g_wall >= WALL_OBSIDIAN) ? 0x66666F : 0xFF9F0A, GI_BOLT, TR(SET_T[1]), TR(SET_S[1]), 560); break;
    case O_LANG: { static const wchar_t *nm[2] = { L"English", L"T\x00FCrk\x00E7" L"e" };
        for (int i = 0; i < 2; i++) dg_tx(o->sub ? dx_names[i] : nm[i], 47 + i * 94.f, 18.8f, 600, 12.5f, (o->sub ? dx_index() : g_lang) == i ? C_W(1) : gc(0xEBEBF5, .72f), 1, 0, 0); } break;
    case O_KFILES: dg_kick(TR(L"GAME FILES"), 0, 12, 0, 0); break;
    case O_GC2TXT: dg_rowtxt(0, 56, (ph_style() || g_wall >= WALL_OBSIDIAN) ? 0x66666F : 0x0A84FF, GI_FOLDER, TR(L"Game folder"), g_game, 500); dg_hair(54, 56, 708);
        dg_rowtxt(56, 56, 0x8E8E93, GI_WRENCH, TR(L"Repair game files"), TR(sd_rep ? L"Checks every game file and downloads what's wrong. Takes a few minutes." : L"When the game is up to date and closed."), 500);
        dg_hair(54, 112, 708);
        dg_rowtxt(112, 56, 0xFF453A, GI_TRASH, TR(L"Uninstall the game"), sc_v.unin_sub, 500); break;
    case O_BTNLBL: { static const wchar_t *nm[4] = { L"Open", L"Repair", L"Uninstall", L"Reset" }; int en = q_btn_en(o->sub);
        GgC c = o->sub == 2 ? gc(0xFF8C82, en ? 1 : .45f) : en ? C_W(1) : C_T; dg_tx(TR(nm[o->sub]), w / 2, h / 2 + 4.6f, 600, 12.5f, c, 1, 0, 0); } break;
    case O_FOOT: dg_tx(sc_v.foot, 0, 12, 450, 11, C_T, 0, 0, 688); break;
    case O_KSTY: dg_kick(TR(L"STYLES"), 0, 12, 0, 0); break;
    case O_KWAL: dg_kick(g_ph ? (g_lang ? L"PSO DUVAR KA\x011EIDI" : L"PSO WALLPAPER") : TR(L"WALLPAPER"), 0, 12, 0, 0); break;
    case O_WALPIC: { int on = g_wall == o->sub;                         /* the picture itself the card draws in (wall_pass) */
        if (on) { GgB b = gb_s(C_W(.9f)); dg_rrs(21, 3, 182, 116, 13, 2, &b); }
        dg_tx(TR(WP_NM[o->sub]), 112, 136, 550, 12.5f, on ? C_W(1) : C_S, 1, 0, 200); } break;
    case O_STYLES: { int on = lg_style_on();
        for (int i = 0; i < 6; i++) { float x = i * 118.f; const LgStyle *s = &LG_STY[i];
            dg_orb(x + 59, 40, 15, s->tint ? LG_TINT[s->tint][0] : 0xDCE6F5, s->frost);
            if (on == i) { GgB b = gb_s(C_W(.9f)); dg_rrs(x + 8, 8, 102, 88, 14, 1.6f, &b); }
            dg_tx(TR(s->nm), x + 59, 84, 550, 12, on == i ? C_W(1) : C_S, 1, 0, 96); } } break;
    case O_KGLS: dg_kick(TR(L"GLASS"), 0, 12, 0, 0); break;
    case O_GROWS: { static const int ic[7] = { GI_DROP, GI_LENS, GI_SUN, GI_EYE, GI_PALETTE, GI_SLIDERS, GI_CURSOR }; static const uint32_t bg[7] = { 0x32ADE6, 0x5E5CE6, 0xFFB800, 0x30D158, 0xFF375F, 0xBF5AF2, 0xFF9F0A };
        static const wchar_t *tt[7] = { L"Frost", L"Refraction", L"Highlights", L"See-through", L"Tint", L"Tint strength", L"Light follows the mouse" };
        float fr = g_glo.frost; const wchar_t *sub[7];
        sub[0] = fr < .12f ? L"Optical clear" : fr < .42f ? L"Clear glass" : fr < .72f ? L"Soft frost" : L"Deep frost"; sub[1] = L"How much the rim bends what's behind"; sub[2] = L"Light along the glass edges";
        sub[3] = L"How much of your desktop shows through"; sub[4] = LG_TINT_NM[g_glo.tint]; sub[5] = g_glo.tint ? L"How much colour fills the glass" : L"Pick a colour first"; sub[6] = L"A glint runs along the edge under the pointer";
        for (int i = 0; i < 7; i++) { float y = i * 46.f; if (i) dg_hair(54, y, 708); dg_tile(16, y + 10, 26, (ph_style() || g_wall >= WALL_OBSIDIAN) ? 0x66666F : bg[i], ic[i]);
            dg_tx(TR(tt[i]), 54, y + 20, 550, 13.5f, C_W(1), 0, 0, 370); dg_tx(TR(sub[i]), 54, y + 36, 450, 11.5f, C_S, 0, 0, 370); } } break;
    case O_SLVAL: swprintf(t, 400, L"%d%%", (int)lrintf(sc_gv[o->sub].x * 100)); dg_tx(t, w, 14.5f, 600, 12.5f, q_slen(o->sub) ? C_W(1) : C_T, 2, 0, 0); break;
    case O_SWATCH: for (int i = 0; i < 8; i++) { float x = 13 + i * 26.f; uint32_t c = LG_TINT[i][0]; GgB g = gb_v(4.5f, 23.5f, gc_mix(c, 0xFFFFFF, .25f, 1), gc(c, 1)), s = gb_s(C_W(.25f));
            dg_ci(x, 14, 9.5f, &g); dg_cis(x, 14, 9.5f, 1, &s); if (i == g_glo.tint) { GgB r = gb_s(C_W(.95f)); dg_cis(x, 14, 12.6f, 1.6f, &r); } } break;
    case O_MKICK: dg_kick(TR(L"JOIN A DISCORD"), 18, 24, 0, 0); break;
    case O_MROW: { static const wchar_t *nm[2] = { L"PSO UE4", L"Ballers League" }, *sb[2] = { L"Official community", L"League community" }; int i = o->sub; float hv = sc_o[o_mhl[i]].hv;
        if (!i) { GgB g = gb_v(8, 44, gc(0x7480FF, 1), gc(0x5865F2, 1)), wt = gb_s(C_W(1)); dg_rr(8, 8, 36, 36, 10, &g); dg_geo(1, gl_dc, 26, 26.5f, 22, 0, &wt); }
        else { GgB k = gb_s(gc(0, 1)), s = gb_s(gc(0xD9B45E, .3f)); dg_rr(8, 8, 36, 36, 10, &k); dg_img(&g_bl, 8, 8, 36, 36, 10); dg_rrs(8, 8, 36, 36, 10, 1, &s); }
        dg_tx(nm[i], 56, 23, 600, 13.5f, C_W(1), 0, 0, 150); dg_tx(TR(sb[i]), 56, 40, 450, 12, C_S, 0, 0, 150); dg_icon(GI_ARROW, 222, 26, 14, C_W(.38f + .6f * hv), 2.2f, 0); } break;
    case O_TOASTLBL: dg_tx(sc_toast, w / 2, h / 2 + 4.6f, 550, 12.5f, C_W(1), 1, 0, 0); break;
    }
}

/* ---- the launcher's data, every frame */
static void sc_go(int p) {
    int old = sc_page; sc_page = p;
    for (int i = 0; i < sc_n; i++) { ScObj *o = &sc_o[i]; int n, w; if (!o->pg) continue;
        n = (o->pg >> p) & 1u; w = old >= 0 && ((o->pg >> old) & 1u);
        if (n && !w) { o->want = 1; o->when = sc_clk + .07 + o->delay * .6; sp_set(&o->ap, o->spr ? .48f : .6f, o->spr ? .92f : .74f); }
        else if (!n && w) { o->want = 0; o->when = sc_clk + o->delay * .1; sp_set(&o->ap, .2f, 1); } }
    sp_drop.t = 108 + (p < 3 ? p : 3) * 36.f;
    if (p >= 3) sp_seg.t = GCR - 309 + (p - 3) * 102.f;
}
static void sc_toast_show(const wchar_t *s) { wcsncpy(sc_toast, s, 159); sc_toast[159] = 0; sc_toastW = fmaxf(220, gw_w(sc_toast, 550, 12.5f, 0) + 44); sc_toast_t0 = sc_clk; sp_toast.t = 1; }
static void sc_sync(void) {
    int tp, i;
    view_get(&sc_v); eu_now(&sc_e); sc_odd = lo_eu_odd(&sc_e);
    tp = g_settings ? 3 + (g_setsec > 0 && g_setsec < 3 ? g_setsec : 0) : (g_page >= 0 && g_page <= 2 ? g_page : 0);
    if (sc_page < 0) sc_page = tp; else if (tp != sc_page) sc_go(tp);
    if (sc_menu != !!g_dmenu) { sc_menu = !!g_dmenu; sp_set(&sp_menu, sc_menu ? .52f : .3f, sc_menu ? .7f : .95f); sp_menu.t = sc_menu ? 1.f : 0.f; }
    if (!sp_ph.k) sp_ph=sp_mk((float)g_ph,.88f,.92f);
    sp_ph.t=(float)g_ph;
    if (g_motion && sc_acting && sc_moved && sc_act.act==HA_EDITION && item_live(HOT_PHOENIX)) {
        sp_ph.t=q_c1((sc_mx-GCL-sp_playW.x-60)/102);
        sp_snap(&sp_ph);
    }
    sp_ph.x=q_c1(sp_ph.x);
    sp_lang.t = GCR - 204 + (g_lang ? 94 : 0);
    sp_dx.t = GCR - 204 + dx_index() * 94;
    if (sc_wall != g_wall) { int w = g_wall >= 0 && g_wall < WP_N ? g_wall : 0;   /* build 46g: a new wallpaper fades in */
        if (sc_wall < 0) { wp_fill(wp_to, w); memcpy(wp_from, wp_to, sizeof wp_to); memcpy(wp_cur, wp_to, sizeof wp_to); sp_wal = sp_mk(1, .6f, 1); }
        else { memcpy(wp_from, wp_cur, sizeof wp_cur); wp_fill(wp_to, w); sp_wal.x = 0; sp_wal.v = 0; sp_wal.t = 1; }
        sc_wall = g_wall; }
    {   uint32_t c = LG_TINT[g_glo.tint][0]; float tg[9]; tg[0] = g_glo.frost; tg[1] = g_glo.refr; tg[2] = g_glo.rim; tg[3] = g_glo.see; tg[4] = g_glo.tinta; tg[5] = g_glo.tint ? 1.f : 0.f;
        tg[6] = ((c >> 16) & 255) / 255.f; tg[7] = ((c >> 8) & 255) / 255.f; tg[8] = (c & 255) / 255.f; for (i = 0; i < 9; i++) sc_gv[i].t = tg[i]; }
    sd_dl = !ph_blocked(g_ph) && sc_v.st == ST_DOWNLOADING; sd_armed = sd_dl && g_play_after;
    sd_rep = !ph_busy && g_state == ST_READY && g_installed_once && !g_updating && !g_monitoring && !g_play_pending && !gg_game_seen;
    sp_dlA.t = sc_v.mode == 1 ? 1.f : 0.f; sp_dlP.t = (float)sc_v.fr;
    {   wchar_t lb[128]; const wchar_t *s = sd_dl ? TR(sd_armed ? L"GAME STARTS AFTER THE UPDATE" : L"PLAY WHEN READY") : sc_v.btn ? sc_v.btn : L"";
        wcsncpy(lb, s, 127); lb[127] = 0;
        if (!g_lang && !ph_blocked(g_ph)) { for (i = 1; lb[i]; i++) lb[i] = (wchar_t)towlower(lb[i]); for (wchar_t *q = wcsstr(lb, L"pso"); q; q = wcsstr(q + 3, L"pso")) { q[0] = L'P'; q[1] = L'S'; q[2] = L'O'; } }
        sd_glyph = ph_blocked(g_ph) ? 0 : sd_dl ? (sd_armed ? 2 : 1) : sc_v.icon == IC_PLAY ? 1 : (sc_v.icon == IC_INSTALL || (sc_v.icon == IC_ARROW && sc_v.kind == 1)) ? 3 : 0;
        sd_go = sc_v.kind == 0 || sc_v.kind == 1 || sd_dl; sd_live = sc_v.en || sd_dl;
        if (wcscmp(lb, sd_label) || sd_lang != g_lang) { int first = !sd_label[0] && sd_lang < 0; wcscpy(sd_label, lb); sd_lang = g_lang;
            sp_playW.t = fmaxf(PH_ORIGINAL_PAUSED ? 252 : 136, gw_w(sd_label, 650, 15, -.1f) + (sd_glyph ? 18 : 0) + 52); sp_notesW.t = 212;
            if (first) { sp_snap(&sp_playW); sp_snap(&sp_notesW); } } }
    {   int changed; EnterCriticalSection(&g_cs); changed = g_notes != nt_src || (g_notes ? wcslen(g_notes) : 0) != nt_len; LeaveCriticalSection(&g_cs);
        if (changed || nt_empty < 0) { nt_parse(); nt_empty = 0; } }
    EnterCriticalSection(&g_frcs); sd_frn = g_fr_n < 8 ? g_fr_n : 8; sd_frmore = g_fr_more; sd_frst = g_fr_state; for (i = 0; i < sd_frn; i++) wcscpy(sd_fr[i], g_fr_names[i]); LeaveCriticalSection(&g_frcs);
    if (g_lobbies < 0) wcscpy(sd_lob, L"\x2014"); else swprintf(sd_lob, 16, L"%d", g_lobbies);
    if (g_players < 0) wcscpy(sd_inm, L"\x2014"); else swprintf(sd_inm, 16, L"%d", g_players);
    ro_set(&sc_ro[0], sc_e.count); ro_set(&sc_ro[1], sc_e.count); ro_set(&sc_ro[2], sd_lob); ro_set(&sc_ro[3], sd_inm); ro_set(&sc_ro[4], sd_lob); ro_set(&sc_ro[5], sd_inm);
}

/* ---- the mouse */
static int sc_hit(float x, float y, ScHit *H) {
    int p = sc_page, i;
#define HT(X0, Y0, W_, H_, IT_, ACT, ARG) do { float rr_[4]; rr_[0] = (X0); rr_[1] = (Y0); rr_[2] = (W_); rr_[3] = (H_); \
        if (q_in(x, y, rr_, 0)) { memcpy(H->r, rr_, sizeof rr_); H->it = (IT_); H->act = (ACT); H->arg = (ARG); return 1; } } while (0)
    if (sp_menu.x > .8f) { for (i = 0; i < 2; i++) HT(220, 408 + i * 56.f, 240, 52, o_mhl[i], HA_MROW, i); HT(212, 374, 256, 154, -1, HA_ABS, 0); }
    HT(16, 18, 16, 16, -1, HA_TLC, 0); HT(36, 18, 16, 16, -1, HA_TLM, 0); HT(56, 18, 16, 16, -1, HA_TLX, 0);
    for (i = 0; i < 4; i++) HT(16, 108 + i * 36.f, 168, 32, o_rowhl[i], HA_NAV, i);
    HT(16, 484, 168, 32, o_dischl, HA_DISC, 0);
    if (p == 0) { HT(GCR - 120, 62, 120, 120, o_heroic, HA_CARD, 0); HT(GCL, 151, sp_playW.x, 44, o_play, HA_PLAY, 0); HT(GCL + sp_playW.x + 12, 151, 92, 44, o_nbtn, HA_EDITION, 0);
        HT(GCL + sp_playW.x + 104, 151, 120, 44, o_nbtn, HA_EDITION, 1);
        for (i=0;i<2;i++) HT(GCL + i * 126.f, 205, 126, 38, -1, HA_DX, i);
        if (sc_v.mode == 2) HT(GCR - 84, 246, 84, 26, o_chg, HA_CHG, 0);
        HT(GCL, GY0, 324, 256, o_eu, HA_CARD, 0); HT(GCL + 336, GY0, 180, 256, o_on, HA_CARD, 0); HT(GCL + 528, GY0, 180, 256, o_fr, HA_CARD, 0); }
    if (p == 1 && sc_v.ver) HT(GCR - 106, 56, 106, 28, o_vchip, HA_CARD, 0);
    if (p == 2) { HT(GCL, 98, 348, 318, o_eub, HA_CARD, 0); HT(GCL + 360, 98, 348, 318, o_nab, HA_CARD, 0); HT(GCL, 428, 708, 148, o_stb, HA_CARD, 0); }
    if (p >= 3) for (i = 0; i < 3; i++) HT(GCR - 312 + i * 104.f, 52, 104, 34, -1, HA_SEG, i);
    if (p == 3) for (i = 0; i < 3; i++) HT(GCR - 104, 390 + i * 56.f, 88, 28, o_btn[i], HA_BTN, i);
    if (p == 4) HT(GCR - 84, 88, 84, 26, o_btn[3], HA_BTN, 3);
    for (i = 0; i < 3; i++) if ((sc_tg[i].pg >> p) & 1u) HT(sc_tg[i].x - 8, sc_tg[i].cy - 18, 64, 36, sc_tg[i].kn, HA_TOG, i);
    if (p == 3) for (i = 0; i < 2; i++) {
        HT(GCR - 204 + i * 94.f, 128, 94, 28, -1, HA_LANG, i);
        HT(GCR - 204 + i * 94.f, 184, 94, 28, -1, HA_DX, i);
    }
    if (p == 4) { for (i = 0; i < 6; i++) HT(GCL + i * 118.f + 8, 126, 102, 88, o_styhl[i], HA_STY, i);
        for (i = 0; i < 5; i++) HT(GCR - 290, sc_sl[i].cy - 16, 238, 32, sc_sl[i].kn, HA_SL, i);
        for (i = 0; i < 8; i++) HT(GCR - 224 + i * 26.f, q_rowcy(4) - 14, 26, 28, -1, HA_TINT, i); }
    if (p == 5) for (i = 0; i < WP_N; i++) HT(GCL + (i % 3) * 236.f + 6, 126 + (i / 3) * 149.f, 224, 144, o_walhl[i], HA_WAL, i);
#undef HT
    return 0;
}
static int sc_clickable(const ScHit *h) {
    switch (h->act) {
    case HA_PLAY: return sd_live; case HA_BTN: return q_btn_en(h->arg); case HA_CHG: return sc_v.can_change; case HA_SL: return q_slen(h->arg);
    case HA_CARD: return h->it != o_eu; case HA_ABS: case HA_TLX: case HA_NONE: return 0; }
    return 1;
}
static void sc_slide(int j, float x) {
    float before;
    if (!q_slen(j)) return;
    before = *lg_val(j); lg_set_norm(j, (x - (GCR - 276)) / 210); sc_gv[j].t = sc_gv[j].x = *lg_val(j); sc_gv[j].v = 0;
    if (*lg_val(j) != before) sc_wake = 1;
}
static void sc_down(HWND h, float x, float y) {
    ScHit t; int got = sc_hit(x, y, &t);
    sc_mx = x; sc_my = y;
    if (g_dmenu && (!got || (t.act != HA_ABS && t.act != HA_MROW && t.act != HA_DISC))) { dmenu_set(h, 0); return; }
    if (!got || t.act == HA_ABS || t.act == HA_TLX || !sc_clickable(&t) && t.act != HA_CARD) return;
#ifndef OBSIDIAN_TEST
    SetCapture(h);
#endif
    sc_act = t; sc_acting = 1; sc_dx0 = x; sc_dy0 = y; sc_moved = 0; sc_navdrag = 0;
    if (t.it >= 0) { ScObj *o = &sc_o[t.it]; o->prs = 1; o->px = x; o->py = y; o->hasp = 1; o->pt = sc_clk; }
    if (liquid_on() && t.act == HA_PLAY && g_motion && !gd_warp) {
        liquid_press=sc_clk; ripple_x=x; ripple_y=y;
    }
    if (t.act == HA_TOG) sc_tg[t.arg].g.t = 1;
    if (t.act == HA_SL) { sc_sl[t.arg].g.t = 1; sc_slide(t.arg, x); }
    sc_wake = 1;
}
static void sc_move(float x, float y) {
    sc_mx = x; sc_my = y; sc_wake = 1;
    if (!sc_acting) return;
    if (hypotf(x - sc_dx0, y - sc_dy0) > 4) sc_moved = 1;
    if (sc_act.act == HA_NAV && sc_moved) { sc_navdrag = 1; sp_drop.t = q_cl(y - 16, 108, 216); }
    if (sc_act.act == HA_SL) sc_slide(sc_act.arg, x);
    if (sc_act.act == HA_TOG && sc_moved) { ScTog *g = &sc_tg[sc_act.arg]; g->v.t = x > g->x + 24 ? 1.f : 0.f; }
}
static void sc_up(HWND h, int cancel) {
    ScHit t; int inside;
    if (!sc_acting) return;
    t = sc_act; sc_acting = 0; if (!cancel && GetCapture() == h) ReleaseCapture();
    if (t.it >= 0) sc_o[t.it].prs = 0;
    sc_wake = 1;
    if (t.act == HA_NAV) { int i = sc_navdrag ? (int)lrintf((sp_drop.t - 108) / 36) : t.arg; i = i < 0 ? 0 : i > 3 ? 3 : i; sc_navdrag = 0;
        if (!cancel) activate(h, HOT_TAB0 + i); sp_drop.t = 108 + (sc_page < 3 ? sc_page : 3) * 36.f; return; }
    if (t.act == HA_TOG) { ScTog *g = &sc_tg[t.arg]; int cur = q_tog_get(t.arg), nv = sc_moved ? g->v.t > .5f : !cur; g->g.t = 0; if (cancel) nv = cur;
        if (nv != cur) activate(h, t.arg == 0 ? HOT_TOG1 : t.arg == 1 ? HOT_TOG2 : HOT_GGLINT); g->v.t = q_tog_get(t.arg) ? 1.f : 0.f; return; }
    if (t.act == HA_SL) { sc_sl[t.arg].g.t = 0; save_settings(); return; }
    inside = !cancel && q_in(sc_mx, sc_my, t.r, 10);
    if (t.act==HA_DX && !cancel) {
        ScHit drop;
        if (!sc_hit(sc_mx,sc_my,&drop) || drop.act!=HA_DX) return;
        t.arg=drop.arg; inside=1;
    }
    if (t.act==HA_EDITION && !cancel && sc_moved) {
        ScHit drop;
        if (!sc_hit(sc_mx,sc_my,&drop) || drop.act!=HA_EDITION) return;
        t.arg=drop.arg; inside=1;
    }
    if (!inside) return;
    switch (t.act) {
    case HA_TLC: PostMessageW(h, WM_CLOSE, 0, 0); break;
    case HA_TLM: gg_minimize(h); break;
    case HA_DISC: activate(h, HOT_DISC); break;
    case HA_MROW: sc_toast_show(TR(t.arg ? L"Opens the Ballers League Discord in your browser" : L"Opens the PSO UE4 Discord in your browser")); activate(h, t.arg ? HOT_LEAG : HOT_DUE4); break;
    case HA_PLAY: activate(h, HOT_PLAY); break;
    case HA_EDITION:
        if (item_live(t.arg ? HOT_PHOENIX : HOT_ORIGINAL)) activate(h,t.arg ? HOT_PHOENIX : HOT_ORIGINAL);
        else sc_toast_show(L"Finish launching or close the game to switch.");
        break;
    case HA_CHG: activate(h, HOT_CHANGE); break;
    case HA_SEG: activate(h, t.arg == 2 ? HOT_SEC2 : HOT_SEC0 + t.arg); break;
    case HA_BTN: if (t.arg == 0) { sc_toast_show(TR(L"Opens the game folder")); activate(h, HOT_SFOLDER); }
        else if (t.arg == 1) { sc_toast_show(TR(L"Repair starts checking every game file")); activate(h, HOT_REPAIR); }
        else if (t.arg == 2) activate(h, HOT_SUNIN); else activate(h, HOT_GRESET); break;
    case HA_LANG: activate(h, HOT_LANG0 + t.arg); break;
    case HA_DX: activate(h, HOT_DX11 + t.arg); break;
    case HA_STY: activate(h, HOT_GSTY0 + t.arg); break;
    case HA_TINT: activate(h, HOT_GTN0 + t.arg); break;
    case HA_WAL:
        activate(h, HOT_WAL0+t.arg);
        if (g_ph) sc_toast_show(g_lang ? L"PSO i\x00E7in kaydedildi" : L"Saved for PSO");
        break;
    }
}
static void sc_wheel(float x, float y, int delta) {
    float card[4] = { GCL, 98, 708, 478 }, mx = fmaxf(0, nt_H - 410), d = -(float)delta / 120.f * 100.f;
    if (sc_page != 1 || !q_in(x, y, card, 0)) return;
    if ((sc_scrT <= 0 && d < 0) || (sc_scrT >= mx && d > 0)) d *= .35f;
    sc_scrT = q_cl(sc_scrT + d, -90, mx + 90); sp_scr.t = sc_scrT; sc_wheel_t = sc_clk; sc_wake = 1;
}

/* ---- one step of everything that moves; 1 while something still moves */
/* Keep the latest values even if a digit was halfway through rolling. */
static void ro_finish_all(void) {
    for (int k = 0; k < 6; k++) for (int i = 0; i < sc_ro[k].n; i++) {
        RCell *cell = &sc_ro[k].cl[i];
        if (cell->o) { cell->o = 0; sp_snap(&cell->p); }
    }
}
static void sc_snap_all(void) {
    for (int i = 0; i < sc_n; i++) { ScObj *o = &sc_o[i]; sp_snap(&o->ap); sp_snap(&o->s); sp_snap(&o->pr); sp_snap(&o->dx); sp_snap(&o->dy); sp_snap(&o->sw); o->when = 0; o->hv = o->hvT; }
    {   Sp *m[] = { &sw_S, &sw_A, &sw_Y, &sp_drop, &sp_seg, &sp_lang, &sp_dx, &sp_menu, &sp_playW, &sp_notesW, &sp_scr, &sp_toast, &sp_dlA, &sp_dlP, &sp_ph, &sp_wal }; for (unsigned i = 0; i < sizeof m / sizeof *m; i++) sp_snap(m[i]); }
    for (int i = 0; i < 9; i++) sp_snap(&sc_gv[i]);
    for (int i = 0; i < 3; i++) { sp_snap(&sc_tg[i].v); sp_snap(&sc_tg[i].g); }
    for (int i = 0; i < 5; i++) sp_snap(&sc_sl[i].g);
    ro_finish_all();
}
static int sc_shown(const ScObj *o);
static int ro_shown(int r) { static const short id[6] = { O_RCD, O_RCDB, O_RLOB, O_RINM, O_RLOB2, O_RINM2 }; for (int i = 0; i < sc_n; i++) if (sc_o[i].id == id[r]) return sc_shown(&sc_o[i]); return 0; }
static int sc_update(float dt) {
    int busy = 0, i, k; ScHit hv; int hov; float hs = dt / 4;
    Sp *misc[] = { &sw_S, &sw_A, &sw_Y, &sp_drop, &sp_seg, &sp_lang, &sp_dx, &sp_menu, &sp_playW, &sp_notesW, &sp_scr, &sp_toast, &sp_dlA, &sp_dlP, &sp_ph, &sp_wal,
                   &sc_gv[0], &sc_gv[1], &sc_gv[2], &sc_gv[3], &sc_gv[4], &sc_gv[5], &sc_gv[6], &sc_gv[7], &sc_gv[8],
                   &sc_tg[0].v, &sc_tg[0].g, &sc_tg[1].v, &sc_tg[1].g, &sc_tg[2].v, &sc_tg[2].g, &sc_sl[0].g, &sc_sl[1].g, &sc_sl[2].g, &sc_sl[3].g, &sc_sl[4].g };
    const int nm = (int)(sizeof misc / sizeof *misc);
    if (sc_outro && sc_clk - sc_outro_t >= .16 && sw_A.t != 0) { sw_S.t = .955f; sw_A.t = 0; }
    for (i = 0; i < sc_n; i++) { ScObj *o = &sc_o[i]; if (sc_clk >= o->when && o->ap.t != o->want) { o->ap.t = o->want; if (o->want == 1 && o->ring) { o->sw.x = 0; o->sw.v = 0; o->sw.t = 1; } }
        if (o->ap.t != o->want) busy = 1; }
    hov = !sc_acting && sc_mx > -900 && sc_hit(sc_mx, sc_my, &hv);
    for (i = 0; i < sc_n; i++) sc_o[i].hvT = 0;
    {   const ScHit *hh = sc_acting ? &sc_act : hov ? &hv : NULL; if (hh && hh->it >= 0 && (sc_acting || sc_clickable(hh) || hh->act == HA_CARD)) sc_o[hh->it].hvT = 1; }
    sc_tlhov = hov && (hv.act == HA_TLC || hv.act == HA_TLM || hv.act == HA_TLX);
    sc_cursor = hov && sc_clickable(&hv);
    for (i = 0; i < sc_n; i++) { ScObj *o = &sc_o[i]; int p = o->prs; if (o->spr) continue;
        if (p != o->wasP) { o->wasP = p; sp_set(&o->s, p ? .25f : .48f, p ? .62f : .5f); }
        o->pr.t = p ? 1.f : 0.f; o->s.t = p ? o->psc : 1.f;
        o->dx.t = p && o->elas ? q_cl((sc_mx - sc_dx0) * .08f, -6, 6) : 0; o->dy.t = p && o->elas ? q_cl((sc_my - sc_dy0) * .08f, -6, 6) : 0;
        o->hv += (o->hvT - o->hv) * (1 - expf(-dt / .09f)); if (fabsf(o->hv - o->hvT) < .002f) o->hv = o->hvT; else busy = 1; }
    if (sc_clk - sc_wheel_t > .14) { float mx = fmaxf(0, nt_H - 410), c = q_cl(sc_scrT, 0, mx); if (c != sc_scrT) { sc_scrT = c; sp_scr.t = c; } }
    if (sc_clk - sc_wheel_t < 1.45) busy = 1;
    if (sc_clk - sc_toast_t0 > 2.4) sp_toast.t = 0;
    for (i = 0; i < 3; i++) if (!(sc_acting && sc_act.act == HA_TOG && sc_act.arg == i)) sc_tg[i].v.t = q_tog_get(i) ? 1.f : 0.f;
    for (k = 0; k < 4; k++) {
        for (i = 0; i < sc_n; i++) { ScObj *o = &sc_o[i]; sp_step(&o->ap, hs); if (!o->spr) { sp_step(&o->s, hs); sp_step(&o->pr, hs); sp_step(&o->dx, hs); sp_step(&o->dy, hs); } if (o->ring) sp_step(&o->sw, hs); }
        for (i = 0; i < nm; i++) sp_step(misc[i], hs);
        for (int r = 0; r < 6; r++) for (i = 0; i < sc_ro[r].n; i++) if (sc_ro[r].cl[i].o) sp_step(&sc_ro[r].cl[i].p, hs); }
    if (!g_motion) sc_snap_all();
    for (i = 0; i < sc_n; i++) { ScObj *o = &sc_o[i]; busy |= sp_moving(&o->ap); if (!o->spr) { busy |= sp_moving(&o->s) | sp_moving(&o->pr) | sp_moving(&o->dx) | sp_moving(&o->dy); } if (o->ring) busy |= sp_moving(&o->sw); }
    for (i = 0; i < nm; i++) busy |= sp_moving(misc[i]);
    for (int r = 0; r < 6; r++) { int on = ro_shown(r);                   /* a number on a page that doesn't show doesn't roll: it simply is the new number */
        for (i = 0; i < sc_ro[r].n; i++) { RCell *c = &sc_ro[r].cl[i]; if (!c->o) continue;
            if (!on) { c->o = 0; c->p.x = c->p.t = 1; c->p.v = 0; } else if (sp_moving(&c->p)) busy = 1; else { c->o = 0; c->p.x = 1; busy = 1; } } }
    if (sc_outro || sc_mini || sc_clk - sc_introT < 3 || liquid_age()<1.f) busy = 1;
    return busy;
}

/* ---- the pictures: drawn again only when what they show has changed */
/* Stagger the theme-specific text layers as the wave crosses the window.
   Use the same thresholds for dirty checking and drawing, even in reverse. */
static void ob_draw(ScObj *o,float w,float h) {
    switch (o->id) {
    case O_PLAYDX: case O_STAT: ph_cut=.29f; break;
    case O_EURING: case O_RCD: ph_cut=.365f; break;
    case O_EUTXT: ph_cut=.415f; break;
    case O_ONTXT: ph_cut=.505f; break;
    case O_NAV: ph_cut=.552f; break;
    case O_LOGO: ph_cut=.598f; break;
    case O_FRTXT: ph_cut=.645f; break;
    case O_DISC: case O_STEAM: ph_cut=.71f; break;
    default: ph_cut=.46f; break;
    }
    ob_paint(o,w,h);
    ph_cut=.46f;
}
static unsigned ob_sig(ScObj *o, float w, float h) { dg_sig = 1; dg_h = 2166136261u; dg_hf(w); dg_hf(h); dg_hf(gd_RS); ob_draw(o, w, h); dg_sig = 0; return dg_h | 1u; }
static void ob_free(ScObj *o) { GREL(o->rtv); GREL(o->srv); GREL(o->tex); o->sig = 0; o->cw = o->ch = 0; }
static void nt_free(void) { for (int k = 0; k < 64; k++) { GREL(nt_c[k].srv); GREL(nt_c[k].tex); nt_c[k].sig = 0; nt_c[k].wtry = 0; } }
static void sc_free_tex(void) { for (int i = 0; i < sc_n; i++) { ob_free(&sc_o[i]); sc_o[i].wtry = 0; } nt_free(); }
static int sc_shown(const ScObj *o) { return ob_vis(o) && (o->ap.x >= .003f || o->ap.t > 0); }
static int sc_sigs(void) {                                               /* 1 when a picture that shows must be drawn again */
    int ch = 0;
    for (int i = 0; i < sc_n; i++) { ScObj *o = &sc_o[i]; float r[4];
        if (!o->spr) continue;
        if (!sc_shown(o)) continue;                                         /* (a hidden page keeps its pictures: no drawing again when it comes back) */
        if (o->id == O_NBODY) continue;
        ob_rect(o, r); o->nsig = ob_sig(o, r[2], r[3]); if (o->nsig != o->sig || !o->srv) ch = 1; }
    return ch;
}
static int tex_make(int cw, int ch, int rtv, ID3D11Texture2D **tex, ID3D11ShaderResourceView **srv, ID3D11RenderTargetView **rv) {
    D3D11_TEXTURE2D_DESC d; memset(&d, 0, sizeof d); d.Width = (UINT)cw; d.Height = (UINT)ch; d.MipLevels = 0; d.ArraySize = 1; d.Format = DXGI_FORMAT_B8G8R8A8_UNORM;
    d.SampleDesc.Count = 1; d.Usage = D3D11_USAGE_DEFAULT; d.BindFlags = D3D11_BIND_SHADER_RESOURCE | D3D11_BIND_RENDER_TARGET; d.MiscFlags = D3D11_RESOURCE_MISC_GENERATE_MIPS;
    if (FAILED(ID3D11Device_CreateTexture2D(gd_dev, &d, NULL, tex)) || !*tex) return 0;
    ID3D11Device_CreateShaderResourceView(gd_dev, (ID3D11Resource *)*tex, NULL, srv);
    if (rtv && rv) { D3D11_RENDER_TARGET_VIEW_DESC rd; memset(&rd, 0, sizeof rd); rd.Format = DXGI_FORMAT_B8G8R8A8_UNORM; rd.ViewDimension = D3D11_RTV_DIMENSION_TEXTURE2D; rd.Texture2D.MipSlice = 0;
        ID3D11Device_CreateRenderTargetView(gd_dev, (ID3D11Resource *)*tex, &rd, rv); }
    return *srv != NULL;
}
static int d2_begin(int cw, int ch, float bx, float by) {             /* the scratch page, cleared where the picture goes */
    D2D1_MATRIX_3X2_F id; D2D1_RECT_F q; D2D1_COLOR_F z = { 0, 0, 0, 0 };
    id._11 = 1; id._12 = 0; id._21 = 0; id._22 = 1; id._31 = 0; id._32 = 0;
    ID2D1RenderTarget_BeginDraw(gd_rt); ID2D1RenderTarget_SetTransform(gd_rt, &id);
    q.left = 0; q.top = 0; q.right = (float)cw + 1; q.bottom = (float)ch + 1; ID2D1RenderTarget_PushAxisAlignedClip(gd_rt, &q, D2D1_ANTIALIAS_MODE_ALIASED);
    ID2D1RenderTarget_Clear(gd_rt, &z); dg_bx = bx; dg_by = by; dg_sig = 0; dg_tf0();
    return 1;
}
static int d2_end(void) { HRESULT hr; ID2D1RenderTarget_PopAxisAlignedClip(gd_rt); hr = ID2D1RenderTarget_EndDraw(gd_rt, NULL, NULL); dg_bx = dg_by = 0; if (hr == D2DERR_RECREATE_TARGET) gg_lost = 1; return SUCCEEDED(hr); }
static void d2_copy(ID3D11Texture2D *dst, int cw, int ch) { D3D11_BOX b; b.left = 0; b.top = 0; b.front = 0; b.right = (UINT)cw; b.bottom = (UINT)ch; b.back = 1; ID3D11DeviceContext_CopySubresourceRegion(gd_ctx, (ID3D11Resource *)dst, 0, 0, 0, 0, (ID3D11Resource *)gd_scr, 0, &b); }
static void ring_pass(ScObj *o, float S) {                              /* the arc, its glow and the knob, into the ring's own picture */
    float p[8], u[20]; uint32_t col; ID3D11ShaderResourceView *none = NULL; const float bf[4] = { 0, 0, 0, 0 };
    ring_params(o, S, p); col = (uint32_t)p[7];
    memset(u, 0, sizeof u); u[2] = (float)o->cw; u[3] = (float)o->ch; u[4] = (float)o->cw; u[5] = (float)o->ch; u[6] = 1;
    u[8] = S; u[9] = p[1]; u[10] = p[2]; u[11] = o->cw / gd_RS; u[12] = p[3]; u[13] = p[4]; u[14] = p[5]; u[15] = p[6];
    u[16] = ((col >> 16) & 255) / 255.f; u[17] = ((col >> 8) & 255) / 255.f; u[18] = (col & 255) / 255.f; u[19] = (ph_style() || g_wall >= WALL_OBSIDIAN);
    gd_target(o->rtv, o->cw, o->ch); ID3D11DeviceContext_OMSetBlendState(gd_ctx, gd_bpm, bf, 0xFFFFFFFF);
    gd_quad(gd_prg, none, u, 5); ID3D11DeviceContext_OMSetBlendState(gd_ctx, NULL, bf, 0xFFFFFFFF);
}
static void wall_pass(ScObj *o) {                                        /* build 46g: a wallpaper drawn small by the card, into its tile's own picture */
    float b[44], d[29]; const float bf[4] = { 0, 0, 0, 0 }; ID3D11ShaderResourceView *st = (o->sub == 0 || o->sub >= WALL_OBSIDIAN) ? gd_stad() : NULL;
    memset(b, 0, sizeof b); wp_fill(d, o->sub); memcpy(b + 8, d, 24 * sizeof(float));
    b[0] = 24 * gd_RS; b[1] = 6 * gd_RS; b[2] = 176 * gd_RS / 960; b[4] = .85f; b[5] = st ? d[24] : 0; b[6] = st ? d[25] : 0;
    memcpy(b+32,d+26,3*sizeof(float)); b[42]=1;
    gd_cbs_set(b, 11); gd_target(o->rtv, o->cw, o->ch); ID3D11DeviceContext_OMSetBlendState(gd_ctx, gd_bpm, bf, 0xFFFFFFFF);
    gd_full(gd_pwp, st, NULL, NULL); ID3D11DeviceContext_OMSetBlendState(gd_ctx, NULL, bf, 0xFFFFFFFF);
}
static void gd_state(void) {                                            /* everything the passes need, set again after Direct2D has drawn */
    ID3D11SamplerState *ss[2]; ID3D11Buffer *cb[2]; const float bf[4] = { 0, 0, 0, 0 };
    ss[0] = gd_sl; ss[1] = gd_st; cb[0] = gd_cbe; cb[1] = gd_cbs;
    ID3D11DeviceContext_IASetInputLayout(gd_ctx, NULL); ID3D11DeviceContext_RSSetState(gd_ctx, gd_ras); ID3D11DeviceContext_OMSetDepthStencilState(gd_ctx, NULL, 0);
    ID3D11DeviceContext_GSSetShader(gd_ctx, NULL, NULL, 0); ID3D11DeviceContext_PSSetSamplers(gd_ctx, 0, 2, ss);
    ID3D11DeviceContext_PSSetConstantBuffers(gd_ctx, 0, 2, cb); ID3D11DeviceContext_VSSetConstantBuffers(gd_ctx, 1, 1, &gd_cbs);
    ID3D11DeviceContext_OMSetBlendState(gd_ctx, NULL, bf, 0xFFFFFFFF);
}
static int ob_raster(ScObj *o, int *rings) {                            /* one picture into its own texture, and its mips */
    float r[4]; int cw, ch;
    ob_rect(o, r); cw = (int)ceilf(r[2] * gd_RS - .01f); ch = (int)ceilf(r[3] * gd_RS - .01f);
    if (cw < 1) cw = 1; if (ch < 1) ch = 1; if (cw > gd_scw - 2) cw = gd_scw - 2; if (ch > gd_sch - 2) ch = gd_sch - 2;
    if (!o->tex || o->cw != cw || o->ch != ch) { ob_free(o); if (!tex_make(cw, ch, o->ring || o->wpv, &o->tex, &o->srv, &o->rtv)) { ob_free(o); return 0; } o->cw = cw; o->ch = ch; }
    d2_begin(cw, ch, 0, 0); ob_draw(o, r[2], r[3]); if (!d2_end()) return 0;
    d2_copy(o->tex, cw, ch);
    if ((o->ring || o->wpv) && o->rtv) { if (!(*rings)++) gd_state(); if (o->wpv) wall_pass(o); else ring_pass(o, r[2]); }
    ID3D11DeviceContext_GenerateMips(gd_ctx, o->srv); o->sig = o->nsig; o->ver++; return 1;
}
static unsigned nt_sig(int k) { dg_h = 2166136261u; dg_hi((int)nt_gen); dg_hi(k); dg_hf(gd_RS); dg_hi(sc_v.empty); dg_hi(sc_v.loading); dg_hi(g_lang); return dg_h | 1u; }
static int nt_count(void) { int nk = (int)ceilf(nt_H / NT_CH); return nk > 64 ? 64 : nk < 1 ? 1 : nk; }
static int nt_raster(int k) {                                            /* one piece (512 high) of the patch notes */
    NChunk *c = &nt_c[k]; float y0 = k * NT_CH, hh = fminf(NT_CH, nt_H - y0); unsigned sig = nt_sig(k); int cw, ch;
    if (c->srv && c->sig == sig) return 0;
    cw = (int)ceilf(660 * gd_RS); ch = (int)ceilf(hh * gd_RS); if (ch < 1) ch = 1; if (cw > gd_scw - 2) cw = gd_scw - 2; if (ch > gd_sch - 2) ch = gd_sch - 2;
    if (!c->tex || c->cw != cw || c->ch != ch) { GREL(c->srv); GREL(c->tex); if (!tex_make(cw, ch, 0, &c->tex, &c->srv, NULL)) { GREL(c->srv); GREL(c->tex); return 0; } c->cw = cw; c->ch = ch; }
    d2_begin(cw, ch, 0, -y0); nt_draw(y0, y0 + hh); if (!d2_end()) return 0;
    d2_copy(c->tex, cw, ch); ID3D11DeviceContext_GenerateMips(gd_ctx, c->srv); c->sig = sig; c->ver++; return 1;
}
static void sc_raster(void) {                                            /* the pictures that show and changed */
    int rings = 0; ScObj *nb = NULL;
    for (int i = 0; i < sc_n; i++) { ScObj *o = &sc_o[i];
        if (o->id == O_NBODY) nb = o;
        if (!o->spr || o->id == O_NBODY || !sc_shown(o) || (o->srv && o->nsig == o->sig)) continue;
        ob_raster(o, &rings); }
    if (nb && sc_shown(nb)) { float r[4]; ob_rect(nb, r);                /* the notes: the pieces near the part in view (the rest at a quiet moment) */
        for (int k = 0, nk = nt_count(); k < nk; k++) { float top = r[1] + k * NT_CH; if (top + NT_CH >= 150 - 200 && top <= 568 + 200) nt_raster(k); } }
}
static int sc_warm(void) {                                               /* a quiet moment: one picture not drawn yet (another page, the menu, the notes) drawn ahead */
    int rings = 0;
    if (!gd_dev || !gd_scratch()) return 0;
    for (int i = 0; i < sc_n; i++) { ScObj *o = &sc_o[i]; float r[4];
        if (!o->spr || o->srv || o->wtry || o->ring || o->id == O_NBODY) continue;
        o->wtry = 1; ob_rect(o, r); o->nsig = ob_sig(o, r[2], r[3]); ob_raster(o, &rings); return 1; }
    for (int k = 0, nk = nt_count(); k < nk; k++) { NChunk *c = &nt_c[k];
        if (c->wtry || (c->srv && c->sig == nt_sig(k))) continue;
        c->wtry = 1; nt_raster(k); return 1; }
    return 0;
}

/* ---- the passes of a frame.
   A whole frame: the silk (drawn again only when it moved), then the three levels, each: its blurs only where its panes read
   them, its glass only where its panes are (elsewhere the picture under it, copied), its pictures over it.
   A small frame: when only pictures of the first level changed (a number rolling, a ring's hand) and no glass above reads
   that place, only their boxes are drawn again, over the first level's glass kept from the last whole frame.
   The picture on the screen is the same either way. */
typedef struct { const void *who; ID3D11ShaderResourceView *srv; unsigned ver; int lv; float u[16], r[4]; } SprD;
static SprD gg_sl[2][SC_MAX + 64]; static int gg_sn[2], gg_cur; static GgCE gg_ce[2][3]; static int gg_cn[2][3]; static float gg_bgk[12], gg_pfn[8];
static int sc_collect(int lv, GgCE *ce) {                               /* a level's panes, and what its glass shader reads with them */
    int n = 0, mouse = sc_mx > -900; float *E = &ce->E[0][0], RS = gd_RS, LX, LY;
    for (int i = 0; i < sc_n && n < 64; i++) { ScObj *o = &sc_o[i]; XF X; float a, r[4], w, h, x, y, rad, age, pR, tn[4], *f, m;
        if (o->spr || o->lv != lv || !ob_vis(o)) continue;
        X = ob_xf(o); a = X.a * ob_alpha(o); if (!o->sec && a < .003f) continue;
        ob_rect(o, r); w = r[2] * X.sc; h = r[3] * X.sc; if (w < .5f || h < .5f) continue;
        x = X.cx - w / 2; y = X.cy - h / 2; rad = fminf(fminf(ob_radius(o) * X.sc, w / 2), h / 2);
        age = (float)(sc_clk - o->pt); pR = (14 + 260 * (1 - expf(-age / .3f))) * RS; ob_tint(o, tn);
        f = E + n * 32; memset(f, 0, 32 * sizeof *f);
        f[0] = x * RS; f[1] = y * RS; f[2] = w * RS; f[3] = h * RS; f[4] = (o->id==O_HEROIC ? rad*(1-.52f*q_ss(.32f,.9f,ph_phase())) : rad) * RS; f[5] = (float)o->kind; f[6] = q_c1(a); f[7] = (float)o->grp;
        f[8] = o->hv; f[9] = o->pr.x; f[10] = o->lens; f[11] = o->frost; f[12] = (o->hasp ? o->px : X.cx) * RS; f[13] = (o->hasp ? o->py : X.cy) * RS; f[14] = pR; f[15] = ob_mag(o);
        f[16] = tn[0]; f[17] = tn[1]; f[18] = tn[2]; f[19] = tn[3]; f[20] = o->rim;
        if ((ph_style() || g_wall >= WALL_OBSIDIAN) && o->kind != K_WHITE) {
            float rest = o->kind == K_DOME ? .85f : liquid_on() ? .72f : .54f;
            f[20] *= q_lp(rest, .96f, q_c1(o->hv + o->pr.x));
        }
        f[21] = o->sh; f[22] = o->hv * .6f; f[23] = o->sec ? 1.f : 0.f;
        m = (o->sh > 0 ? 44 : 3) * RS; f[24] = x * RS - m; f[25] = y * RS - m; f[26] = (x + w) * RS + m; f[27] = (y + h) * RS + m; f[28] = ob_kg(o);
        if (f[9] <= .002f) f[12] = f[13] = f[14] = 0;                    /* (the press glow's place and size count only while pressed: the shader skips them) */
        n++; }
    {   float x0 = 1e9f, y0 = 1e9f, x1 = -1e9f, y1 = -1e9f; int any = 0;                     /* one group (the Discord menu): one box for all its panes */
        for (int i = 0; i < n; i++) { float *f = E + i * 32; if (f[7] < .5f) continue; any = 1; x0 = fminf(x0, f[24]); y0 = fminf(y0, f[25]); x1 = fmaxf(x1, f[26]); y1 = fmaxf(y1, f[27]); }
        if (any) for (int i = 0; i < n; i++) { float *f = E + i * 32; if (f[7] < .5f) continue; f[24] = x0; f[25] = y0; f[26] = x1; f[27] = y1; } }
    LX = -.62f + (mouse ? (sc_mx / 960 - .5f) * .45f : 0); LY = -.78f + (mouse ? (sc_my / 600 - .5f) * .3f : 0);
    ce->G0[0] = sc_gv[2].x; ce->G0[1] = sc_gv[1].x; ce->G0[2] = sc_gv[0].x / .3f; ce->G0[3] = 1.3f;
    ce->G1[0] = LX; ce->G1[1] = LY; ce->G1[2] = sc_mx * gd_RS; ce->G1[3] = sc_my * gd_RS;
    ce->G2[0] = g_glo.glint && mouse ? 1.f : 0.f; ce->G2[1] = liquid_on() ? 1.f : 0.f; ce->G2[2] = q_c1(sc_gv[5].x) * sc_gv[4].x * .5f; ce->G2[3] = (ph_style() || g_wall >= WALL_OBSIDIAN);
    ce->TC[0] = sc_gv[6].x; ce->TC[1] = sc_gv[7].x; ce->TC[2] = sc_gv[8].x; ce->TC[3] = liquid_on() ? (float)sc_ambq : 0;
    ce->RR[0] = (float)gd_W; ce->RR[1] = (float)gd_H; ce->RR[2] = gd_RS; ce->RR[3] = (float)n;
    return n;
}
static void sc_qp(float *u, float x, float y, float w, float h, float op, float lod, const float *clip, float fe, float shA, float shL) {
    memset(u, 0, 16 * sizeof *u);
    u[0] = x * gd_RS; u[1] = y * gd_RS; u[2] = w * gd_RS; u[3] = h * gd_RS; u[4] = (float)gd_W; u[5] = (float)gd_H; u[6] = op; u[7] = lod;
    if (clip) { u[8] = clip[0] * gd_RS; u[9] = clip[1] * gd_RS; u[10] = clip[2] * gd_RS; u[11] = clip[3] * gd_RS; }
    u[12] = fe * gd_RS; u[13] = shA; u[14] = shL;
}
static int sl_put(SprD *L, int n, const void *who, ID3D11ShaderResourceView *srv, unsigned ver, int lv, const float *u) {
    SprD *e; if (n >= SC_MAX + 64) return n;
    e = &L[n]; e->who = who; e->srv = srv; e->ver = ver; e->lv = lv; memcpy(e->u, u, sizeof e->u);
    e->r[0] = floorf(u[0]) - 2; e->r[1] = floorf(u[1]) - 2; e->r[2] = ceilf(u[0] + u[2]) + 2; e->r[3] = ceilf(u[1] + u[3]) + 2;
    return n + 1;
}
static float sc_glint(void) {                                          /* build 46g: the light that runs over the title every 6 s (screen x of its line; 0 = none) */
    double gp = fmod(sc_ambq + 3.5, 6.0) / 1.4;
    return sc_ambon && gp < 1 ? (float)((180 + 660 * gp) * gd_RS) : 0;
}
static int sc_list(SprD *L) {                                           /* every picture that shows, in the order drawn, with where and how */
    int n = 0;
    for (int lv = 1; lv <= 3; lv++) for (int i = 0; i < sc_n; i++) { ScObj *o = &sc_o[i]; XF X; float r[4], u[16], op, cx0, cy0, x, y, w, h, lod, a;
        if (!o->spr || o->lv != lv || !ob_vis(o)) continue;
        a = o->ap.x; if (a < .003f) continue;
        X = ob_xf(o); op = X.a * ob_op(o); if (op < .003f) continue;
        ob_rect(o, r); cx0 = r[0] + r[2] / 2; cy0 = r[1] + r[3] / 2; lod = (1 - q_c1(a)) * 2.4f + ob_lod(o);
        x = X.cx - (cx0 - r[0]) * X.sc; y = X.cy - (cy0 - r[1]) * X.sc;
        if (fabsf(X.sc - 1) < 1e-4f && q_c1(a) > .999f) { x = roundf(x * gd_RS) / gd_RS; y = roundf(y * gd_RS) / gd_RS; }
        if (o->id == O_NBODY) { float cl[4] = { GCL + 8, 150, 692, 418 }; int nk = (int)ceilf(nt_H / NT_CH); if (nk > 64) nk = 64;
            for (int k = 0; k < nk; k++) if (nt_c[k].srv) { sc_qp(u, x, y + k * NT_CH * X.sc, nt_c[k].cw / gd_RS * X.sc, nt_c[k].ch / gd_RS * X.sc, op, lod, cl, o->fe, 0, 0);
                n = sl_put(L, n, &nt_c[k], nt_c[k].srv, nt_c[k].ver, lv, u); }
            continue; }
        if (!o->srv) continue;
        w = o->cw / gd_RS * X.sc; h = o->ch / gd_RS * X.sc;
        if (o->id==O_HEROICO) {
            float k=q_ss(.32f,.90f,ph_phase()), blend=q_ss(.32f,.68f,k);
            float scale=1.f-.31f*(4.f*k*(1.f-k));
            op*=o->sub ? blend : 1.f-blend;
            if (op<.001f) continue;
            x+=w*.5f*(1.f-scale); y+=h*.5f*(1.f-scale); w*=scale; h*=scale;
        }
        if (o->id==O_HERO) {
            float reveal=q_ss(.31f,.89f,ph_phase()), fade=q_ss(.03f,.48f,ph_phase());
            op*=o->sub ? reveal : 1.f-fade;
            if (op<.001f) continue;
            y+=X.sc*(o->sub ? 14*(1-reveal) : -16*fade);
        }
        if (o->id == O_HERO) { sc_qp(u, x, y, w, h, op, lod, NULL, o->fe, .22f, log2f(5 * gd_RS) + .5f); u[15] = (ph_style() || g_wall >= WALL_OBSIDIAN) ? 0 : sc_glint(); }
        else sc_qp(u, x, y, w, h, op, lod, NULL, o->fe, 0, 0);
        n = sl_put(L, n, o, o->srv, o->ver, lv, u); }
    return n;
}
static float gg_fr(const GgCE *ce, const float *f) { return q_c1(f[11] * ce->G0[2]) * q_lp(.3f, 1, q_c1(f[6])); }       /* a pane's frost, as its shader works it out */
static float gg_rf(const GgCE *ce, const float *f) { return (19 * f[10] * ce->G0[1] * q_c1(f[6]) + 8) * gd_RS + 2; }   /* how far past its box it reads (bend, colour split) */
static void sc_need(const GgCE *ce, int n, GgRL *qL, GgRL *qH, GgRL *pb) {    /* pb: where the glass draws; qL, qH: where it reads the light, the heavy blur */
    qL->n = qH->n = pb->n = 0;
    for (int i = 0; i < n; i++) { const float *f = &ce->E[i * 8][0], *b = f + 24; float fr, m;
        rl_add(pb, b[0], b[1], b[2], b[3]);
        if (f[23] > .5f || q_c1(f[6]) < .003f || (int)(f[5] + .5f) == K_SOLID) continue;
        fr = gg_fr(ce, f); if (fr <= .001f) continue;
        m = gg_rf(ce, f); rl_add(qL, b[0] - m, b[1] - m, b[2] + m, b[3] + m);
        if (fr > .49f) rl_add(qH, b[0] - m, b[1] - m, b[2] + m, b[3] + m); }
}
static int sc_looks(const GgCE *ce, int n, const float *d) {           /* 1 when this level's glass draws in the box d, or reads the picture there */
    for (int i = 0; i < n; i++) { const float *f = &ce->E[i * 8][0], *b = f + 24; float m = 0, fr;
        if (f[23] > .5f || q_c1(f[6]) < .003f) continue;
        if ((int)(f[5] + .5f) != K_SOLID) { fr = gg_fr(ce, f); m = gg_rf(ce, f) + (fr > .49f ? 236 : fr > .001f ? 56 : 2); }
        if (d[0] < b[2] + m && d[2] > b[0] - m && d[1] < b[3] + m && d[3] > b[1] - m) return 1; }
    return 0;
}
static void gg_level(int lv, GgT *src, GgT *dst, const SprD *L, int nL) {
    const float bf[4] = { 0, 0, 0, 0 }; const GgCE *ce = &gg_ce[gg_cur][lv - 1]; int n = gg_cn[gg_cur][lv - 1];
    ID3D11DeviceContext_CopyResource(gd_ctx, (ID3D11Resource *)dst->t, (ID3D11Resource *)src->t);
    if (n) { GgRL qL, qH, pb; sc_need(ce, n, &qL, &qH, &pb); gd_pyr(src, &qL, &qH);
        ID3D11DeviceContext_UpdateSubresource(gd_ctx, (ID3D11Resource *)gd_cbe, 0, NULL, ce, 0, 0);
        gd_target(dst->r, dst->w, dst->h); ID3D11DeviceContext_OMSetBlendState(gd_ctx, NULL, bf, 0xFFFFFFFF);
        gd_boxes(dst, &pb, gd_plv, src->v, gt_LI.v, gt_HE.v); }
    if (lv == 1) ID3D11DeviceContext_CopyResource(gd_ctx, (ID3D11Resource *)gt_P1.t, (ID3D11Resource *)dst->t);
    gd_target(dst->r, dst->w, dst->h); ID3D11DeviceContext_OMSetBlendState(gd_ctx, gd_bpm, bf, 0xFFFFFFFF);
    for (int k = 0; k < nL; k++) if (L[k].lv == lv) gd_quad(gd_psp, L[k].srv, L[k].u, 4);
    ID3D11DeviceContext_OMSetBlendState(gd_ctx, NULL, bf, 0xFFFFFFFF);
}
static void gg_part(const SprD *L, int nL, const GgRL *dr) {            /* a small frame: in each box, the first glass as kept, then every picture there in order */
    const float bf[4] = { 0, 0, 0, 0 };
    for (int i = 0; i < dr->n; i++) { const float *d = dr->r[i]; D3D11_RECT q; D3D11_BOX b;
        q.left = (LONG)floorf(d[0]); q.top = (LONG)floorf(d[1]); q.right = (LONG)ceilf(d[2]); q.bottom = (LONG)ceilf(d[3]);
        if (q.left < 0) q.left = 0; if (q.top < 0) q.top = 0; if (q.right > gd_W) q.right = gd_W; if (q.bottom > gd_H) q.bottom = gd_H;
        if (q.right <= q.left || q.bottom <= q.top) continue;
        b.left = (UINT)q.left; b.top = (UINT)q.top; b.right = (UINT)q.right; b.bottom = (UINT)q.bottom; b.front = 0; b.back = 1;
        ID3D11DeviceContext_CopySubresourceRegion(gd_ctx, (ID3D11Resource *)gt_A.t, 0, (UINT)q.left, (UINT)q.top, 0, (ID3D11Resource *)gt_P1.t, 0, &b);
        gd_target(gt_A.r, gd_W, gd_H); ID3D11DeviceContext_OMSetBlendState(gd_ctx, gd_bpm, bf, 0xFFFFFFFF);
        ID3D11DeviceContext_RSSetState(gd_ctx, gd_rss); ID3D11DeviceContext_RSSetScissorRects(gd_ctx, 1, &q);
        for (int k = 0; k < nL; k++) { const float *r = L[k].r; if (r[0] < q.right && r[2] > q.left && r[1] < q.bottom && r[3] > q.top) gd_quad(gd_psp, L[k].srv, L[k].u, 4); }
        ID3D11DeviceContext_RSSetState(gd_ctx, gd_ras); ID3D11DeviceContext_OMSetBlendState(gd_ctx, NULL, bf, 0xFFFFFFFF); }
}
static int gg_render(void) {                                            /* 1 when a frame went to the screen (0: nothing on it changed, or no card) */
    float u[8], bgk[12]; HRESULT hr; int cur, nL, full, i; SprD *L, *P; GgRL dr;
    if (!gd_sc || !gd_bb) return 0;
    if (!gt_on && !gt_alloc()) return 0;
    if (!gd_scratch()) return 0;
    /* The small alternative sidebar mark is needed at the midpoint.
       Load both variants once after startup, DPI changes and device resets. */
    if (!gi_n) {
        int p=(int)ceilf(38*gd_RS-.01f), q=(int)ceilf(36*gd_RS-.01f);
        if (ph_icon) gi_get(&ph_icon,p,p);
        if (gg_icon) gi_get(&gg_icon,q,q);
    }
    sc_raster();
    if (gg_lost) return 0;
    gd_state();
    cur = gg_cur ^ 1; L = gg_sl[cur]; P = gg_sl[gg_cur];
    for (i = 0; i < 3; i++) gg_cn[cur][i] = sc_collect(i + 1, &gg_ce[cur][i]);
    nL = sc_list(L);
    bgk[0] = (float)gd_W; bgk[1] = (float)gd_H; bgk[2] = sc_wall == WALL_OBSIDIAN && sp_wal.x == 1.f && ph_phase()==0 ? 0 : (float)sc_ambq; bgk[3] = sc_gv[3].x; bgk[4] = (float)sc_wall; bgk[5] = sp_wal.x;
    bgk[6] = liquid_on() && g_glo.glint && sc_mx > -900 ? 1.f : 0.f;
    bgk[7] = bgk[6] ? sc_mx : 0; bgk[8] = bgk[6] ? sc_my : 0; bgk[9] = liquid_age();
    bgk[11] = ph_phase();
    bgk[10] = liquid_on() ? sc_o[o_play].hv*q_c1(sc_o[o_play].ap.x) : 0;
    memset(u, 0, sizeof u); u[0] = (float)gd_W; u[1] = (float)gd_H; u[2] = gd_RS; u[3] = sw_S.x; u[4] = sw_Y.x * gd_RS; u[5] = q_c1(sw_A.x);
    full = gt_new || memcmp(bgk, gg_bgk, sizeof bgk) || memcmp(u, gg_pfn, sizeof u) || nL != gg_sn[gg_cur];
    for (i = 0; i < 3 && !full; i++) full = gg_cn[cur][i] != gg_cn[gg_cur][i] || memcmp(&gg_ce[cur][i], &gg_ce[gg_cur][i], 80 + (size_t)gg_cn[cur][i] * 128);
    dr.n = 0;
    for (i = 0; i < nL && !full; i++) { const SprD *a = &L[i], *b = &P[i];
        if (a->who != b->who || a->lv != b->lv) full = 1;
        else if (a->srv != b->srv || a->ver != b->ver || memcmp(a->u, b->u, sizeof a->u)) {
            if (a->lv != 1) full = 1; else { rl_add(&dr, a->r[0], a->r[1], a->r[2], a->r[3]); rl_add(&dr, b->r[0], b->r[1], b->r[2], b->r[3]); } } }
    for (i = 0; i < dr.n && !full; i++) full = sc_looks(&gg_ce[cur][1], gg_cn[cur][1], dr.r[i]) || sc_looks(&gg_ce[cur][2], gg_cn[cur][2], dr.r[i]);
    gg_cur = cur; gg_sn[cur] = nL;
    if (!full && !dr.n) { gs_alpha(q_c1(sw_A.x) * q_ss(.75f, 1, sw_S.x)); return 0; }   /* nothing on the screen changed */
    if (full) {
        if (gt_new || memcmp(bgk, gg_bgk, sizeof bgk)) { float b[44], k = q_c1(sp_wal.x); ID3D11ShaderResourceView *st; memset(b, 0, sizeof b);
            for (i = 0; i < 29; i++) wp_cur[i] = wp_from[i] + (wp_to[i] - wp_from[i]) * k;     /* the wallpaper, part way through its fade */
            st = bgk[11]>0 || wp_cur[24] > 0 || wp_cur[25] > 0 ? gd_stad() : NULL;
            b[6] = st ? wp_cur[25] : 0; b[2] = gd_RS; b[3] = (float)sc_ambq * .8f; b[4] = sc_gv[3].x; b[5] = st ? wp_cur[24] : 0; b[7] = (float)sc_ambq; memcpy(b + 8, wp_cur, 24 * sizeof(float));
            memcpy(b+32,wp_cur+26,3*sizeof(float)); b[35]=bgk[11];
            b[36]=bgk[7]; b[37]=bgk[8]; b[38]=bgk[6]; b[39]=bgk[10];
            b[40]=ripple_x; b[41]=ripple_y; b[42]=bgk[9];
            gd_cbs_set(b, 11); gd_target(gt_BG.r, gd_W, gd_H); gd_full(gd_pbg, st, NULL, NULL); memcpy(gg_bgk, bgk, sizeof bgk); }
        gg_level(1, &gt_BG, &gt_A, L, nL); gg_level(2, &gt_A, &gt_B, L, nL); gg_level(3, &gt_B, &gt_A, L, nL);
        memcpy(gg_pfn, u, sizeof u); gt_new = 0;
    } else gg_part(L, nL, &dr);
    gd_cbs_set(u, 2); gd_target(gd_bb, gd_W, gd_H); gd_full(gd_pfn, gt_A.v, NULL, NULL);
    gd_target(gd_bb, gd_W, gd_H);
#if defined(PSO_SHOT) && defined(OBSIDIAN_TEST)
    test_capture();
#endif
    hr = IDXGISwapChain1_Present(gd_sc, 1, 0);
    if (hr == DXGI_ERROR_DEVICE_REMOVED || hr == DXGI_ERROR_DEVICE_RESET) { llog("gpu: the graphics card was reset (0x%08lx)", (unsigned long)hr); gg_lost = 1; }
    gs_alpha(q_c1(sw_A.x) * q_ss(.75f, 1, sw_S.x));
    return 1;
}

/* ---- the window */
static void gg_free_big(void) { gt_free(); sc_free_tex(); gd_scratch_free(); }
static void gg_size(int *ww, int *wh, const RECT *wa) {
    float rs = g_dpi / 96.f, aw = (float)(wa->right - wa->left), ah = (float)(wa->bottom - wa->top);
    if (960 * rs > aw) rs = aw / 960; if (600 * rs > ah) rs = ah / 600;
    *ww = (int)(960 * rs + .5f); *wh = (int)(600 * rs + .5f);
}
static int gg_init(void) {                                              /* before the window: the DLLs, the card, the shaders */
    if (!gd_load() || !gd_device()) { gd_release_device(); llog("gpu: off, the launcher draws as build 46f"); return 0; }
    g_gpu = 1; return 1;
}
static void gg_off(void) { sc_free_tex(); gd_release_device(); g_gpu = 0; llog("gpu: off, the launcher draws as build 46f"); }
static void sc_intro(void) {
    sc_introT = sc_clk; sw_S.x = .94f; sw_S.v = 0; sw_S.t = 1; sw_A.x = 0; sw_A.v = 0; sw_A.t = 1; sw_Y.x = 0; sw_Y.v = 0; sw_Y.t = 0;
    for (int i = 0; i < sc_n; i++) { ScObj *o = &sc_o[i]; o->ap.x = 0; o->ap.v = 0; o->ap.t = 0; o->want = ob_on(o) ? 1.f : 0.f; o->when = sc_clk + .05 + o->delay;
        sp_set(&o->ap, o->spr ? .48f : .6f, o->spr ? .92f : .74f); }
    if (!g_motion) sc_snap_all();
    sc_wake = 1;
}
static void gg_intro(void) { sc_tl = now_s(); sc_sync(); sc_intro(); g_intro_on = 0; }
static void gg_minimize(HWND h) {
    dmenu_set(h, 0);
    if (!g_motion || !IsWindowVisible(h) || IsIconic(h)) { ShowWindow(h, SW_MINIMIZE); return; }
    sc_mini = 1; sw_S.t = .3f; sw_Y.t = 200; sw_A.t = 0; sc_wake = 1;
}
static int gg_attach(HWND h) {
    HMONITOR mon = MonitorFromWindow(h, MONITOR_DEFAULTTONEAREST); MONITORINFO mi; RECT rc; int ww, wh;
    memset(&mi, 0, sizeof mi); mi.cbSize = sizeof mi; GetMonitorInfoW(mon, &mi);
    gg_size(&ww, &wh, &mi.rcWork);
    SetWindowPos(h, NULL, mi.rcWork.left + (mi.rcWork.right - mi.rcWork.left - ww) / 2, mi.rcWork.top + (mi.rcWork.bottom - mi.rcWork.top - wh) / 2, ww, wh, SWP_NOZORDER | SWP_NOACTIVATE);
    {   MARGINS mg = { 0, 0, 0, 0 }; DWORD v; BOOL t = TRUE; DwmExtendFrameIntoClientArea(h, &mg);
        v = 1; DwmSetWindowAttribute(h, 33, &v, sizeof v); v = 0xFFFFFFFE; DwmSetWindowAttribute(h, 34, &v, sizeof v);
        v = 1; DwmSetWindowAttribute(h, 2, &v, sizeof v); DwmSetWindowAttribute(h, 3, &t, sizeof t); }
    GetClientRect(h, &rc);
    if (!gd_attach_hwnd(h, rc.right - rc.left, rc.bottom - rc.top) || !gd_scratch()) { llog("gpu: the window can't show the card's picture"); return 0; }
    if (!gg_icon) gg_icon = load_image_mem(GG_ICON_PNG, (UINT)sizeof GG_ICON_PNG);
    sc_build(); gs_make(h); KillTimer(h, 4); CloseHandle(CreateThread(NULL, 0, gg_probe, NULL, 0, NULL));                           /* the 16 ms timer only while the window is dragged */
    llog("gpu: on, %dx%d, scale %.2f", gd_W, gd_H, gd_RS);
    return 1;
}
static void gg_rebuild(HWND h) {                                        /* the card was reset (driver update, sleep): everything again */
    RECT rc; static double last;
    if (now_s() - last < 1.0) return;
    last = now_s(); gg_free_big(); gd_release_device(); gg_lost = 0;
    if (!gd_device() || !GetClientRect(h, &rc) || !gd_attach_hwnd(h, rc.right - rc.left, rc.bottom - rc.top)) { gg_lost = 1; return; }
    llog("gpu: the picture came back after a reset");
}
static void gg_resize(int w, int h) {
    if (w < 8 || h < 8 || !gd_sc || (w == gd_W && h == gd_H)) return;
    GREL(gd_bb); gt_free(); gd_scratch_free(); sc_free_tex();
    ID3D11DeviceContext_OMSetRenderTargets(gd_ctx, 0, NULL, NULL); ID3D11DeviceContext_Flush(gd_ctx);
    if (FAILED(IDXGISwapChain1_ResizeBuffers(gd_sc, 0, (UINT)w, (UINT)h, DXGI_FORMAT_UNKNOWN, 0))) { gg_lost = 1; return; }
    gd_W = w; gd_H = h; gd_RS = w / 960.f;
    if (!gd_bbuf()) gg_lost = 1;
    sc_wake = 1;
}
static int gs_bw, gs_bh;
static void gs_sync(HWND h, int show) {
    RECT r; if (!gs_w) return;
    if (!show) { ShowWindow(gs_w, SW_HIDE); return; }
    GetWindowRect(h, &r);
    if (!gs_built || gs_bw != r.right - r.left || gs_bh != r.bottom - r.top) { gs_build(h, gs_a < 0 ? 0 : gs_a); gs_bw = r.right - r.left; gs_bh = r.bottom - r.top; }
    else gs_follow(h);
    ShowWindow(gs_w, SW_SHOWNOACTIVATE);
}
/* one turn of the loop: the data, the springs, a frame when something changed. wait: sleep until the next thing to do */
static void gg_tick(int wait) {
    HWND h = g_wnd; double now = now_s(), rdt = now - sc_tl; float dt; int amb, busy, vis;
    if (!h || !IsWindow(h)) { if (wait) MsgWaitForMultipleObjects(0, NULL, FALSE, 50, QS_ALLINPUT); return; }
    if (gg_lost) { gg_rebuild(h); if (gg_lost) { if (wait) MsgWaitForMultipleObjects(0, NULL, FALSE, 250, QS_ALLINPUT); return; } }
    if (rdt < 0) rdt = 0; sc_tl = now; sc_clk += rdt; dt = (float)(rdt > .05 ? .05 : rdt);
    vis = IsWindowVisible(h) && !IsIconic(h);
    if (!vis) { sc_ambon = 0; if (wait) MsgWaitForMultipleObjects(0, NULL, FALSE, 250, QS_ALLINPUT); return; }
    amb = g_motion && !gd_warp && GetForegroundWindow() == h && g_state != ST_RUNNING;
    if (amb) sc_amb += dt;
    sc_ambq = floor(sc_amb * 30) / 30;                                   /* the silk, the glows and the online dot move in 30 steps a second */
    sc_sync();
    /* The clock and counts still refresh. Only roll while continuously active,
       so restoring the window never animates stale digits. */
    if (!amb || !sc_ambon) ro_finish_all();
    if (amb != sc_ambon) { sc_ambon = amb; sc_wake = 1; }
    busy = sc_update(dt);
    if (sc_mini && sw_A.x < .02f) { sc_mini = 0; ShowWindow(h, SW_MINIMIZE); return; }
    if (sc_outro && sc_clk - sc_outro_t > .16 && sw_A.x < .02f) { DestroyWindow(h); return; }
    busy |= sc_sigs();
    if (busy || sc_wake || sc_ambq != gg_ambd) { sc_wake = 0; gg_ambd = sc_ambq;
        if (gg_render()) { gg_last = now_s(); return; }
        if (busy) { if (wait) MsgWaitForMultipleObjects(0, NULL, FALSE, 12, QS_ALLINPUT); return; } }   /* (nothing new to show yet: a short wait, not a spin) */
    if (sc_warm()) return;                                               /* (and straight back: the next one, or the wait) */
    if (wait) {
        double due = .25; FILETIME ft; ULONGLONG ms;
        if (amb) due = fmin(due, (floor(sc_amb * 30) + 1) / 30 - sc_amb + .001);
        if (sp_toast.t > 0) due = fmin(due, sc_toast_t0 + 2.41 - sc_clk);
        GetSystemTimeAsFileTime(&ft); ms = (((ULONGLONG)ft.dwHighDateTime << 32) | ft.dwLowDateTime) / 10000; due = fmin(due, (1000 - (double)(ms % 1000)) / 1000.0 + .004);
        if (due < .001) due = .001;
        MsgWaitForMultipleObjects(0, NULL, FALSE, (DWORD)(due * 1000 + .5), QS_ALLINPUT);
    }
}
static void gg_loop(void) { gg_tick(1); }

/* the window's messages the card's picture answers itself (1 = answered, *r the answer) */
static void gg_track(HWND h, int nc) { TRACKMOUSEEVENT te; te.cbSize = sizeof te; te.dwFlags = TME_LEAVE | (nc ? TME_NONCLIENT : 0); te.hwndTrack = h; te.dwHoverTime = 0; TrackMouseEvent(&te); }
static int gg_wndproc(HWND h, UINT msg, WPARAM w, LPARAM l, LRESULT *r) {
    float RS = gd_RS > 0 ? gd_RS : 1;
    *r = 0;
    switch (msg) {
    case WM_NCHITTEST: {
        POINT p; ScHit t; float x, y, card[4] = { GCL, 98, 708, 478 }, menu[4] = { 212, 374, 256, 154 };
        p.x = GET_X_LPARAM(l); p.y = GET_Y_LPARAM(l); ScreenToClient(h, &p); x = p.x / RS; y = p.y / RS;
        *r = (sc_outro || sc_acting || sc_hit(x, y, &t) || (sc_page == 1 && q_in(x, y, card, 0)) || (g_dmenu && q_in(x, y, menu, 0))) ? HTCLIENT : HTCAPTION;
        return 1; }
    case WM_MOUSEMOVE: gg_track(h, 0); sc_move(GET_X_LPARAM(l) / RS, GET_Y_LPARAM(l) / RS); return 1;
    case WM_NCMOUSEMOVE: { POINT p; p.x = GET_X_LPARAM(l); p.y = GET_Y_LPARAM(l); ScreenToClient(h, &p); gg_track(h, 1); if (!sc_acting) sc_move(p.x / RS, p.y / RS); return 0; }
    case WM_MOUSELEAVE: case WM_NCMOUSELEAVE: { POINT p; GetCursorPos(&p); if (!sc_acting && WindowFromPoint(p) != h) { sc_mx = sc_my = -999; sc_wake = 1; } return 1; }
    case WM_LBUTTONDOWN: case WM_LBUTTONDBLCLK: if (!sc_outro) sc_down(h, GET_X_LPARAM(l) / RS, GET_Y_LPARAM(l) / RS); return 1;
    case WM_LBUTTONUP: sc_move(GET_X_LPARAM(l) / RS, GET_Y_LPARAM(l) / RS); sc_up(h, 0); return 1;
    case WM_CAPTURECHANGED: if (sc_acting && (HWND)l != h) sc_up(h, 1); return 1;
    case WM_NCLBUTTONDOWN: if (g_dmenu) dmenu_set(h, 0); return 0;
    case WM_MOUSEWHEEL: { POINT p; p.x = GET_X_LPARAM(l); p.y = GET_Y_LPARAM(l); ScreenToClient(h, &p); sc_wheel(p.x / RS, p.y / RS, GET_WHEEL_DELTA_WPARAM(w)); return 1; }
    case WM_SETCURSOR: if (LOWORD(l) == HTCLIENT) { SetCursor(LoadCursor(NULL, sc_cursor ? IDC_HAND : IDC_ARROW)); *r = TRUE; return 1; } return 0;
    case WM_KEYDOWN: if (w == VK_ESCAPE) dmenu_set(h, 0); return 1;
    case WM_CHAR: case WM_KEYUP: return 1;
    case WM_PAINT: { PAINTSTRUCT ps; BeginPaint(h, &ps); EndPaint(h, &ps); sc_wake = 1; return 1; }
    case WM_ERASEBKGND: *r = 1; return 1;
    case WM_GETMINMAXINFO: ((MINMAXINFO *)l)->ptMinTrackSize.x = 1; ((MINMAXINFO *)l)->ptMinTrackSize.y = 1; return 1;
    case WM_DPICHANGED: {
        RECT *sr = (RECT *)l; MONITORINFO mi; int ww, wh; memset(&mi, 0, sizeof mi); mi.cbSize = sizeof mi;
        g_dpi = HIWORD(w); make_fonts(); GetMonitorInfoW(MonitorFromRect(sr, MONITOR_DEFAULTTONEAREST), &mi); gg_size(&ww, &wh, &mi.rcWork);
        SetWindowPos(h, NULL, sr->left, sr->top, ww, wh, SWP_NOZORDER | SWP_NOACTIVATE); calc_layout(h); return 1; }
    case WM_SIZE:
        if (w == SIZE_MINIMIZED) { sw_S.x = sw_S.t = .3f; sw_Y.x = sw_Y.t = 200; sw_A.x = sw_A.t = 0; sw_S.v = sw_Y.v = sw_A.v = 0; sc_mini = 0; sc_wasmin = 1; gs_sync(h, 0); gg_free_big(); }
        else { if (sc_wasmin) { sc_wasmin = 0; sw_S.t = 1; sw_Y.t = 0; sw_A.t = 1; if (!g_motion) { sp_snap(&sw_S); sp_snap(&sw_Y); sp_snap(&sw_A); } }
            gg_resize(LOWORD(l), HIWORD(l)); if (IsWindowVisible(h)) gs_sync(h, 1); sc_wake = 1; }
        return 0;
    case WM_MOVE: gs_follow(h); return 0;
    case WM_ENTERSIZEMOVE: SetTimer(h, 4, 16, NULL); return 0;
    case WM_EXITSIZEMOVE: KillTimer(h, 4); return 0;
    case WM_SHOWWINDOW: if (w) { if (sc_clk - sc_introT > .3) sc_intro(); gs_sync(h, 1); } else { gs_sync(h, 0); gg_free_big(); } return 0;
    case WM_SYSCOMMAND: if ((w & 0xFFF0) == SC_MINIMIZE && g_motion && !sc_mini && IsWindowVisible(h) && !IsIconic(h)) { gg_minimize(h); return 1; } return 0;
    case WM_CLOSE:
        if (!sc_outro && g_motion && IsWindowVisible(h) && !IsIconic(h)) {
            sc_outro = 1; sc_outro_t = sc_clk; g_outro_on = 1; dmenu_set(h, 0);
            for (int i = 0; i < sc_n; i++) { ScObj *o = &sc_o[i]; o->want = 0; o->when = sc_clk + (.3 - o->delay) * .25; sp_set(&o->ap, .2f, 1); }
            SetTimer(h, 5, 900, NULL); sc_wake = 1; return 1; }
        DestroyWindow(h); return 1;
    case WM_DESTROY: if (gs_w) { DestroyWindow(gs_w); gs_w = NULL; } sc_free_tex(); gd_release_device(); return 0;
    case WM_TIMER:
        if (w == 4) { if (g_modal) gg_tick(0); return 1; }
        if (w == 2) sc_wake = 1;
        return 0;
    }
    return 0;
}
