/* PSOLauncher.exe - "PSO UE4 Launcher"
 * Installs / updates the private-server version of Pro Soccer Online from the PSO server and starts it.
 * Game goes to %LOCALAPPDATA%\UE4PSO\Game (no admin rights needed, Steam's copy is untouched).
 * Server address: DEFAULT_SERVER, or "server=..." in PSOLauncher.ini next to the exe.
 * Build 26 (secure downloads): the server's certificate is checked like a browser does (no more "accept any certificate"),
 * the file list must carry the owner's signature (ECDSA P-256, public key below) before anything is downloaded, every file is
 * checked with SHA-256, and a launcher update is only taken when its SHA-256 is in that signed list.
 * Build 27: "Ask before updating" (Settings): game and launcher updates wait for the player, who first sees which files
 * changed; the Steam label says what it is ("Your Steam account" - read from Steam on this PC, not a sign-in).
 * Build 29 (2026-11-30): the ONLY key it trusts is the server owner's (strawZ, fingerprint 06A6 D22A 465F 22A1); list from /launcher/manifest3, signature "sig3".
 * Build 28: the ONLY key it trusts was the independent reviewer's (Vxie). The server owner can upload files but can't approve
 * them: without the reviewer's signature ("sig2" in the file list) nothing is downloaded and no launcher update is taken.
 * Settings show who approves and the key's fingerprint. A launcher update is checked for as soon as the signed list is in,
 * and if an antivirus removes the new launcher right after the swap, the old one is put back so the player keeps a launcher.
 * Build 34: themes (Settings: Classic, Sayo, Midnight, Pitch, Sunset, Frost; kept as "theme=" in launcher-settings.txt,
 * anything else there means Classic). The window is arranged as in builds 30-32 again - title bar, picture panel, play
 * bar, patch notes beside the server card, all flat panels - and Classic is that build's black and red. Sayo is a skin,
 * a look with its own drawing routines in the same four places (the night look of the owner's other app: polka dots,
 * drifting hearts, a ball with a bow, sticker letters, pill buttons); the others are Classic in other colours, with the
 * picture panel recoloured to match. "Ask before updating" and "Discord link (PUGs)" are gone from
 * Settings: updates behave as they always did with the switch off, and an old "askupdates=" line is simply skipped.
 * New: "Uninstall the game" (Settings) removes the game's own files from the game folder after a yes/no question.
 * Build 36 (2026-12-08): PSO UE4 moves to Pro Soccer Online 1.6.4 - one game, no add-on. 1.6.4 goes into a FRESH folder
 * (%LOCALAPPDATA%\UE4PSO\Game164; next to a game folder the player had chosen: "<that folder>164"), from its own owner-signed
 * list (/launcher/manifest4, "sig4", signed text starts "PSO-FILES-164"), with its own records (installed164.txt,
 * files164.cache). Reason: the old launchers never delete files, so the 2023 add-on DLLs and 2023 patch paks would stay in the
 * old folder and the 1.6.4 game would load them. The 2023 folder ("gamedir=" stays in the settings for older launchers) is
 * offered for deletion once 1.6.4 is installed, or when the disk is too full for 1.6.4; "No" is remembered (oldasked=1). */
#define PSO_BUILD 36          /* launcher build number (the self-update compares it) */
#ifndef UNICODE
#define UNICODE          /* (the build command also passes -DUNICODE) */
#endif
#define _UNICODE
#include <windows.h>
#include <windowsx.h>
#include <winhttp.h>
#include <bcrypt.h>
#include <tlhelp32.h>
#include <shellapi.h>
#include <dwmapi.h>
#include <stdio.h>
#include <stdint.h>
#include <wchar.h>
#include <ctype.h>
#include <time.h>
#include <math.h>
#include <objidl.h>
#include <shlobj.h>
#include <shobjidl.h>

#define DEFAULT_SERVER L"play.pso-ue4.com"       /* a name, so the server can move without a new launcher (and the certificate is for it) */
/* the owner's file-list key (strawZ, build 29; public half - the private half never leaves his PC): X || Y of an ECDSA P-256 key.
   build 26/27 had the server owner's key here; since build 28 the owner can't approve updates. */
#define APPROVER_NAME L"strawZ"
#ifdef PSO_LOCALTEST   /* sandbox test build only, never for players: a throw-away test key, plain HTTP to 127.0.0.1:8768 */
static const unsigned char FILES_PUB[64] = { 0xf6, 0x6e, 0xb9, 0xa8, 0xcd, 0xd7, 0x5c, 0x01, 0xd3, 0x1b, 0x61, 0x37, 0x57, 0x4d, 0xa9, 0x08, 0x3f, 0x55, 0x5b, 0xee, 0xfc, 0x0c, 0xc8, 0xaf, 0xc6, 0x7b, 0xc6, 0xae, 0x24, 0x28, 0x3b, 0x64, 0xfb, 0x14, 0x1a, 0xcc, 0x3c, 0x83, 0xb3, 0x03, 0xe8, 0x48, 0x66, 0x04, 0xd6, 0xc3, 0xad, 0xc3, 0x74, 0xb7, 0x13, 0xba, 0x78, 0x85, 0xac, 0x91, 0x32, 0x7e, 0xb6, 0xa3, 0xe2, 0x37, 0x3b, 0x30 };
#define PSO_PORT 8768
#define PSO_SECURE 0
#else
static const unsigned char FILES_PUB[64] = { 0x69, 0xb9, 0x46, 0x07, 0x84, 0x26, 0x39, 0xce, 0xce, 0x25, 0x86, 0x24, 0x8f, 0xbf, 0x3b, 0x22, 0x1f, 0xdd, 0x38, 0x36, 0x1d, 0x92, 0xd8, 0x12, 0x28, 0x16, 0xbf, 0x1c, 0x72, 0xcd, 0xfc, 0xf8, 0xe4, 0x5c, 0x39, 0x88, 0x86, 0x0f, 0xdb, 0x90, 0xde, 0x4d, 0xfc, 0x07, 0x0a, 0xbe, 0xce, 0xa8, 0x63, 0xa9, 0xe8, 0xf0, 0xca, 0x12, 0xee, 0xc7, 0x76, 0xcc, 0xdc, 0x62, 0x0c, 0xdc, 0xcc, 0x3e };
#define PSO_PORT 443
#define PSO_SECURE WINHTTP_FLAG_SECURE
#endif
#define WM_REFRESH (WM_APP + 1)

/* ------------------------------------------------------------ state shared with the UI */
enum { ST_CONNECTING, ST_OFFLINE, ST_CHECKING, ST_NEED, ST_DOWNLOADING, ST_READY, ST_ERROR, ST_WAITING, ST_RUNNING };
static volatile int g_state = ST_CONNECTING;
static CRITICAL_SECTION g_cs;
static wchar_t g_status[256] = L"Connecting to the server...";
static int g_lobbies = -1, g_players = -1, g_online;
static wchar_t *g_notes;
static volatile LONGLONG g_done, g_total;
static volatile int g_installed_once;
static HWND g_wnd;
static wchar_t g_server[128] = DEFAULT_SERVER, g_base[MAX_PATH], g_game[MAX_PATH];
static wchar_t g_old_game[MAX_PATH];  /* build 36: the 2023 game's folder ("gamedir=", default UE4PSO\Game) - only ever offered for deletion */
static int g_old_asked;               /* build 36: the player answered the "delete the old version?" question (oldasked=1) */
#define WM_ASK_OLD (WM_APP + 0x7A)    /* build 36: worker -> window: ask about the old 2023 folder (wParam 1 = because the disk is full) */
#define CACHE_NAME L"files164.cache"  /* build 36: 1.6.4's records (the 2023 game's were files2.cache / installed.txt) */
#define STATE_NAME L"installed164.txt"
#define OLD_CACHE_NAME L"files2.cache"
#define OLD_STATE_NAME L"installed.txt"
#define OLD_MARKER1 L"ProSoccerOnline\\Binaries\\Win64\\pso_core.dll"   /* build 36: only the 2023 game (the add-on) has these */
#define OLD_MARKER2 L"ProSoccerOnline\\Binaries\\Win64\\xinput1_3.dll"
static volatile LONG g_old_posted, g_old_disk_posted;                     /* build 36: the question was sent this run (after install / disk full) */
static int old_game_there(void);
static int holds_old_game(const wchar_t *dir);
/* the player's own choices, kept in %LOCALAPPDATA%\UE4PSO\launcher-settings.txt */
static int g_stay_open;               /* 1 = the launcher stays on screen while the game runs (0 = it hides and comes back afterwards) */
static int g_anim_pref = 1;           /* 1 = opening, closing and the moving background */
static int g_theme;                   /* build 34: which look (index into THEMES, 0 = Classic) */
static int g_sys_motion = 1;          /* Windows' own "show animations" switch */
static volatile int g_updating;       /* a newer launcher is being put in place: nothing else may start */
static volatile int g_ui_busy;        /* a Windows dialog of ours is open (folder choice) */

static void set_status(int st, const wchar_t *fmt, ...) {
    EnterCriticalSection(&g_cs);
    if (st >= 0) g_state = st;
    if (fmt) { va_list ap; va_start(ap, fmt); _vsnwprintf(g_status, 255, fmt, ap); va_end(ap); g_status[255] = 0; }
    LeaveCriticalSection(&g_cs);
    PostMessage(g_wnd, WM_REFRESH, 3, 0);      /* 3 = state / status line */
}

/* ------------------------------------------------------------ HTTP (HTTPS, certificate checked by Windows) */
static HINTERNET g_ses; static int g_from_ini;
static volatile DWORD g_net_err;                 /* last connection error (ERROR_WINHTTP_SECURE_FAILURE etc.) */
static int tls_error(DWORD e) { return e == 12175 /* SECURE_FAILURE */ || e == 12037 || e == 12038 || e == 12044 || e == 12045 || e == 12169 || e == 12179 || e == 12157; }
static HINTERNET open_req_r(const wchar_t *path, LONGLONG range_from, LONGLONG range_to);
static HINTERNET open_req(const wchar_t *path, LONGLONG range_from) { return open_req_r(path, range_from, -1); }
static HINTERNET open_req_r(const wchar_t *path, LONGLONG range_from, LONGLONG range_to) {   /* range_to: last byte wanted, -1 = to the end */
    HINTERNET c = WinHttpConnect(g_ses, g_server, PSO_PORT, 0);
    if (!c) { g_net_err = GetLastError(); return NULL; }
    HINTERNET r = WinHttpOpenRequest(c, L"GET", path, NULL, NULL, NULL, PSO_SECURE);
    if (!r) { g_net_err = GetLastError(); WinHttpCloseHandle(c); return NULL; }
    wchar_t hdr[64] = L"";
    if (range_to >= 0) swprintf(hdr, 64, L"Range: bytes=%lld-%lld", range_from, range_to);
    else if (range_from > 0) swprintf(hdr, 64, L"Range: bytes=%lld-", range_from);
    if (!WinHttpSendRequest(r, hdr[0] ? hdr : WINHTTP_NO_ADDITIONAL_HEADERS, hdr[0] ? (DWORD)-1L : 0, NULL, 0, 0, 0)
        || !WinHttpReceiveResponse(r, NULL)) { g_net_err = GetLastError(); WinHttpCloseHandle(r); WinHttpCloseHandle(c); return NULL; }
    g_net_err = 0;
    return r;   /* connection handle is closed together with the session; fine for this program */
}
static HINTERNET open_req_host(const wchar_t *host, const wchar_t *path, LONGLONG range_from, LONGLONG range_to) {
    HINTERNET c = WinHttpConnect(g_ses, host, 443, 0); if (!c) return NULL;
    HINTERNET r = WinHttpOpenRequest(c, L"GET", path, NULL, NULL, NULL, WINHTTP_FLAG_SECURE);
    if (!r) { WinHttpCloseHandle(c); return NULL; }
    wchar_t hdr[64]; swprintf(hdr, 64, L"Range: bytes=%lld-%lld", range_from, range_to);
    if (!WinHttpSendRequest(r, hdr, (DWORD)-1L, NULL, 0, 0, 0) || !WinHttpReceiveResponse(r, NULL)) { WinHttpCloseHandle(r); WinHttpCloseHandle(c); return NULL; }
    return r;
}
static DWORD status_code(HINTERNET r) {
    DWORD code = 0, sz = sizeof code;
    WinHttpQueryHeaders(r, WINHTTP_QUERY_STATUS_CODE | WINHTTP_QUERY_FLAG_NUMBER, NULL, &code, &sz, NULL);
    return code;
}
/* whole response into a malloc'd, NUL-terminated buffer */
static char *http_get(const wchar_t *path, DWORD *code) {
    HINTERNET r = open_req(path, 0);
    if (!r) return NULL;
    *code = status_code(r);
    size_t cap = 1 << 16, n = 0; char *buf = malloc(cap);
    for (;;) {
        DWORD got = 0;
        if (n + 65536 + 1 > cap) { cap *= 2; buf = realloc(buf, cap); }
        if (!WinHttpReadData(r, buf + n, 65536, &got) || !got) break;
        n += got;
    }
    buf[n] = 0;
    WinHttpCloseHandle(r);
    return buf;
}

/* ------------------------------------------------------------ tiny JSON helpers (server output is simple) */
static const char *json_num(const char *s, const char *key, double *out) {
    char k[64]; snprintf(k, sizeof k, "\"%s\":", key);
    const char *p = strstr(s, k);
    if (!p) return NULL;
    p += strlen(k); while (*p == ' ') p++;
    *out = atof(p);
    return p;
}
/* JSON string value -> wide string (handles \n \" \\ \uXXXX); returns malloc'd */
static wchar_t *json_wstr(const char *s, const char *key) {
    char k[64]; snprintf(k, sizeof k, "\"%s\":", key);
    const char *p = strstr(s, k);
    if (!p) return NULL;
    p += strlen(k); while (*p == ' ') p++;
    if (*p != '"') return NULL;
    p++;
    wchar_t *out = malloc((strlen(p) * 2 + 2) * sizeof(wchar_t)); int n = 0;
    while (*p && *p != '"') {
        if (*p == '\\' && p[1]) {
            p++;
            switch (*p) {
            case 'n': out[n++] = L'\r'; out[n++] = L'\n'; break;
            case 't': out[n++] = L'\t'; break;
            case 'r': break;
            case 'u': { char hx[5] = {0}; memcpy(hx, p + 1, 4); out[n++] = (wchar_t)strtol(hx, NULL, 16); p += 4; break; }
            default: out[n++] = (wchar_t)(unsigned char)*p;
            }
            p++;
        } else {
            /* UTF-8 pass-through for safety (server sends ASCII + \u escapes) */
            out[n++] = (wchar_t)(unsigned char)*p++;
        }
    }
    out[n] = 0;
    return out;
}

/* ------------------------------------------------------------ files */
typedef struct { char p[400]; LONGLONG s; char h[41], h2[65]; int need, cdn; } FileEnt;   /* h: SHA-1 (only names the file on Cloudflare), h2: SHA-256 (what is checked); cdn: also on the server's Cloudflare storage */
static wchar_t g_cdn[128];              /* e.g. files.pso-ue4.com (from the manifest), empty = none */
static volatile int g_cdn_bad;          /* Cloudflare failed in this run: only the server from then on (small files) */
static volatile LONG g_cdn_nofail;      /* Cloudflare connections that failed in a row */
static FileEnt *g_files; static int g_nfiles, g_version;
static void llog(const char *fmt, ...);
static volatile int g_signed;                    /* the file list now in g_files carries the owner's valid signature */
static CRITICAL_SECTION g_selfcs; static LONGLONG g_self_s; static char g_self_h2[65];
static HANDLE g_selfupd_evt;                     /* build 28: set when a signed list has come in */   /* the launcher the signed list names (0 = none) */

typedef struct { char p[400]; LONGLONG s; LONGLONG mt; char h[65]; } CacheEnt;   /* h = SHA-256 */
static CacheEnt *g_cache; static int g_ncache;

static void path_of(const char *rel, wchar_t *out) {
    wchar_t w[400]; MultiByteToWideChar(CP_UTF8, 0, rel, -1, w, 400);
    for (wchar_t *c = w; *c; c++) if (*c == L'/') *c = L'\\';
    swprintf(out, MAX_PATH * 2, L"%ls\\%ls", g_game, w);
}
static void make_dirs(const wchar_t *file) {
    wchar_t d[MAX_PATH * 2]; wcscpy(d, file);
    for (wchar_t *c = d + 3; *c; c++) if (*c == L'\\') { *c = 0; CreateDirectoryW(d, NULL); *c = L'\\'; }
}
static int file_info(const wchar_t *path, LONGLONG *size, LONGLONG *mtime) {
    WIN32_FILE_ATTRIBUTE_DATA a;
    if (!GetFileAttributesExW(path, GetFileExInfoStandard, &a)) return 0;
    *size = ((LONGLONG)a.nFileSizeHigh << 32) | a.nFileSizeLow;
    *mtime = ((LONGLONG)a.ftLastWriteTime.dwHighDateTime << 32) | a.ftLastWriteTime.dwLowDateTime;
    return 1;
}

static void load_cache(void) {
    wchar_t path[MAX_PATH * 2]; swprintf(path, MAX_PATH * 2, L"%ls\\" CACHE_NAME, g_base);   /* build 26: SHA-256 (files.cache had SHA-1); build 36: 1.6.4's own */
    FILE *f = _wfopen(path, L"r"); if (!f) return;
    char line[600];
    g_cache = calloc(4096, sizeof(CacheEnt));
    while (g_ncache < 4096 && fgets(line, sizeof line, f)) {
        CacheEnt *c = &g_cache[g_ncache];
        if (sscanf(line, "%64[0-9a-f]|%lld|%lld|%399[^\r\n]", c->h, &c->s, &c->mt, c->p) == 4 && strlen(c->h) == 64) g_ncache++;
    }
    fclose(f);
}
static void save_cache(void) {
    wchar_t path[MAX_PATH * 2]; swprintf(path, MAX_PATH * 2, L"%ls\\" CACHE_NAME, g_base);   /* build 26: SHA-256 (files.cache had SHA-1); build 36: 1.6.4's own */
    FILE *f = _wfopen(path, L"w"); if (!f) return;
    for (int i = 0; i < g_nfiles; i++) {
        wchar_t fp[MAX_PATH * 2]; LONGLONG s, mt;
        path_of(g_files[i].p, fp);
        if (!g_files[i].need && file_info(fp, &s, &mt)) fprintf(f, "%s|%lld|%lld|%s\n", g_files[i].h2, s, mt, g_files[i].p);
    }
    fclose(f);
}

/* SHA-256 of a file (with progress for big files) */
static int sha256_file(const wchar_t *path, char out[65], int show) {
    BCRYPT_ALG_HANDLE alg; BCRYPT_HASH_HANDLE h; unsigned char dig[32];
    HANDLE f = CreateFileW(path, GENERIC_READ, FILE_SHARE_READ, NULL, OPEN_EXISTING, FILE_FLAG_SEQUENTIAL_SCAN, NULL);
    if (f == INVALID_HANDLE_VALUE) return 0;
    if (BCryptOpenAlgorithmProvider(&alg, BCRYPT_SHA256_ALGORITHM, NULL, 0)) { CloseHandle(f); return 0; }
    BCryptCreateHash(alg, &h, NULL, 0, NULL, 0, 0);
    unsigned char *buf = (unsigned char *)malloc(1 << 20); DWORD got; LONGLONG tot = 0, size, mt;   /* (own buffer: files are checked by several threads) */
    if (!buf) { BCryptDestroyHash(h); BCryptCloseAlgorithmProvider(alg, 0); CloseHandle(f); return 0; }
    file_info(path, &size, &mt);
    while (ReadFile(f, buf, 1 << 20, &got, NULL) && got) {
        BCryptHashData(h, buf, got, 0);
        tot += got;
        if (show && size > (64 << 20) && (tot & ((64 << 20) - 1)) < got)
            set_status(-1, L"Checking game files... %d%%", (int)(tot * 100 / size));
    }
    free(buf);
    BCryptFinishHash(h, dig, 32, 0);
    BCryptDestroyHash(h); BCryptCloseAlgorithmProvider(alg, 0); CloseHandle(f);
    for (int i = 0; i < 32; i++) sprintf(out + i * 2, "%02x", dig[i]);
    return 1;
}
static int sha256_buf(const void *data, size_t n, unsigned char dig[32]) {
    BCRYPT_ALG_HANDLE alg; BCRYPT_HASH_HANDLE h; int ok = 0;
    if (BCryptOpenAlgorithmProvider(&alg, BCRYPT_SHA256_ALGORITHM, NULL, 0)) return 0;
    if (!BCryptCreateHash(alg, &h, NULL, 0, NULL, 0, 0)) {
        ok = !BCryptHashData(h, (PUCHAR)data, (ULONG)n, 0) && !BCryptFinishHash(h, dig, 32, 0);
        BCryptDestroyHash(h); }
    BCryptCloseAlgorithmProvider(alg, 0);
    return ok;
}
static void hex_of(const unsigned char *b, int n, char *out) { for (int i = 0; i < n; i++) sprintf(out + i * 2, "%02x", b[i]); }
/* the owner's signature (r || s, 64 bytes as 128 hex characters) over SHA-256(msg) */
static int sig_ok(const char *msg, size_t n, const char *sighex) {
    unsigned char sig[64], dig[32]; int ok = 0;
    if (!sighex || strlen(sighex) != 128) return 0;
    for (int i = 0; i < 64; i++) { unsigned v; if (sscanf(sighex + i * 2, "%2x", &v) != 1) return 0; sig[i] = (unsigned char)v; }
    if (!sha256_buf(msg, n, dig)) return 0;
    BCRYPT_ALG_HANDLE a; BCRYPT_KEY_HANDLE k;
    if (BCryptOpenAlgorithmProvider(&a, BCRYPT_ECDSA_P256_ALGORITHM, NULL, 0)) return 0;
    struct { BCRYPT_ECCKEY_BLOB h; unsigned char xy[64]; } blob;
    blob.h.dwMagic = BCRYPT_ECDSA_PUBLIC_P256_MAGIC; blob.h.cbKey = 32; memcpy(blob.xy, FILES_PUB, 64);
    if (!BCryptImportKeyPair(a, NULL, BCRYPT_ECCPUBLIC_BLOB, &k, (PUCHAR)&blob, sizeof blob, 0)) {
        ok = BCryptVerifySignature(k, NULL, dig, 32, sig, 64, 0) == 0;
        BCryptDestroyKey(k); }
    BCryptCloseAlgorithmProvider(a, 0);
    return ok;
}
static int is_hex(const char *s, int n) { for (int i = 0; i < n; i++) if (!isxdigit((unsigned char)s[i]) || isupper((unsigned char)s[i])) return 0; return 1; }
static int fe_cmp(const void *a, const void *b) { return strcmp(((const FileEnt *)a)->p, ((const FileEnt *)b)->p); }
/* What the owner signs (the backend's /launcher/canonical shows the same text):
     "PSO-FILES-164\n" (build 36; builds 29-35 signed "PSO-FILES-1\n" from /launcher/canonical), then for every file sorted by path "path<TAB>size<TAB>sha256\n", then "@launcher<TAB>size<TAB>sha256\n"
   when the server hands out a launcher. Version number and patch notes are not part of it (they change nothing on disk). */
static int verify_list(const char *sighex, LONGLONG self_s, const char *self_h2) {
    FileEnt *srt = malloc((size_t)g_nfiles * sizeof(FileEnt)); if (!srt) return 0;
    memcpy(srt, g_files, (size_t)g_nfiles * sizeof(FileEnt)); qsort(srt, g_nfiles, sizeof(FileEnt), fe_cmp);
    size_t cap = (size_t)g_nfiles * 500 + 256, n = 0; char *t = malloc(cap); int ok = 0;
    if (t) {
        n += sprintf(t + n, "PSO-FILES-164\n");                     /* build 36: the 1.6.4 list (a 2023 list's signature can't pass here) */
        for (int i = 0; i < g_nfiles; i++) n += sprintf(t + n, "%s\t%lld\t%s\n", srt[i].p, srt[i].s, srt[i].h2);
        if (self_s > 0) n += sprintf(t + n, "@launcher\t%lld\t%s\n", self_s, self_h2);
        ok = sig_ok(t, n, sighex);
        free(t); }
    free(srt);
    return ok;
}

static int parse_manifest(const char *js) {
    double v;
    if (!json_num(js, "version", &v)) return 0;
    g_version = (int)v;
    g_signed = 0;
    g_cdn[0] = 0;
    { const char *c = strstr(js, "\"cdn\": \""); if (c) { c += 8; int k = 0; while (*c && *c != '"' && k < 120 && (isalnum((unsigned char)*c) || *c == '.' || *c == '-')) g_cdn[k++] = (wchar_t)*c++; g_cdn[k] = 0; if (*c != '"') g_cdn[0] = 0; } }
    int cap = 256; g_nfiles = 0;
    free(g_files); g_files = calloc(cap, sizeof(FileEnt));
    const char *p = js;
    while ((p = strstr(p, "{\"p\": \""))) {
        if (g_nfiles == cap) { cap *= 2; g_files = realloc(g_files, cap * sizeof(FileEnt)); }
        FileEnt *e = &g_files[g_nfiles]; memset(e, 0, sizeof *e);
        p += 7;
        int n = 0; while (*p && *p != '"' && n < 399) e->p[n++] = *p++;
        e->p[n] = 0;
        if (strstr(e->p, "..") || strchr(e->p, ':') || e->p[0] == '/' || e->p[0] == '\\') return 0;   /* stay inside the game folder */
        if (!json_num(p, "s", &v)) return 0;
        e->s = (LONGLONG)v;
        const char *hp = strstr(p, "\"h\": \"");
        if (!hp) return 0;
        memcpy(e->h, hp + 6, 40); e->h[40] = 0;
        p = hp + 46;
        const char *nx = strstr(p, "{\"p\": \""), *h2 = strstr(p, "\"h2\": \"");
        if (!h2 || (nx && h2 > nx) || !is_hex(h2 + 7, 64)) return 0;   /* build 26: SHA-256 required */
        memcpy(e->h2, h2 + 7, 64); e->h2[64] = 0;
        { const char *cm = strstr(p, "\"c\": 1"); e->cdn = cm && (!nx || cm < nx); }
        g_nfiles++;
    }
    if (g_nfiles <= 0) return 0;
    /* the owner's signature over the list (and the launcher it names) */
    LONGLONG ss = 0; char sh[65] = "";
    const char *sf = strstr(js, "\"self\": {");
    if (sf) { double d; const char *q = strstr(sf, "\"h2\": \"");
        if (json_num(sf, "s", &d) && q && is_hex(q + 7, 64)) { ss = (LONGLONG)d; memcpy(sh, q + 7, 64); sh[64] = 0; } }
    char sig[129] = ""; const char *sg = strstr(js, "\"sig4\": \"");          /* build 29: the owner's signature (build 36: "sig4", the 1.6.4 list) */
    if (sg && is_hex(sg + 9, 128) && sg[137] == '"') { memcpy(sig, sg + 9, 128); sig[128] = 0; }
    g_signed = sig[0] && verify_list(sig, ss, sh);
    EnterCriticalSection(&g_selfcs);
    if (g_signed) { g_self_s = ss; strcpy(g_self_h2, sh); }
    LeaveCriticalSection(&g_selfcs);
    if (g_signed && g_selfupd_evt) SetEvent(g_selfupd_evt);     /* build 28: look for a launcher update now, not on the next timer */
    llog("file list version %d: %d files, signature %s", g_version, g_nfiles, g_signed ? "valid" : sig[0] ? "INVALID" : "missing");
    return 1;
}

/* mark which files must be downloaded; returns bytes needed */
static LONGLONG check_files(void) {
    LONGLONG need = 0;
    for (int i = 0; i < g_nfiles; i++) {
        FileEnt *e = &g_files[i];
        wchar_t fp[MAX_PATH * 2]; LONGLONG s, mt;
        path_of(e->p, fp);
        e->need = 1;
        if (file_info(fp, &s, &mt) && s == e->s) {
            const char *known = NULL;
            for (int k = 0; k < g_ncache; k++)
                if (g_cache[k].s == s && g_cache[k].mt == mt && !strcmp(g_cache[k].p, e->p)) { known = g_cache[k].h; break; }
            char h[65];
            if (known) e->need = strcmp(known, e->h2) != 0;
            else if (sha256_file(fp, h, 1)) e->need = strcmp(h, e->h2) != 0;
        }
        if (e->need) need += e->s;
    }
    return need;
}

/* ---- big files: several pieces at once (one connection over a long distance, e.g. Europe <-> the server, is capped far
 * below the player's line; 6 of them together are not). Each piece resumes on its own; where each one is, is kept in
 * "<file>.part.prog" (written every second), so closing the launcher loses nothing. */
#define PAR_N 6
#define PAR_MIN (64LL << 20)                       /* files from 64 MB */
typedef struct { const wchar_t *url, *part, *curl; LONGLONG start, end; volatile LONGLONG done; volatile int ok, fail, cdn_fails; } ParSeg;   /* curl: the same file on Cloudflare (NULL = only the server) */
/* launcher.log next to the game (%LOCALAPPDATA%\UE4PSO\launcher.log): only download problems, at most ~200 lines a run */
static CRITICAL_SECTION g_lcs; static int g_lcs_ok; static volatile LONG g_lines;
static void llog(const char *fmt, ...) {
    if (InterlockedIncrement(&g_lines) > 200) return;
    if (!g_lcs_ok) { InitializeCriticalSection(&g_lcs); g_lcs_ok = 1; }
    EnterCriticalSection(&g_lcs);
    wchar_t path[MAX_PATH * 2]; swprintf(path, MAX_PATH * 2, L"%ls\\launcher.log", g_base);
    FILE *f = _wfopen(path, g_lines == 1 ? L"w" : L"a");
    if (f) { SYSTEMTIME t; GetLocalTime(&t); fprintf(f, "[%02d:%02d:%02d] ", t.wHour, t.wMinute, t.wSecond);
        va_list ap; va_start(ap, fmt); vfprintf(f, fmt, ap); va_end(ap); fputc('\n', f); fclose(f); }
    LeaveCriticalSection(&g_lcs);
}
static DWORD WINAPI par_thread(LPVOID u) {
    ParSeg *g = (ParSeg *)u; char *buf = (char *)malloc(1 << 18); if (!buf) return 0;
    /* Cloudflare first; a piece only moves to the server after Cloudflare failed it 8 times in a row (a hiccup in the
       middle of 4.5 GB must not slow the whole rest down). Both send exactly the same bytes, so it carries on where it is. */
    for (int tries = 0; tries < 20 && g->start + g->done < g->end; tries++) {
        int cdn = g->curl && g_cdn[0] && g->cdn_fails < 8;
        if (tries) Sleep(cdn ? 1000 + 500 * (g->cdn_fails < 6 ? g->cdn_fails : 6) : 1500);
        LONGLONG at = g->start + g->done;
        HINTERNET r = cdn ? open_req_host(g_cdn, g->curl, at, g->end - 1) : open_req_r(g->url, at, g->end - 1);
        if (!r) { if (cdn) g->cdn_fails++; llog("piece %lld-%lld: %s didn't answer (error %lu), try %d", g->start, g->end, cdn ? "Cloudflare" : "server", GetLastError(), tries + 1); continue; }
        if (status_code(r) != 206) {
            llog("piece %lld-%lld: %s answered %lu", g->start, g->end, cdn ? "Cloudflare" : "server", status_code(r));
            WinHttpCloseHandle(r);
            if (cdn) { g->cdn_fails = 8; continue; }                 /* Cloudflare doesn't have it: the server */
            g->fail = 1; free(buf); return 0;                      /* the server doesn't send pieces: the caller goes back to one connection */
        }
        HANDLE f = CreateFileW(g->part, GENERIC_WRITE, FILE_SHARE_READ | FILE_SHARE_WRITE, NULL, OPEN_EXISTING, 0, NULL);
        if (f == INVALID_HANDLE_VALUE) { WinHttpCloseHandle(r); continue; }
        LARGE_INTEGER z; z.QuadPart = at; SetFilePointerEx(f, z, NULL, FILE_BEGIN);
        DWORD got, wr; LONGLONG before = g->done;
        for (;;) {
            LONGLONG left = g->end - (g->start + g->done); if (left <= 0) break;
            if (!WinHttpReadData(r, buf, (DWORD)(left < (1 << 18) ? left : (1 << 18)), &got) || !got) break;
            if (!WriteFile(f, buf, got, &wr, NULL) || wr != got) break;
            g->done += got; InterlockedExchangeAdd64(&g_done, got);
            PostMessage(g_wnd, WM_REFRESH, 2, 0);
        }
        DWORD le = GetLastError();
        CloseHandle(f); WinHttpCloseHandle(r);
        if (g->start + g->done < g->end) llog("piece %lld-%lld: %s stopped after %lld MB this time (error %lu), at %lld of %lld MB", g->start, g->end, cdn ? "Cloudflare" : "server", (g->done - before) >> 20, le, g->done >> 20, (g->end - g->start) >> 20);
        if (cdn) { if (g->done > before) g->cdn_fails = 0; else g->cdn_fails++; if (g->cdn_fails == 8) llog("piece %lld-%lld: moves to the server", g->start, g->end); }   /* it was moving: a hiccup, not a broken Cloudflare */
        if (g->done > before) tries = 0;                           /* progress: keep going as long as it moves */
    }
    g->ok = g->start + g->done >= g->end;
    free(buf);
    return 0;
}
static void par_save(const wchar_t *prog, LONGLONG size, ParSeg *sg, int n) {
    FILE *f = _wfopen(prog, L"w"); if (!f) return;
    fprintf(f, "%lld %d\n", size, n);
    for (int i = 0; i < n; i++) fprintf(f, "%lld %lld %lld\n", sg[i].start, sg[i].end, (LONGLONG)sg[i].done);
    fclose(f);
}
/* 1 = done (the .part is complete), 0 = not finished (try again later), -1 = the server doesn't send pieces */
static int download_parallel(FileEnt *e, const wchar_t *url, const wchar_t *part, const wchar_t *curl) {
    wchar_t prog[MAX_PATH * 2 + 8]; swprintf(prog, MAX_PATH * 2 + 8, L"%ls.prog", part);
    ParSeg sg[PAR_N]; memset(sg, 0, sizeof sg); int n = 0;
    LONGLONG have = 0, mt; int have_part = file_info(part, &have, &mt);
    FILE *pf = _wfopen(prog, L"r");                          /* pieces from last time? */
    if (pf) { LONGLONG sz = 0; int k = 0;
        if (fscanf(pf, "%lld %d", &sz, &k) == 2 && sz == e->s && k > 0 && k <= PAR_N && have_part && have == e->s) {
            for (n = 0; n < k; n++) { LONGLONG a, b, d; if (fscanf(pf, "%lld %lld %lld", &a, &b, &d) != 3 || a < 0 || b > sz || a > b || d < 0 || d > b - a) break; sg[n].start = a; sg[n].end = b; sg[n].done = d; }
            if (n != k) n = 0; }
        fclose(pf); }
    if (!n && have_part && have == e->s && !pf) return 1;    /* a complete .part from before: the hash check decides */
    if (!n) {                                                /* new (or an old one-connection .part: keep what it has) */
        LONGLONG from = (have_part && have < e->s) ? have : 0, rest = e->s - from;
        HANDLE f = CreateFileW(part, GENERIC_WRITE, 0, NULL, from ? OPEN_ALWAYS : CREATE_ALWAYS, 0, NULL);
        if (f == INVALID_HANDLE_VALUE) return 0;
        LARGE_INTEGER z; z.QuadPart = e->s; SetFilePointerEx(f, z, NULL, FILE_BEGIN); SetEndOfFile(f); CloseHandle(f);   /* the whole size now: the pieces write into it */
        n = PAR_N; LONGLONG per = (rest + n - 1) / n;
        for (int i = 0; i < n; i++) { sg[i].start = from + per * i; sg[i].end = from + per * (i + 1); if (sg[i].end > e->s) sg[i].end = e->s; if (sg[i].start > e->s) sg[i].start = e->s; }
        g_done += from;
    }
    for (int i = 0; i < n; i++) { sg[i].url = url; sg[i].part = part; sg[i].curl = curl; g_done += sg[i].done; }
    par_save(prog, e->s, sg, n);
    HANDLE th[PAR_N]; int nt = 0;
    for (int i = 0; i < n; i++) if (sg[i].done < sg[i].end - sg[i].start) { th[nt] = CreateThread(NULL, 0, par_thread, &sg[i], 0, NULL); if (th[nt]) nt++; } else sg[i].ok = 1;
    while (nt && WaitForMultipleObjects(nt, th, TRUE, 1000) == WAIT_TIMEOUT) par_save(prog, e->s, sg, n);
    for (int i = 0; i < nt; i++) CloseHandle(th[i]);
    par_save(prog, e->s, sg, n);
    int all = 1, nopieces = 0; for (int i = 0; i < n; i++) { if (!sg[i].ok) all = 0; if (sg[i].fail) nopieces = 1; }
    if (nopieces) { DeleteFileW(prog); DeleteFileW(part); return -1; }
    if (!all) return 0;
    DeleteFileW(prog);
    return 1;
}

static __thread LONGLONG t_gd;                 /* what this thread added to g_done (undone when its try fails) */
static void gd_add(LONGLONG v) { InterlockedExchangeAdd64(&g_done, v); t_gd += v; }
static int download_file(FileEnt *e) {
    wchar_t fp[MAX_PATH * 2], part[MAX_PATH * 2], url[1200], wrel[400];
    path_of(e->p, fp);
    swprintf(part, MAX_PATH * 2, L"%ls.part", fp);
    make_dirs(fp);
    /* URL-encode the path */
    char enc[1200]; int n = 0;
    for (const unsigned char *c = (const unsigned char *)e->p; *c && n < 1180; c++) {
        if (isalnum(*c) || strchr("-_.~/", *c)) enc[n++] = *c;
        else n += sprintf(enc + n, "%%%02X", *c);
    }
    enc[n] = 0;
    MultiByteToWideChar(CP_UTF8, 0, enc, -1, wrel, 400);
    swprintf(url, 1200, L"/launcher/file4?v=4&p=%ls", wrel);          /* build 36: the 1.6.4 files */

    LONGLONG have = 0, mt; int from_cdn = 0;
    static int no_pieces;                                    /* the server answered whole files only: one connection from then on */
    if (e->s >= PAR_MIN && !no_pieces) {                        /* big: 6 pieces, each from Cloudflare first (near the player), the server as backup */
        wchar_t cu[64]; swprintf(cu, 64, L"/%hs", e->h);
        int use_cdn = e->cdn && g_cdn[0];
        int pr = download_parallel(e, url, part, use_cdn ? cu : NULL);
        if (pr == 1 && use_cdn) from_cdn = 1;
        if (pr == 0) return 0;
        if (pr < 0) no_pieces = 1;
        if (pr == 1) goto check;
    }
    if (!file_info(part, &have, &mt)) have = 0;
    if (have > e->s) { DeleteFileW(part); have = 0; }
    gd_add(have);
    if (have < e->s) {
        HINTERNET r = NULL;
        if (e->cdn && g_cdn[0] && !g_cdn_bad && e->s > 0) {         /* Cloudflare first: a server near the player answers at once */
            wchar_t cu[64]; swprintf(cu, 64, L"/%hs", e->h);
            r = open_req_host(g_cdn, cu, have, e->s - 1);
            if (r && status_code(r) == 206) { from_cdn = 1; g_cdn_nofail = 0; }
            else { llog("%s: Cloudflare %s %lu", e->p, r ? "answered" : "didn't answer, error", r ? status_code(r) : GetLastError()); if (r) WinHttpCloseHandle(r); else if (InterlockedIncrement(&g_cdn_nofail) >= 5) { g_cdn_bad = 1; llog("Cloudflare off for small files in this run"); } r = NULL; }   /* (5 times no answer in a row: the server for the rest of this run) */
        }
        if (!r) r = open_req(url, have);
        if (!r) return 0;
        DWORD code = status_code(r);
        if (code == 200 && have) { gd_add(-have); have = 0; }          /* server ignored the resume */
        else if (code != 206 && code != 200) { WinHttpCloseHandle(r); return 0; }
        HANDLE f = CreateFileW(part, GENERIC_WRITE, 0, NULL, have ? OPEN_ALWAYS : CREATE_ALWAYS, 0, NULL);
        if (f == INVALID_HANDLE_VALUE) { WinHttpCloseHandle(r); return 0; }
        LARGE_INTEGER z; z.QuadPart = have; SetFilePointerEx(f, z, NULL, FILE_BEGIN); SetEndOfFile(f);
        char *buf = (char *)malloc(1 << 18); DWORD got, wr; int ok = 1;     /* (own buffer: 8 files at once) */
        if (!buf) { CloseHandle(f); WinHttpCloseHandle(r); return 0; }
        for (;;) {
            if (!WinHttpReadData(r, buf, 1 << 18, &got)) { ok = 0; break; }
            if (!got) break;
            if (!WriteFile(f, buf, got, &wr, NULL) || wr != got) { ok = 0; break; }
            have += got; gd_add(got);
            PostMessage(g_wnd, WM_REFRESH, 2, 0);      /* 2 = download progress only */
        }
        free(buf);
        CloseHandle(f); WinHttpCloseHandle(r);
        if (!ok || have != e->s) return 0;
    }
check:;
    char h[65];
    if (!g_signed || !sha256_file(part, h, 0) || strcmp(h, e->h2)) { DeleteFileW(part); if (from_cdn) e->cdn = 0; return 0; }
    SetFileAttributesW(fp, FILE_ATTRIBUTE_NORMAL);
    if (!MoveFileExW(part, fp, MOVEFILE_REPLACE_EXISTING)) return 0;
    e->need = 0;
    return 1;
}

static volatile LONG g_sm_next, g_sm_fail;
static DWORD WINAPI small_thread(LPVOID u) {           /* takes the next small file that's needed, until none are left */
    (void)u;
    for (;;) {
        int i = -1;
        for (;;) { LONG k = InterlockedIncrement(&g_sm_next) - 1; if (k >= g_nfiles) break; if (g_files[k].need && g_files[k].s < PAR_MIN) { i = (int)k; break; } }
        if (i < 0 || g_sm_fail) return 0;
        int ok = 0;
        for (int tries = 0; tries < 3 && !ok; tries++) {
            t_gd = 0;
            ok = download_file(&g_files[i]);
            if (!ok) { InterlockedExchangeAdd64(&g_done, -t_gd); Sleep(1500); }
        }
        if (!ok) { g_sm_fail = 1; return 0; }
    }
}

static void save_state(void) {
    wchar_t path[MAX_PATH * 2]; swprintf(path, MAX_PATH * 2, L"%ls\\" STATE_NAME, g_base);
    FILE *f = _wfopen(path, L"w"); if (f) { fprintf(f, "version=%d\n", g_version); fclose(f); }
}


/* ------------------------------------------------------------ game process watch */
static int game_running(void);
static void start_monitor(void);
/* ------------------------------------------------------------ worker */
static volatile int g_go;      /* user pressed Install/Update/Retry */
static volatile int g_reloc;   /* the player picked another game folder: look at the files again before anything is downloaded */
static int g_auto_retry;
static volatile LONG g_recheck;          /* the game was just closed: look for an update right away */
/* build 24 / 25: the owner published add-on v239 and players who closed their game were never asked to update - the launcher said "Up to
   date" and they pressed Play again. Cause: the monitor asked for the re-check BEFORE it set "Up to date" (and Steam's play time was
   read in between), so the check came back while the state was still RUNNING and was thrown away; the next one was 20 s later.
   Now: when the game closes the launcher says "Looking for updates..." (ST_CHECKING) until the check is back - an update shows at
   once (and downloads by itself, as before), otherwise "Up to date". Pressing Play also checks first (g_play_pending): with an
   update the download starts instead of the game; without one, or when the server doesn't answer, the game starts as before. */
static volatile LONG g_play_pending;     /* Play was pressed: start the game once the update check is back */
#define WM_PLAY_NOW (WM_APP + 0x79)

/* build 34, "Uninstall the game" (Settings): the game folder belongs to one of them at a time. The worker holds g_gamecs while
   it looks at the game files and while it downloads; the uninstall holds it while it deletes. g_rescan tells the worker that
   the files it knew about are gone: it starts again from the top (and then waits at "Install", like a first start). */
static CRITICAL_SECTION g_gamecs;
static volatile LONG g_rescan;

/* wait for a click, or (auto > 0) retry by itself after that many seconds */
static void wait_click(int auto_secs) {
    for (int t = 0; !g_go; t++) {
        Sleep(100);
        if (auto_secs > 0 && t >= auto_secs * 10) break;
    }
    g_go = 0;
}

static DWORD WINAPI worker(LPVOID u) {
    (void)u;
    for (;;) {
        set_status(ST_CONNECTING, L"Connecting to the server...");
        DWORD code = 0;
        char *info = http_get(L"/launcher/info", &code);
        double ver = 0;
        if (!info || code != 200) {
            free(info);
            g_online = 0;
            if (!info && tls_error(g_net_err))
                set_status(ST_OFFLINE, L"Can't make a secure connection to the server (its certificate couldn't be verified). Nothing is downloaded until it can. Press Retry.");
            else
                set_status(ST_OFFLINE, L"Can't reach the server. Check your internet connection, then press Retry.");
            wait_click(30);
            continue;
        }
        g_online = 1;
        if (!json_num(info, "version4", &ver)) {          /* build 36: the 1.6.4 list's version */
            /* the server answered, but it doesn't have the 1.6.4 files yet */
            free(info);
            set_status(ST_OFFLINE, L"The server isn't set up for Pro Soccer Online 1.6.4 yet. Retrying automatically...");
            wait_click(60);
            continue;
        }
        double lob = 0, pl = 0;
        json_num(info, "lobbies", &lob); json_num(info, "players", &pl);
        wchar_t *notes = json_wstr(info, "notes");
        EnterCriticalSection(&g_cs);
        g_lobbies = (int)lob; g_players = (int)pl;
        free(g_notes); g_notes = notes;
        LeaveCriticalSection(&g_cs);
        free(info);
        PostMessage(g_wnd, WM_REFRESH, 1, 0);

        EnterCriticalSection(&g_gamecs);         /* build 34: from here the file list and the game folder are the worker's (see g_gamecs) ... */
        char *man = http_get(L"/launcher/manifest4", &code);         /* build 36: the 1.6.4 list */
        if (!man || code != 200 || !parse_manifest(man)) {
            free(man);
            if (code == 503)
                set_status(ST_WAITING, L"The server is preparing the game files (the first start after an update can take a few minutes). Retrying automatically...");
            else
                set_status(ST_OFFLINE, L"The server sent an unexpected answer. Press Retry.");
            LeaveCriticalSection(&g_gamecs);
            wait_click(code == 503 ? 15 : 0);
            continue;
        }
        free(man);

        InterlockedExchange(&g_rescan, 0);       /* (what is looked at now is what is there, also after an uninstall) */
        set_status(ST_CHECKING, L"Checking game files...");
        LONGLONG need = check_files();
        if (need && !g_signed) {                 /* build 26: nothing is downloaded from a list the owner didn't sign */
            set_status(ST_ERROR, L"This update isn't approved by " APPROVER_NAME L" yet, so it isn't downloaded (that keeps your PC safe). Trying again in a minute...");
            LeaveCriticalSection(&g_gamecs);
            wait_click(60);
            continue;
        }
        if (!need) {
            g_installed_once = 1;                    /* (also when the chosen folder already had the whole game in it) */
            save_state(); save_cache();
            set_status(ST_READY, L"Up to date \x2022 version %d", g_version);
            LeaveCriticalSection(&g_gamecs);         /* ... to here */
            if (!g_old_asked && old_game_there() && !InterlockedExchange(&g_old_posted, 1)) PostMessage(g_wnd, WM_ASK_OLD, 0, 0);   /* build 36: 1.6.4 is in: the old 2023 game? (once a run, until answered) */
            if (game_running()) start_monitor();
            /* keep the numbers fresh, and notice a new update while the launcher is open (like Steam) */
            for (int t = 0;; t++) {
                for (int w = 0; w < 200 && !g_recheck; w++) Sleep(100);   /* every 20 s, or at once when the game closes */
                InterlockedExchange(&g_recheck, 0);
                if (g_rescan) break;                 /* build 34: the game was uninstalled: start again from the top */
                char *i2 = http_get(L"/launcher/info", &code);
                double nv = 0;
                if (i2 && code == 200 && json_num(i2, "lobbies", &lob) && json_num(i2, "players", &pl)) {
                    g_lobbies = (int)lob; g_players = (int)pl; g_online = 1;
                    PostMessage(g_wnd, WM_REFRESH, 0, 0);
                }
                int newer = i2 && code == 200 && json_num(i2, "version4", &nv) && (int)nv != g_version;
                free(i2);
                EnterCriticalSection(&g_gamecs);     /* build 34: (an uninstall can't slip in between this look and the new state) */
                int again = g_rescan != 0;
                if (!again && newer && (g_state == ST_READY || g_state == ST_CHECKING)) { InterlockedExchange(&g_play_pending, 0); again = 1; }     /* re-check files -> update */
                if (!again && g_state == ST_CHECKING) {     /* build 24: the check after the game closed / after Play: nothing new */
                    set_status(ST_READY, L"Up to date \x2022 version %d", g_version);
                    if (InterlockedExchange(&g_play_pending, 0)) PostMessage(g_wnd, WM_PLAY_NOW, 0, 0);
                }
                LeaveCriticalSection(&g_gamecs);
                if (again) break;
            }
            continue;
        }
        int cnt = 0; for (int i = 0; i < g_nfiles; i++) cnt += g_files[i].need;
        g_total = need; g_done = 0;
        set_status(ST_NEED, g_installed_once ? L"Update available \x2022 version %d \x2022 %d file(s), %.1f MB"
                                             : L"Ready to install \x2022 version %d \x2022 %d file(s), %.2f GB",
                   g_version, cnt, g_installed_once ? need / 1048576.0 : need / 1073741824.0);
        LeaveCriticalSection(&g_gamecs);
        /* An update for a game that's already installed starts by itself (like Steam) - as soon as the game isn't running.
           The first install still waits for the player to press Install (it's big, and they may want another folder). */
        if (g_auto_retry) g_go = 0;
        else if (g_installed_once) { while (game_running() && !g_go) Sleep(1000); g_go = 0; }
        else { while (!g_go && !g_rescan) Sleep(100); g_go = 0; }      /* (wait_click(0), which also ends when an uninstall changed the folder) */
        if (g_reloc) { g_reloc = 0; continue; }           /* another folder was chosen: check that one first */

        EnterCriticalSection(&g_gamecs);                  /* build 34: the download: the folder is the worker's again */
        if (g_rescan) { LeaveCriticalSection(&g_gamecs); continue; }      /* the game was uninstalled while this waited: look again first */
        ULARGE_INTEGER freeb; wchar_t droot[4] = { g_game[0], L':', L'\\', 0 };
        if (GetDiskFreeSpaceExW(g_game[1] == L':' ? droot : g_base, &freeb, NULL, NULL) && (LONGLONG)freeb.QuadPart < need + (256LL << 20)) {
            set_status(ST_ERROR, L"Not enough disk space: %.1f GB free space needed. Free some space and press Retry.", need / 1073741824.0);
            LeaveCriticalSection(&g_gamecs);
            if (old_game_there() && !InterlockedExchange(&g_old_disk_posted, 1)) PostMessage(g_wnd, WM_ASK_OLD, 1, 0);   /* build 36: the old 2023 game could make room (asked once a run, even after a "No") */
            wait_click(0);
            continue;
        }
        set_status(ST_DOWNLOADING, L"Downloading...");
        llog("launcher build %d: downloading %.2f GB (Cloudflare: %ls)", PSO_BUILD, need / 1073741824.0, g_cdn[0] ? g_cdn : L"none");
        int ok = 1;
        {   int nsmall = 0; for (int i = 0; i < g_nfiles; i++) if (g_files[i].need && g_files[i].s < PAR_MIN) nsmall++;
            if (nsmall > 1) {                                   /* the small files 8 at a time: far away, each one waits a whole round trip */
                set_status(-1, L"Downloading %d files", nsmall);
                g_sm_next = 0; g_sm_fail = 0;
                HANDLE th[8]; int nt = 0;
                for (int k = 0; k < 8 && k < nsmall; k++) { th[nt] = CreateThread(NULL, 0, small_thread, NULL, 0, NULL); if (th[nt]) nt++; }
                if (nt) WaitForMultipleObjects(nt, th, TRUE, INFINITE);
                for (int k = 0; k < nt; k++) CloseHandle(th[k]);
                if (g_sm_fail) ok = 0;
            }
        }
        for (int i = 0; i < g_nfiles && ok; i++) {
            if (!g_files[i].need) continue;
            const char *nm = strrchr(g_files[i].p, '/'); nm = nm ? nm + 1 : g_files[i].p;
            wchar_t wn[200]; MultiByteToWideChar(CP_UTF8, 0, nm, -1, wn, 200);
            set_status(-1, L"Downloading %ls", wn);
            LONGLONG before = g_done;
            int tries = 0;
            while (!(ok = download_file(&g_files[i])) && ++tries < 3) { g_done = before; Sleep(2000); }
        }
        save_cache();
        free(g_cache); g_cache = NULL; g_ncache = 0; load_cache();   /* remember what was just verified */
        if (!ok) {
            /* often the owner just published something newer: fetch the new file list and carry on by itself */
            if (++g_auto_retry <= 2) { LeaveCriticalSection(&g_gamecs); Sleep(1500); continue; }
            set_status(ST_ERROR, L"Download interrupted. Press Retry to continue where it stopped.");
            LeaveCriticalSection(&g_gamecs);
            wait_click(0);
            continue;
        }
        g_auto_retry = 0;
        g_installed_once = 1;
        save_state();
        LeaveCriticalSection(&g_gamecs);
        /* loop: re-check everything, then show Play */
    }
}

/* ------------------------------------------------------------ Play */
static int is_wine(void);
static int unix_steam_running(void) {                                   /* Linux under Wine: the real Steam is a Linux program, seen in /proc */
    WIN32_FIND_DATAW fd; HANDLE f = FindFirstFileW(L"Z:\\proc\\*", &fd); int found = 0;
    if (f == INVALID_HANDLE_VALUE) return 0;
    do {
        if (fd.cFileName[0] < L'0' || fd.cFileName[0] > L'9') continue;
        wchar_t p[64]; swprintf(p, 64, L"Z:\\proc\\%ls\\comm", fd.cFileName);
        HANDLE h = CreateFileW(p, GENERIC_READ, FILE_SHARE_READ | FILE_SHARE_WRITE, NULL, OPEN_EXISTING, 0, NULL);
        if (h == INVALID_HANDLE_VALUE) continue;
        char b[32] = ""; DWORD got = 0; ReadFile(h, b, sizeof b - 1, &got, NULL); CloseHandle(h); b[got] = 0;
        if (!strncmp(b, "steam\n", 6) || !strncmp(b, "steamwebhelper", 14) || !strncmp(b, "steam_osx", 9)) found = 1;
    } while (!found && FindNextFileW(f, &fd));
    FindClose(f);
    return found;
}
static int steam_running(void) {
    if (is_wine() && unix_steam_running()) return 1;
    HANDLE s = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);
    PROCESSENTRY32W pe = { sizeof pe }; int found = 0;
    if (s == INVALID_HANDLE_VALUE) return 1;
    for (BOOL ok = Process32FirstW(s, &pe); ok; ok = Process32NextW(s, &pe))
        if (!_wcsicmp(pe.szExeFile, L"steam.exe")) { found = 1; break; }
    CloseHandle(s);
    return found;
}
static int proc_exists(const wchar_t *name) {
    HANDLE s = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);
    PROCESSENTRY32W pe = { sizeof pe }; int found = 0;
    if (s == INVALID_HANDLE_VALUE) return 0;
    for (BOOL ok = Process32FirstW(s, &pe); ok; ok = Process32NextW(s, &pe))
        if (!_wcsicmp(pe.szExeFile, name)) { found = 1; break; }
    CloseHandle(s);
    return found;
}
static int game_running(void) {
#ifdef PSO_LOCALTEST                                                     /* (sandbox test build: a real game open on the test PC isn't "the game") */
    return proc_exists(L"PSO-localtest-game.exe");
#else
    return proc_exists(L"ProSoccerOnline-Win64-Shipping.exe") || proc_exists(L"ProSoccerOnline.exe");
#endif
}
static void steam_refresh(void);
static volatile int g_monitoring;
/* RUNNING while the game is open; back to PLAY when it closes */
static DWORD WINAPI monitor(LPVOID u) {
    (void)u;
    int seen = 0;
    set_status(ST_RUNNING, L"Pro Soccer Online is running. Have fun!");
    for (int t = 0;; t++) {
        Sleep(1500);
        int r = game_running();
        if (r) seen = 1;
        if (!r && (seen || t > 40)) break;      /* closed (or never started after 60 s) */
    }
    g_monitoring = 0;
    set_status(ST_CHECKING, L"Looking for updates...");   /* build 24: not "Up to date" before the check is back (the worker sets it) */
    InterlockedExchange(&g_recheck, 1);           /* a new update may have come out while they played: get it now */
    PostMessage(g_wnd, WM_APP + 0x77, 0, 0);      /* game closed: show the launcher again */
    steam_refresh();                              /* new play time from Steam */
    return 0;
}
static void start_monitor(void) {
    if (g_monitoring) return;
    g_monitoring = 1;
    CloseHandle(CreateThread(NULL, 0, monitor, NULL, 0, NULL));
}
static void play_now(void);
static void play(void) {                          /* build 24: Play looks for an update first (the worker answers with WM_PLAY_NOW or an update) */
    if (g_state == ST_READY && !game_running() && !g_monitoring) {
        InterlockedExchange(&g_play_pending, 1); set_status(ST_CHECKING, L"Looking for updates..."); InterlockedExchange(&g_recheck, 1); return; }
    play_now();
}
static void play_now(void) {
    if (game_running()) { if (!g_stay_open) ShowWindow(g_wnd, SW_HIDE); start_monitor(); return; }
    if (!steam_running()) {
        int a = MessageBoxW(g_wnd, L"Steam isn't running.\n\n"
                                   L"Yes  -  open Steam (then press Play again when it's ready)\n"
                                   L"No  -  play without Steam (Mac or Linux without Steam: GameHub, CrossOver, Wine)",
                            L"PSO UE4 Launcher", MB_YESNOCANCEL | MB_ICONQUESTION);
        if (a == IDYES) { ShellExecuteW(NULL, L"open", L"steam://open/main", NULL, NULL, SW_SHOWNORMAL); return; }
        if (a != IDNO) return;
    }
    wchar_t exe[MAX_PATH * 2]; swprintf(exe, MAX_PATH * 2, L"%ls\\ProSoccerOnline.exe", g_game);
    STARTUPINFOW si = { sizeof si }; PROCESS_INFORMATION pi;
    if (!CreateProcessW(exe, NULL, NULL, NULL, FALSE, 0, NULL, g_game, &si, &pi)) {
        MessageBoxW(g_wnd, L"Could not start the game. Restart the launcher to repair the files.", L"PSO UE4 Launcher", MB_ICONERROR);
        return;
    }
    CloseHandle(pi.hThread); CloseHandle(pi.hProcess);
    if (!g_stay_open) ShowWindow(g_wnd, SW_HIDE);  /* game started: the launcher gets out of the way (unless the player wants it kept open) ... */
    start_monitor();                               /* ... and comes back when the game is closed */
}

/* launcher build number: the game add-on only replaces a launcher with a higher one */
#ifndef PSO_BUILD
#endif
#define PSO_STR2(x) #x
#define PSO_STR(x) PSO_STR2(x)
/* the one place this text may appear in the program: the game add-on reads the FIRST "PSOLAUNCHER_BUILD=" it finds in a launcher file */
__attribute__((used)) static const char g_build_tag[] = "PSOLAUNCHER_BUILD=" PSO_STR(PSO_BUILD) ";";
#include "steamstats.h"

/* ------------------------------------------------------------ GDI+ flat API (antialiased drawing, images) */
typedef struct { UINT32 GdiplusVersion; void *DebugEventCallback; BOOL SuppressBackgroundThread; BOOL SuppressExternalCodecs; } GpStartupInput;
typedef struct { INT X, Y; } GpPointI;
int WINAPI GdiplusStartup(ULONG_PTR *, const GpStartupInput *, void *);
int WINAPI GdipCreateBitmapFromStream(IStream *, void **);
int WINAPI GdipDisposeImage(void *);
int WINAPI GdipGetImageWidth(void *, UINT *);
int WINAPI GdipGetImageHeight(void *, UINT *);
int WINAPI GdipCreateFromHDC(HDC, void **);
int WINAPI GdipDeleteGraphics(void *);
int WINAPI GdipSetInterpolationMode(void *, int);
int WINAPI GdipSetSmoothingMode(void *, int);
int WINAPI GdipSetPixelOffsetMode(void *, int);
int WINAPI GdipDrawImageRectRectI(void *, void *, int, int, int, int, int, int, int, int, int, void *, void *, void *);
int WINAPI GdipCreatePath(int, void **);
int WINAPI GdipDeletePath(void *);
int WINAPI GdipAddPathArcI(void *, INT, INT, INT, INT, float, float);
int WINAPI GdipAddPathEllipseI(void *, INT, INT, INT, INT);
int WINAPI GdipClosePathFigure(void *);
int WINAPI GdipCreateSolidFill(DWORD, void **);
int WINAPI GdipCreateLineBrushI(const GpPointI *, const GpPointI *, DWORD, DWORD, int, void **);
int WINAPI GdipDeleteBrush(void *);
int WINAPI GdipFillPath(void *, void *, void *);
int WINAPI GdipFillRectangleI(void *, void *, INT, INT, INT, INT);
int WINAPI GdipFillPolygonI(void *, void *, const GpPointI *, INT, int);
int WINAPI GdipSetClipPath(void *, void *, int);
int WINAPI GdipResetClip(void *);
int WINAPI GdipCreatePen1(DWORD, float, int, void **);
int WINAPI GdipDeletePen(void *);
int WINAPI GdipDrawPath(void *, void *, void *);
int WINAPI GdipDrawLineI(void *, void *, INT, INT, INT, INT);
int WINAPI GdipDrawEllipseI(void *, void *, INT, INT, INT, INT);
int WINAPI GdipFillEllipseI(void *, void *, INT, INT, INT, INT);
int WINAPI GdipDrawArc(void *, void *, float, float, float, float, float, float);
int WINAPI GdipSetPenStartCap(void *, int);
int WINAPI GdipSetPenEndCap(void *, int);
int WINAPI GdipFillPolygon(void *, void *, const void *, INT, int);
IStream *WINAPI SHCreateMemStream(const BYTE *, UINT);
#include "art.h"
/* a number from 0 to 1 that only depends on x and y (where the Sayo skin's hearts are) */
static inline float sc_hash(int x, int y) { uint32_t n = (uint32_t)x * 374761393u + (uint32_t)y * 668265263u; n = (n ^ (n >> 13)) * 1274126177u; n ^= n >> 16; return (float)(n & 0xFFFFFF) / 16777216.0f; }

#define ARGB(a, r, g, b) ((DWORD)(((a) << 24) | ((r) << 16) | ((g) << 8) | (b)))
static void *g_banner, *g_avatar, *g_backdrop, *g_logo;
static CRITICAL_SECTION g_imgcs;

static void *load_image_mem(const void *data, UINT len) {
    IStream *s = SHCreateMemStream((const BYTE *)data, len); void *img = NULL;
    if (s) { GdipCreateBitmapFromStream(s, &img); s->lpVtbl->Release(s); }
    return img;
}
static void *load_image_file(const wchar_t *path) {
    long n; char *d = read_all(path, &n); void *img = NULL;
    if (d) { img = load_image_mem(d, (UINT)n); free(d); }
    return img;
}
static void draw_img(void *G, void *img, int x, int y, int w, int h) {   /* cover: crop to fill */
    if (!img || w <= 0 || h <= 0) return;
    UINT iw = 0, ih = 0; GdipGetImageWidth(img, &iw); GdipGetImageHeight(img, &ih);
    if (!iw || !ih) return;
    double sx = (double)w / iw, sy = (double)h / ih, s = sx > sy ? sx : sy;
    int cw = (int)(w / s), ch = (int)(h / s);
    if (cw > (int)iw) cw = iw; if (ch > (int)ih) ch = ih;
    GdipDrawImageRectRectI(G, img, x, y, w, h, (iw - cw) / 2, (ih - ch) / 2, cw, ch, 2, NULL, NULL, NULL);
}
static int g_rr_max = 4, g_bg_w, g_bg_h;      /* how round a corner may be; the size the kept background was made for */
static void *rr_path(int x, int y, int w, int h, int r) {
    void *p; GdipCreatePath(0, &p);
    if (r > g_rr_max) r = g_rr_max;
    if (r < 1) r = 1; int d = r * 2;
    GdipAddPathArcI(p, x, y, d, d, 180, 90);
    GdipAddPathArcI(p, x + w - d - 1, y, d, d, 270, 90);
    GdipAddPathArcI(p, x + w - d - 1, y + h - d - 1, d, d, 0, 90);
    GdipAddPathArcI(p, x, y + h - d - 1, d, d, 90, 90);
    GdipClosePathFigure(p);
    return p;
}
static void rr_fill(void *G, int x, int y, int w, int h, int r, DWORD c) {
    void *p = rr_path(x, y, w, h, r), *b; GdipCreateSolidFill(c, &b);
    GdipFillPath(G, b, p); GdipDeleteBrush(b); GdipDeletePath(p);
}
static void rr_grad(void *G, int x, int y, int w, int h, int r, DWORD top, DWORD bot) {
    void *p = rr_path(x, y, w, h, r), *b;
    GpPointI a = { x, y - 1 }, z = { x, y + h + 1 };
    GdipCreateLineBrushI(&a, &z, top, bot, 0, &b);
    GdipFillPath(G, b, p); GdipDeleteBrush(b); GdipDeletePath(p);
}
static void rr_line(void *G, int x, int y, int w, int h, int r, DWORD c) {
    void *p = rr_path(x, y, w, h, r), *pen; GdipCreatePen1(c, 1.0f, 2, &pen);
    GdipDrawPath(G, pen, p); GdipDeletePen(pen); GdipDeletePath(p);
}
static void vgrad(void *G, int x, int y, int w, int h, DWORD top, DWORD bot) {
    void *b; GpPointI a = { x, y - 1 }, z = { x, y + h + 1 };
    GdipCreateLineBrushI(&a, &z, top, bot, 0, &b);
    GdipFillRectangleI(G, b, x, y, w, h); GdipDeleteBrush(b);
}

/* ------------------------------------------------------------ DPI + fonts */
/* The look follows the website: near-black, a field of small moving dots, glass panels, white pill buttons,
 * Space Grotesk for headings / labels / buttons (carried inside this exe) and Segoe UI for running text. */
int WINAPI GdipFillEllipse(void *, void *, float, float, float, float);
int WINAPI GdipCreateBitmapFromScan0(INT, INT, INT, INT, BYTE *, void **);
int WINAPI GdipGetImageGraphicsContext(void *, void **);
int WINAPI GdipDrawImageRectI(void *, void *, INT, INT, INT, INT);
int WINAPI GdipSetClipRectI(void *, INT, INT, INT, INT, int);
#include "fonts.h"
static int g_dpi = 96;
#define S(v) MulDiv((v), g_dpi, 96)
static int g_fonts_ok;
static HFONT f_btn, f_btn2, f_lbl, f_val, f_text, f_small, f_h2, f_big, f_valb, f_title, f_splash, f_splash2;
static HFONT k_lbl, k_tag, k_chip, k_sub, k_val, k_title, k_btn, k_btnb, k_btns, k_big, k_h2, k_text, k_hand, k_pct;      /* build 34: the Sayo skin's own (see sy_fonts) */
static void sy_fonts(void);
static HFONT mkfont(int px, int weight, const wchar_t *face) {
    return CreateFontW(-S(px), 0, 0, 0, weight, 0, 0, 0, DEFAULT_CHARSET, OUT_TT_PRECIS, CLIP_DEFAULT_PRECIS,
                       CLEARTYPE_QUALITY, DEFAULT_PITCH, face);
}
#define F_BODY L"Segoe UI"
static const wchar_t *f_disp(int bold) { return !g_fonts_ok ? F_BODY : bold ? L"Space Grotesk" : L"Space Grotesk Medium"; }
static void make_fonts(void) {
    HFONT *all[] = { &f_btn, &f_btn2, &f_lbl, &f_val, &f_text, &f_small, &f_h2, &f_big, &f_valb, &f_title, &f_splash, &f_splash2 };
    for (unsigned i = 0; i < sizeof all / sizeof *all; i++) if (*all[i]) DeleteObject(*all[i]);
    g_bg_w = 0;
    f_btn = mkfont(15, 700, f_disp(1)); f_btn2 = mkfont(13, 700, f_disp(1)); f_lbl = mkfont(11, g_fonts_ok ? 500 : 700, f_disp(0));
    f_val = mkfont(17, g_fonts_ok ? 500 : 600, f_disp(0)); f_valb = mkfont(15, 600, F_BODY); f_text = mkfont(14, 400, F_BODY); f_small = mkfont(12, 400, F_BODY);
    f_h2 = mkfont(17, 700, f_disp(1)); f_big = mkfont(30, 700, f_disp(1)); f_title = mkfont(12, 700, f_disp(1));
    f_splash = mkfont(30, 700, f_disp(1)); f_splash2 = mkfont(12, g_fonts_ok ? 500 : 600, f_disp(0));
    sy_fonts();
}

/* ------------------------------------------------------------ look
 * build 34: every colour that belongs to the look comes from the theme in use (TH). Colours are 0xRRGGBB.
 * The arrangement is the one of builds 30 to 32: the title bar, the picture panel, the play bar, and under it the patch
 * notes beside the server card - flat panels with one hairline. "Classic" has that build's black and red; Midnight, Pitch,
 * Sunset and Frost are the same thing in their own colours; Sayo is a skin (its own drawing, further down) in the same
 * four places. The colours that say something (online green, offline / error red, the red of the window's close button)
 * are the same in every theme. */
typedef struct {
    const char *id; const wchar_t *name, *about;      /* id: the word in launcher-settings.txt; about: a few words for the settings card */
    DWORD acc, acc2;                          /* accent: the main button, a switch that is on, the download bar, the theme's swatch (acc -> acc2 from left to right; twice the same = one flat colour) */
    DWORD acc_hot, acc2_hot;                  /* ... with the mouse over it */
    DWORD acc_dn, acc2_dn;                    /* ... held down */
    DWORD btn_text;                           /* the text and icon on the main button (also a switch's knob) */
    DWORD bg;                                 /* the window */
    DWORD panel, edge;                        /* the panels: their fill, and the colour of their hairline */
    DWORD box, off;                           /* the boxes inside a panel (the two numbers); a switch that is off, the bar's track, a small square button under the mouse */
    DWORD text, dim, lbl;                     /* headings and values (every light grey leans to it); second lines; small labels */
    DWORD tint; int mix;                      /* the picture panel: its greys lean to this colour, 0 (not at all, Classic) .. 256, and its red becomes acc */
    int skin;                                 /* 0 = the flat look in this theme's colours; 1 = the Sayo skin: its own drawing routines (sy_...) */
} Theme;
#define NTHEMES 6
static const Theme THEMES[NTHEMES] = {
    { "classic", L"Classic", L"Black and red, the look you know", 0xFF3B3B, 0xFF3B3B, 0xFF5C5C, 0xFF5C5C, 0xD02828, 0xD02828, 0xFFFFFF,
      0x000000, 0x0C0C0D, 0xFFFFFF, 0x141416, 0x222224, 0xFFFFFF, 0xA8A8AE, 0x808088, 0, 0, 0 },
    /* Sayo, night: a skin (the last number). These are the colours of the owner's other app (--a1 #ff5c9a, --a2 #ff9ac1, --bg1 #1d0f1b,
       --ink #ffeaf3, --muted #c79bb1); of this row the skin itself uses the swatch (acc -> acc2), the window colour and the text colours */
    { "sayo", L"Sayo", L"Polka dots and hearts", 0xFF5C9A, 0xFF9AC1, 0xFF74AA, 0xFFB0CF, 0xE04482, 0xF07FAE, 0xFFFFFF,
      0x1D0F1B, 0x2A1426, 0xFF96C3, 0x341A30, 0x3C2036, 0xFFEAF3, 0xC79BB1, 0x9E768C, 0, 0, 1 },
    { "midnight", L"Midnight", L"Deep blue and indigo", 0x5B8CFF, 0x8B6CFF, 0x78A2FF, 0xA088FF, 0x4668D8, 0x6A50D0, 0xFFFFFF,
      0x04050B, 0x0B0E1A, 0xAAC3FF, 0x121628, 0x1E2336, 0xECF1FF, 0x9EA8C4, 0x707A9A, 0x8FAEFF, 200, 0 },
    { "pitch", L"Pitch", L"Emerald green", 0x19C37D, 0x19C37D, 0x35D592, 0x35D592, 0x12905A, 0x12905A, 0xFFFFFF,
      0x030705, 0x0A100D, 0xBEFFE1, 0x111A16, 0x1C2622, 0xECFAF3, 0xA0B4AA, 0x70867C, 0x8CF0C0, 170, 0 },
    { "sunset", L"Sunset", L"Amber into magenta", 0xFFAA3C, 0xEC4096, 0xFFBC5E, 0xF25EA8, 0xDB8A28, 0xC22E78, 0x23060F,
      0x0A0507, 0x150C10, 0xFFCDAA, 0x1E1318, 0x2C1E24, 0xFFF4EC, 0xC4A8A4, 0x927676, 0xFFAA8C, 180, 0 },
    { "frost", L"Frost", L"Ice blue on charcoal", 0x5AD6FF, 0x5AD6FF, 0x86E2FF, 0x86E2FF, 0x48B4DC, 0x48B4DC, 0x061A26,
      0x0C0E12, 0x161920, 0xC8F0FF, 0x1E222A, 0x2C3038, 0xF0F8FC, 0xA4B0BA, 0x76828E, 0xBEE6FF, 200, 0 },
};
#define TH (&THEMES[g_theme])
#define XA(a, rgb) ((DWORD)(((DWORD)(a) << 24) | ((DWORD)(rgb) & 0xFFFFFFu)))                    /* a theme colour at a strength, for GDI+ */
#define XC(rgb) RGB(((rgb) >> 16) & 255, ((rgb) >> 8) & 255, (rgb) & 255)                        /* a theme colour for text */
#define C_INK   XC(TH->text)
#define C_DIM   XC(TH->dim)
#define C_LBL   XC(TH->lbl)
#define C_GREEN RGB(120, 226, 140)            /* online (every theme) */
#define C_RED   RGB(255, 59, 59)              /* offline (every theme) */
/* a light grey of the Classic look, leaning to the theme's text colour (Classic: text is white, so the grey is unchanged) */
static COLORREF ink(int r, int g, int b) { DWORD t = TH->text; return RGB(r * (int)((t >> 16) & 255) / 255, g * (int)((t >> 8) & 255) / 255, b * (int)(t & 255) / 255); }
static DWORD inka(int a, int r, int g, int b) { COLORREF c = ink(r, g, b); return ARGB(a, GetRValue(c), GetGValue(c), GetBValue(c)); }
static int theme_by_id(const char *id) { for (int i = 0; i < NTHEMES; i++) if (!strcmp(THEMES[i].id, id)) return i; return 0; }      /* unknown = Classic */
/* build 34: a theme can be a skin - a look with its own drawing routines (see "the Sayo skin" further down). Its colours: */
#define SK (TH->skin)
enum { SY_A1 = 0xFF5C9A, SY_A2 = 0xFF9AC1, SY_INK = 0xFFEAF3, SY_MUTED = 0xC79BB1, SY_PLUM = 0x2A1426,      /* pink, rose, text, second lines, a plum for small backgrounds */
       SY_DEEP = 0xD7457F, SY_SHADE = 0x8A2C5C,                          /* the solid edge under the main button; the solid shadow of the headline */
       SY_GOOD = 0x3DDC97, SY_BAD = 0xFF4F7B,                            /* fine / not fine */
       SY_OV = 0x12070F, SY_OV_A = 150 };                                /* the dark veil behind Settings and how dense it is (0 .. 255) */
static void sy_title(HDC m, void *G); static void sy_window_buttons(void *G); static void sy_action(HDC m, void *G); static void sy_cards(HDC m, void *G); static void sy_hero(HDC m, void *G);
static void sy_settings(HDC m, void *G); static void sy_heart(void *G, float x, float y, float s, float rot, DWORD argb);

static void text(HDC dc, HFONT f, COLORREF c, int x, int y, int w, int h, const wchar_t *s, UINT fl) {
    RECT r = { x, y, x + w, y + h }; SelectObject(dc, f); SetTextColor(dc, c);
    DrawTextW(dc, s, -1, &r, fl | DT_NOPREFIX);
}
static int text_w(HDC dc, HFONT f, const wchar_t *s) {
    SIZE sz; SelectObject(dc, f); GetTextExtentPoint32W(dc, s, (int)wcslen(s), &sz); return sz.cx;
}
/* the same with the letters spread apart (small capital labels, buttons) */
static void text_sp(HDC dc, HFONT f, COLORREF c, int x, int y, int w, int h, const wchar_t *s, UINT fl, int extra) {
    SetTextCharacterExtra(dc, extra); text(dc, f, c, x, y, w, h, s, fl); SetTextCharacterExtra(dc, 0);
}
static int text_w_sp(HDC dc, HFONT f, const wchar_t *s, int extra) {
    SetTextCharacterExtra(dc, extra); int w = text_w(dc, f, s) - extra; SetTextCharacterExtra(dc, 0); return w;
}
static void fmt_hours(long long minutes, wchar_t *out, int cap) {
    double h = minutes / 60.0; long long whole = (long long)h; int dec = (int)((h - whole) * 10 + 0.5);
    if (dec == 10) { whole++; dec = 0; }
    wchar_t num[32]; swprintf(num, 32, L"%lld", whole);
    wchar_t grp[48]; int n = (int)wcslen(num), j = 0;
    for (int i = 0; i < n; i++) { grp[j++] = num[i]; if ((n - i - 1) % 3 == 0 && i != n - 1) grp[j++] = L','; }
    grp[j] = 0;
    swprintf(out, cap, L"%ls.%d hours", grp, dec);
}
static void fmt_last(long long t, wchar_t *out, int cap) {
    if (t <= 0) { wcscpy(out, L"Never"); return; }
    __time64_t now = _time64(NULL), tt = t; struct tm a, b;
    _localtime64_s(&a, &tt); _localtime64_s(&b, &now);
    static const wchar_t *mon[] = { L"Jan", L"Feb", L"Mar", L"Apr", L"May", L"Jun", L"Jul", L"Aug", L"Sep", L"Oct", L"Nov", L"Dec" };
    __time64_t mid = now - (b.tm_hour * 3600 + b.tm_min * 60 + b.tm_sec);
    if (tt >= mid) wcscpy(out, L"Today");
    else if (tt >= mid - 86400) wcscpy(out, L"Yesterday");
    else if (a.tm_year == b.tm_year) swprintf(out, cap, L"%ls %d", mon[a.tm_mon], a.tm_mday);
    else swprintf(out, cap, L"%ls %d, %d", mon[a.tm_mon], a.tm_mday, a.tm_year + 1900);
}

/* ------------------------------------------------------------ layout */
/* From top to bottom: the title bar (L.tb high), the picture panel (L.hero), the play bar (L.act: the main button, what is
 * known about the game, the Steam account), and at the bottom the patch notes (L.notes, left) beside the server card
 * (L.server, right). The same boxes for every theme; the Sayo skin only has a taller play bar for its taller button and
 * rounder corners. Everything that can be clicked is tested against these boxes (hit_item), so what is drawn must stay
 * inside them. */
typedef struct { int W, H, M, tb, srow; RECT hero, act, play, bmin, bclose, notes, server, title, gear, change, set, sclose, tog[2], sw[NTHEMES], sfolder, sunin; } Layout;
static Layout L;
static void layout_wh(int cw, int ch);
static void calc_layout(HWND h) { RECT rc; GetClientRect(h, &rc); layout_wh(rc.right, rc.bottom); }
static void layout_wh(int cw, int ch) {
    int sk = SK, gap = S(14), acth = sk ? S(104) : S(88), rw = S(330);
    L.W = cw; L.H = ch; L.M = S(20); L.tb = S(58); g_rr_max = sk ? S(64) : S(4);
    int heroH = (L.W - 2 * L.M) * 10 / 38;                          /* a wide banner ... */
    int maxH = L.H - L.tb - gap - acth - gap - S(200) - L.M;         /* ... that leaves room for the cards */
    if (heroH > maxH) heroH = maxH; if (heroH > S(380)) heroH = S(380); if (heroH < S(160)) heroH = S(160);
    SetRect(&L.hero, L.M, L.tb, L.W - L.M, L.tb + heroH);
    SetRect(&L.act, L.M, L.hero.bottom + gap, L.W - L.M, L.hero.bottom + gap + acth);
    if (sk) SetRect(&L.play, L.act.left + S(18), L.act.top + S(16), L.act.left + S(18) + S(252), L.act.top + S(16) + S(66));      /* the skin's pill */
    else SetRect(&L.play, L.act.left + S(20), L.act.top + S(20), L.act.left + S(20) + S(200), L.act.top + S(20) + S(48));
    SetRect(&L.bclose, L.W - L.M - S(32), S(13), L.W - L.M, S(45));
    SetRect(&L.bmin, L.W - L.M - S(72), S(13), L.W - L.M - S(40), S(45));
    SetRect(&L.gear, L.W - L.M - S(112), S(13), L.W - L.M - S(80), S(45));
    SetRect(&L.title, L.M, S(13), L.M + S(260), S(45));
    {   /* "Change" (the install folder, before the first install): left of the Steam account, which takes the last 274 */
        int r = L.act.right - S(274) - S(22), w = sk ? S(92) : S(86), hh = sk ? S(30) : S(28), y = L.act.top + (acth - hh) / 2;
        SetRect(&L.change, r - w, y, r, y + hh); }
    {   int cy = L.act.bottom + gap;
        SetRect(&L.notes, L.M, cy, L.W - L.M - rw - gap, L.H - L.M);
        SetRect(&L.server, L.W - L.M - rw, cy, L.W - L.M, L.H - L.M); }
    {   /* the settings card, in the middle of the window */
        /* build 34: the heading (54 high), then five rows of 76 with a hairline between them - the two switches, Theme (a round
           swatch per theme), Game folder, Uninstall - then the footer (50 high). L.srow = the height of a row. */
        int row = S(76), cw = S(520), ch = S(54) + 5 * row + S(50); if (cw > L.W - 2 * L.M) cw = L.W - 2 * L.M; if (ch > L.H - 2 * L.M) ch = L.H - 2 * L.M;
        int x = (L.W - cw) / 2, y = (L.H - ch) / 2, top = y + S(54) + S(17), rx = x + cw - S(24);
        L.srow = row;
        SetRect(&L.set, x, y, x + cw, y + ch);
        SetRect(&L.sclose, x + cw - S(48), y + S(13), x + cw - S(18), y + S(43));
        for (int i = 0; i < 2; i++) SetRect(&L.tog[i], rx - S(44), top + i * row, rx, top + i * row + S(24));
        {   int d = S(26), gap = S(10), x0 = rx - (NTHEMES * d + (NTHEMES - 1) * gap), sy = top + 2 * row - S(1);
            for (int i = 0; i < NTHEMES; i++) SetRect(&L.sw[i], x0 + i * (d + gap), sy, x0 + i * (d + gap) + d, sy + d); }
        SetRect(&L.sfolder, rx - S(100), top + 3 * row - S(2), rx, top + 3 * row + S(26));
        SetRect(&L.sunin, rx - S(100), top + 4 * row - S(2), rx, top + 4 * row + S(26));
        if (sk) {                                                        /* the skin: fatter switches, bigger swatches, pill buttons - in the same rows */
            for (int i = 0; i < 2; i++) SetRect(&L.tog[i], rx - S(50), top + i * row - S(2), rx, top + i * row + S(26));
            {   int d = S(28), gap = S(12), x0 = rx - (NTHEMES * d + (NTHEMES - 1) * gap), sy = top + 2 * row - S(2);
                for (int i = 0; i < NTHEMES; i++) SetRect(&L.sw[i], x0 + i * (d + gap), sy, x0 + i * (d + gap) + d, sy + d); }
            SetRect(&L.sfolder, rx - S(118), top + 3 * row - S(3), rx, top + 3 * row + S(27));
            SetRect(&L.sunin, rx - S(118), top + 4 * row - S(3), rx, top + 4 * row + S(27));
        }
    }
}
static int in_rect(const RECT *r, int x, int y) { return x >= r->left && x < r->right && y >= r->top && y < r->bottom; }

/* ------------------------------------------------------------ interaction state */
enum { HOT_NONE, HOT_PLAY, HOT_MIN, HOT_CLOSE, HOT_GEAR, HOT_CHANGE, HOT_SCLOSE, HOT_TOG1, HOT_TOG2, HOT_SFOLDER, HOT_SUNIN,
       HOT_THEME, HOT_THEME_LAST = HOT_THEME + NTHEMES - 1, HOT_SOUT };      /* HOT_THEME + i = the swatch of theme i */
static int g_settings;               /* the settings card is open */
/* before the first install the play bar shows where the game will go, with a button to change it */
static int loc_shown(void) { return !g_installed_once && g_state != ST_DOWNLOADING && !(g_state == ST_NEED && g_done > 0); }
static int g_hot, g_pressed, g_scroll, g_content_h;
static double g_speed;
static LONGLONG g_last_done;
static float g_spin;                 /* update-arrow angle (degrees) */
static int spinning(void) { return g_state == ST_DOWNLOADING || g_state == ST_CHECKING || g_state == ST_CONNECTING || g_state == ST_WAITING; }

/* ------------------------------------------------------------ movement: the opening and the dot field */
static double now_s(void) {
    static LARGE_INTEGER f, t0; LARGE_INTEGER t;
    if (!f.QuadPart) { QueryPerformanceFrequency(&f); QueryPerformanceCounter(&t0); }
    QueryPerformanceCounter(&t); return (double)(t.QuadPart - t0.QuadPart) / (double)f.QuadPart;
}
#define INTRO_END 2.40                /* seconds: logo in, name in, logo flies to its place, the panels rise */
#define OUTRO_END 0.44                /* closing: the panels sink away one after the other while the window fades */
static int g_motion = 1, g_intro_on, g_outro_on; static double g_intro0, g_outro0, g_shot_out = -1;
static double outro_t(void) { return g_shot_out >= 0 ? g_shot_out : now_s() - g_outro0; }
static double g_shot_t = -1;          /* preview builds only: a fixed moment of the opening */
static double intro_t(void) { return g_shot_t >= 0 ? g_shot_t : g_intro_on ? now_s() - g_intro0 : 99.0; }
static float ease(double p) { if (p <= 0) return 0; if (p >= 1) return 1; double q = 1 - p; return (float)(1 - q * q * q * q); }
static float seg(double t, double start, double dur) { return ease((t - start) / dur); }

typedef struct { float bx, by, x, y, sp, sz, ph; } Dot;     /* not drawn since build 31 */
static Dot *g_dots; static int g_ndots; static float g_wave;
static POINT g_mouse = { -10000, -10000 }; static int g_mouse_in;
static float frnd(void) { static uint32_t z = 2463534242u; z ^= z << 13; z ^= z >> 17; z ^= z << 5; return (float)(z & 0xFFFFFF) / 16777216.0f; }
static void dots_setup(void) {
    int gap = S(38), n = (L.W / gap + 2) * (L.H / gap + 2), k = 0;
    if (n <= 0 || n > 20000) { g_ndots = 0; return; }
    Dot *d = realloc(g_dots, sizeof(Dot) * n); if (!d) { g_ndots = 0; return; }
    g_dots = d;
    for (; k < n; k++) { Dot *p = &g_dots[k]; p->bx = p->x = frnd() * (float)L.W; p->by = p->y = frnd() * (float)L.H;
        p->sz = frnd(); p->sp = (float)S(18) + (float)S(46) * p->sz; p->ph = frnd() * 6.2832f; }
    g_ndots = k;
}
static void dots_step(double dt) {                                      /* snow: falls, sways, and the flakes lean away from the mouse */
    float amp = (float)S(14), reach = (float)S(170), push = (float)S(55);
    float follow = 1.0f - expf(-6.0f * (float)dt);
    g_wave += 0.9f * (float)dt;
    for (int i = 0; i < g_ndots; i++) { Dot *p = &g_dots[i];
        p->by += p->sp * (float)dt;
        if (p->by > (float)L.H + (float)S(20)) { p->by -= (float)L.H + (float)S(40); p->bx = frnd() * (float)L.W; p->y = p->by; p->x = p->bx; }
        float tx = p->bx + sinf(g_wave * (0.6f + 0.5f * p->sz) + p->ph) * amp, ty = p->by;
        if (g_mouse_in) { float dx = (float)g_mouse.x - tx, dy = (float)g_mouse.y - ty, d = sqrtf(dx * dx + dy * dy);
            if (d < reach && d > 0.01f) { float f = (reach - d) / reach, e = f * f * (3 - 2 * f); tx -= dx / d * e * push; ty -= dy / d * e * push; } }
        p->x += (tx - p->x) * follow; p->y = p->y + (ty - p->y) * follow; if (fabsf(ty - p->y) > (float)S(60)) p->y = ty; }
}
/* The dots and the opening's soft light are written straight into the frame's pixels: a few hundred tiny soft discs
 * cost next to nothing this way, and they can sit between two pixels, so slow movement stays smooth.
 * px = the frame (32-bit, top row first), hide = the boxes that cover the background (the panels). */
static void px_add(uint32_t *q, int v) {
    uint32_t c = *q; int b = (int)(c & 255) + v, g = (int)((c >> 8) & 255) + v, r = (int)((c >> 16) & 255) + v;
    if (b > 255) b = 255; if (g > 255) g = 255; if (r > 255) r = 255;
    *q = 0xFF000000u | ((uint32_t)r << 16) | ((uint32_t)g << 8) | (uint32_t)b;
}
static void dots_px(uint32_t *px, int W, int H, float alpha, const RECT *hide, int nhide) {
    if (!px || alpha <= 0.01f || !g_ndots) return;
    float r0 = 0.55f + 0.55f * (float)g_dpi / 96.0f; int pad = (int)(r0 * 2.6f) + 2;
    for (int i = 0; i < g_ndots; i++) { float fx = g_dots[i].x, fy = g_dots[i].y, r = r0 * (0.8f + 1.6f * g_dots[i].sz), lum = (95.0f + 110.0f * g_dots[i].sz) * alpha; int x = (int)fx, y = (int)fy, in = 0;
        if (x < pad || y < pad || x >= W - pad || y >= H - pad) continue;
        for (int k = 0; k < nhide && !in; k++) in = x >= hide[k].left - pad && x < hide[k].right + pad && y >= hide[k].top - pad && y < hide[k].bottom + pad;
        if (in) continue;
        for (int yy = y - pad + 1; yy <= y + pad; yy++) for (int xx = x - pad + 1; xx <= x + pad; xx++) {
            float dx = (float)xx + 0.5f - fx, dy = (float)yy + 0.5f - fy, cov = r + 0.5f - sqrtf(dx * dx + dy * dy);
            if (cov <= 0) continue; if (cov > 1) cov = 1;
            px_add(px + (size_t)yy * W + xx, (int)(lum * cov + 0.5f)); } }
}
static void glow_px(uint32_t *px, int W, int H, float cx, float cy, float R, float peak) {      /* a soft round light, brightest in the middle */
    if (!px || peak < 0.5f || R < 2) return;
    int x0 = (int)(cx - R), x1 = (int)(cx + R) + 1, y0 = (int)(cy - R), y1 = (int)(cy + R) + 1;
    if (x0 < 0) x0 = 0; if (y0 < 0) y0 = 0; if (x1 > W) x1 = W; if (y1 > H) y1 = H;
    for (int y = y0; y < y1; y++) for (int x = x0; x < x1; x++) { float dx = (float)x + 0.5f - cx, dy = (float)y + 0.5f - cy, d = sqrtf(dx * dx + dy * dy) / R;
        if (d >= 1) continue; float f = 1 - d; int v = (int)(peak * f * f + 0.5f); if (v > 0) px_add(px + (size_t)y * W + x, v); }
}

/* circular "refresh" arrow, rotated by deg, centred at cx,cy */
typedef struct { float X, Y; } GpPointF;
static void draw_update_arrow(void *G, float cx, float cy, float r, float deg, DWORD col) {
    void *pen; GdipCreatePen1(col, r * 0.30f, 2, &pen);
    GdipSetPenStartCap(pen, 2); GdipSetPenEndCap(pen, 0);
    float start = deg + 40.0f, sweep = 270.0f;
    GdipDrawArc(G, pen, cx - r, cy - r, 2 * r, 2 * r, start, sweep);
    GdipDeletePen(pen);
    float a = (start + sweep) * 3.14159265f / 180.0f;                 /* arrow head at the end of the arc */
    float ex = cx + r * cosf(a), ey = cy + r * sinf(a);
    float tx = -sinf(a), ty = cosf(a);                                  /* direction of travel */
    float nx = cosf(a), ny = sinf(a);                                   /* outward */
    float hl = r * 0.62f, hw = r * 0.48f;
    GpPointF tri[3] = { { ex + tx * hl, ey + ty * hl }, { ex + nx * hw - tx * hl * 0.15f, ey + ny * hw - ty * hl * 0.15f },
                        { ex - nx * hw - tx * hl * 0.15f, ey - ny * hw - ty * hl * 0.15f } };
    void *br; GdipCreateSolidFill(col, &br); GdipFillPolygon(G, br, tri, 3, 0); GdipDeleteBrush(br);
}

static const wchar_t *btn_text(void) {
    switch (g_state) {
    case ST_CONNECTING: return L"CONNECTING";
    case ST_CHECKING:   return L"CHECKING";
    case ST_NEED:       return g_installed_once ? L"UPDATE" : L"INSTALL";
    case ST_DOWNLOADING:return L"DOWNLOADING";
    case ST_READY:      return L"PLAY";
    case ST_RUNNING:    return L"RUNNING";
    case ST_WAITING:    return L"WAITING";
    default:            return L"RETRY";
    }
}
static int btn_enabled(void) { return !g_updating && (g_state == ST_NEED || g_state == ST_READY || g_state == ST_OFFLINE || g_state == ST_ERROR || g_state == ST_WAITING); }

static void hgrad(void *G, int x, int y, int w, int h, DWORD left, DWORD right) {
    if (w <= 0) return;
    void *b; GpPointI a = { x - 1, y }, z = { x + w + 1, y };
    GdipCreateLineBrushI(&a, &z, left, right, 0, &b);
    GdipFillRectangleI(G, b, x, y, w, h); GdipDeleteBrush(b);
}
static void rr_grad_dir(void *G, int x, int y, int w, int h, int r, DWORD from, DWORD to, int side) {      /* side 1: from left to right */
    if (!side) { rr_grad(G, x, y, w, h, r, from, to); return; }
    void *p = rr_path(x, y, w, h, r), *b; GpPointI a = { x - 1, y }, z = { x + w + 1, y };
    GdipCreateLineBrushI(&a, &z, from, to, 0, &b); GdipFillPath(G, b, p); GdipDeleteBrush(b); GdipDeletePath(p);
}
/* a panel: one flat fill and one hairline (the look of builds 30-32) */
static void glass(void *G, RECT r, int rad) {
    int w = r.right - r.left, h = r.bottom - r.top;
    rr_fill(G, r.left, r.top, w, h, rad, XA(255, TH->panel));
    rr_line(G, r.left, r.top, w, h, rad, XA(26, TH->edge));
}
/* the theme's accent as a fill: st 0 = as it is, 1 = the mouse is over it, 2 = held down */
static void acc_fill(void *G, int x, int y, int w, int h, int r, int st) {
    const Theme *t = TH; DWORD a = st == 2 ? t->acc_dn : st ? t->acc_hot : t->acc, b = st == 2 ? t->acc2_dn : st ? t->acc2_hot : t->acc2;
    if (a == b) rr_fill(G, x, y, w, h, r, XA(255, a)); else rr_grad_dir(G, x, y, w, h, r, XA(255, a), XA(255, b), 1);
}
static void dot(void *G, int x, int y, int d, DWORD c) { void *b; GdipCreateSolidFill(c, &b); GdipFillEllipseI(G, b, x, y, d, d); GdipDeleteBrush(b); }

/* ------------------------------------------------------------ pieces */
static int g_title_w;                /* how wide the title came out */
static void title_logo_rect(RECT *o) { RECT t = L.title; int h = t.bottom - t.top, lg = S(20); SetRect(o, t.left + S(12), t.top + (h - lg) / 2, t.left + S(12) + lg, t.top + (h - lg) / 2 + lg); }
static void draw_title(HDC m, void *G) {
    if (SK) { sy_title(m, G); return; }
    RECT t = L.title, lr; int h = t.bottom - t.top, sp = S(2);
    int w1 = text_w_sp(m, f_title, L"PSO UE4", sp), w2 = text_w_sp(m, f_title, L"LAUNCHER", sp);
    title_logo_rect(&lr);
    int lg = lr.right - lr.left, tx = lr.right + S(10), w = (tx - t.left) + w1 + S(8) + w2 + S(18);
    g_title_w = w;
    EnterCriticalSection(&g_imgcs);
    if (g_logo) GdipDrawImageRectRectI(G, g_logo, lr.left, lr.top, lg, lg, 0, 0, 128, 128, 2, NULL, NULL, NULL);
    LeaveCriticalSection(&g_imgcs);
    text_sp(m, f_title, C_INK, tx, t.top, w1 + S(8), h, L"PSO UE4", DT_SINGLELINE | DT_VCENTER, sp);
    text_sp(m, f_title, C_DIM, tx + w1 + S(8), t.top, w2 + S(8), h, L"LAUNCHER", DT_SINGLELINE | DT_VCENTER, sp);
}

/* settings, minimize, close: three small square buttons at the right end of the title bar */
static void draw_window_buttons(void *G) {
    if (SK) { sy_window_buttons(G); return; }
    RECT bs[3] = { L.gear, L.bmin, L.bclose }; int ids[3] = { HOT_GEAR, HOT_MIN, HOT_CLOSE };
    for (int i = 0; i < 3; i++) {
        RECT r = bs[i]; int w = r.right - r.left, h = r.bottom - r.top, hot = g_hot == ids[i];
        DWORD bgc = hot ? (i == 2 ? ARGB(255, 255, 59, 59) : XA(255, TH->off)) : XA(255, TH->panel);
        rr_fill(G, r.left, r.top, w, h, h / 2, bgc);
        rr_line(G, r.left, r.top, w, h, h / 2, XA(hot ? 70 : 26, TH->edge));
        void *pen; GdipCreatePen1(ARGB(hot ? 255 : 200, 255, 255, 255), (float)S(2) * 0.7f, 2, &pen);
        int cx = (r.left + r.right) / 2, cy = (r.top + r.bottom) / 2, k = S(4);
        if (i == 0) {        /* settings: two sliders */
            int q = S(6); GdipDrawLineI(G, pen, cx - q, cy - S(3), cx + q, cy - S(3)); GdipDrawLineI(G, pen, cx - q, cy + S(3), cx + q, cy + S(3));
            dot(G, cx + S(1), cy - S(6), S(6), ARGB(255, 255, 255, 255)); dot(G, cx + S(2) + 1, cy - S(5) + 1, S(4) - 2, bgc);
            dot(G, cx - S(6), cy, S(6), ARGB(255, 255, 255, 255)); dot(G, cx - S(5) + 1, cy + S(1) + 1, S(4) - 2, bgc);
        }
        else if (i == 1) GdipDrawLineI(G, pen, cx - k, cy, cx + k, cy);
        else { GdipDrawLineI(G, pen, cx - k, cy - k, cx + k, cy + k); GdipDrawLineI(G, pen, cx - k, cy + k, cx + k, cy - k); }
        GdipDeletePen(pen);
    }
}

/* the main button: flat, in the theme's colour = go (Play, Install, Update); a quiet outline = busy or Retry */
static int g_arrow_on; static float g_arrow_cx, g_arrow_cy; static DWORD g_arrow_col;
static void draw_play_button(HDC m, void *G) {
    g_arrow_on = 0;
    RECT r = L.play; int w = r.right - r.left, h = r.bottom - r.top, en = btn_enabled(), rad = h / 2;
    int hot = en && g_hot == HOT_PLAY, down = hot && g_pressed == HOT_PLAY;
    int busy = g_state == ST_RUNNING || g_state == ST_DOWNLOADING || g_state == ST_CHECKING || g_state == ST_CONNECTING;
    int kind = (g_state == ST_READY || (g_state == ST_NEED && !g_installed_once)) ? 0 : (g_state == ST_NEED) ? 1 : 2;
    COLORREF tc; DWORD ic;
    if (kind == 0 || kind == 1) {
        acc_fill(G, r.left, r.top, w, h, rad, down ? 2 : hot ? 1 : 0);
        tc = XC(TH->btn_text); ic = XA(255, TH->btn_text);
    } else {
        rr_fill(G, r.left, r.top, w, h, rad, XA(en ? (down ? 14 : hot ? 34 : 16) : 8, TH->edge));
        rr_line(G, r.left, r.top, w, h, rad, XA(en ? (hot ? 90 : 50) : 26, TH->edge));
        tc = (en || busy) ? C_INK : C_DIM; ic = (en || busy) ? XA(255, TH->text) : inka(255, 161, 161, 170);
    }
    const wchar_t *t = btn_text();
    HFONT f = wcslen(t) > 8 ? f_btn2 : f_btn; int sp = S(1), cy = r.top + h / 2;
    int tw = text_w_sp(m, f, t, sp);
    if (g_state == ST_READY || g_state == ST_RUNNING) {
        int iw = S(g_state == ST_RUNNING ? 15 : 13), gap = S(12), x0 = r.left + (w - (iw + gap + tw)) / 2;
        void *b; GdipCreateSolidFill(ic, &b);
        if (g_state == ST_RUNNING) {         /* two bars = in game */
            GdipFillRectangleI(G, b, x0, cy - S(8), S(5), S(16)); GdipFillRectangleI(G, b, x0 + S(10), cy - S(8), S(5), S(16));
        } else {
            GpPointI tri[3] = { { x0, cy - S(8) }, { x0, cy + S(8) }, { x0 + iw, cy } };
            GdipFillPolygonI(G, b, tri, 3, 0);
        }
        GdipDeleteBrush(b);
        text_sp(m, f, tc, x0 + iw + gap, r.top, tw + S(8), h, t, DT_LEFT | DT_VCENTER | DT_SINGLELINE, sp);
    } else {
        int iw = S(18), gap = S(10), x0 = r.left + (w - (iw + gap + tw)) / 2;      /* arrow + text (the arrow turns while working) */
        g_arrow_on = 1; g_arrow_cx = (float)(x0 + iw / 2); g_arrow_cy = (float)cy; g_arrow_col = ic;
        if (!spinning()) draw_update_arrow(G, g_arrow_cx, g_arrow_cy, (float)S(7), 0.0f, ic);      /* while it turns it is drawn per frame, see compose() */
        text_sp(m, f, tc, x0 + iw + gap, r.top, tw + S(8), h, t, DT_LEFT | DT_VCENTER | DT_SINGLELINE, sp);
    }
}

static void icon_clock(void *G, int x, int y) {
    void *pen; GdipCreatePen1(inka(255, 161, 161, 170), (float)S(2) * 0.8f, 2, &pen);
    GdipDrawEllipseI(G, pen, x, y, S(24), S(24));
    GdipDrawLineI(G, pen, x + S(12), y + S(6), x + S(12), y + S(12));
    GdipDrawLineI(G, pen, x + S(12), y + S(12), x + S(17), y + S(15));
    GdipDeletePen(pen);
}
static void icon_calendar(void *G, int x, int y) {
    void *pen; GdipCreatePen1(inka(255, 161, 161, 170), (float)S(2) * 0.8f, 2, &pen);
    void *p = rr_path(x, y + S(3), S(24), S(21), S(5)); GdipDrawPath(G, pen, p); GdipDeletePath(p);
    GdipDrawLineI(G, pen, x, y + S(10), x + S(24), y + S(10));
    GdipDrawLineI(G, pen, x + S(7), y, x + S(7), y + S(6)); GdipDrawLineI(G, pen, x + S(17), y, x + S(17), y + S(6));
    GdipDeletePen(pen);
}
static void icon_folder(void *G, int x, int y) {
    void *pen; GdipCreatePen1(inka(255, 161, 161, 170), (float)S(2) * 0.8f, 2, &pen);
    void *p = rr_path(x, y + S(5), S(24), S(18), S(4)); GdipDrawPath(G, pen, p); GdipDeletePath(p);
    GdipDrawLineI(G, pen, x + S(3), y + S(5), x + S(3), y + S(2)); GdipDrawLineI(G, pen, x + S(3), y + S(2), x + S(10), y + S(2)); GdipDrawLineI(G, pen, x + S(10), y + S(2), x + S(13), y + S(5));
    GdipDeletePen(pen);
}
static void vsep(void *G, int x, int y, int h) {
    void *b; GdipCreateSolidFill(XA(22, TH->edge), &b); GdipFillRectangleI(G, b, x, y, 1, h); GdipDeleteBrush(b);
}

/* the play bar: the main button; then what there is to say - the download while one runs, where the game will be installed
 * before the first install, otherwise last played and play time; and at the right end the Steam account */
static void draw_action(HDC m, void *G) {
    if (SK) { sy_action(m, G); return; }
    glass(G, L.act, S(22));
    draw_play_button(m, G);
    int ay = L.act.top - S(6), sx = L.play.right + S(32), right_limit = L.act.right - S(274), lsp = S(1);
    EnterCriticalSection(&g_cs);
    if (g_state == ST_DOWNLOADING || (g_state == ST_NEED && g_done > 0)) {
        double fr = g_total ? (double)g_done / g_total : 0; if (fr > 1) fr = 1;
        int pw = right_limit - S(22) - sx;
        wchar_t sp[96] = L"";
        if (g_state == ST_DOWNLOADING && g_speed > 1) {
            double left = (g_total - g_done) / g_speed;
            if (left < 60) swprintf(sp, 96, L"%.1f MB/s  \x2022  %d sec left", g_speed / 1048576.0, (int)left + 1);
            else swprintf(sp, 96, L"%.1f MB/s  \x2022  %d min left", g_speed / 1048576.0, (int)(left / 60) + 1);
        }
        int spw = sp[0] ? text_w(m, f_small, sp) + S(14) : 0;               /* the file name stops where the speed begins */
        text(m, f_valb, C_INK, sx, ay + S(22), pw - spw, S(24), g_status, DT_SINGLELINE | DT_END_ELLIPSIS);
        text(m, f_small, C_DIM, sx, ay + S(25), pw, S(20), sp, DT_SINGLELINE | DT_RIGHT);
        rr_fill(G, sx, ay + S(55), pw, S(6), S(3), XA(255, TH->off));
        int fw = (int)(pw * fr); if (fw > 0 && fw < S(6)) fw = S(6);
        if (fw > 0) acc_fill(G, sx, ay + S(55), fw, S(6), S(3), 0);
        wchar_t t[96]; swprintf(t, 96, L"%.2f / %.2f GB   %d%%", g_done / 1073741824.0, g_total / 1073741824.0, (int)(fr * 100));
        text(m, f_small, C_DIM, sx, ay + S(70), pw, S(20), t, DT_SINGLELINE);
    } else if (loc_shown()) {
        /* where the game will be installed, and a way to choose another place */
        int col = sx, can = g_state == ST_NEED, hot = can && g_hot == HOT_CHANGE, down = hot && g_pressed == HOT_CHANGE, tw = L.change.left - S(14) - (col + S(38));
        wchar_t lbl[96] = L"INSTALL LOCATION", root[4] = { g_game[0], L':', L'\\', 0 }; ULARGE_INTEGER fr;
        if (g_game[1] == L':' && GetDiskFreeSpaceExW(root, &fr, NULL, NULL)) swprintf(lbl, 96, L"INSTALL LOCATION  \x2022  %.0f GB FREE", fr.QuadPart / 1073741824.0);
        vsep(G, col - S(16), L.act.top + S(20), S(48));
        icon_folder(G, col, ay + S(38));
        text_sp(m, f_lbl, C_LBL, col + S(38), ay + S(30), tw, S(18), lbl, DT_SINGLELINE | DT_END_ELLIPSIS, lsp);
        text(m, f_valb, C_INK, col + S(38), ay + S(49), tw, S(24), g_game, DT_SINGLELINE | DT_PATH_ELLIPSIS);
        RECT c = L.change; int cw = c.right - c.left, ch = c.bottom - c.top;
        rr_fill(G, c.left, c.top, cw, ch, ch / 2, XA(can ? (down ? 14 : hot ? 40 : 18) : 8, TH->edge));
        rr_line(G, c.left, c.top, cw, ch, ch / 2, XA(can ? (hot ? 100 : 54) : 24, TH->edge));
        text_sp(m, f_lbl, can ? C_INK : C_LBL, c.left + S(1), c.top, cw, ch, L"CHANGE", DT_CENTER | DT_VCENTER | DT_SINGLELINE, S(1));
    } else {
        wchar_t v[64], v2[64]; int col = sx, colw = S(160), room, need;
        if (g_steam.ok) fmt_last(g_steam.last_played, v, 64); else wcscpy(v, L"\x2014");
        if (g_steam.ok && g_steam.minutes >= 0) fmt_hours(g_steam.minutes, v2, 64); else wcscpy(v2, L"\x2014");
        room = right_limit - S(10) - text_w(m, f_val, v2) - S(38) - (sx + S(38));      /* how wide the first column may be so that the second still fits (a narrow window) */
        need = text_w(m, f_val, v) + S(24); if (need < S(112)) need = S(112);
        if (colw > room) colw = room; if (colw < need) colw = need;
        vsep(G, col - S(16), L.act.top + S(20), S(48));
        icon_calendar(G, col, ay + S(38));
        text_sp(m, f_lbl, C_LBL, col + S(38), ay + S(30), colw, S(18), L"LAST PLAYED", DT_SINGLELINE, lsp);
        text(m, f_val, C_INK, col + S(38), ay + S(48), colw, S(28), v, DT_SINGLELINE | DT_END_ELLIPSIS);
        col += S(38) + colw;
        room = right_limit - S(10) - (col + S(38)); if (room > S(220)) room = S(220);      /* (the value ends before the Steam account) */
        vsep(G, col - S(16), L.act.top + S(20), S(48));
        icon_clock(G, col, ay + S(38));
        text_sp(m, f_lbl, C_LBL, col + S(38), ay + S(30), room, S(18), L"PLAY TIME", DT_SINGLELINE, lsp);
        text(m, f_val, C_INK, col + S(38), ay + S(48), room, S(28), v2, DT_SINGLELINE | DT_END_ELLIPSIS);
    }
    LeaveCriticalSection(&g_cs);

    /* the Steam account */
    int ax = L.act.right - S(252), avy = L.act.top + S(21), av = S(46);
    vsep(G, ax - S(22), L.act.top + S(20), S(48));
    if (g_steam.ok) {
        dot(G, ax - S(3), avy - S(3), av + S(6), XA(70, TH->edge));
        dot(G, ax - S(1), avy - S(1), av + S(2), XA(255, TH->panel));
        void *clip; GdipCreatePath(0, &clip); GdipAddPathEllipseI(clip, ax, avy, av, av);
        GdipSetClipPath(G, clip, 0);
        void *ph; GdipCreateSolidFill(XA(255, TH->off), &ph); GdipFillEllipseI(G, ph, ax, avy, av, av); GdipDeleteBrush(ph);
        EnterCriticalSection(&g_imgcs); draw_img(G, g_avatar, ax, avy, av, av); LeaveCriticalSection(&g_imgcs);
        GdipResetClip(G); GdipDeletePath(clip);
        text(m, f_valb, C_INK, ax + av + S(14), avy + S(2), S(180), S(24), g_steam.name, DT_SINGLELINE | DT_END_ELLIPSIS);
        dot(G, ax + av + S(15), avy + S(33), S(7), ARGB(255, 120, 226, 140));
        text(m, f_small, C_DIM, ax + av + S(28), avy + S(27), S(160), S(20), g_state == ST_RUNNING ? L"In game" : L"Your Steam account", DT_SINGLELINE);
    } else {
        text(m, f_valb, C_DIM, ax, avy + S(2), S(240), S(24), L"Steam not found", DT_SINGLELINE);
        text(m, f_small, C_LBL, ax, avy + S(28), S(240), S(20), L"Open Steam to see your stats", DT_SINGLELINE);
    }
}

/* patch notes: first line = title, "- " / "* " lines = bullets. measure=1 only returns height */
static int draw_notes_text(HDC m, int x, int y, int w, int measure) {
    EnterCriticalSection(&g_cs);
    const wchar_t *s = g_notes && g_notes[0] ? g_notes : L"No patch notes yet.";
    int cy = y, first = 1;
    while (*s) {
        const wchar_t *e = s; while (*e && *e != L'\r' && *e != L'\n') e++;
        int n = (int)(e - s);
        wchar_t line[2048]; if (n > 2047) n = 2047; wcsncpy(line, s, n); line[n] = 0;
        wchar_t *t = line; while (*t == L' ') t++;
        if (!*t) cy += S(10);
        else {
            int bullet = (t[0] == L'-' || t[0] == L'*' || t[0] == 0x2022) && t[1] == L' ';
            HFONT f = SK ? (first ? k_h2 : k_text) : first ? f_h2 : f_text;
            int ix = bullet ? S(20) : 0;
            const wchar_t *body = bullet ? t + 2 : t;
            RECT r = { x + ix, cy, x + w, cy + 10000 };
            SelectObject(m, f);
            DrawTextW(m, body, -1, &r, DT_WORDBREAK | DT_NOPREFIX | DT_CALCRECT);
            int lh = r.bottom - r.top;
            if (!measure) {
                if (bullet) {
                    void *G2; GdipCreateFromHDC(m, &G2); GdipSetSmoothingMode(G2, 4);
                    if (SK) sy_heart(G2, (float)(x + S(8)), (float)(cy + S(10)), (float)g_dpi / 96.0f * 4.4f, 0, XA(255, SY_A1));      /* (the skin's bullets are little hearts) */
                    else dot(G2, x + S(5), cy + S(7), S(5), ARGB(150, 255, 255, 255));
                    GdipDeleteGraphics(G2);
                }
                r.right = x + w; SetTextColor(m, first ? C_INK : ink(212, 212, 216));
                DrawTextW(m, body, -1, &r, DT_WORDBREAK | DT_NOPREFIX);
            }
            cy += lh + (first ? S(12) : S(6));
            first = 0;
        }
        s = e; if (*s == L'\r') s++; if (*s == L'\n') s++;
    }
    LeaveCriticalSection(&g_cs);
    return cy - y;
}

static void card_header(HDC m, void *G, RECT r, const wchar_t *title, DWORD accent) {
    dot(G, r.left + S(22), r.top + S(21), S(7), accent);
    text_sp(m, f_lbl, ink(228, 228, 231), r.left + S(38), r.top + S(14), S(220), S(22), title, DT_SINGLELINE | DT_VCENTER, S(2));
}
static void pill(HDC m, void *G, int right, int top, const wchar_t *s, COLORREF tc, DWORD fill, DWORD line, DWORD dotc) {
    int sp = S(1), tw = text_w_sp(m, f_lbl, s, sp), lead = dotc ? S(15) : 0, w = tw + S(24) + lead, h = S(24), x = right - w;
    rr_fill(G, x, top, w, h, h / 2, fill); rr_line(G, x, top, w, h, h / 2, line);
    if (dotc) dot(G, x + S(11), top + S(8), S(7), dotc);
    text_sp(m, f_lbl, tc, x + S(12) + lead, top, tw + S(10), h, s, DT_LEFT | DT_VCENTER | DT_SINGLELINE, sp);
}
/* the dot in front of a heading: white in Classic, the accent in the coloured themes */
static DWORD head_dot(void) { return TH->mix ? XA(255, TH->acc) : XA(255, TH->text); }

/* the bottom row: patch notes (left), and the server card (right): how it is, two numbers, and the line that says where things stand */
static void draw_cards(HDC m, void *G) {
    if (SK) { sy_cards(m, G); return; }
    RECT n = L.notes; int nw = n.right - n.left, nh = n.bottom - n.top;
    if (nh > S(70) && nw > S(120)) {
        glass(G, n, S(22));
        card_header(m, G, n, L"PATCH NOTES", head_dot());
        if (g_version) { wchar_t v[32]; swprintf(v, 32, L"VERSION %d", g_version);
            pill(m, G, n.right - S(20), n.top + S(13), v, ink(228, 228, 231), XA(12, TH->edge), XA(34, TH->edge), 0); }
        void *b; GdipCreateSolidFill(XA(18, TH->edge), &b); GdipFillRectangleI(G, b, n.left + S(22), n.top + S(50), nw - S(44), 1); GdipDeleteBrush(b);
        int tx = n.left + S(24), ty = n.top + S(64), tw = nw - S(56), th = nh - S(78);
        g_content_h = draw_notes_text(m, tx, 0, tw, 1);
        int maxs = g_content_h - th; if (maxs < 0) maxs = 0;
        if (g_scroll > maxs) g_scroll = maxs; if (g_scroll < 0) g_scroll = 0;
        SaveDC(m); IntersectClipRect(m, tx, ty, tx + tw, ty + th);
        draw_notes_text(m, tx, ty - g_scroll, tw, 0);
        RestoreDC(m, -1);
        if (maxs > 0) {
            int thumb = th * th / g_content_h; if (thumb < S(30)) thumb = S(30);
            int pos = ty + (th - thumb) * g_scroll / maxs;
            rr_fill(G, n.right - S(13), pos, S(4), thumb, S(2), XA(60, TH->edge));
        }
    }
    RECT s = L.server; int sw = s.right - s.left, sh = s.bottom - s.top;
    if (sh > S(70)) {
        glass(G, s, S(22));
        int on = g_online && g_state != ST_OFFLINE, conn = g_state == ST_CONNECTING;
        COLORREF pc = on ? C_GREEN : (conn ? C_DIM : C_RED);
        DWORD pa = on ? ARGB(255, 120, 226, 140) : conn ? inka(255, 161, 161, 170) : ARGB(255, 248, 113, 113);
        card_header(m, G, s, L"SERVER", pa);
        pill(m, G, s.right - S(20), s.top + S(13), on ? L"ONLINE" : (conn ? L"CONNECTING" : L"OFFLINE"), pc,
             (pa & 0x00FFFFFF) | (22u << 24), (pa & 0x00FFFFFF) | (80u << 24), pa);
        void *b; GdipCreateSolidFill(XA(18, TH->edge), &b); GdipFillRectangleI(G, b, s.left + S(22), s.top + S(50), sw - S(44), 1); GdipDeleteBrush(b);
        int tw2 = (sw - S(44) - S(10)) / 2, ty = s.top + S(64), th2 = S(76);
        const wchar_t *lbl[2] = { L"LOBBIES OPEN", L"IN MATCHES" };
        int val[2] = { g_lobbies, g_players };
        for (int i = 0; i < 2; i++) {
            int tx = s.left + S(22) + i * (tw2 + S(10));
            rr_fill(G, tx, ty, tw2, th2, S(16), XA(255, TH->box));
            rr_line(G, tx, ty, tw2, th2, S(16), XA(22, TH->edge));
            wchar_t v[16]; if (val[i] >= 0) swprintf(v, 16, L"%d", val[i]); else wcscpy(v, L"\x2014");
            text(m, f_big, C_INK, tx + S(16), ty + S(10), tw2 - S(22), S(40), v, DT_SINGLELINE);
            text_sp(m, f_lbl, C_LBL, tx + S(16), ty + S(50), tw2 - S(20), S(18), lbl[i], DT_SINGLELINE, S(1));
        }
        EnterCriticalSection(&g_cs);
        int my = ty + th2 + S(16);
        if (sh - (my - s.top) - S(14) > S(12)) text(m, f_small, C_DIM, s.left + S(24), my, sw - S(48), sh - (my - s.top) - S(14), g_status, DT_WORDBREAK | DT_END_ELLIPSIS);
        LeaveCriticalSection(&g_cs);
    }
}

static void toggle(void *G, RECT r, int on, int hot) {
    int w = r.right - r.left, h = r.bottom - r.top, k = h - S(8);
    if (on) { acc_fill(G, r.left, r.top, w, h, h / 2, hot ? 1 : 0); dot(G, r.right - S(4) - k, r.top + S(4), k, XA(255, TH->btn_text)); }
    else { rr_fill(G, r.left, r.top, w, h, h / 2, XA(255, TH->off)); rr_line(G, r.left, r.top, w, h, h / 2, XA(hot ? 110 : 50, TH->edge)); dot(G, r.left + S(4), r.top + S(4), k, inka(255, 161, 161, 170)); }
}
/* build 34: one round swatch per theme (its accent); a ring marks the one in use */
static void swatch(void *G, RECT r, const Theme *t, int sel, int hot) {
    int d = r.right - r.left; void *p, *b, *pen; GpPointI a = { r.left - 1, r.top - 1 }, z = { r.right + 1, r.bottom + 1 };
    GdipCreatePath(0, &p); GdipAddPathEllipseI(p, r.left, r.top, d, d);
    GdipCreateLineBrushI(&a, &z, XA(255, t->acc), XA(255, t->acc2), 0, &b);
    GdipFillPath(G, b, p); GdipDeleteBrush(b);
    GdipCreatePen1(ARGB(hot ? 150 : 70, 255, 255, 255), 1.0f, 2, &pen); GdipDrawPath(G, pen, p); GdipDeletePen(pen); GdipDeletePath(p);
    if (sel || hot) { int o = S(4); GdipCreatePen1(sel ? XA(255, TH->text) : ARGB(90, 255, 255, 255), (float)S(2) * 0.8f, 2, &pen);
        GdipDrawEllipseI(G, pen, r.left - o, r.top - o, d + 2 * o, d + 2 * o); GdipDeletePen(pen); }
}
/* build 34: may the game be uninstalled now? (asked again, with the game folder locked, before anything is deleted) */
static int g_unin_left;                                                  /* in this run an uninstall left files behind (in use): it can be pressed again */
static int uninstall_possible(void) {
    int st = g_state;
    return (g_installed_once || g_unin_left) && !g_updating && !g_monitoring && !g_play_pending
        && (st == ST_READY || st == ST_NEED || st == ST_OFFLINE || st == ST_ERROR || st == ST_WAITING);
}
/* a small outlined button of the settings card; danger = it turns red under the mouse */
static void small_button(HDC m, void *G, RECT b, const wchar_t *label, int en, int hot, int danger) {
    int bw = b.right - b.left, bh = b.bottom - b.top;
    if (en && hot && danger) { rr_fill(G, b.left, b.top, bw, bh, bh / 2, ARGB(52, 255, 84, 84)); rr_line(G, b.left, b.top, bw, bh, bh / 2, ARGB(170, 255, 84, 84)); }
    else { rr_fill(G, b.left, b.top, bw, bh, bh / 2, XA(en ? (hot ? 40 : 18) : 8, TH->edge)); rr_line(G, b.left, b.top, bw, bh, bh / 2, XA(en ? (hot ? 100 : 54) : 24, TH->edge)); }
    text_sp(m, f_lbl, en ? C_INK : C_LBL, b.left + S(1), b.top, bw, bh, label, DT_CENTER | DT_VCENTER | DT_SINGLELINE, S(1));
}
static void draw_settings(HDC m, void *G) {
    if (SK) { sy_settings(m, G); return; }
    { void *b; GdipCreateSolidFill(ARGB(176, 0, 0, 0), &b); GdipFillRectangleI(G, b, 0, 0, L.W, L.H); GdipDeleteBrush(b); }      /* everything behind goes dark */
    RECT s = L.set; int sw = s.right - s.left, x = s.left + S(24);
    glass(G, s, S(22));
    card_header(m, G, s, L"SETTINGS", head_dot());
    {   RECT r = L.sclose; int w = r.right - r.left, h = r.bottom - r.top, hot = g_hot == HOT_SCLOSE, cx = (r.left + r.right) / 2, cy = (r.top + r.bottom) / 2, k = S(4);
        rr_fill(G, r.left, r.top, w, h, h / 2, hot ? XA(255, TH->off) : XA(255, TH->panel)); rr_line(G, r.left, r.top, w, h, h / 2, XA(hot ? 70 : 26, TH->edge));
        void *pen; GdipCreatePen1(ARGB(hot ? 255 : 200, 255, 255, 255), (float)S(2) * 0.7f, 2, &pen);
        GdipDrawLineI(G, pen, cx - k, cy - k, cx + k, cy + k); GdipDrawLineI(G, pen, cx - k, cy + k, cx + k, cy - k); GdipDeletePen(pen); }
    { void *b; GdipCreateSolidFill(ARGB(18, 255, 255, 255), &b); GdipFillRectangleI(G, b, s.left + S(22), s.top + S(54), sw - S(44), 1);      /* a hairline under the heading, one above the footer ... */
      GdipFillRectangleI(G, b, s.left + S(22), s.top + S(54) + 5 * L.srow, sw - S(44), 1); GdipDeleteBrush(b);
      GdipCreateSolidFill(ARGB(10, 255, 255, 255), &b);                                                                                    /* ... and a fainter one between the rows */
      for (int i = 1; i < 5; i++) GdipFillRectangleI(G, b, s.left + S(22), s.top + S(54) + i * L.srow, sw - S(44), 1);
      GdipDeleteBrush(b); }
    static const wchar_t *tt[2] = { L"Keep the launcher open while playing", L"Animations" };
    static const wchar_t *sub[2] = { L"Off: the launcher hides when the game starts and comes back when you close the game.",
                                     L"The opening and the closing of the launcher." };
    int on[2] = { g_stay_open, g_anim_pref };
    for (int i = 0; i < 2; i++) { RECT t = L.tog[i]; int tw = t.left - S(18) - x;
        text(m, f_valb, C_INK, x, t.top - S(4), tw, S(22), tt[i], DT_SINGLELINE | DT_END_ELLIPSIS);
        text(m, f_small, C_DIM, x, t.top + S(20), tw, S(36), sub[i], DT_WORDBREAK);
        toggle(G, t, on[i], g_hot == (i ? HOT_TOG2 : HOT_TOG1)); }
    {   /* build 34: the look. The second line names the theme under the mouse, otherwise the one in use */
        int ty = L.sw[0].top + S(1), tw = L.sw[0].left - S(22) - x, show = g_hot >= HOT_THEME && g_hot <= HOT_THEME_LAST ? g_hot - HOT_THEME : g_theme;
        wchar_t line[96]; swprintf(line, 96, L"%ls  \x2022  %ls", THEMES[show].name, THEMES[show].about);
        text(m, f_valb, C_INK, x, ty - S(4), tw, S(22), L"Theme", DT_SINGLELINE);
        text(m, f_small, C_DIM, x, ty + S(20), tw, S(18), line, DT_SINGLELINE | DT_END_ELLIPSIS);
        for (int i = 0; i < NTHEMES; i++) swatch(G, L.sw[i], &THEMES[i], i == g_theme, g_hot == HOT_THEME + i); }
    {   RECT b = L.sfolder; int have = GetFileAttributesW(g_game) != INVALID_FILE_ATTRIBUTES, hot = have && g_hot == HOT_SFOLDER, tw = b.left - S(18) - x;
        text(m, f_valb, C_INK, x, b.top - S(2), tw, S(22), L"Game folder", DT_SINGLELINE);
        text(m, f_small, C_DIM, x, b.top + S(22), tw, S(18), g_game, DT_SINGLELINE | DT_PATH_ELLIPSIS);
        small_button(m, G, b, L"OPEN", have, hot, 0); }
    {   /* build 34: uninstall. The second line says why the button is off when it is */
        RECT b = L.sunin; int can = uninstall_possible(), hot = can && g_hot == HOT_SUNIN, tw = b.left - S(18) - x;
        text(m, f_valb, C_INK, x, b.top - S(2), tw, S(22), L"Uninstall the game", DT_SINGLELINE);
        text(m, f_small, C_DIM, x, b.top + S(22), tw, S(36), can ? (g_unin_left && !g_installed_once ? L"Some files were in use and are still there. Close what uses them, then press Uninstall again."
                                                                                                    : L"Deletes the game files from this PC. Your launcher settings stay.")
                                                             : !g_installed_once ? L"The game isn't installed on this PC."
                                                             : L"Not while the game is running or its files are being checked or downloaded.", DT_WORDBREAK);
        small_button(m, G, b, L"UNINSTALL", can, hot, 1); }
    {   wchar_t foot[160]; int bn = PSO_BUILD;
        static wchar_t fpw[24]; if (!fpw[0]) { unsigned char d[32]; char hx[65]; if (sha256_buf(FILES_PUB, 64, d)) { hex_of(d, 8, hx);
            for (int i = 0, k = 0; i < 16; i++) { if (i && !(i % 4)) fpw[k++] = L' '; fpw[k++] = (wchar_t)toupper((unsigned char)hx[i]); fpw[k] = 0; } } }
        swprintf(foot, 160, L"Launcher build %d  \x2022  Updates approved by " APPROVER_NAME L"  \x2022  key %ls", bn, fpw);
        text(m, f_small, C_LBL, x, s.bottom - S(34), sw - S(48), S(18), foot, DT_SINGLELINE | DT_END_ELLIPSIS); }
}

/* ------------------------------------------------------------ the picture panel
 * The launcher's own picture (art.h: the pitch lines with the name of the game on it, as in builds 30-32), or the one the
 * server sends when it has one. It is scaled to its box once and kept (scaling the big picture every time something is
 * drawn would be slow). build 34: in a coloured theme the kept copy is recoloured - the picture's red becomes the theme's
 * accent, its greys lean to the theme's tint and stand on the theme's dark; what is nearly white stays white. */
int WINAPI GdipFlush(void *, int);
static void *g_hero_img;                                                  /* the launcher's own picture; the server's is g_banner */
static void *g_hero_cache, *g_hc_src; static uint32_t *g_hc_px; static int g_hc_w, g_hc_h, g_hc_theme = -1;
static void hero_tint(uint32_t *px, size_t n) {
    const Theme *t = TH; if (!t->mix || !px) return;
    int ar = (int)((t->acc >> 16) & 255), ag = (int)((t->acc >> 8) & 255), ab = (int)(t->acc & 255);
    int tr = (int)((t->tint >> 16) & 255), tg = (int)((t->tint >> 8) & 255), tb = (int)(t->tint & 255), mix = t->mix;
    int tl = (tr * 77 + tg * 150 + tb * 29) >> 8; if (tl < 1) tl = 1;
    int fr = (int)((t->bg >> 16) & 255) * 2, fg = (int)((t->bg >> 8) & 255) * 2, fb = (int)(t->bg & 255) * 2;
    for (size_t i = 0; i < n; i++) { uint32_t c = px[i]; int r = (int)((c >> 16) & 255), g = (int)((c >> 8) & 255), b = (int)(c & 255);
        int e = r - (g > b ? g : b), w, l, m2; if (e < 0) e = 0;
        w = e * 256 / 190; if (w > 256) w = 256;                         /* how red this is */
        r -= e;
        l = (r * 77 + g * 150 + b * 29) >> 8;
        m2 = l <= 96 ? mix : l >= 224 ? 0 : mix * (224 - l) / 128;         /* (the white letters stay white) */
        r += (l * tr / tl - r) * m2 / 256; g += (l * tg / tl - g) * m2 / 256; b += (l * tb / tl - b) * m2 / 256;
        if (r > 255) r = 255; if (g > 255) g = 255; if (b > 255) b = 255; if (r < 0) r = 0; if (g < 0) g = 0; if (b < 0) b = 0;
        r += fr * (255 - r) / 255; g += fg * (255 - g) / 255; b += fb * (255 - b) / 255;
        r += (ar - r) * w / 256; g += (ag - g) * w / 256; b += (ab - b) * w / 256;
        px[i] = 0xFF000000u | ((uint32_t)r << 16) | ((uint32_t)g << 8) | (uint32_t)b; }
}
static void draw_hero(HDC m, void *G) {
    if (SK) { sy_hero(m, G); return; }
    RECT hr = L.hero; int hw = hr.right - hr.left, hh = hr.bottom - hr.top, rad = S(22);
    if (hw <= 0 || hh <= 0) return;
    rr_fill(G, hr.left, hr.top, hw, hh, rad, XA(255, TH->panel));
    void *clip = rr_path(hr.left, hr.top, hw, hh, rad); GdipSetClipPath(G, clip, 0);
    EnterCriticalSection(&g_imgcs);
    void *src = g_banner ? g_banner : g_hero_img;
    if (!g_hero_cache || g_hc_w != hw || g_hc_h != hh || g_hc_src != src || g_hc_theme != g_theme) {
        void *bmp = NULL, *g2 = NULL;
        if (g_hero_cache) { GdipDisposeImage(g_hero_cache); g_hero_cache = NULL; }
        free(g_hc_px); g_hc_px = src ? malloc((size_t)hw * hh * 4) : NULL;
        if (g_hc_px) {
            memset(g_hc_px, 0, (size_t)hw * hh * 4);
            if (GdipCreateBitmapFromScan0(hw, hh, hw * 4, 0x00022009 /* 32-bit, no alpha */, (BYTE *)g_hc_px, &bmp) == 0 && bmp) {
                if (GdipGetImageGraphicsContext(bmp, &g2) == 0 && g2) { GdipSetInterpolationMode(g2, 7); GdipSetPixelOffsetMode(g2, 4);
                    draw_img(g2, src, 0, 0, hw, hh); GdipFlush(g2, 1); GdipDeleteGraphics(g2);
                    hero_tint(g_hc_px, (size_t)hw * hh); g_hero_cache = bmp; }
                else GdipDisposeImage(bmp); }
            if (!g_hero_cache) { free(g_hc_px); g_hc_px = NULL; } }
        g_hc_w = hw; g_hc_h = hh; g_hc_src = src; g_hc_theme = g_theme;
    }
    if (g_hero_cache) { GdipSetInterpolationMode(G, 5); GdipDrawImageRectI(G, g_hero_cache, hr.left, hr.top, hw, hh); GdipSetInterpolationMode(G, 7); }
    LeaveCriticalSection(&g_imgcs);
    GdipResetClip(G); GdipDeletePath(clip);
    rr_line(G, hr.left, hr.top, hw, hh, rad, XA(26, TH->edge));
    (void)m;
}

static COLORREF fade_col(COLORREF c, float a) {                       /* a colour on the near-black background at strength a */
    DWORD bg = TH->bg; int br = (int)((bg >> 16) & 255), bgn = (int)((bg >> 8) & 255), bb = (int)(bg & 255);
    int r = br + (int)((GetRValue(c) - br) * a), g = bgn + (int)((GetGValue(c) - bgn) * a), b = bb + (int)((GetBValue(c) - bb) * a);
    return RGB(r, g, b);
}
static void solid(HDC m, int x, int y, int w, int h, COLORREF c) { RECT r = { x, y, x + w, y + h }; HBRUSH b = CreateSolidBrush(c); FillRect(m, &r, b); DeleteObject(b); }

/* ------------------------------------------------------------ build 34: the Sayo skin
 * Sayo is not a set of colours for the flat look, it is a look of its own - the night mode of the owner's other app:
 * no picture; a dark plum background with soft pink lights in the corners, a grid of big polka dots and small hearts that
 * drift upward; a glowing ball with a bow, a dashed circle and two orbits with a dot travelling on each; the headline as a
 * sticker (heavy letters, thick outline with round corners, a solid shadow); a main button that is a full pill with a white
 * badge and a solid edge it stands on; chips; round see-through cards. A theme with skin = 1 is drawn by the sy_... routines
 * below instead of the ones every other theme shares, in the same four places (layout_wh gives it a taller play bar for
 * its taller button; its picture panel holds the headline and the ball). Everything is drawn by the
 * launcher itself (GDI+ shapes and Windows' own fonts): no picture files, no new fonts. */
typedef struct { float X, Y, Width, Height; } GpRectF;
int WINAPI GdipCreateFontFamilyFromName(const WCHAR *, void *, void **);
int WINAPI GdipAddPathString(void *, const WCHAR *, INT, void *, INT, float, const GpRectF *, void *);
int WINAPI GdipGetPathWorldBounds(void *, GpRectF *, void *, void *);
int WINAPI GdipSetPenLineJoin(void *, int);
int WINAPI GdipSetPenDashArray(void *, const float *, INT);
int WINAPI GdipTranslateWorldTransform(void *, float, float, int);
int WINAPI GdipResetWorldTransform(void *);
int WINAPI GdipCreateMatrix2(float, float, float, float, float, float, void **);
int WINAPI GdipDeleteMatrix(void *);
int WINAPI GdipTransformPath(void *, void *);
int WINAPI GdipAddPathEllipse(void *, float, float, float, float);
int WINAPI GdipAddPathLine(void *, float, float, float, float);
int WINAPI GdipAddPathArc(void *, float, float, float, float, float, float);
int WINAPI GdipAddPathBezier(void *, float, float, float, float, float, float, float, float);
int WINAPI GdipStartPathFigure(void *);
int WINAPI GdipCreateLineBrush(const GpPointF *, const GpPointF *, DWORD, DWORD, int, void **);
int WINAPI GdipCreatePathGradientFromPath(void *, void **);
int WINAPI GdipSetPathGradientCenterColor(void *, DWORD);
int WINAPI GdipSetPathGradientSurroundColorsWithCount(void *, const DWORD *, INT *);
int WINAPI GdipSetPathGradientCenterPoint(void *, const GpPointF *);
int WINAPI GdipDrawEllipse(void *, void *, float, float, float, float);
int WINAPI GdipDrawLine(void *, void *, float, float, float, float);
#define SY_WHITE ARGB(255, 255, 255, 255)
#define SY_DP ((float)g_dpi / 96.0f)

/* ---- fonts: Windows' own. Heavy letters = Segoe UI Black (in Windows since 8), the handwriting = Ink Free (Windows 10 1803
   and later), else Segoe Print, else Comic Sans MS. Whatever is missing falls back to Segoe UI. */
static const wchar_t *g_k_heavy = F_BODY, *g_k_hand = F_BODY; static int g_k_heavy_bold = 1;
static int CALLBACK sy_font_seen(const LOGFONTW *lf, const TEXTMETRICW *tm, DWORD type, LPARAM p) { (void)lf; (void)tm; (void)type; *(int *)p = 1; return 0; }
static int sy_font_there(const wchar_t *face) {
    LOGFONTW lf; int seen = 0; HDC dc = GetDC(NULL); memset(&lf, 0, sizeof lf); lf.lfCharSet = DEFAULT_CHARSET; wcsncpy(lf.lfFaceName, face, LF_FACESIZE - 1);
    EnumFontFamiliesExW(dc, &lf, sy_font_seen, (LPARAM)&seen, 0); ReleaseDC(NULL, dc); return seen;
}
static void sy_fonts(void) {
    static int looked;
    if (!looked) { looked = 1;
        if (sy_font_there(L"Segoe UI Black")) { g_k_heavy = L"Segoe UI Black"; g_k_heavy_bold = 0; }
        g_k_hand = sy_font_there(L"Ink Free") ? L"Ink Free" : sy_font_there(L"Segoe Print") ? L"Segoe Print" : sy_font_there(L"Comic Sans MS") ? L"Comic Sans MS" : F_BODY; }
    HFONT *all[] = { &k_lbl, &k_tag, &k_chip, &k_sub, &k_val, &k_title, &k_btn, &k_btnb, &k_btns, &k_big, &k_h2, &k_text, &k_hand, &k_pct };
    for (unsigned i = 0; i < sizeof all / sizeof *all; i++) if (*all[i]) DeleteObject(*all[i]);
    int hw = g_k_heavy_bold ? 700 : 900;
    k_lbl = mkfont(11, 700, F_BODY); k_tag = mkfont(10, 700, F_BODY); k_chip = mkfont(12, 600, F_BODY); k_sub = mkfont(12, 600, F_BODY);
    k_val = mkfont(15, 700, F_BODY); k_title = mkfont(12, 700, F_BODY); k_btn = mkfont(23, hw, g_k_heavy); k_btnb = mkfont(15, 700, F_BODY);
    k_btns = mkfont(11, 700, F_BODY); k_big = mkfont(44, hw, g_k_heavy); k_h2 = mkfont(17, 700, F_BODY); k_text = mkfont(14, 400, F_BODY);
    k_hand = mkfont(20, 700, g_k_hand); k_pct = mkfont(21, hw, g_k_heavy);
}

/* ---- small shapes */
static void rr_pen(void *G, int x, int y, int w, int h, int r, DWORD c, float lw) {
    void *p = rr_path(x, y, w, h, r), *pen; GdipCreatePen1(c, lw, 2, &pen); GdipDrawPath(G, pen, p); GdipDeletePen(pen); GdipDeletePath(p);
}
static DWORD sy_dim(DWORD rgb, int ova) {                               /* a colour as it looks under the dark veil that lies behind Settings */
    int r = (int)((rgb >> 16) & 255), g = (int)((rgb >> 8) & 255), b = (int)(rgb & 255);
    r += (((SY_OV >> 16) & 255) - r) * ova / 255; g += (((SY_OV >> 8) & 255) - g) * ova / 255; b += ((SY_OV & 255) - b) * ova / 255;
    return ((DWORD)r << 16) | ((DWORD)g << 8) | (DWORD)b;
}
/* a heart: the same curve as in the other app; s = about half its width, rot in radians */
static void *sy_heart_path(float x, float y, float s, float rot) {
    static const float hp[7][2] = { { 0, 0.9f }, { -1.4f, -0.1f }, { -0.7f, -1.1f }, { 0, -0.35f }, { 0.7f, -1.1f }, { 1.4f, -0.1f }, { 0, 0.9f } };
    float cs = cosf(rot), sn = sinf(rot), px[7], py[7]; void *p;
    for (int k = 0; k < 7; k++) { px[k] = x + (hp[k][0] * cs - hp[k][1] * sn) * s; py[k] = y + (hp[k][0] * sn + hp[k][1] * cs) * s; }
    GdipCreatePath(0, &p); GdipAddPathBezier(p, px[0], py[0], px[1], py[1], px[2], py[2], px[3], py[3]); GdipAddPathBezier(p, px[3], py[3], px[4], py[4], px[5], py[5], px[6], py[6]);
    GdipClosePathFigure(p); return p;
}
static void sy_heart(void *G, float x, float y, float s, float rot, DWORD argb) {
    void *p = sy_heart_path(x, y, s, rot), *b; GdipCreateSolidFill(argb, &b); GdipFillPath(G, b, p); GdipDeleteBrush(b); GdipDeletePath(p);
}
/* the small bow of the title bar: two loops, two ribbon ends, a white knot. size = how wide */
static void sy_bow(void *G, float cx, float cy, float size) {
    float k = size / 48.0f, ox = cx - 24.0f * k, oy = cy - 25.0f * k; void *p, *b, *pen;
#define BX(v) (ox + (float)(v) * k)
#define BY(v) (oy + (float)(v) * k)
    GpPointF a = { BX(5), BY(11) }, z = { BX(43), BY(41) };
    GdipCreatePen1(XA(255, 0xFF78AB), 5.0f * k, 2, &pen); GdipSetPenStartCap(pen, 2); GdipSetPenEndCap(pen, 2);
    GdipDrawLine(G, pen, BX(21), BY(26), BX(16), BY(41)); GdipDrawLine(G, pen, BX(27), BY(26), BX(32), BY(41)); GdipDeletePen(pen);
    GdipCreatePath(1, &p);
    GdipAddPathBezier(p, BX(24), BY(22), BX(17), BY(10), BX(5), BY(11), BX(5), BY(22)); GdipAddPathBezier(p, BX(5), BY(22), BX(5), BY(33), BX(17), BY(34), BX(24), BY(22)); GdipClosePathFigure(p);
    GdipAddPathBezier(p, BX(24), BY(22), BX(31), BY(10), BX(43), BY(11), BX(43), BY(22)); GdipAddPathBezier(p, BX(43), BY(22), BX(43), BY(33), BX(31), BY(34), BX(24), BY(22)); GdipClosePathFigure(p);
    GdipCreateLineBrush(&a, &z, XA(255, SY_A1), XA(255, SY_A2), 3, &b); GdipFillPath(G, b, p); GdipDeleteBrush(b); GdipDeletePath(p);
    GdipCreateSolidFill(SY_WHITE, &b); GdipFillEllipse(G, b, BX(18.5), BY(16.5), 11.0f * k, 11.0f * k); GdipDeleteBrush(b);
    GdipCreatePen1(XA(255, SY_A1), 3.0f * k, 2, &pen); GdipDrawEllipse(G, pen, BX(18.5), BY(16.5), 11.0f * k, 11.0f * k); GdipDeletePen(pen);
#undef BX
#undef BY
}
/* a soft dark shadow under a shape and not behind it (the shapes are see-through, a shadow behind them would show) */
static void sy_shadow(void *G, int x, int y, int w, int h, int r, int a) {
    void *clip = rr_path(x, y, w, h, r); GdipSetClipPath(G, clip, 4); GdipDeletePath(clip);
    for (int i = 5; i >= 1; i--) rr_fill(G, x + S(6) - S(i * 2), y + S(12) - S(i), w - S(12) + S(i * 4), h + S(i * 2) - S(6), r + S(i), ARGB(a / (i + 1), 0, 0, 0));
    GdipResetClip(G);
}
/* the polka dots, where they are on the background (two grids, one half a step off the other) - drawn again inside a box */
static void sy_polka(void *G, RECT r, DWORD argb) {
    int step = S(140), half = step / 2, rad = S(24); void *b; GdipCreateSolidFill(argb, &b);
    for (int k = 0; k < 2; k++) for (int y = k * half - step; y < r.bottom + rad; y += step) { if (y < r.top - rad) continue;
        for (int x = k * half - step; x < r.right + rad; x += step) if (x >= r.left - rad) GdipFillEllipseI(G, b, x - rad, y - rad, rad * 2, rad * 2); }
    GdipDeleteBrush(b);
}
/* a card: see-through plum glass with a thin pink-white edge. solid = the Settings card, which lies over the darkened
   window: nearly closed, with the polka dots drawn again inside it so they seem to show through */
static void sy_glass(void *G, RECT r, int rad, int solid) {
    int w = r.right - r.left, h = r.bottom - r.top;
    sy_shadow(G, r.left, r.top, w, h, rad, solid ? 110 : 70);
    if (solid) { void *clip = rr_path(r.left, r.top, w, h, rad); GdipSetClipPath(G, clip, 0);
        vgrad(G, r.left, r.top, w, h, XA(248, 0x321834), XA(248, 0x241021)); sy_polka(G, r, XA(20, 0xFF96C3));
        GdipResetClip(G); GdipDeletePath(clip); }
    else rr_fill(G, r.left, r.top, w, h, rad, ARGB(19, 255, 255, 255));
    rr_grad(G, r.left, r.top, w, h > S(150) ? S(150) : h, rad, ARGB(14, 255, 170, 210), ARGB(0, 255, 170, 210));
    rr_pen(G, r.left, r.top, w, h, rad, ARGB(solid ? 64 : 46, 255, 214, 232), 1.6f * SY_DP);
}
static void sy_chip(void *G, int x, int y, int w, int h) {             /* a chip: a small see-through pill */
    rr_fill(G, x, y, w, h, h / 2, ARGB(20, 255, 255, 255)); rr_pen(G, x, y, w, h, h / 2, ARGB(42, 255, 255, 255), 1.5f * SY_DP);
}
/* a small label in a pill: f1 -> f2 its fill from left to right, line its edge (0 = none), dotc a light in front (0 = none) */
static void sy_tag(HDC m, void *G, int right, int top, const wchar_t *s, COLORREF tc, DWORD f1, DWORD f2, DWORD line, DWORD dotc) {
    int sp = S(1), tw = text_w_sp(m, k_tag, s, sp), lead = dotc ? S(13) : 0, w = tw + S(22) + lead, h = S(22), x = right - w;
    rr_grad_dir(G, x, top, w, h, h / 2, f1, f2, 1); if (line) rr_pen(G, x, top, w, h, h / 2, line, 1.2f * SY_DP);
    if (dotc) dot(G, x + S(9), top + h / 2 - S(4), S(7), dotc);
    text_sp(m, k_tag, tc, x + S(11) + lead, top - S(1), tw + S(10), h, s, DT_LEFT | DT_VCENTER | DT_SINGLELINE, sp);
}
/* small pill buttons: kind 0 = pink (the thing to do), 1 = a quiet outline, 2 = an outline that turns red under the mouse (it deletes) */
static void sy_small_button(HDC m, void *G, RECT b, const wchar_t *label, int en, int hot, int kind) {
    int w = b.right - b.left, h = b.bottom - b.top; COLORREF tc = RGB(255, 255, 255);
    if (kind == 0 && en) { rr_fill(G, b.left + S(4), b.top + S(5), w - S(8), h, h / 2, XA(hot ? 96 : 60, SY_A1));
        rr_grad_dir(G, b.left, b.top, w, h, h / 2, XA(255, hot ? 0xFF72A8 : SY_A1), XA(255, hot ? 0xFFB0CF : SY_A2), 1); }
    else if (kind == 2 && en && hot) rr_fill(G, b.left, b.top, w, h, h / 2, XA(240, SY_BAD));
    else { rr_fill(G, b.left, b.top, w, h, h / 2, ARGB(en ? (hot ? 44 : 20) : 8, 255, 255, 255));
        rr_pen(G, b.left, b.top, w, h, h / 2, en ? XA(hot ? 230 : 130, kind == 2 ? SY_BAD : SY_A2) : ARGB(26, 255, 255, 255), 1.5f * SY_DP);
        tc = en ? XC(SY_INK) : XC(0x9E768C); }
    text_sp(m, k_lbl, tc, b.left + S(1), b.top - S(1), w, h, label, DT_CENTER | DT_VCENTER | DT_SINGLELINE, S(1));
}
static void sy_toggle(void *G, RECT r, int on, int hot) {              /* a fat pill with a white knob */
    int w = r.right - r.left, h = r.bottom - r.top, k = h - S(6), kx = on ? r.right - S(3) - k : r.left + S(3);
    if (on) { rr_fill(G, r.left + S(4), r.top + S(5), w - S(8), h, h / 2, XA(hot ? 100 : 66, SY_A1));
        rr_grad_dir(G, r.left, r.top, w, h, h / 2, XA(255, hot ? 0xFF72A8 : SY_A1), XA(255, hot ? 0xFFB0CF : SY_A2), 1); }
    else rr_fill(G, r.left, r.top, w, h, h / 2, XA(hot ? 120 : 80, SY_MUTED));
    dot(G, kx, r.top + S(4), k, ARGB(70, 120, 40, 80)); dot(G, kx, r.top + S(3), k, SY_WHITE);
}
static void sy_swatch(void *G, RECT r, const Theme *t, int sel, int hot) {      /* a theme: its colours in a white ring; the one in use gets a second ring and a tiny heart */
    int g = hot && !sel ? S(2) : 0, d = r.right - r.left + 2 * g, x = r.left - g, y = r.top - g; void *p, *b, *pen; GpPointI a = { x - 1, y - 1 }, z = { x + d + 1, y + d + 1 };
    dot(G, x + S(1), y + S(3), d, XA(70, t->acc));
    GdipCreatePath(0, &p); GdipAddPathEllipseI(p, x, y, d, d);
    GdipCreateLineBrushI(&a, &z, XA(255, t->acc), XA(255, t->acc2), 0, &b); GdipFillPath(G, b, p); GdipDeleteBrush(b); GdipDeletePath(p);
    GdipCreatePen1(SY_WHITE, 2.4f * SY_DP, 2, &pen); GdipDrawEllipse(G, pen, (float)x + 1.2f * SY_DP, (float)y + 1.2f * SY_DP, (float)d - 2.4f * SY_DP, (float)d - 2.4f * SY_DP); GdipDeletePen(pen);
    if (sel) { int o = S(5); GdipCreatePen1(SY_WHITE, 1.7f * SY_DP, 2, &pen); GdipDrawEllipseI(G, pen, x - o, y - o, d + 2 * o, d + 2 * o); GdipDeletePen(pen);
        sy_heart(G, (float)x + (float)d * 0.5f, (float)y + (float)d * 0.5f + 0.5f * SY_DP, (float)d * 0.17f, 0, SY_WHITE); }
}

/* ---- the headline: text as outlines, so it can have a thick outline with round corners */
static void *g_sy_fam;
static void *sy_text_path(const wchar_t *s, float em, GpRectF *bd) {   /* the outlines of s at the origin; bd = the box around them */
    void *p = NULL; GpRectF box = { 0, 0, 0, 0 }; memset(bd, 0, sizeof *bd);
    if (!g_sy_fam && (GdipCreateFontFamilyFromName(g_k_heavy, NULL, &g_sy_fam) != 0 || !g_sy_fam)) {      /* no heavy face: Segoe UI in bold */
        g_sy_fam = NULL; g_k_heavy_bold = 1; GdipCreateFontFamilyFromName(F_BODY, NULL, &g_sy_fam); }
    GdipCreatePath(1, &p);
    if (g_sy_fam) { GdipAddPathString(p, s, -1, g_sy_fam, g_k_heavy_bold ? 1 : 0, em, &box, NULL); GdipGetPathWorldBounds(p, bd, NULL, NULL); }
    return p;
}
static void sy_sticker(void *G, void *path, float dx, float dy, DWORD fill, DWORD line, float lw, DWORD shade, float sx, float sy) {
    void *pen, *b;
    for (int pass = 0; pass < 2; pass++) {                               /* first the solid shadow (the whole shape, moved), then the letters */
        GdipTranslateWorldTransform(G, dx + (pass ? 0 : sx), dy + (pass ? 0 : sy), 0);
        GdipCreatePen1(pass ? line : shade, lw, 2, &pen); GdipSetPenLineJoin(pen, 2); GdipDrawPath(G, pen, path); GdipDeletePen(pen);
        GdipCreateSolidFill(pass ? fill : shade, &b); GdipFillPath(G, b, path); GdipDeleteBrush(b);
        GdipResetWorldTransform(G);
    }
}

/* ---- the ball with its bow and orbits */
typedef struct { float cx, cy, R; int on; } SyOrb;
static SyOrb g_orb;                                                      /* where it is in this window (set when the background is made) */
static void *sy_bow_loops(float cx, float cy, float rb, float grow) {   /* the two loops of the ball's bow (grow: a little bigger, for cutting out) */
    void *p, *mx; float k = rb / 64.0f, kg = k * grow, cs = 0.8660254f, sn = -0.5f;      /* turned 30 degrees to the left */
    GdipCreatePath(1, &p);
    GdipAddPathBezier(p, 0, 0, -10, -20, -36, -18, -34, 2); GdipAddPathBezier(p, -34, 2, -32, 20, -10, 16, 0, 0); GdipClosePathFigure(p);
    GdipAddPathBezier(p, 0, 0, 10, -20, 36, -18, 34, 2); GdipAddPathBezier(p, 34, 2, 32, 20, 10, 16, 0, 0); GdipClosePathFigure(p);
    GdipCreateMatrix2(kg * cs, kg * sn, -kg * sn, kg * cs, cx - 42.0f * k, cy - 50.0f * k, &mx); GdipTransformPath(p, mx); GdipDeleteMatrix(mx);
    return p;
}
static void *sy_orbit_b(float cx, float cy, float R) {                  /* the second orbit: a circle seen at a slant */
    void *p, *mx; float r = 0.82f * R; GdipCreatePath(0, &p); GdipAddPathEllipse(p, -r, -r, 2 * r, 2 * r);
    GdipCreateMatrix2(0.375f, 0.0f, 0.377f, 0.914f, cx, cy, &mx); GdipTransformPath(p, mx); GdipDeleteMatrix(mx); return p;
}
static void sy_orb_art(void *G) {                                        /* what doesn't move: circle, orbits, ball, bow */
    if (!g_orb.on) return;
    float cx = g_orb.cx, cy = g_orb.cy, R = g_orb.R, dp = SY_DP, rb = R * 0.47f, k = rb / 64.0f; void *p, *b, *pen, *mx;
    { float r = R * 0.93f, dash[2] = { 3.0f, 3.2f }; GdipCreatePen1(ARGB(50, 255, 255, 255), 1.7f * dp, 2, &pen); GdipSetPenDashArray(pen, dash, 2);
      GdipDrawEllipse(G, pen, cx - r, cy - r, 2 * r, 2 * r); GdipDeletePen(pen); }
    GdipCreatePen1(XA(125, SY_A1), 1.6f * dp, 2, &pen); GdipDrawEllipse(G, pen, cx - 0.97f * R, cy - 0.97f * R * 0.309f, 1.94f * R, 1.94f * R * 0.309f); GdipDeletePen(pen);
    p = sy_orbit_b(cx, cy, R); GdipCreatePen1(XA(150, SY_A2), 1.6f * dp, 2, &pen); GdipDrawPath(G, pen, p); GdipDeletePen(pen); GdipDeletePath(p);
    /* the ball: white going to pale pink, lit from the upper left */
    GdipCreatePath(0, &p); GdipAddPathEllipse(p, cx - rb, cy - rb, 2 * rb, 2 * rb);
    if (GdipCreatePathGradientFromPath(p, &b) == 0 && b) { GpPointF c = { cx - 0.28f * rb, cy - 0.44f * rb }; DWORD sur = ARGB(255, 255, 217, 232); INT n = 1;
        GdipSetPathGradientCenterColor(b, SY_WHITE); GdipSetPathGradientSurroundColorsWithCount(b, &sur, &n); GdipSetPathGradientCenterPoint(b, &c);
        GdipFillPath(G, b, p); GdipDeleteBrush(b); }
    GdipDeletePath(p);
    {   /* its pink patches: one in the middle, five reaching the rim, and the seams between them */
        float rot = 14.0f, r24 = 24.0f * k, r46 = 46.0f * k, px[5], py[5]; GpPointF a = { cx - rb, cy - rb }, z = { cx + rb, cy + rb };
        GdipCreatePath(1, &p);
        for (int i = 0; i < 5; i++) { float an = (-90.0f + 72.0f * (float)i + rot) * 0.0174533f; px[i] = cx + r24 * cosf(an); py[i] = cy + r24 * sinf(an); }
        for (int i = 0; i < 4; i++) GdipAddPathLine(p, px[i], py[i], px[i + 1], py[i + 1]);
        GdipClosePathFigure(p);
        for (int i = 0; i < 5; i++) { float deg = -90.0f + 72.0f * (float)i + rot, an = deg * 0.0174533f, a0 = (deg - 24.0f) * 0.0174533f;
            GdipStartPathFigure(p); GdipAddPathLine(p, cx + r46 * cosf(an), cy + r46 * sinf(an), cx + rb * cosf(a0), cy + rb * sinf(a0));
            GdipAddPathArc(p, cx - rb, cy - rb, 2 * rb, 2 * rb, deg - 24.0f, 48.0f); GdipClosePathFigure(p); }
        GdipCreateLineBrush(&a, &z, XA(255, SY_A1), XA(255, SY_A2), 3, &b); GdipFillPath(G, b, p); GdipDeleteBrush(b); GdipDeletePath(p);
        GdipCreatePen1(XA(255, 0xFF78AB), 3.0f * k, 2, &pen); GdipSetPenStartCap(pen, 2); GdipSetPenEndCap(pen, 2);
        for (int i = 0; i < 5; i++) { float an = (-90.0f + 72.0f * (float)i + rot) * 0.0174533f; GdipDrawLine(G, pen, px[i], py[i], cx + r46 * cosf(an), cy + r46 * sinf(an)); }
        GdipDeletePen(pen);
    }
    GdipCreatePen1(SY_WHITE, 5.0f * k, 2, &pen); GdipDrawEllipse(G, pen, cx - rb, cy - rb, 2 * rb, 2 * rb); GdipDeletePen(pen);
    GdipCreatePath(0, &p); GdipAddPathEllipse(p, -26.0f * k, -11.0f * k, 52.0f * k, 22.0f * k);      /* a shine on it */
    GdipCreateMatrix2(0.848f, -0.530f, 0.530f, 0.848f, cx - 22.0f * k, cy - 32.0f * k, &mx); GdipTransformPath(p, mx); GdipDeleteMatrix(mx);
    GdipCreateSolidFill(ARGB(140, 255, 255, 255), &b); GdipFillPath(G, b, p); GdipDeleteBrush(b); GdipDeletePath(p);
    {   /* the bow on its upper left: loops with a white edge, two ribbon ends, a knot */
        float bx = cx - 42.0f * k, by = cy - 50.0f * k, cs = 0.8660254f, sn = -0.5f, t[4][2] = { { -4, 6 }, { -12, 30 }, { 4, 6 }, { 12, 30 } }, tx[4], ty[4];
        GpPointF a = { bx - 36.0f * k, by - 30.0f * k }, z = { bx + 36.0f * k, by + 30.0f * k };
        p = sy_bow_loops(cx, cy, rb, 1.0f);
        GdipCreateLineBrush(&a, &z, XA(255, SY_A1), XA(255, SY_A2), 3, &b); GdipFillPath(G, b, p); GdipDeleteBrush(b);
        GdipCreatePen1(SY_WHITE, 4.0f * k, 2, &pen); GdipSetPenLineJoin(pen, 2); GdipDrawPath(G, pen, p); GdipDeletePen(pen); GdipDeletePath(p);
        for (int i = 0; i < 4; i++) { tx[i] = bx + k * (t[i][0] * cs - t[i][1] * sn); ty[i] = by + k * (t[i][0] * sn + t[i][1] * cs); }
        GdipCreatePen1(XA(255, 0xFF6FA6), 8.0f * k, 2, &pen); GdipSetPenStartCap(pen, 2); GdipSetPenEndCap(pen, 2);
        GdipDrawLine(G, pen, tx[0], ty[0], tx[1], ty[1]); GdipDrawLine(G, pen, tx[2], ty[2], tx[3], ty[3]); GdipDeletePen(pen);
        GdipCreateSolidFill(XA(255, 0xFF6FA6), &b); GdipFillEllipse(G, b, bx - 8.0f * k, by - 8.0f * k, 16.0f * k, 16.0f * k); GdipDeleteBrush(b);
        GdipCreatePen1(SY_WHITE, 4.0f * k, 2, &pen); GdipDrawEllipse(G, pen, bx - 8.0f * k, by - 8.0f * k, 16.0f * k, 16.0f * k); GdipDeletePen(pen);
    }
}
/* what moves: a small dot on each orbit, at time t. They pass behind the ball and its bow (and behind the Settings card);
   ova = how dark the veil behind Settings is (0 = Settings is closed) */
static void sy_orb_dots(void *G, double t, float fade, int ova) {
    if (!g_orb.on || fade <= 0.01f) return;
    float cx = g_orb.cx, cy = g_orb.cy, R = g_orb.R, rb = R * 0.47f, k = rb / 64.0f, keep = fade * (1.0f - (float)ova / 255.0f), r = 7.0f * R / 185.0f; void *p, *b;
    if (r < 4.6f * SY_DP) r = 4.6f * SY_DP;
    GdipCreatePath(0, &p); GdipAddPathEllipse(p, cx - rb - 3.0f * k, cy - rb - 3.0f * k, 2 * rb + 6.0f * k, 2 * rb + 6.0f * k); GdipSetClipPath(G, p, 4); GdipDeletePath(p);
    p = sy_bow_loops(cx, cy, rb, 1.14f); GdipSetClipPath(G, p, 4); GdipDeletePath(p);
    if (g_settings) GdipSetClipRectI(G, L.set.left, L.set.top, L.set.right - L.set.left, L.set.bottom - L.set.top, 4);
    for (int i = 0; i < 2; i++) { float x, y; DWORD core = i ? SY_A2 : SY_A1; int al = (int)(255.0f * fade);
        if (!i) { float a = (float)(t * 6.2831853 / 9.0); x = cx + 0.97f * R * sinf(a); y = cy - 0.97f * R * 0.309f * cosf(a); }      /* once round in 9 seconds */
        else { float a = 3.72f - (float)(t * 6.2831853 / 14.0), qx = 0.82f * R * sinf(a), qy = -0.82f * R * cosf(a); x = cx + 0.375f * qx + 0.377f * qy; y = cy + 0.914f * qy; }   /* the other way, in 14 */
        GdipCreateSolidFill(XA((int)(30.0f * keep), SY_A1), &b); GdipFillEllipse(G, b, x - 2.7f * r, y - 2.7f * r, 5.4f * r, 5.4f * r); GdipDeleteBrush(b);
        GdipCreateSolidFill(XA((int)(52.0f * keep), SY_A1), &b); GdipFillEllipse(G, b, x - 1.8f * r, y - 1.8f * r, 3.6f * r, 3.6f * r); GdipDeleteBrush(b);
        GdipCreateSolidFill(XA(al, sy_dim(0xFFFFFF, ova)), &b); GdipFillEllipse(G, b, x - r, y - r, 2 * r, 2 * r); GdipDeleteBrush(b);
        GdipCreateSolidFill(XA(al, sy_dim(core, ova)), &b); GdipFillEllipse(G, b, x - 0.58f * r, y - 0.58f * r, 1.16f * r, 1.16f * r); GdipDeleteBrush(b); }
    GdipResetClip(G);
}

/* ---- the background. First everything soft, straight into the pixels: the plum gradient, a pink light in two corners and
   one behind the ball, darker edges, the polka dots. A copy of that is kept (g_pure): the drifting
   hearts are only drawn where a frame still shows it, which puts them behind everything else without drawing anything twice. */
static uint32_t *g_pure; static int g_pure_w, g_pure_h;
static void sy_soft(uint32_t *px, int W, int H) {
    const float gx = 0.4226f, gy = 0.9063f; float glen = (float)W * gx + (float)H * gy; int ng = 2;
    struct { float x, y, R, a, r, g, b; } gl[4] = {
        { 0.10f * (float)W, -0.02f * (float)W, 0.36f * (float)W, 0.25f, 255, 154, 193 },
        { 0.92f * (float)W, (float)H + 0.04f * (float)W, 0.38f * (float)W, 0.27f, 255, 92, 154 } };
    float ox = g_orb.cx, oy = g_orb.cy, orb = g_orb.on ? g_orb.R * 0.47f : 0.0f, hk = 0.115f * g_orb.R, hr2 = (orb + 5.0f * hk) * (orb + 5.0f * hk);      /* the ball and how far its own light reaches */
    if (g_orb.on) { gl[2].x = g_orb.cx; gl[2].y = g_orb.cy + 0.06f * g_orb.R; gl[2].R = 1.10f * g_orb.R; gl[2].a = 0.40f; gl[2].r = 255; gl[2].g = 92; gl[2].b = 154;
        gl[3].x = g_orb.cx; gl[3].y = g_orb.cy; gl[3].R = 0.74f * g_orb.R; gl[3].a = 0.38f; gl[3].r = 255; gl[3].g = 154; gl[3].b = 193; ng = 4; }
    for (int y = 0; y < H; y++) { uint32_t *row = px + (size_t)y * W; float fy = (float)y + 0.5f, ey = (fy - 0.4f * (float)H) / (0.9f * (float)H), ey2 = ey * ey;
        for (int x = 0; x < W; x++) { float fx = (float)x + 0.5f, t = ((fx - (float)W * 0.5f) * gx + (fy - (float)H * 0.5f) * gy) / glen + 0.5f;
            float r = 29.0f + 23.0f * t, g = 15.0f + 8.0f * t, b = 27.0f + 18.0f * t;                        /* #1d0f1b at the top left to #34172d at the bottom right */
            for (int k = 0; k < ng; k++) { float dx = fx - gl[k].x, dy = fy - gl[k].y, d2 = (dx * dx + dy * dy) / (gl[k].R * gl[k].R);
                if (d2 < 1.0f) { float f = 1.0f - sqrtf(d2), a = gl[k].a * f * f; r += (gl[k].r - r) * a; g += (gl[k].g - g) * a; b += (gl[k].b - b) * a; } }
            if (orb > 0.0f) { float dx = fx - ox, dy = fy - oy, d2 = dx * dx + dy * dy;                      /* the ball glows: bright at its rim, gone a little way out */
                if (d2 < hr2) { float d = sqrtf(d2) - orb, a; if (d < 0) d = 0; a = 0.66f * expf(-d / hk); r += (255.0f - r) * a; g += (116.0f - g) * a; b += (174.0f - b) * a; } }
            { float ex = (fx - 0.5f * (float)W) / (1.2f * (float)W), d2 = ex * ex + ey2;
              if (d2 > 0.2025f) { float a = 0.5f * (sqrtf(d2) - 0.45f) / 0.55f; if (a > 0.5f) a = 0.5f; r *= 1.0f - a; g *= 1.0f - a; b *= 1.0f - a; } }
            { uint32_t n = (uint32_t)x * 374761393u + (uint32_t)y * 668265263u; n = (n ^ (n >> 13)) * 1274126177u; n ^= n >> 16;      /* a grain of half a step, so the slow gradient has no bands */
              float nz = (float)(n & 255) / 255.0f; int ri = (int)(r + nz), gi = (int)(g + nz), bi = (int)(b + nz);
              if (ri > 255) ri = 255; if (gi > 255) gi = 255; if (bi > 255) bi = 255;
              row[x] = 0xFF000000u | ((uint32_t)ri << 16) | ((uint32_t)gi << 8) | (uint32_t)bi; } } }
    {   int step = S(140), half = step / 2, rad = S(24);
        for (int k = 0; k < 2; k++) for (int cy = k * half - step; cy < H + rad; cy += step) for (int cx = k * half - step; cx < W + rad; cx += step) {
            int y0 = cy - rad - 1, y1 = cy + rad + 1, x0 = cx - rad - 1, x1 = cx + rad + 1; if (y0 < 0) y0 = 0; if (x0 < 0) x0 = 0; if (y1 >= H) y1 = H - 1; if (x1 >= W) x1 = W - 1;
            for (int y = y0; y <= y1; y++) for (int x = x0; x <= x1; x++) { float dx = (float)(x - cx) + 0.5f, dy = (float)(y - cy) + 0.5f, cov = (float)rad + 0.5f - sqrtf(dx * dx + dy * dy);
                if (cov <= 0) continue; if (cov > 1) cov = 1;
                float a = 0.085f * cov; uint32_t c = px[(size_t)y * W + x]; int r = (int)((c >> 16) & 255), g = (int)((c >> 8) & 255), b = (int)(c & 255);
                r += (int)((float)(255 - r) * a + 0.5f); g += (int)((float)(150 - g) * a + 0.5f); b += (int)((float)(195 - b) * a + 0.5f);
                px[(size_t)y * W + x] = 0xFF000000u | ((uint32_t)r << 16) | ((uint32_t)g << 8) | (uint32_t)b; } } }
}
static void sy_hello_text(wchar_t *o, int cap) {                         /* the handwritten line above the headline */
    if (g_steam.ok && g_steam.name[0]) swprintf(o, cap, L"Welcome back, %.40ls!", g_steam.name); else swprintf(o, cap, L"Community server");
}
/* the ball stands at the right end of the picture panel, as big as the panel is high */
static void sy_orb_place(void) {
    RECT hr = L.hero; float hh = (float)(hr.bottom - hr.top), hw = (float)(hr.right - hr.left), R = (hh - (float)S(20)) * 0.5f;
    if (R > (float)S(215)) R = (float)S(215); if (R > hw * 0.2f) R = hw * 0.2f;
    g_orb.R = R; g_orb.cx = (float)(hr.right - S(28)) - R; g_orb.cy = (float)hr.top + hh * 0.5f; g_orb.on = R >= (float)S(44);
}
static void sy_backdrop(uint32_t *bits) {
    int W = L.W, H = L.H;
    sy_orb_place();
    sy_soft(bits, W, H);
    if (!g_pure || g_pure_w != W || g_pure_h != H) { free(g_pure); g_pure = malloc((size_t)W * H * 4); g_pure_w = W; g_pure_h = H; }
    if (g_pure) memcpy(g_pure, bits, (size_t)W * H * 4);
}
/* the picture panel of the skin: a glass card; in it at the left the handwritten line and the headline as a sticker in two
   lines, as big as the card allows, and at the right the ball with its bow and orbits */
static void sy_hero(HDC m, void *G) {
    RECT hr = L.hero; int hw = hr.right - hr.left, hh = hr.bottom - hr.top, pad = S(28), helloH = S(28), gap = S(8), vp = S(20); float dp = SY_DP; GpRectF b1, b2; void *p1, *p2;
    if (hw <= 0 || hh <= 0) return;
    if (hh < S(200)) { vp = S(13); gap = S(5); helloH = S(26); }           /* (a low card: closer to its edges) */
    sy_glass(G, hr, S(24), 0);
    sy_orb_place();
    { void *clip = rr_path(hr.left, hr.top, hw, hh, S(24)); GdipSetClipPath(G, clip, 0); GdipDeletePath(clip); }
    sy_orb_art(G);
    float room = (g_orb.on ? g_orb.cx - g_orb.R - (float)S(18) : (float)(hr.right - pad)) - (float)(hr.left + pad);
    float avail = (float)(hh - 2 * vp - helloH - gap), em = (float)S(92);
    p1 = sy_text_path(L"PRO SOCCER", em, &b1);
    {   float k0 = em / 66.0f, total = b1.Height + 88.0f * k0, wide = b1.Width + 12.0f * k0, sc = 1.0f;      /* too high or too wide for the card: smaller */
        if (total > avail && total > 1.0f) sc = avail / total;
        if (wide * sc > room && wide > 1.0f) sc = room / wide;
        if (sc < 0.2f) sc = 0.2f;
        if (sc < 1.0f) { em *= sc; GdipDeletePath(p1); p1 = sy_text_path(L"PRO SOCCER", em, &b1); } }
    p2 = sy_text_path(L"ONLINE", em, &b2);
    float k = em / 66.0f, lw = 9.5f * k, total = b1.Height + 88.0f * k;      /* k: the size of one unit of the design (at its first size, one pixel at 100%) */
    float top = (float)hr.top + ((float)hh - ((float)(helloH + gap) + total)) * 0.5f, top1 = top + (float)(helloH + gap);
    float base1 = top1 + lw * 0.5f + b1.Height, base2 = base1 + 72.0f * k, x0 = (float)(hr.left + pad);
    float dx1 = x0 + lw * 0.5f - b1.X, dy1 = base1 - (b1.Y + b1.Height), dx2 = x0 + lw * 0.5f - b2.X, dy2 = base2 - (b2.Y + b2.Height);
    sy_sticker(G, p1, dx1, dy1, SY_WHITE, XA(255, SY_A1), lw, XA(255, SY_SHADE), 2.0f * k, 6.5f * k);      /* white letters, pink outline ... */
    sy_sticker(G, p2, dx2, dy2, XA(255, SY_A1), SY_WHITE, lw, XA(255, SY_SHADE), 2.0f * k, 6.5f * k);      /* ... and the other way round, as in the other app */
    wchar_t hello[120]; sy_hello_text(hello, 120);
    int hx = hr.left + pad + S(2), hy = (int)top, hwid = (int)room - S(26); if (hwid < S(40)) hwid = S(40);
    sy_heart(G, (float)(hx + S(9)), (float)hy + (float)helloH * 0.5f + dp, (float)S(7), 0, XA(255, SY_A1));
    GdipResetClip(G); GdipDeletePath(p1); GdipDeletePath(p2);
    text(m, k_hand, XC(SY_A1), hx + S(24), hy, hwid, helloH, hello, DT_SINGLELINE | DT_VCENTER | DT_END_ELLIPSIS);
}
/* the hearts (two in three; the rest are small dots), written into a frame's pixels. Where they are follows from the time
   alone: each rises at its own pace, sways a little, turns a little, comes back in at the bottom somewhere else. A pixel only
   takes a heart as far as the frame still shows the bare background there (pure), so text, buttons and the ball hide them and
   glass lets a little through. ova = the dark veil behind Settings (0 = closed), skip = its card: nothing in there. */
static void sy_hearts_px(uint32_t *px, const uint32_t *pure, int W, int H, double t, float fade, int ova, const RECT *skip) {
    float dp = SY_DP, keep = fade * (1.0f - (float)ova / 255.0f);
    int n = (int)(34.0f * ((float)W * (float)H) / ((float)S(1120) * (float)S(680))); if (n < 24) n = 24; if (n > 80) n = 80;
    const int ovr = (SY_OV >> 16) & 255, ovg = (SY_OV >> 8) & 255, ovb = SY_OV & 255;
    for (int i = 0; i < n; i++) {
        float v = 0.020f + 0.050f * sc_hash(i, 53);                      /* window heights a second: 14 to 50 seconds from bottom to top */
        double u = (double)sc_hash(i, 23) * 1.08 - (double)v * t; int wr = (int)floor(u / 1.08);
        float y = (float)(u - (double)wr * 1.08) - 0.04f, q = sc_hash(i, 37), ph = sc_hash(i, 71) * 6.2832f + (float)t * 0.9f;
        float cx = (sc_hash(i - wr * 977, 11) + sinf(ph) * 0.014f) * (float)W, cy = y * (float)H, s = (3.0f + 6.0f * q) * dp;
        float al = (0.30f + 0.20f * sinf(ph * 1.7f)) * keep; if (al <= 0.004f) continue;
        int heart = sc_hash(i, 89) < 0.65f; DWORD col = sc_hash(i, 97) < 0.34f ? SY_A1 : SY_A2;
        int cr = (int)((col >> 16) & 255), cg = (int)((col >> 8) & 255), cb = (int)(col & 255);
        float rot = heart ? sinf(ph * 1.3f) * 0.35f : 0.0f, cs = cosf(rot), sn = sinf(rot), ext = heart ? s * 1.2f + 1.5f : s * 0.45f + 1.5f;
        int x0 = (int)floorf(cx - ext), x1 = (int)ceilf(cx + ext), y0 = (int)floorf(cy - ext), y1 = (int)ceilf(cy + ext);
        if (x0 < 0) x0 = 0; if (y0 < 0) y0 = 0; if (x1 >= W) x1 = W - 1; if (y1 >= H) y1 = H - 1;
        for (int yy = y0; yy <= y1; yy++) for (int xx = x0; xx <= x1; xx++) {
            if (skip && xx >= skip->left && xx < skip->right && yy >= skip->top && yy < skip->bottom) continue;
            size_t ix = (size_t)yy * W + xx; uint32_t c = px[ix], p = pure[ix];
            int pr = (int)((p >> 16) & 255), pg = (int)((p >> 8) & 255), pb = (int)(p & 255), er = pr, eg = pg, eb = pb;
            int r = (int)((c >> 16) & 255), g = (int)((c >> 8) & 255), b = (int)(c & 255);
            if (ova) { er += (ovr - er) * ova / 255; eg += (ovg - eg) * ova / 255; eb += (ovb - eb) * ova / 255; }
            int d = abs(r - er), d2 = abs(g - eg), d3 = abs(b - eb); if (d2 > d) d = d2; if (d3 > d) d = d3;
            if (d >= 40) continue;                                       /* something is drawn here */
            float cov;
            if (heart) { int in = 0;                                     /* nine places in the pixel: how many lie inside the heart */
                for (int k = 0; k < 9; k++) { float dx = (float)xx + 0.1667f + 0.3333f * (float)(k % 3) - cx, dy = (float)yy + 0.1667f + 0.3333f * (float)(k / 3) - cy;
                    float lx = dx * cs + dy * sn, ly = dy * cs - dx * sn, uu = lx / (0.86f * s), vv = (0.9f * s - ly) / (0.725f * s) - 1.0f, a2 = uu * uu + vv * vv - 1.0f;
                    if (a2 * a2 * a2 - uu * uu * vv * vv * vv <= 0.0f) in++; }
                cov = (float)in / 9.0f; }
            else { float dx = (float)xx + 0.5f - cx, dy = (float)yy + 0.5f - cy; cov = s * 0.45f + 0.5f - sqrtf(dx * dx + dy * dy); if (cov > 1) cov = 1; }
            if (cov <= 0) continue;
            float f = al * cov * (1.0f - (float)d / 40.0f);
            r += (int)((float)(cr - pr) * f); g += (int)((float)(cg - pg) * f); b += (int)((float)(cb - pb) * f);
            if (r > 255) r = 255; if (g > 255) g = 255; if (b > 255) b = 255; if (r < 0) r = 0; if (g < 0) g = 0; if (b < 0) b = 0;
            px[ix] = (c & 0xFF000000u) | ((uint32_t)r << 16) | ((uint32_t)g << 8) | (uint32_t)b; }
    }
}
/* what the skin adds to every frame: the hearts and the two dots on the orbits. g_amb_t = the time they are at; it only runs
   while Animations are on and the window is the one in use, so with Animations off the same things are there, standing still */
static double g_amb_t = 2.0, g_fx_since = -100.0;
static void sy_fx(HDC m, uint32_t *px, float mul) {                     /* mul: 1, or less while the window closes */
    if (!g_pure || g_pure_w != L.W || g_pure_h != L.H || !px) return;
    double f = (now_s() - g_fx_since) / 0.9; float fade = (f >= 1 ? 1.0f : f <= 0 ? 0.0f : (float)f) * mul;      /* after the opening they come in softly */
    int ova = g_settings ? SY_OV_A : 0; void *G;
    if (fade <= 0.0f) return;
    sy_hearts_px(px, g_pure, L.W, L.H, g_amb_t, fade, ova, g_settings ? &L.set : NULL);
    GdipCreateFromHDC(m, &G); GdipSetSmoothingMode(G, 4); GdipSetPixelOffsetMode(G, 4); sy_orb_dots(G, g_amb_t, fade, ova); GdipDeleteGraphics(G);
}

/* ---- the top bar */
static void sy_title(HDC m, void *G) {
    RECT t = L.title, lr; int h = t.bottom - t.top, sp = S(3), cy = t.top + h / 2;
    title_logo_rect(&lr); int lg = lr.right - lr.left;
    EnterCriticalSection(&g_imgcs);
    if (g_logo) GdipDrawImageRectRectI(G, g_logo, lr.left, lr.top, lg, lg, 0, 0, 128, 128, 2, NULL, NULL, NULL);
    LeaveCriticalSection(&g_imgcs);
    int bs = S(22), bx = lr.right + S(9), tx = bx + bs + S(8), w1 = text_w_sp(m, k_title, L"PSO UE4", sp);
    sy_bow(G, (float)bx + (float)bs * 0.5f, (float)cy, (float)bs);
    text_sp(m, k_title, XC(SY_A1), tx, t.top - S(1), w1 + S(8), h, L"PSO UE4", DT_SINGLELINE | DT_VCENTER, sp);
    {   int sp2 = S(1), w2 = text_w_sp(m, k_tag, L"LAUNCHER", sp2), px0 = tx + w1 + S(12), pw = w2 + S(18), ph = S(18), py = cy - ph / 2;      /* a pink pill tag */
        rr_grad_dir(G, px0, py, pw, ph, ph / 2, XA(255, SY_A1), XA(255, SY_A2), 1);
        text_sp(m, k_tag, RGB(255, 255, 255), px0 + S(9), py - S(1), w2 + S(8), ph, L"LAUNCHER", DT_SINGLELINE | DT_VCENTER, sp2);
        g_title_w = px0 + pw - t.left; }
}
static void sy_window_buttons(void *G) {                                /* the same three buttons, in the skin's colours */
    RECT bs[3] = { L.gear, L.bmin, L.bclose }; int ids[3] = { HOT_GEAR, HOT_MIN, HOT_CLOSE };
    for (int i = 0; i < 3; i++) {
        RECT r = bs[i]; int w = r.right - r.left, h = r.bottom - r.top, hot = g_hot == ids[i], cx = (r.left + r.right) / 2, cy = (r.top + r.bottom) / 2, k = S(4);
        DWORD c = hot ? (i == 2 ? SY_WHITE : XA(255, SY_A1)) : XA(240, SY_MUTED); void *pen;
        if (hot) rr_fill(G, r.left, r.top, w, h, S(11), i == 2 ? XA(255, SY_BAD) : ARGB(40, 255, 130, 180));
        GdipCreatePen1(c, (float)S(2) * 0.7f, 2, &pen);
        if (i == 0) { int q = S(6); GdipDrawLineI(G, pen, cx - q, cy - S(3), cx + q, cy - S(3)); GdipDrawLineI(G, pen, cx - q, cy + S(3), cx + q, cy + S(3));
            dot(G, cx + S(1), cy - S(6), S(6), c); dot(G, cx - S(6), cy, S(6), c); }
        else if (i == 1) GdipDrawLineI(G, pen, cx - k, cy, cx + k, cy);
        else { GdipDrawLineI(G, pen, cx - k, cy - k, cx + k, cy + k); GdipDrawLineI(G, pen, cx - k, cy + k, cx + k, cy - k); }
        GdipDeletePen(pen);
    }
}

/* ---- the main button: a full pill. Go (Play, Install, Update) = pink with a white ring, standing on a solid darker edge
   that it sinks into when pressed and rises from under the mouse; busy or Retry = the same pill in glass. On its left a
   round white badge with the sign (play, arrow, the turning ring while it works, a green light while the game runs). */
static void sy_spinner(void *G, float cx, float cy, float r, float deg) {
    void *pen; float lw = 3.0f * SY_DP;
    GdipCreatePen1(XA(70, SY_A2), lw, 2, &pen); GdipDrawEllipse(G, pen, cx - r, cy - r, 2 * r, 2 * r); GdipDeletePen(pen);
    GdipCreatePen1(XA(255, SY_A1), lw, 2, &pen); GdipSetPenStartCap(pen, 2); GdipSetPenEndCap(pen, 2); GdipDrawArc(G, pen, cx - r, cy - r, 2 * r, 2 * r, deg, 110.0f); GdipDeletePen(pen);
}
static void sy_play(HDC m, void *G) {
    g_arrow_on = 0;
    RECT r = L.play; int w = r.right - r.left, h = r.bottom - r.top, en = btn_enabled(), rad = h / 2; float dp = SY_DP;
    int hot = en && g_hot == HOT_PLAY, down = hot && g_pressed == HOT_PLAY;
    int busy = g_state == ST_RUNNING || g_state == ST_DOWNLOADING || g_state == ST_CHECKING || g_state == ST_CONNECTING;
    int kind = (g_state == ST_READY || (g_state == ST_NEED && !g_installed_once)) ? 0 : (g_state == ST_NEED) ? 1 : 2;
    int y = r.top + (down ? S(4) : hot ? -S(2) : 0), bd = S(44), bx = r.left + S(11), by = y + (h - bd) / 2, cxb = bx + bd / 2, cyb = by + bd / 2, tx = bx + bd + S(14), tw = r.right - tx - S(12);
    const wchar_t *t = btn_text(); DWORD ic = XA(255, SY_A1); void *pen, *b;
    if (kind != 2) {
        for (int i = 7; i >= 1; i--) rr_fill(G, r.left + S(8) - S(i * 3), r.top + S(10) - S(i * 2), w - S(16) + S(i * 6), h - S(8) + S(i * 4), rad + S(i * 2), XA((hot ? 86 : 60) / (i + 1), SY_A1));
        rr_fill(G, r.left, r.top + S(7), w, h, rad, XA(255, SY_DEEP));                                     /* the solid edge it stands on */
        rr_grad_dir(G, r.left, y, w, h, rad, XA(255, hot && !down ? 0xFF6CA5 : SY_A1), XA(255, hot && !down ? 0xFFAACC : SY_A2), 1);
        { int x0 = r.left + rad, x1 = r.right - rad, mid = (x0 + x1) / 2, a = down ? 60 : 150, hy = y + S(5), hh = S(2) > 1 ? S(2) - 1 : 1;
          hgrad(G, x0, hy, mid - x0, hh, ARGB(0, 255, 255, 255), ARGB(a, 255, 255, 255)); hgrad(G, mid, hy, x1 - mid, hh, ARGB(a, 255, 255, 255), ARGB(0, 255, 255, 255)); }
        rr_pen(G, r.left + S(1), y + S(1), w - S(2), h - S(2), rad - S(1), SY_WHITE, 2.7f * dp);            /* the white ring */
        dot(G, bx + S(1), by + S(3), bd, ARGB(80, 130, 20, 76)); dot(G, bx, by, bd, SY_WHITE);
        text_sp(m, k_btn, RGB(224, 88, 142), tx, y + S(9), tw, S(40), t, DT_SINGLELINE | DT_END_ELLIPSIS, S(2));      /* (a solid shadow two pixels under the letters) */
        text_sp(m, k_btn, RGB(255, 255, 255), tx, y + S(7), tw, S(40), t, DT_SINGLELINE | DT_END_ELLIPSIS, S(2));
        text(m, k_btns, RGB(255, 242, 247), tx + S(1), y + S(39), tw, S(18), L"Pro Soccer Online", DT_SINGLELINE | DT_END_ELLIPSIS);
    } else {
        sy_shadow(G, r.left, y, w, h, rad, 80);
        rr_fill(G, r.left, y, w, h, rad, ARGB(en ? (down ? 18 : hot ? 40 : 24) : 20, 255, 255, 255));
        if (g_state == ST_DOWNLOADING && g_total > 0) {                  /* how far the download is, also along the pill's bottom edge */
            double fr = (double)g_done / (double)g_total; if (fr > 1) fr = 1; if (fr < 0) fr = 0;
            void *clip = rr_path(r.left, y, w, h, rad); GdipSetClipPath(G, clip, 0);
            hgrad(G, r.left, y + h - S(5), (int)((double)w * fr), S(5), XA(255, SY_A1), XA(255, SY_A2));
            GdipResetClip(G); GdipDeletePath(clip); }
        rr_pen(G, r.left + S(1), y + S(1), w - S(2), h - S(2), rad - S(1), en && hot ? XA(210, SY_A2) : ARGB(50, 255, 214, 232), 1.8f * dp);
        dot(G, bx, by, bd, ARGB(en || busy ? 255 : 170, 255, 255, 255));
        text_sp(m, k_btnb, (en || busy) ? XC(SY_INK) : XC(SY_MUTED), tx, y + S(13), tw, S(24), t, DT_SINGLELINE | DT_END_ELLIPSIS, S(1));
        text(m, k_btns, XC(SY_MUTED), tx + S(1), y + S(36), tw, S(18), L"Pro Soccer Online", DT_SINGLELINE | DT_END_ELLIPSIS);
    }
    if (g_state == ST_READY) {                                           /* play: a triangle with round corners */
        GpPointF tri[3] = { { (float)cxb - 5.0f * dp, (float)cyb - 8.5f * dp }, { (float)cxb - 5.0f * dp, (float)cyb + 8.5f * dp }, { (float)cxb + 9.5f * dp, (float)cyb } }; void *p;
        GdipCreatePath(0, &p); GdipAddPathLine(p, tri[0].X, tri[0].Y, tri[1].X, tri[1].Y); GdipAddPathLine(p, tri[1].X, tri[1].Y, tri[2].X, tri[2].Y); GdipClosePathFigure(p);
        GdipCreateSolidFill(ic, &b); GdipFillPath(G, b, p); GdipDeleteBrush(b);
        GdipCreatePen1(ic, 2.6f * dp, 2, &pen); GdipSetPenLineJoin(pen, 2); GdipDrawPath(G, pen, p); GdipDeletePen(pen); GdipDeletePath(p);
    } else if (g_state == ST_RUNNING) {                                  /* in game: a green light */
        dot(G, cxb - S(11), cyb - S(11), S(22), XA(56, SY_GOOD)); dot(G, cxb - S(6), cyb - S(6), S(12), XA(255, SY_GOOD));
    } else if (g_state == ST_NEED && !g_installed_once) {                /* install: an arrow down into a tray */
        GdipCreatePen1(ic, 2.8f * dp, 2, &pen); GdipSetPenStartCap(pen, 2); GdipSetPenEndCap(pen, 2); GdipSetPenLineJoin(pen, 2);
        GdipDrawLine(G, pen, (float)cxb, (float)cyb - 9.0f * dp, (float)cxb, (float)cyb + 3.5f * dp);
        GdipDrawLine(G, pen, (float)cxb - 6.0f * dp, (float)cyb - 2.5f * dp, (float)cxb, (float)cyb + 3.5f * dp); GdipDrawLine(G, pen, (float)cxb + 6.0f * dp, (float)cyb - 2.5f * dp, (float)cxb, (float)cyb + 3.5f * dp);
        GdipDrawLine(G, pen, (float)cxb - 8.0f * dp, (float)cyb + 9.5f * dp, (float)cxb + 8.0f * dp, (float)cyb + 9.5f * dp); GdipDeletePen(pen);
    } else {                                                             /* update, retry: the round arrow; working: a ring that turns (drawn per frame, see compose) */
        g_arrow_on = 1; g_arrow_cx = (float)cxb; g_arrow_cy = (float)cyb; g_arrow_col = ic;
        if (!spinning()) draw_update_arrow(G, g_arrow_cx, g_arrow_cy, (float)S(9), 0.0f, ic);
    }
}
static void sy_action(HDC m, void *G) {
    RECT a = L.act; int ah = a.bottom - a.top, cyc = a.top + ah / 2; float dp = SY_DP;
    sy_glass(G, a, S(24), 0);
    sy_play(m, G);
    int sx = L.play.right + S(24), right = a.right - S(274) - S(18);
    EnterCriticalSection(&g_cs);
    if (g_state == ST_DOWNLOADING || (g_state == ST_NEED && g_done > 0)) {      /* the download: a fat round bar with a glow and a white stripe of light */
        double fr = g_total ? (double)g_done / g_total : 0; if (fr > 1) fr = 1;
        int pw = right - sx, by = cyc - S(7), bh = S(16); if (pw > S(480)) pw = S(480);
        wchar_t sp[96] = L"", pc[16], t[96]; swprintf(pc, 16, L"%d%%", (int)(fr * 100));
        if (g_state == ST_DOWNLOADING && g_speed > 1) {
            double left = (g_total - g_done) / g_speed;
            if (left < 60) swprintf(sp, 96, L"%.1f MB/s  \x2022  %d sec left", g_speed / 1048576.0, (int)left + 1);
            else swprintf(sp, 96, L"%.1f MB/s  \x2022  %d min left", g_speed / 1048576.0, (int)(left / 60) + 1);
        }
        text(m, k_pct, RGB(255, 255, 255), sx, cyc - S(40), S(100), S(30), pc, DT_SINGLELINE);
        text(m, k_sub, XC(SY_MUTED), sx, cyc - S(31), pw, S(20), sp, DT_SINGLELINE | DT_RIGHT);
        rr_fill(G, sx, by, pw, bh, bh / 2, ARGB(26, 255, 255, 255)); rr_pen(G, sx, by, pw, bh, bh / 2, ARGB(40, 255, 214, 232), 1.2f * dp);
        int fw = (int)(pw * fr); if (fw > 0 && fw < bh) fw = bh;
        if (fw > 0) { for (int i = 5; i >= 1; i--) rr_fill(G, sx - S(i * 2), by - S(i * 2) + S(2), fw + S(i * 4), bh + S(i * 4), bh / 2 + S(i * 2), XA(110 / (i + 1), SY_A1));
            rr_grad_dir(G, sx, by, fw, bh, bh / 2, XA(255, SY_A1), XA(255, SY_A2), 1);
            if (fw > S(24)) rr_fill(G, sx + S(8), by + S(4), fw - S(16), S(3), S(2), ARGB(150, 255, 255, 255)); }
        swprintf(t, 96, L"%.2f of %.2f GB", g_done / 1073741824.0, g_total / 1073741824.0);
        text(m, k_sub, XC(SY_MUTED), sx, cyc + S(15), pw, S(20), t, DT_SINGLELINE);
    } else if (loc_shown()) {                                            /* before the first install: where the game will go, and a way to choose another place */
        int can = g_state == ST_NEED, hot = can && g_hot == HOT_CHANGE, ix = sx, iy = cyc - S(12), tw = L.change.left - S(14) - (sx + S(36));
        wchar_t lbl[96] = L"INSTALL LOCATION", root[4] = { g_game[0], L':', L'\\', 0 }; ULARGE_INTEGER fr; void *pen, *p;
        if (g_game[1] == L':' && GetDiskFreeSpaceExW(root, &fr, NULL, NULL)) swprintf(lbl, 96, L"INSTALL LOCATION  \x2022  %.0f GB FREE", fr.QuadPart / 1073741824.0);
        if (text_w_sp(m, k_tag, lbl, S(1)) > tw) wcscpy(lbl, L"INSTALL LOCATION");      /* (a narrow window: say less rather than cut it off) */
        if (text_w_sp(m, k_tag, lbl, S(1)) > tw) wcscpy(lbl, L"LOCATION");
        GdipCreatePen1(XA(255, SY_A2), (float)S(2) * 0.85f, 2, &pen);
        p = rr_path(ix, iy + S(5), S(24), S(18), S(4)); GdipDrawPath(G, pen, p); GdipDeletePath(p);
        GdipDrawLineI(G, pen, ix + S(3), iy + S(5), ix + S(3), iy + S(2)); GdipDrawLineI(G, pen, ix + S(3), iy + S(2), ix + S(10), iy + S(2)); GdipDrawLineI(G, pen, ix + S(10), iy + S(2), ix + S(13), iy + S(5));
        GdipDeletePen(pen);
        text_sp(m, k_tag, XC(SY_A1), sx + S(36), cyc - S(19), tw, S(18), lbl, DT_SINGLELINE | DT_END_ELLIPSIS, S(1));
        text(m, k_val, XC(SY_INK), sx + S(36), cyc - S(2), tw, S(24), g_game, DT_SINGLELINE | DT_PATH_ELLIPSIS);
        sy_small_button(m, G, L.change, L"CHANGE", can, hot, 1);
    } else {                                                             /* last played and play time: two chips - side by side, or one above the other when the window is narrow */
        const wchar_t *lbl[2] = { L"LAST PLAYED", L"PLAY TIME" }; wchar_t v[2][64]; int lw[2], cw[2], side;
        if (g_steam.ok) fmt_last(g_steam.last_played, v[0], 64); else wcscpy(v[0], L"\x2014");
        if (g_steam.ok && g_steam.minutes >= 0) fmt_hours(g_steam.minutes, v[1], 64); else wcscpy(v[1], L"\x2014");
        for (int i = 0; i < 2; i++) { lw[i] = text_w_sp(m, k_tag, lbl[i], S(1)); cw[i] = S(29) + lw[i] + S(9) + text_w(m, k_chip, v[i]) + S(15); }
        side = sx + cw[0] + S(10) + cw[1] <= right;
        for (int i = 0; i < 2; i++) { int ch = side ? S(34) : S(30), cx0 = side && i ? sx + cw[0] + S(10) : sx, cy0 = side ? cyc - ch / 2 : cyc - S(32) + i * S(34), w = cw[i];
            if (w > right - cx0) w = right - cx0;
            if (w < S(60)) continue;
            sy_chip(G, cx0, cy0, w, ch); sy_heart(G, (float)(cx0 + S(16)), (float)cy0 + (float)ch * 0.5f + 0.5f * dp, 4.6f * dp, 0, XA(255, SY_A1));
            text_sp(m, k_tag, XC(SY_A2), cx0 + S(29), cy0 - S(1), lw[i] + S(6), ch, lbl[i], DT_SINGLELINE | DT_VCENTER, S(1));
            text(m, k_chip, XC(SY_INK), cx0 + S(29) + lw[i] + S(9), cy0 - S(1), w - (S(29) + lw[i] + S(9)) - S(8), ch, v[i], DT_SINGLELINE | DT_VCENTER | DT_END_ELLIPSIS); }
    }
    LeaveCriticalSection(&g_cs);
    {   /* the Steam account, at the right end: the picture in a pink ring, the name, and a green light */
        int ax = a.right - S(252), av = S(46), avy = cyc - av / 2;
        { void *b; GdipCreateSolidFill(XA(46, 0xFF96C3), &b); GdipFillRectangleI(G, b, ax - S(22), cyc - S(24), 1, S(48)); GdipDeleteBrush(b); }
        if (g_steam.ok) {
            { void *p, *b; GpPointI c0 = { ax - S(4), avy - S(4) }, c1 = { ax + av + S(4), avy + av + S(4) }; GdipCreatePath(0, &p); GdipAddPathEllipseI(p, ax - S(3), avy - S(3), av + S(6), av + S(6));
              GdipCreateLineBrushI(&c0, &c1, XA(255, SY_A1), XA(255, SY_A2), 0, &b); GdipFillPath(G, b, p); GdipDeleteBrush(b); GdipDeletePath(p); }
            void *clip; GdipCreatePath(0, &clip); GdipAddPathEllipseI(clip, ax, avy, av, av); GdipSetClipPath(G, clip, 0);
            void *phb; GdipCreateSolidFill(XA(255, SY_PLUM), &phb); GdipFillEllipseI(G, phb, ax, avy, av, av); GdipDeleteBrush(phb);
            EnterCriticalSection(&g_imgcs); draw_img(G, g_avatar, ax, avy, av, av); LeaveCriticalSection(&g_imgcs);
            GdipResetClip(G); GdipDeletePath(clip);
            text(m, k_val, XC(SY_INK), ax + av + S(14), avy + S(3), S(180), S(24), g_steam.name, DT_SINGLELINE | DT_END_ELLIPSIS);
            dot(G, ax + av + S(15), avy + S(31), S(7), XA(255, SY_GOOD));
            text(m, k_sub, XC(SY_MUTED), ax + av + S(28), avy + S(25), S(160), S(20), g_state == ST_RUNNING ? L"In game" : L"Your Steam account", DT_SINGLELINE);
        } else {
            text(m, k_val, XC(SY_MUTED), ax, avy + S(3), S(236), S(24), L"Steam not found", DT_SINGLELINE);
            text(m, k_sub, XC(0x9E768C), ax, avy + S(26), S(236), S(20), L"Open Steam to see your stats", DT_SINGLELINE | DT_END_ELLIPSIS);
        }
    }
}

/* ---- the bottom row: Patch notes (left) and the Server card (right: how it is, two numbers, and where things stand as a chip) */
static void sy_cards(HDC m, void *G) {
    RECT s = L.server, n = L.notes;
    int sw = s.right - s.left, sh = s.bottom - s.top, nw = n.right - n.left;
    if (nw > S(120)) sy_glass(G, n, S(24), 0);
    sy_glass(G, s, S(24), 0);
    int on = g_online && g_state != ST_OFFLINE, conn = g_state == ST_CONNECTING; DWORD pa = conn ? SY_MUTED : on ? SY_GOOD : SY_BAD;
    text_sp(m, k_lbl, XC(SY_A1), s.left + S(24), s.top + S(14), S(200), S(22), L"SERVER", DT_SINGLELINE | DT_VCENTER, S(2));
    sy_tag(m, G, s.right - S(18), s.top + S(14), on ? L"ONLINE" : (conn ? L"CONNECTING" : L"OFFLINE"), XC(pa), XA(30, pa), XA(30, pa), XA(110, pa), XA(255, pa));
    const wchar_t *lbl[2] = { L"LOBBIES OPEN", L"IN MATCHES" }; int val[2] = { g_lobbies, g_players }, half = (sw - S(48)) / 2;
    void *hb; GdipCreateSolidFill(XA(46, 0xFF96C3), &hb);
    for (int i = 0; i < 2; i++) {
        int tx = s.left + S(24) + i * half;
        if (i) GdipFillRectangleI(G, hb, tx - S(14), s.top + S(54), 1, S(62));
        wchar_t v[16]; if (val[i] >= 0) swprintf(v, 16, L"%d", val[i]); else wcscpy(v, L"\x2014");
        text(m, k_big, RGB(255, 255, 255), tx - S(2), s.top + S(37), half - S(16), S(62), v, DT_SINGLELINE);
        text_sp(m, k_tag, XC(SY_MUTED), tx, s.top + S(101), half - S(10), S(18), lbl[i], DT_SINGLELINE, S(1));
    }
    GdipDeleteBrush(hb);
    if (sh >= S(176)) {                                                  /* where things stand, as a chip with a light: green = fine, red = not, pale = still finding out */
        EnterCriticalSection(&g_cs);
        int ok = g_online && g_state != ST_OFFLINE && g_state != ST_ERROR, ch = S(32), x = s.left + S(18), cy0 = s.top + S(132), maxw = sw - S(36), tw = text_w(m, k_chip, g_status), cw = tw + S(30) + S(16), wrap = 0;
        DWORD dc = g_state == ST_CONNECTING ? SY_MUTED : ok ? SY_GOOD : SY_BAD;
        if (cw > maxw) {                                                 /* too long for a chip: a box, the text on as many lines as fit under the numbers */
            RECT rc = { 0, 0, maxw - S(29) - S(14), 0 }; int room = s.bottom - S(12) - cy0;
            SelectObject(m, k_chip); DrawTextW(m, g_status, -1, &rc, DT_WORDBREAK | DT_EDITCONTROL | DT_NOPREFIX | DT_CALCRECT);
            cw = maxw; ch = rc.bottom + S(14); wrap = 1; if (ch > room) ch = room; if (ch < S(32)) ch = S(32); }
        if (!wrap) sy_chip(G, x, cy0, cw, ch);
        else { rr_fill(G, x, cy0, cw, ch, S(16), ARGB(20, 255, 255, 255)); rr_pen(G, x, cy0, cw, ch, S(16), ARGB(42, 255, 255, 255), 1.5f * SY_DP); }
        dot(G, x + S(10), cy0 + S(16) - S(7), S(14), XA(52, dc)); dot(G, x + S(13), cy0 + S(16) - S(4), S(8), XA(255, dc));
        if (!wrap) text(m, k_chip, XC(SY_INK), x + S(29), cy0 - S(1), cw - S(29) - S(12), ch, g_status, DT_SINGLELINE | DT_VCENTER | DT_END_ELLIPSIS);
        else text(m, k_chip, XC(SY_INK), x + S(29), cy0 + S(6), cw - S(29) - S(14), ch - S(12), g_status, DT_WORDBREAK | DT_EDITCONTROL | DT_END_ELLIPSIS);
        LeaveCriticalSection(&g_cs);
    }
    if (nw <= S(120)) return;
    text_sp(m, k_lbl, XC(SY_A1), n.left + S(24), n.top + S(14), S(200), S(22), L"PATCH NOTES", DT_SINGLELINE | DT_VCENTER, S(2));
    if (g_version) { wchar_t v[32]; swprintf(v, 32, L"VERSION %d", g_version);
        sy_tag(m, G, n.right - S(18), n.top + S(14), v, RGB(255, 255, 255), XA(255, SY_A1), XA(255, SY_A2), 0, 0); }
    int tx = n.left + S(24), ty = n.top + S(52), tw = nw - S(52), th = n.bottom - S(20) - ty;
    if (th > S(30)) {
        g_content_h = draw_notes_text(m, tx, 0, tw, 1);
        int maxs = g_content_h - th; if (maxs < 0) maxs = 0;
        if (g_scroll > maxs) g_scroll = maxs; if (g_scroll < 0) g_scroll = 0;
        SaveDC(m); IntersectClipRect(m, tx, ty, tx + tw, ty + th);
        draw_notes_text(m, tx, ty - g_scroll, tw, 0);
        RestoreDC(m, -1);
        if (maxs > 0) { int thumb = th * th / g_content_h; if (thumb < S(30)) thumb = S(30);
            rr_fill(G, n.right - S(14), ty + (th - thumb) * g_scroll / maxs, S(5), thumb, S(3), XA(130, SY_A2)); }
    }
}

/* ---- Settings: the same rows and the same boxes as layout_wh made for this skin */
static void sy_settings(HDC m, void *G) {
    { void *b; GdipCreateSolidFill(XA(SY_OV_A, SY_OV), &b); GdipFillRectangleI(G, b, 0, 0, L.W, L.H); GdipDeleteBrush(b); }      /* a dark plum veil over everything behind */
    RECT s = L.set; int sw = s.right - s.left, x = s.left + S(24), top = s.top + S(54) + S(17), row = L.srow; float dp = SY_DP;
    sy_glass(G, s, S(24), 1);
    sy_bow(G, (float)(x + S(10)), (float)(s.top + S(28)), (float)S(21));
    text_sp(m, k_lbl, XC(SY_A1), x + S(28), s.top + S(16), S(200), S(22), L"SETTINGS", DT_SINGLELINE | DT_VCENTER, S(2));
    {   RECT r = L.sclose; int w = r.right - r.left, h = r.bottom - r.top, hot = g_hot == HOT_SCLOSE, cx = (r.left + r.right) / 2, cy = (r.top + r.bottom) / 2, k = S(4); void *pen;
        rr_fill(G, r.left, r.top, w, h, h / 2, hot ? ARGB(48, 255, 130, 180) : ARGB(22, 255, 255, 255)); rr_pen(G, r.left, r.top, w, h, h / 2, hot ? XA(200, SY_A2) : ARGB(44, 255, 214, 232), 1.4f * dp);
        GdipCreatePen1(hot ? XA(255, SY_A1) : XA(255, SY_INK), (float)S(2) * 0.75f, 2, &pen);
        GdipDrawLineI(G, pen, cx - k, cy - k, cx + k, cy + k); GdipDrawLineI(G, pen, cx - k, cy + k, cx + k, cy - k); GdipDeletePen(pen); }
    { void *b; GdipCreateSolidFill(XA(44, 0xFF96C3), &b);                 /* a pink hairline under the heading, between the rows and above the footer */
      for (int i = 0; i <= 5; i++) GdipFillRectangleI(G, b, s.left + S(22), s.top + S(54) + i * row, sw - S(44), 1);
      GdipDeleteBrush(b); }
    static const wchar_t *tt[2] = { L"Keep the launcher open while playing", L"Animations" };
    static const wchar_t *sub[2] = { L"Off: the launcher hides when the game starts and comes back when you close the game.",
                                     L"The opening, the closing, the drifting hearts and the light on the Play button." };
    int on[2] = { g_stay_open, g_anim_pref };
    for (int i = 0; i < 2; i++) { RECT t = L.tog[i]; int by = top + i * row, tw = t.left - S(18) - x;
        text(m, k_val, XC(SY_INK), x, by - S(5), tw, S(22), tt[i], DT_SINGLELINE | DT_END_ELLIPSIS);
        text(m, k_sub, XC(SY_MUTED), x, by + S(19), tw, S(36), sub[i], DT_WORDBREAK);
        sy_toggle(G, t, on[i], g_hot == (i ? HOT_TOG2 : HOT_TOG1)); }
    {   int by = top + 2 * row, tw = L.sw[0].left - S(24) - x, show = g_hot >= HOT_THEME && g_hot <= HOT_THEME_LAST ? g_hot - HOT_THEME : g_theme;
        wchar_t line[96]; swprintf(line, 96, L"%ls  \x2022  %ls", THEMES[show].name, THEMES[show].about);
        text(m, k_val, XC(SY_INK), x, by - S(5), tw, S(22), L"Theme", DT_SINGLELINE);
        text(m, k_sub, XC(SY_MUTED), x, by + S(19), tw, S(36), line, DT_WORDBREAK);
        for (int i = 0; i < NTHEMES; i++) sy_swatch(G, L.sw[i], &THEMES[i], i == g_theme, g_hot == HOT_THEME + i); }
    {   RECT b = L.sfolder; int by = top + 3 * row, have = GetFileAttributesW(g_game) != INVALID_FILE_ATTRIBUTES, hot = have && g_hot == HOT_SFOLDER, tw = b.left - S(18) - x;
        text(m, k_val, XC(SY_INK), x, by - S(5), tw, S(22), L"Game folder", DT_SINGLELINE);
        text(m, k_sub, XC(SY_MUTED), x, by + S(19), tw, S(18), g_game, DT_SINGLELINE | DT_PATH_ELLIPSIS);
        sy_small_button(m, G, b, L"OPEN", have, hot, 0); }
    {   RECT b = L.sunin; int by = top + 4 * row, can = uninstall_possible(), hot = can && g_hot == HOT_SUNIN, tw = b.left - S(18) - x;
        text(m, k_val, XC(SY_INK), x, by - S(5), tw, S(22), L"Uninstall the game", DT_SINGLELINE);
        text(m, k_sub, XC(SY_MUTED), x, by + S(19), tw, S(36), can ? (g_unin_left && !g_installed_once ? L"Some files were in use and are still there. Close what uses them, then press Uninstall again."
                                                                                                        : L"Deletes the game files from this PC. Your launcher settings stay.")
                                                                 : !g_installed_once ? L"The game isn't installed on this PC."
                                                                 : L"Not while the game is running or its files are being checked or downloaded.", DT_WORDBREAK);
        sy_small_button(m, G, b, L"UNINSTALL", can, hot, 2); }
    {   wchar_t foot[160]; int bn = PSO_BUILD;
        static wchar_t fpw[24]; if (!fpw[0]) { unsigned char d[32]; char hx[65]; if (sha256_buf(FILES_PUB, 64, d)) { hex_of(d, 8, hx);
            for (int i = 0, k = 0; i < 16; i++) { if (i && !(i % 4)) fpw[k++] = L' '; fpw[k++] = (wchar_t)toupper((unsigned char)hx[i]); fpw[k] = 0; } } }
        swprintf(foot, 160, L"Launcher build %d  \x2022  Updates approved by " APPROVER_NAME L"  \x2022  key %ls", bn, fpw);
        text(m, f_small, XC(0x9E768C), x, s.bottom - S(34), sw - S(48), S(18), foot, DT_SINGLELINE | DT_END_ELLIPSIS); }
}

/* Drawing every panel, picture and line of text afresh for each frame is what made the first version of this look
 * slow. Now the finished window (everything except what moves) is drawn once into a kept picture and drawn again
 * only when something in it changes (hover, state, progress, size). A frame is then: copy the kept picture, add what
 * moves (the turning arrow; in the Sayo skin its hearts). During the opening the four parts of the window (title bar,
 * picture panel, play bar, cards) are copied from the same kept picture at their rising positions with a fade, which
 * Windows does in one fast step each. */
static HDC g_ui_dc; static HBITMAP g_ui_bm; static HGDIOBJ g_ui_old; static int g_ui_w, g_ui_h, g_ui_dirty = 1, g_dirty_all = 1; static RECT g_dirty_rc;
static HBITMAP dib32(HDC ref, int w, int h, uint32_t **bits) {         /* a picture whose pixels can be reached directly */
    BITMAPINFO bi = { { sizeof(BITMAPINFOHEADER), w, -h, 1, 32, BI_RGB, 0, 0, 0, 0, 0 } }; void *p = NULL;
    HBITMAP bm = CreateDIBSection(ref, &bi, DIB_RGB_COLORS, &p, NULL, 0); if (bits) *bits = (uint32_t *)p; return bm;
}
static int hits(const RECT *a, const RECT *clip) { RECT t; return !clip || IntersectRect(&t, a, clip); }
static void bg_fill(HDC m, int x, int y, int w, int h) {                /* the window's own colour */
    void *G, *b;
    GdipCreateFromHDC(m, &G); GdipCreateSolidFill(XA(255, TH->bg), &b);
    GdipFillRectangleI(G, b, x, y, w, h); GdipDeleteBrush(b); GdipDeleteGraphics(G);
}
/* what lies behind the panels, kept: one colour - or, in the Sayo skin, its plum background with the lights and the dots */
static HDC g_bg_dc; static HBITMAP g_bg_bm; static HGDIOBJ g_bg_old;
static int g_bg_theme = -1;                                              /* the theme it was made for */
static void bg_ensure(HDC ref) {
    if (g_bg_dc && g_bg_w == L.W && g_bg_h == L.H && g_bg_theme == g_theme) return;
    if (g_bg_dc) { SelectObject(g_bg_dc, g_bg_old); DeleteObject(g_bg_bm); DeleteDC(g_bg_dc); }
    uint32_t *bits = NULL;
    g_bg_dc = CreateCompatibleDC(ref); g_bg_bm = dib32(ref, L.W > 0 ? L.W : 1, L.H > 0 ? L.H : 1, &bits); g_bg_old = SelectObject(g_bg_dc, g_bg_bm);
    g_bg_w = L.W; g_bg_h = L.H; g_bg_theme = g_theme;
    bg_fill(g_bg_dc, 0, 0, L.W, L.H); SetBkMode(g_bg_dc, TRANSPARENT); GdiFlush();
    if (SK && bits && L.W >= 64 && L.H >= 64) { sy_backdrop(bits); GdiFlush(); }
    else if (g_pure) { free(g_pure); g_pure = NULL; g_pure_w = g_pure_h = 0; }      /* (another theme: the skin's copy of its background isn't needed) */
    g_ui_dirty = g_dirty_all = 1;
}
static void render_static(HDC m, const RECT *clip) {                    /* everything that doesn't move; clip = only this part changed */
    int saved = SaveDC(m);
    if (clip) IntersectClipRect(m, clip->left, clip->top, clip->right, clip->bottom);
    SetBkMode(m, TRANSPARENT);
    if (clip) BitBlt(m, clip->left, clip->top, clip->right - clip->left, clip->bottom - clip->top, g_bg_dc, clip->left, clip->top, SRCCOPY);
    else BitBlt(m, 0, 0, L.W, L.H, g_bg_dc, 0, 0, SRCCOPY);
    GdiFlush();
    void *G; GdipCreateFromHDC(m, &G);
    GdipSetSmoothingMode(G, 4); GdipSetPixelOffsetMode(G, 4); GdipSetInterpolationMode(G, 7);
    RECT top = { 0, 0, L.W, L.tb }, hero = L.hero, act = L.act, cards; UnionRect(&cards, &L.notes, &L.server);
    if (SK) { InflateRect(&hero, S(6), S(12)); InflateRect(&act, S(6), S(12)); InflateRect(&cards, S(6), S(12)); }      /* (the skin's cards have a soft shadow) */
    else { InflateRect(&hero, 1, 1); InflateRect(&act, 1, 1); InflateRect(&cards, 1, 1); }                              /* (a panel's hairline lies half outside its box) */
    if (hits(&top, clip)) { draw_title(m, G); draw_window_buttons(G); }
    if (hits(&hero, clip)) draw_hero(m, G);
    if (hits(&act, clip)) draw_action(m, G);
    if (hits(&cards, clip)) draw_cards(m, G);
    if (g_settings) draw_settings(m, G);
    GdipDeleteGraphics(G);
    RestoreDC(m, saved);
}
static void ui_ensure(HDC ref) {
    bg_ensure(ref);
    if (!g_ui_dc || g_ui_w != L.W || g_ui_h != L.H) {
        if (g_ui_dc) { SelectObject(g_ui_dc, g_ui_old); DeleteObject(g_ui_bm); DeleteDC(g_ui_dc); }
        g_ui_dc = CreateCompatibleDC(ref); g_ui_bm = dib32(ref, L.W > 0 ? L.W : 1, L.H > 0 ? L.H : 1, NULL);
        g_ui_old = SelectObject(g_ui_dc, g_ui_bm); g_ui_w = L.W; g_ui_h = L.H; g_ui_dirty = g_dirty_all = 1;
    }
    if (g_ui_dirty) { int all = g_dirty_all; RECT rc = g_dirty_rc; g_ui_dirty = g_dirty_all = 0; SetRectEmpty(&g_dirty_rc); render_static(g_ui_dc, all ? NULL : &rc); }
}
/* the Sayo skin only: now and then a light runs over its main button */
static int sheen_on(void) { return SK && g_motion && g_state == ST_READY && !g_settings && !g_updating && !g_outro_on && fmod(now_s(), 6.5) < 0.95 && g_hot != HOT_PLAY; }
static void sheen_px(uint32_t *px, int W, int H) {
    if (!sheen_on()) return;
    RECT r = L.play; int w = r.right - r.left, h = r.bottom - r.top, rad = g_rr_max < h / 2 ? g_rr_max : h / 2;
    float p = (float)(fmod(now_s(), 6.5) / 0.95), half = (float)S(34); p = p * p * (3 - 2 * p);
    float cxs = (float)r.left - half * 2 + ((float)w + half * 4) * p;
    for (int y = r.top; y < r.bottom; y++) { if (y < 0 || y >= H) continue;
        int dy = y < r.top + rad ? r.top + rad - y : y >= r.bottom - rad ? y - (r.bottom - rad - 1) : 0;
        for (int x = r.left; x < r.right; x++) { if (x < 0 || x >= W) continue;
            int dx = x < r.left + rad ? r.left + rad - x : x >= r.right - rad ? x - (r.right - rad - 1) : 0;
            if (dx && dy && dx * dx + dy * dy > rad * rad) continue;
            float d = fabsf(((float)x + (float)(y - r.top) * 0.5f) - cxs) / half; if (d >= 1) continue;
            float k = (1 - d) * (1 - d) * 0.34f; uint32_t c = px[y * W + x];
            int rr = (c >> 16) & 255, gg = (c >> 8) & 255, bb = c & 255;
            rr += (int)((255 - rr) * k); gg += (int)((255 - gg) * k); bb += (int)((255 - bb) * k);
            px[y * W + x] = (c & 0xFF000000u) | ((uint32_t)rr << 16) | ((uint32_t)gg << 8) | (uint32_t)bb; } }
}
static void blend_from(HDC m, HDC from, RECT c, int dy, float e) {
    if (c.left < 0) c.left = 0; if (c.top < 0) c.top = 0; if (c.right > L.W) c.right = L.W; if (c.bottom > L.H) c.bottom = L.H;
    int cw = c.right - c.left, vis = c.bottom - c.top; if (c.top + dy + vis > L.H) vis = L.H - c.top - dy;
    if (cw <= 0 || vis <= 0 || e <= 0.004f) return;
    if (e > 1) e = 1;
    BLENDFUNCTION bf = { AC_SRC_OVER, 0, (BYTE)(e * 255.0f), 0 };
    GdiAlphaBlend(m, c.left, c.top + dy, cw, vis, from, c.left, c.top, cw, vis, bf);
}
static void compose(HDC m, uint32_t *px) {                              /* one frame into m (px = m's pixels) */
    ui_ensure(m);
    double t = intro_t(); int intro = g_intro_on; void *G;
    RECT full = { 0, 0, L.W, L.H }, parts[4];                             /* the four parts that open and close one after the other */
    SetRect(&parts[0], 0, 0, L.W, L.tb - S(6)); parts[1] = L.hero; parts[2] = L.act; UnionRect(&parts[3], &L.notes, &L.server);
    for (int k = 1; k < 4; k++) InflateRect(&parts[k], SK ? S(6) : S(2), SK ? S(12) : S(2));
    SetBkMode(m, TRANSPARENT);
    if (g_outro_on) {                                                    /* closing: the reverse of the opening, quick. Cards first, title last */
        double ot = outro_t();
        bg_fill(m, 0, 0, L.W, L.H); GdiFlush();
        if (g_settings) { blend_from(m, g_ui_dc, full, 0, 1.0f - seg(ot, 0.0, 0.30)); if (SK) { GdiFlush(); sy_fx(m, px, 1.0f - seg(ot, 0.0, 0.14)); } return; }
        blend_from(m, g_bg_dc, full, 0, 1.0f - seg(ot, 0.10, 0.30));
        for (int k = 0; k < 4; k++) {
            static const double start[4] = { 0.10, 0.07, 0.035, 0.0 };
            double p = (ot - start[k]) / 0.27; if (p < 0) p = 0; if (p > 1) p = 1;
            float e = 1.0f - (float)(p * p * p);
            blend_from(m, g_ui_dc, parts[k], (int)((1 - e) * (float)S(26)), e);
        }
        if (SK) { GdiFlush(); sy_fx(m, px, 1.0f - seg(ot, 0.0, 0.14)); }  /* (the skin's hearts go first) */
        return;
    }
    if (!intro) {
        BitBlt(m, 0, 0, L.W, L.H, g_ui_dc, 0, 0, SRCCOPY); GdiFlush();
        sheen_px(px, L.W, L.H);
        if (SK) sy_fx(m, px, 1.0f);                                       /* build 34, the Sayo skin: the hearts and the dots on the orbits */
        if (spinning() && g_arrow_on && !g_settings) { GdipCreateFromHDC(m, &G); GdipSetSmoothingMode(G, 4); GdipSetPixelOffsetMode(G, 4);
            if (SK) sy_spinner(G, g_arrow_cx, g_arrow_cy, (float)S(15), g_spin);
            else draw_update_arrow(G, g_arrow_cx, g_arrow_cy, (float)S(7), g_spin, g_arrow_col);
            GdipDeleteGraphics(G); }
        return;
    }
    /* the opening */
    if (SK) g_fx_since = now_s();                                        /* (the skin's hearts come in when it is over) */
    float in = seg(t, 0.10, 0.60), fly = seg(t, 1.18, 0.62), name = seg(t, 0.48, 0.55), out = seg(t, 1.08, 0.36), line = seg(t, 0.58, 0.62);
    RECT tl; title_logo_rect(&tl);
    float big = (float)S(112) * (0.84f + 0.16f * in), small = (float)(tl.right - tl.left), sz = big + (small - big) * fly;
    float cx0 = L.W / 2.0f, cy0 = L.H / 2.0f - (float)S(34), cx1 = (tl.left + tl.right) / 2.0f, cy1 = (tl.top + tl.bottom) / 2.0f;
    float cx = cx0 + (cx1 - cx0) * fly, cy = cy0 + (cy1 - cy0) * fly;
    bg_fill(m, 0, 0, L.W, L.H);
    blend_from(m, g_bg_dc, full, 0, seg(t, 1.16, 0.95));                  /* (the skin's background comes out of the dark) */
    GdiFlush();
    if (t < 1.86) glow_px(px, L.W, L.H, cx, cy, sz * 0.5f + (float)S(120) * (1 - fly), 46.0f * in * (1 - fly));      /* the soft light behind the logo */
    int arrow_ok = 0;
    for (int k = 0; k < 4; k++) {                                        /* each part rises into place and comes out of the dark, one after the other */
        static const double start[4] = { 1.30, 1.40, 1.52, 1.64 };
        float e = seg(t, start[k], 0.74); if (e <= 0.004f) continue;
        int dy = (int)((1 - e) * (float)S(34));
        blend_from(m, g_ui_dc, parts[k], dy, e);
        if (k == 0 && t < 1.80) BitBlt(m, tl.left - 1, tl.top - 1 + dy, tl.right - tl.left + 2, tl.bottom - tl.top + 2, g_bg_dc, tl.left - 1, tl.top - 1, SRCCOPY);      /* the logo is still on its way to this spot */
        if (k == 2 && e > 0.985f) arrow_ok = 1;
    }
    GdipCreateFromHDC(m, &G); GdipSetSmoothingMode(G, 4); GdipSetPixelOffsetMode(G, 4); GdipSetInterpolationMode(G, 7);
    if (arrow_ok && spinning() && g_arrow_on) { if (SK) sy_spinner(G, g_arrow_cx, g_arrow_cy, (float)S(15), g_spin); else draw_update_arrow(G, g_arrow_cx, g_arrow_cy, (float)S(7), g_spin, g_arrow_col); }
    if (t < 1.86) {                                                      /* the logo arrives in the middle with the name under it, then flies to its place in the title */
        int lx = (int)(cx - sz / 2), ly = (int)(cy - sz / 2), ls = (int)sz;
        EnterCriticalSection(&g_imgcs);
        if (g_logo && in > 0.01f) GdipDrawImageRectRectI(G, g_logo, lx, ly, ls, ls, 0, 0, 128, 128, 2, NULL, NULL, NULL);
        LeaveCriticalSection(&g_imgcs);
        if (in < 0.996f) { void *b; GdipCreateSolidFill(XA((int)((1 - in) * 255), TH->bg), &b); GdipFillRectangleI(G, b, lx - 2, ly - 2, ls + 4, ls + 4); GdipDeleteBrush(b); }
        float na = name * (1 - out);
        if (na > 0.01f) {
            int ny = (int)(cy0 + (float)S(112) / 2 + (float)S(30) + (1 - name) * (float)S(12)), sp1 = S(4), sp2 = S(7);
            int w1 = text_w_sp(m, f_splash, L"PSO UE4", sp1), w2 = text_w_sp(m, f_splash2, L"LAUNCHER", sp2);
            text_sp(m, f_splash, fade_col(C_INK, na), (L.W - w1) / 2, ny, w1 + S(12), S(42), L"PSO UE4", DT_SINGLELINE, sp1);
            text_sp(m, f_splash2, fade_col(C_DIM, na), (L.W - w2) / 2, ny + S(46), w2 + S(14), S(20), L"LAUNCHER", DT_SINGLELINE, sp2);
            int lw = (int)((float)S(210) * line), la = (int)(150 * (1 - out)), lyy = ny + S(78);
            if (lw > 2 && la > 0) { hgrad(G, L.W / 2 - lw / 2, lyy, lw / 2, 1, ARGB(0, 255, 255, 255), ARGB(la, 255, 255, 255)); hgrad(G, L.W / 2, lyy, lw / 2, 1, ARGB(la, 255, 255, 255), ARGB(0, 255, 255, 255)); }
        }
    }
    GdipDeleteGraphics(G);
    if (t >= INTRO_END) g_intro_on = 0;
}
static HDC g_bb_dc; static HBITMAP g_bb_bm; static HGDIOBJ g_bb_old; static int g_bb_w, g_bb_h; static uint32_t *g_bb_px;
static void draw_to(HDC dc) {
    if (L.W <= 0 || L.H <= 0) return;
    if (!g_bb_dc || g_bb_w != L.W || g_bb_h != L.H) {
        if (g_bb_dc) { SelectObject(g_bb_dc, g_bb_old); DeleteObject(g_bb_bm); DeleteDC(g_bb_dc); }
        g_bb_dc = CreateCompatibleDC(dc); g_bb_bm = dib32(dc, L.W, L.H, &g_bb_px); g_bb_old = SelectObject(g_bb_dc, g_bb_bm); g_bb_w = L.W; g_bb_h = L.H;
    }
    compose(g_bb_dc, g_bb_px);
    BitBlt(dc, 0, 0, L.W, L.H, g_bb_dc, 0, 0, SRCCOPY);
}
static void paint(HWND h) { PAINTSTRUCT ps; HDC dc = BeginPaint(h, &ps); draw_to(dc); EndPaint(h, &ps); }
/* Is anything moving? The opening always; the dots only while this window is the one in use and the game isn't running. */
/* build 34: the Sayo skin's hearts and orbits move while Animations are on, the window is the one in use and the game isn't running */
static int amb_on(HWND h) { return SK && g_motion && g_state != ST_RUNNING && IsWindowVisible(h) && !IsIconic(h) && GetForegroundWindow() == h; }
static int anim_active(HWND h) { return g_intro_on || g_outro_on || ((spinning() || (sheen_on() && GetForegroundWindow() == h)) && IsWindowVisible(h) && !IsIconic(h)) || amb_on(h); }
/* One frame of movement. Called once per screen refresh from the main loop (see wWinMain), so the opening and the dots
 * run at the monitor's own rate (60, 144, 240 ...) with even spacing, instead of at the uneven pace of a Windows timer. */
static double g_frame_last;
static void frame(HWND h) {
    double now = now_s(), dt = g_frame_last > 0 ? now - g_frame_last : 1.0 / 60; g_frame_last = now;
    if (dt > 0.05) dt = 0.05; if (dt < 0) dt = 0;
    g_spin = (float)fmod(now * 300.0, 360.0);
    if (amb_on(h)) {                                                    /* the skin's slow drift: its clock runs, but it is drawn sixty-odd times a second at most, however fast the screen is */
        static double shown; g_amb_t += dt;
        if (!g_intro_on && !g_outro_on && !spinning() && !sheen_on()) { if (now - shown < 0.0125) return; shown = now; } }
    HDC dc = GetDC(h); draw_to(dc); ReleaseDC(h, dc); ValidateRect(h, NULL);
    if (g_outro_on) {                                                   /* closing: the whole window fades with it, then it is gone */
        double ot = outro_t(), a = 1.0 - (ot - 0.16) / 0.27; if (a > 1) a = 1; if (a < 0) a = 0;
        SetLayeredWindowAttributes(h, 0, (BYTE)(a * 255.0), LWA_ALPHA);
        if (ot >= OUTRO_END) DestroyWindow(h);
    }
}
/* ------------------------------------------------------------ window */
static void touch(HWND h) { g_ui_dirty = g_dirty_all = 1; InvalidateRect(h, NULL, FALSE); }      /* the kept picture must be drawn again */
static void touch_rc(HWND h, const RECT *rc) {                          /* ... only this part of it */
    if (!g_dirty_all) { RECT u; UnionRect(&u, &g_dirty_rc, rc); g_dirty_rc = u; }
    g_ui_dirty = 1; InvalidateRect(h, rc, FALSE);
}
static void touch_item(HWND h, int item) {
    RECT top = { 0, 0, L.W, L.tb };
    if (item == HOT_PLAY || item == HOT_CHANGE) touch_rc(h, &L.act);
    else if (item == HOT_MIN || item == HOT_CLOSE || item == HOT_GEAR) touch_rc(h, &top);
    else if (item >= HOT_SCLOSE && item < HOT_SOUT) touch_rc(h, &L.set);
}
static int hit_item(int x, int y) {
    if (g_settings) {                                                    /* the card is on top: only its own controls count */
        if (in_rect(&L.sclose, x, y)) return HOT_SCLOSE;
        if (in_rect(&L.tog[0], x, y)) return HOT_TOG1;
        if (in_rect(&L.tog[1], x, y)) return HOT_TOG2;
        for (int i = 0; i < NTHEMES; i++) { RECT r = L.sw[i]; InflateRect(&r, S(4), S(4)); if (in_rect(&r, x, y)) return HOT_THEME + i; }      /* (the ring counts too) */
        if (in_rect(&L.sfolder, x, y)) return HOT_SFOLDER;
        if (in_rect(&L.sunin, x, y)) return HOT_SUNIN;
        return in_rect(&L.set, x, y) ? HOT_NONE : HOT_SOUT;
    }
    if (in_rect(&L.bclose, x, y)) return HOT_CLOSE;
    if (in_rect(&L.bmin, x, y)) return HOT_MIN;
    if (in_rect(&L.gear, x, y)) return HOT_GEAR;
    if (in_rect(&L.play, x, y)) return HOT_PLAY;
    if (loc_shown() && g_state == ST_NEED && in_rect(&L.change, x, y)) return HOT_CHANGE;
    return HOT_NONE;
}

/* ---- the player's choices: one small text file */
static void settings_file(wchar_t *p) { swprintf(p, MAX_PATH * 2, L"%ls\\launcher-settings.txt", g_base); }
static void save_settings(void) {
    wchar_t p[MAX_PATH * 2]; char dir[MAX_PATH * 4] = "", old[MAX_PATH * 4] = ""; settings_file(p);
    WideCharToMultiByte(CP_UTF8, 0, g_game, -1, dir, sizeof dir, NULL, NULL);
    WideCharToMultiByte(CP_UTF8, 0, g_old_game, -1, old, sizeof old, NULL, NULL);
    FILE *f = _wfopen(p, L"wb"); if (!f) return;
    /* build 36: "gamedir=" is the 2023 game's folder (older launchers still read it), "gamedir164=" is 1.6.4's */
    if (old[0]) fprintf(f, "gamedir=%s\r\n", old);
    fprintf(f, "gamedir164=%s\r\noldasked=%d\r\nstayopen=%d\r\nanimations=%d\r\ntheme=%s\r\n", dir, g_old_asked, g_stay_open, g_anim_pref, THEMES[g_theme].id); fclose(f);
}
static void load_settings(void) {
    wchar_t p[MAX_PATH * 2], old[MAX_PATH] = L"", def_old[MAX_PATH]; char line[MAX_PATH * 4]; int have164 = 0; settings_file(p);
    FILE *f = _wfopen(p, L"rb"); if (!f) return;
    while (fgets(line, sizeof line, f)) { line[strcspn(line, "\r\n")] = 0;
        if (!strncmp(line, "gamedir=", 8) && line[8]) { wchar_t w[MAX_PATH]; if (MultiByteToWideChar(CP_UTF8, 0, line + 8, -1, w, MAX_PATH) > 3 && w[1] == L':') wcscpy(old, w); }
        else if (!strncmp(line, "gamedir164=", 11) && line[11]) { wchar_t w[MAX_PATH]; if (MultiByteToWideChar(CP_UTF8, 0, line + 11, -1, w, MAX_PATH) > 3 && w[1] == L':') { wcscpy(g_game, w); have164 = 1; } }
        else if (!strncmp(line, "oldasked=", 9)) g_old_asked = line[9] == '1';
        else if (!strncmp(line, "stayopen=", 9)) g_stay_open = line[9] == '1';
        else if (!strncmp(line, "animations=", 11)) g_anim_pref = line[11] != '0';
        else if (!strncmp(line, "theme=", 6)) g_theme = theme_by_id(line + 6); }      /* build 34; a name it doesn't know (or no line) = Classic */
    /* (lines it doesn't know are skipped: "askupdates=" from builds 27 to 33 is one of them since build 34) */
    fclose(f);
    /* build 36: the 2023 game's folder stays known (for the "delete the old version?" question). A player who had chosen
       their own folder for it gets 1.6.4 next to it, in "PSO 1.6.4" (never inside the old one) */
    swprintf(def_old, MAX_PATH, L"%ls\\Game", g_base);
    if (old[0]) {
        size_t n = wcslen(old); while (n > 3 && old[n - 1] == L'\\') old[--n] = 0;
        wcscpy(g_old_game, old);
        if (!have164 && _wcsicmp(old, def_old)) {
            wchar_t *s = wcsrchr(old, L'\\');
            if (s && s - old >= 2) { s[1] = 0; if (wcslen(old) + 10 < MAX_PATH) swprintf(g_game, MAX_PATH, L"%lsPSO 1.6.4", old); }
        }
    }
}

/* ---- choosing where the game is installed (only before the first install) */
#ifdef PSO_SHOT
static const wchar_t *g_test_pick;                                       /* test build only: the folder "chosen", no window */
#endif
/* ---- build 34: "Uninstall the game" (Settings)
 * What goes: only the game's own files and folders at the top of the game folder - the names the launcher itself put there,
 * read from its list of checked files (files164.cache) and from the file list the owner signed. Today that is
 * "ProSoccerOnline.exe", "ProSoccerOnline" and "Engine". Anything else that lies in the folder is left alone, and the folder
 * itself only goes when it is empty afterwards. A link to another place (junction) is removed as a link, never followed.
 * The marker: the folder must hold ProSoccerOnline.exe - the program this launcher starts. Without it the folder isn't taken
 * for the game and nothing is deleted. That file goes last, and only when everything else went, so an uninstall that was
 * stopped by a file in use can be pressed again.
 * Never: a whole drive, the Windows folder, Program Files, the user's own folders, or the folder with the launcher's settings. */
#define GAME_MARKER L"ProSoccerOnline.exe"
#define TOPS_MAX 32
static int game_lock_try(void) {                                         /* the game folder for the uninstall, if the worker isn't using it (it waits half a second at most) */
    for (int i = 0; i < 20; i++) { if (TryEnterCriticalSection(&g_gamecs)) return 1; Sleep(25); }
    return 0;
}
static int path_inside(const wchar_t *outer, const wchar_t *p) {        /* 1 = p is the folder outer, or lies inside it */
    size_t n = wcslen(outer); while (n && outer[n - 1] == L'\\') n--;
    if (!n || _wcsnicmp(outer, p, n)) return 0;
    return p[n] == 0 || p[n] == L'\\';
}
/* is this a folder the launcher may delete game files from? dir (MAX_PATH) gets the tidy path; why says what is wrong */
static int unin_path_ok(const wchar_t *in, wchar_t *dir, wchar_t *why, int cap) {
    wchar_t p[MAX_PATH]; dir[0] = 0;
    if (!in || !in[0] || !((in[0] >= L'A' && in[0] <= L'Z') || (in[0] >= L'a' && in[0] <= L'z')) || in[1] != L':' || in[2] != L'\\' || wcspbrk(in + 2, L":*?\"<>|/")) {
        swprintf(why, cap, L"it isn't a plain folder on one of this PC's drives"); return 0; }
    DWORD n = GetFullPathNameW(in, MAX_PATH, dir, NULL);
    if (!n || n >= MAX_PATH || dir[1] != L':' || dir[2] != L'\\') { dir[0] = 0; swprintf(why, cap, L"its path can't be used"); return 0; }
    while (n > 3 && dir[n - 1] == L'\\') dir[--n] = 0;
    if (n <= 3) { swprintf(why, cap, L"it is a whole drive"); return 0; }
    static const wchar_t *env[] = { L"USERPROFILE", L"LOCALAPPDATA", L"APPDATA", L"PUBLIC", L"ProgramData", L"ProgramFiles", L"ProgramFiles(x86)", L"ProgramW6432", L"SystemRoot", L"OneDrive" };
    for (unsigned i = 0; i < sizeof env / sizeof *env; i++) { DWORD k = GetEnvironmentVariableW(env[i], p, MAX_PATH);
        if (k && k < MAX_PATH && path_inside(dir, p)) { swprintf(why, cap, L"it is, or holds, a folder of Windows or of your user account (%ls)", p); return 0; } }
    static const int ids[] = { CSIDL_DESKTOPDIRECTORY, CSIDL_PERSONAL, CSIDL_MYPICTURES, CSIDL_MYMUSIC, CSIDL_MYVIDEO, CSIDL_COMMON_DESKTOPDIRECTORY, CSIDL_COMMON_DOCUMENTS, CSIDL_PROFILE, CSIDL_WINDOWS };
    for (unsigned i = 0; i < sizeof ids / sizeof *ids; i++)
        if (SHGetFolderPathW(NULL, ids[i], NULL, 0, p) == S_OK && p[0] && path_inside(dir, p)) { swprintf(why, cap, L"it is, or holds, one of your own folders (%ls)", p); return 0; }
    { DWORD k = GetEnvironmentVariableW(L"USERPROFILE", p, MAX_PATH - 12);
      if (k && k < MAX_PATH - 12) { wcscat(p, L"\\Downloads"); if (path_inside(dir, p)) { swprintf(why, cap, L"it is, or holds, one of your own folders (%ls)", p); return 0; } } }
    { DWORD k = GetEnvironmentVariableW(L"SystemRoot", p, MAX_PATH);
      if (k && k < MAX_PATH && path_inside(p, dir)) { swprintf(why, cap, L"it is inside the Windows folder"); return 0; } }
    if (g_base[0] && path_inside(dir, g_base)) { swprintf(why, cap, L"the launcher's own settings are kept in it"); return 0; }
    return 1;
}
static int unin_marker_ok(const wchar_t *dir) {                          /* the game's program is there (a file, not a folder of that name) */
    wchar_t p[MAX_PATH * 2]; swprintf(p, MAX_PATH * 2, L"%ls\\" GAME_MARKER, dir);
    DWORD a = GetFileAttributesW(p); return a != INVALID_FILE_ATTRIBUTES && !(a & FILE_ATTRIBUTE_DIRECTORY);
}
/* build 36: the old 2023 game. It is "there" when its folder passes the same safety rules as an uninstall, holds the game's
   program and one of the files only the 2023 game (the add-on) had, and is not the 1.6.4 folder (nor inside it, nor holding it) */
static int holds_old_game(const wchar_t *dir) {
    wchar_t p[MAX_PATH * 2];
    swprintf(p, MAX_PATH * 2, L"%ls\\" OLD_MARKER1, dir); if (GetFileAttributesW(p) != INVALID_FILE_ATTRIBUTES) return 1;
    swprintf(p, MAX_PATH * 2, L"%ls\\" OLD_MARKER2, dir); return GetFileAttributesW(p) != INVALID_FILE_ATTRIBUTES;
}
static int old_game_there(void) {
    wchar_t a[MAX_PATH], b[MAX_PATH], why[300];
    if (!g_old_game[0] || !unin_path_ok(g_old_game, a, why, 300) || !unin_marker_ok(a) || !holds_old_game(a)) return 0;
    if (unin_path_ok(g_game, b, why, 300) && (path_inside(a, b) || path_inside(b, a))) return 0;
    return 1;
}
static int g_old_tops;                                                   /* build 36: 1 = game_tops() gives the 2023 game's fixed names */
/* the game's names at the top of its folder: the first part of every path in the launcher's own lists */
static int game_tops(wchar_t tops[TOPS_MAX][80]) {
    int n = 0;
    if (g_old_tops) { wcscpy(tops[0], L"ProSoccerOnline"); wcscpy(tops[1], L"Engine"); wcscpy(tops[2], GAME_MARKER); return 3; }   /* (the 2023 file list's only top names) */
    for (int pass = 0; pass < 2; pass++) { int cnt = pass ? (g_signed ? g_nfiles : 0) : g_ncache;       /* (the server's list only when the owner's signature on it is valid) */
        for (int i = 0; i < cnt; i++) { const char *p = pass ? g_files[i].p : g_cache[i].p; char a[80]; wchar_t w[80]; int k = 0, have = 0;
            while (p[k] && p[k] != '/' && p[k] != '\\' && k < 79) { a[k] = p[k]; k++; }
            a[k] = 0;
            if (!k || (p[k] && p[k] != '/' && p[k] != '\\')) continue;                                    /* empty, or too long to be one of ours */
            if (!strcmp(a, ".") || !strcmp(a, "..") || strpbrk(a, ":*?\"<>|") || a[k - 1] == '.' || a[k - 1] == ' ') continue;
            if (!MultiByteToWideChar(CP_UTF8, 0, a, -1, w, 80)) continue;
            for (int j = 0; j < n; j++) if (!_wcsicmp(tops[j], w)) have = 1;
            if (!have && n < TOPS_MAX) wcscpy(tops[n++], w); } }
    return n;
}
/* deletes a file, or a folder with all that is in it. A link to another place is removed, what it points at is not touched.
   *left counts what could not be deleted. */
static void rm_tree(const wchar_t *path, int *left) {
    DWORD at = GetFileAttributesW(path);
    if (at == INVALID_FILE_ATTRIBUTES) return;
    if (at & FILE_ATTRIBUTE_READONLY) SetFileAttributesW(path, at & ~(DWORD)FILE_ATTRIBUTE_READONLY);
    if (!(at & FILE_ATTRIBUTE_DIRECTORY)) { if (!DeleteFileW(path)) (*left)++; return; }
    if (!(at & FILE_ATTRIBUTE_REPARSE_POINT)) {
        size_t cap = wcslen(path) + MAX_PATH + 4; wchar_t *q = malloc(cap * sizeof(wchar_t)); WIN32_FIND_DATAW fd;
        if (!q) { (*left)++; return; }
        swprintf(q, cap, L"%ls\\*", path);
        HANDLE h = FindFirstFileW(q, &fd);
        if (h != INVALID_HANDLE_VALUE) {
            do { if (!wcscmp(fd.cFileName, L".") || !wcscmp(fd.cFileName, L"..")) continue;
                 swprintf(q, cap, L"%ls\\%ls", path, fd.cFileName); rm_tree(q, left);
            } while (FindNextFileW(h, &fd));
            FindClose(h); }
        free(q);
    }
    if (!RemoveDirectoryW(path)) (*left)++;
}
/* 0 = refused and nothing touched (why says it); 1 = the game's files are gone (*gone: the folder too, it was empty);
   2 = gone except *left files or folders that could not be deleted (in use) - the marker stays, so it can be done again */
static int uninstall_dir(const wchar_t *in, wchar_t *why, int cap, int *left, int *gone) {
    wchar_t dir[MAX_PATH], p[MAX_PATH * 2], tops[TOPS_MAX][80]; *left = 0; *gone = 0;
    if (!unin_path_ok(in, dir, why, cap)) return 0;
    if (!unin_marker_ok(dir)) { swprintf(why, cap, L"there is no " GAME_MARKER L" in it, so it doesn't look like the game this launcher installed"); return 0; }
    int n = game_tops(tops);
    if (!n) { swprintf(why, cap, L"the launcher has no list of the game's files right now"); return 0; }
    for (int i = 0; i < n; i++) {
        static const wchar_t *tail[3] = { L"", L".part", L".part.prog" };  /* (a download that was under way leaves these) */
        if (!_wcsicmp(tops[i], GAME_MARKER)) continue;
        for (int k = 0; k < 3; k++) { swprintf(p, MAX_PATH * 2, L"%ls\\%ls%ls", dir, tops[i], tail[k]); rm_tree(p, left); } }
    if (*left) return 2;
    swprintf(p, MAX_PATH * 2, L"%ls\\" GAME_MARKER L".part.prog", dir); rm_tree(p, left);
    swprintf(p, MAX_PATH * 2, L"%ls\\" GAME_MARKER L".part", dir); rm_tree(p, left);
    swprintf(p, MAX_PATH * 2, L"%ls\\" GAME_MARKER, dir); rm_tree(p, left);
    if (*left) return 2;
    *gone = RemoveDirectoryW(dir) != 0;                                  /* (Windows only removes an empty folder here) */
    return 1;
}
/* the button: ask, lock the game folder against the worker, delete, and put the launcher back to "not installed" */
static void uninstall_game(HWND h) {
    static const wchar_t *T = L"PSO UE4 Launcher \x2022 uninstall";
    wchar_t dir[MAX_PATH], why[500] = L"", msg[1600], tops[TOPS_MAX][80], names[400] = L"";
    if (!g_installed_once && !g_unin_left) return;                       /* nothing installed: the button is off */
    if (!uninstall_possible() || game_running()) {
        MessageBoxW(h, game_running() || g_monitoring ? L"Pro Soccer Online is running.\n\nClose the game first, then uninstall."
                                                      : L"The launcher is busy with the game files right now (checking, downloading or updating).\n\nTry again when it has finished.", T, MB_ICONINFORMATION);
        return; }
    if (!game_lock_try()) { MessageBoxW(h, L"The launcher is busy with the game files right now.\n\nTry again in a moment.", T, MB_ICONINFORMATION); return; }      /* (the lists are the worker's) */
    int ok = unin_path_ok(g_game, dir, why, 500), nt = 0; LONGLONG bytes = 0;
    if (ok && !unin_marker_ok(dir)) { ok = 0; swprintf(why, 500, L"there is no " GAME_MARKER L" in it, so it doesn't look like the game this launcher installed"); }
    if (ok) { nt = game_tops(tops); for (int i = 0; i < g_ncache; i++) bytes += g_cache[i].s;
        if (!nt) { ok = 0; swprintf(why, 500, L"the launcher has no list of the game's files right now"); } }
    LeaveCriticalSection(&g_gamecs);
    if (!ok) {
        swprintf(msg, 1600, L"The launcher won't delete anything in this folder:\n\n%ls\n\nWhy: %ls.\n\nNothing was changed. If you want the game gone, delete its files there yourself.", dir[0] ? dir : g_game, why);
        MessageBoxW(h, msg, T, MB_ICONWARNING); return; }
    for (int i = 0; i < nt && wcslen(names) < 300; i++) { if (i) wcscat(names, L", "); wcscat(names, tops[i]); }
    swprintf(msg, 1600, L"Uninstall Pro Soccer Online?\n\nThis deletes the game files (%ls%ls) from this folder:\n\n%ls\n\n"
                        L"Anything else in that folder is left alone. The launcher and your settings stay.\n"
                        L"To play again, the game has to be downloaded again. This can't be undone.",
             names, bytes > (64LL << 20) ? L", several GB" : L"", dir);
    g_ui_busy = 1;                                                       /* (a launcher update waits while this is open) */
    if (MessageBoxW(h, msg, T, MB_YESNO | MB_DEFBUTTON2 | MB_ICONWARNING) != IDYES) { g_ui_busy = 0; return; }
    int got = game_lock_try();
    wchar_t now[MAX_PATH] = L""; wchar_t why2[500] = L"";
    if (!got || !uninstall_possible() || game_running() || !unin_path_ok(g_game, now, why2, 500) || _wcsicmp(now, dir)) {      /* something started while the question was open */
        if (got) LeaveCriticalSection(&g_gamecs);
        g_ui_busy = 0;
        MessageBoxW(h, L"The game or the launcher started working with the game files in the meantime, so nothing was deleted.\n\nTry again when it has finished.", T, MB_ICONINFORMATION);
        return; }
    HCURSOR oldc = SetCursor(LoadCursor(NULL, IDC_WAIT));
    int left = 0, gone = 0, r = uninstall_dir(dir, why, 500, &left, &gone);
    if (r) {                                                             /* the game is gone (or mostly): back to "not installed", and the worker starts from the top */
        wchar_t p[MAX_PATH * 2];
        g_installed_once = 0; g_auto_retry = 0; g_unin_left = r == 2;
        swprintf(p, MAX_PATH * 2, L"%ls\\" STATE_NAME, g_base); DeleteFileW(p);
        swprintf(p, MAX_PATH * 2, L"%ls\\" CACHE_NAME, g_base); DeleteFileW(p);
        free(g_cache); g_cache = NULL; g_ncache = 0;
        g_total = 0; g_done = 0; g_speed = 0; InterlockedExchange(&g_play_pending, 0);
        InterlockedExchange(&g_rescan, 1);
        if (g_state == ST_READY || g_state == ST_NEED) set_status(ST_CHECKING, L"The game was uninstalled. Looking at the server...");
        else set_status(-1, L"The game was uninstalled. Press Retry to look at the server again.");
        InterlockedExchange(&g_recheck, 1);
    }
    LeaveCriticalSection(&g_gamecs);
    SetCursor(oldc); g_ui_busy = 0;
    if (r) llog("uninstall: game files deleted from the game folder (result %d, %d left, folder %s)", r, left, gone ? "removed" : "kept");
    touch(h);
    if (!r) swprintf(msg, 1600, L"Nothing was deleted in\n\n%ls\n\nWhy: %ls.", dir, why);
    else if (r == 2) swprintf(msg, 1600, L"Most of the game was deleted, but %d file(s) or folder(s) are in use by another program and are still in\n\n%ls\n\n"
                                         L"Close what uses them and press Uninstall again (or delete them yourself).", left, dir);
    else swprintf(msg, 1600, gone ? L"The game was uninstalled. This folder is gone:\n\n%ls\n\nYour launcher settings are kept. Press Install whenever you want the game back."
                                  : L"The game was uninstalled.\n\nThe folder\n\n%ls\n\nstill holds other things that aren't the game's: they were left alone.\n\nYour launcher settings are kept. Press Install whenever you want the game back.", dir);
    MessageBoxW(h, msg, T, r == 1 ? MB_ICONINFORMATION : MB_ICONWARNING);
}
/* build 36: "delete the old 2023 version?" - once 1.6.4 is installed (disk = 0), or when there is no room for 1.6.4 (disk = 1).
   Same rules as the uninstall (safe folder, marker, only the game's own top names; anything else stays). The answer is kept
   (oldasked=1), so the question after an install comes once; the disk-full one comes once a run. */
static void ask_old_game(HWND h, int disk) {
    static const wchar_t *T = L"PSO UE4 Launcher \x2022 old version";
    wchar_t dir[MAX_PATH], why[500] = L"", msg[1600];
    if (g_ui_busy || (!disk && g_old_asked) || !old_game_there() || !unin_path_ok(g_old_game, dir, why, 500)) return;
    swprintf(msg, 1600, disk
        ? L"There isn't enough free space for Pro Soccer Online 1.6.4.\n\nThe old PSO UE4 version (2023) is still installed in\n\n%ls\n\n"
          L"and takes several GB. The launcher doesn't use it any more. Delete it now to make room?\n\n"
          L"Only the old game's files go (ProSoccerOnline.exe, ProSoccerOnline, Engine). Anything else in that folder is left alone. This can't be undone."
        : L"Pro Soccer Online 1.6.4 is installed.\n\nThe old PSO UE4 version (2023) is still in\n\n%ls\n\n"
          L"The launcher doesn't use it any more. Delete it to free several GB?\n\n"
          L"Only the old game's files go (ProSoccerOnline.exe, ProSoccerOnline, Engine). Anything else in that folder is left alone. This can't be undone.", dir);
    g_ui_busy = 1;
    int yes = MessageBoxW(h, msg, T, MB_YESNO | MB_DEFBUTTON2 | MB_ICONQUESTION) == IDYES;
    g_old_asked = 1; save_settings();
    if (!yes) { g_ui_busy = 0; return; }
    if (game_running()) { g_ui_busy = 0; MessageBoxW(h, L"Pro Soccer Online is running, so nothing was deleted.\n\nClose the game; the launcher will ask again next time it starts.", T, MB_ICONINFORMATION); g_old_asked = 0; save_settings(); return; }
    wchar_t now[MAX_PATH], why2[300];
    if (!old_game_there() || !unin_path_ok(g_old_game, now, why2, 300) || _wcsicmp(now, dir)) { g_ui_busy = 0; return; }   /* (gone or changed meanwhile) */
    HCURSOR oldc = SetCursor(LoadCursor(NULL, IDC_WAIT));
    int left = 0, gone = 0; g_old_tops = 1; int r = uninstall_dir(dir, why, 500, &left, &gone); g_old_tops = 0;
    if (r == 1) { wchar_t p[MAX_PATH * 2];                                  /* the 2023 game's own records go too */
        swprintf(p, MAX_PATH * 2, L"%ls\\" OLD_STATE_NAME, g_base); DeleteFileW(p);
        swprintf(p, MAX_PATH * 2, L"%ls\\" OLD_CACHE_NAME, g_base); DeleteFileW(p); }
    SetCursor(oldc); g_ui_busy = 0;
    llog("old 2023 game: delete result %d, %d left, folder %s", r, left, gone ? "removed" : "kept");
    if (!r) swprintf(msg, 1600, L"Nothing was deleted in\n\n%ls\n\nWhy: %ls.", dir, why);
    else if (r == 2) swprintf(msg, 1600, L"Most of the old version was deleted, but %d file(s) or folder(s) are in use by another program and are still in\n\n%ls\n\nYou can delete them yourself.", left, dir);
    else swprintf(msg, 1600, gone ? L"The old version was deleted. This folder is gone:\n\n%ls%ls"
                                  : L"The old version was deleted.\n\nThe folder\n\n%ls\n\nstill holds other things that aren't the game's: they were left alone.%ls",
                  dir, disk ? L"\n\nThe launcher tries the 1.6.4 install again now." : L"");
    MessageBoxW(h, msg, T, r == 1 ? MB_ICONINFORMATION : MB_ICONWARNING);
    if (disk && r) g_go = 1;                                              /* (the "Retry" the disk-full message asked for) */
    touch(h);
}
#ifdef PSO_SHOT
/* PSOLauncher --uninstalltest : tries the uninstall rules on throw-away folders it makes under %TEMP%, prints what happened.
   It never goes near the real game folder: uninstall_dir() is only ever given the test's own folders. */
static void ut_file(const wchar_t *root, const wchar_t *rel, DWORD attr) {
    wchar_t p[MAX_PATH * 2]; swprintf(p, MAX_PATH * 2, L"%ls\\%ls", root, rel); make_dirs(p);
    HANDLE f = CreateFileW(p, GENERIC_WRITE, 0, NULL, CREATE_ALWAYS, 0, NULL); DWORD wr;
    if (f != INVALID_HANDLE_VALUE) { WriteFile(f, "test", 4, &wr, NULL); CloseHandle(f); }
    if (attr) SetFileAttributesW(p, attr);
}
static int ut_has(const wchar_t *root, const wchar_t *rel) {
    wchar_t p[MAX_PATH * 2]; if (rel[0]) swprintf(p, MAX_PATH * 2, L"%ls\\%ls", root, rel); else wcscpy(p, root);
    return GetFileAttributesW(p) != INVALID_FILE_ATTRIBUTES;
}
static int ut_fails;
static void ut_expect(const wchar_t *what, int cond) { wprintf(L"    %ls  %ls\n", cond ? L"ok  " : L"FAIL", what); if (!cond) ut_fails++; }
static void ut_game(const wchar_t *d, int marker) {                      /* a small stand-in for an installed game */
    if (marker) ut_file(d, GAME_MARKER, 0);
    ut_file(d, L"ProSoccerOnline\\Content\\Paks\\ProSoccerOnline-WindowsNoEditor.pak", FILE_ATTRIBUTE_READONLY);
    ut_file(d, L"ProSoccerOnline\\Binaries\\Win64\\ProSoccerOnline-Win64-Shipping.exe", 0);
    ut_file(d, L"ProSoccerOnline\\Content\\Paks\\big.pak.part", 0); ut_file(d, L"ProSoccerOnline\\Content\\Paks\\big.pak.part.prog", 0);
    ut_file(d, L"Engine\\Binaries\\ThirdParty\\PhysX3\\Win64\\VS2015\\PhysX3_x64.dll", FILE_ATTRIBUTE_HIDDEN);
}
static int uninstall_selftest(void) {
    wchar_t tmp[MAX_PATH], root[MAX_PATH], real[MAX_PATH], d[MAX_PATH], o[MAX_PATH], why[500], dir[MAX_PATH]; int left, gone, r;
    wcscpy(real, g_game);
    DWORD n = GetTempPathW(MAX_PATH - 80, tmp); if (!n || n > MAX_PATH - 80) { wprintf(L"no TEMP folder\n"); return 2; }
    GetLongPathNameW(tmp, tmp, MAX_PATH - 80);
    swprintf(root, MAX_PATH, L"%lsPSO-uninstall-selftest-%lu", tmp, GetCurrentProcessId());
    if (path_inside(root, real) || path_inside(real, root) || path_inside(root, g_base) || ut_has(root, L"")) { wprintf(L"the test folder would touch real files or exists already - stopped\n"); return 2; }
    wprintf(L"uninstall self-test, launcher build %d\ntest folder: %ls\nreal game folder (never passed to the delete routine): %ls\n\n", PSO_BUILD, root, real);
    /* the launcher's list of the game's files, as files2.cache would give it (the real one, read at start, is only dropped from memory) */
    free(g_cache); g_cache = calloc(8, sizeof(CacheEnt)); g_ncache = 0; g_nfiles = 0; g_signed = 0;
    { static const char *fp[] = { "ProSoccerOnline.exe", "ProSoccerOnline/Content/Paks/ProSoccerOnline-WindowsNoEditor.pak", "ProSoccerOnline/Binaries/Win64/ProSoccerOnline-Win64-Shipping.exe", "Engine/Binaries/ThirdParty/PhysX3/Win64/VS2015/PhysX3_x64.dll" };
      for (int i = 0; i < 4; i++) { strcpy(g_cache[i].p, fp[i]); g_cache[i].s = 4; g_ncache++; } }

    wprintf(L"1. a folder with only the game in it (marker there; a read-only file, a hidden file, download leftovers)\n");
    swprintf(d, MAX_PATH, L"%ls\\only-game\\PSO UE4", root); ut_game(d, 1);
    r = uninstall_dir(d, why, 500, &left, &gone); wprintf(L"    result %d, left %d, folder gone %d\n", r, left, gone);
    ut_expect(L"result is 1 (uninstalled)", r == 1); ut_expect(L"the folder itself is gone", gone && !ut_has(d, L""));

    wprintf(L"2. the game plus things that aren't the game's (marker there)\n");
    swprintf(d, MAX_PATH, L"%ls\\mixed", root); ut_game(d, 1); ut_file(d, L"my notes.txt", 0); ut_file(d, L"Screenshots\\goal.png", 0); ut_file(d, L"Engine-backup\\keep.dll", 0);
    r = uninstall_dir(d, why, 500, &left, &gone); wprintf(L"    result %d, left %d, folder gone %d\n", r, left, gone);
    ut_expect(L"result is 1 (uninstalled)", r == 1);
    ut_expect(L"ProSoccerOnline.exe, ProSoccerOnline and Engine are gone", !ut_has(d, GAME_MARKER) && !ut_has(d, L"ProSoccerOnline") && !ut_has(d, L"Engine"));
    ut_expect(L"my notes.txt, Screenshots\\goal.png and Engine-backup\\keep.dll are still there", ut_has(d, L"my notes.txt") && ut_has(d, L"Screenshots\\goal.png") && ut_has(d, L"Engine-backup\\keep.dll"));
    ut_expect(L"the folder stays (it isn't empty)", !gone && ut_has(d, L""));

    wprintf(L"3. the same files WITHOUT the marker (no ProSoccerOnline.exe)\n");
    swprintf(d, MAX_PATH, L"%ls\\no-marker", root); ut_game(d, 0); ut_file(d, L"my notes.txt", 0);
    why[0] = 0; r = uninstall_dir(d, why, 500, &left, &gone); wprintf(L"    result %d: %ls\n", r, why);
    ut_expect(L"result is 0 (refused)", r == 0);
    ut_expect(L"nothing was deleted", ut_has(d, L"ProSoccerOnline\\Content\\Paks\\ProSoccerOnline-WindowsNoEditor.pak") && ut_has(d, L"ProSoccerOnline\\Binaries\\Win64\\ProSoccerOnline-Win64-Shipping.exe")
                                      && ut_has(d, L"Engine\\Binaries\\ThirdParty\\PhysX3\\Win64\\VS2015\\PhysX3_x64.dll") && ut_has(d, L"ProSoccerOnline\\Content\\Paks\\big.pak.part") && ut_has(d, L"my notes.txt"));

    wprintf(L"4. a folder named ProSoccerOnline.exe instead of the file (not a marker)\n");
    swprintf(d, MAX_PATH, L"%ls\\fake-marker", root); ut_game(d, 0); ut_file(d, GAME_MARKER L"\\inside.txt", 0);
    why[0] = 0; r = uninstall_dir(d, why, 500, &left, &gone); wprintf(L"    result %d: %ls\n", r, why);
    ut_expect(L"result is 0 (refused), nothing deleted", r == 0 && ut_has(d, L"Engine") && ut_has(d, GAME_MARKER L"\\inside.txt"));

    wprintf(L"5. a link (junction) inside the game folder that points at a folder outside it\n");
    swprintf(o, MAX_PATH, L"%ls\\outside", root); ut_file(o, L"precious.txt", 0);
    swprintf(d, MAX_PATH, L"%ls\\with-link", root); ut_game(d, 1);
    {   wchar_t cmd[MAX_PATH * 3]; STARTUPINFOW si = { sizeof si }; PROCESS_INFORMATION pi; int made = 0;
        swprintf(cmd, MAX_PATH * 3, L"cmd.exe /c mklink /J \"%ls\\ProSoccerOnline\\Saved\" \"%ls\" >nul 2>nul", d, o);
        si.dwFlags = STARTF_USESHOWWINDOW; si.wShowWindow = SW_HIDE;
        if (CreateProcessW(NULL, cmd, NULL, NULL, FALSE, CREATE_NO_WINDOW, NULL, NULL, &si, &pi)) { WaitForSingleObject(pi.hProcess, 10000); CloseHandle(pi.hThread); CloseHandle(pi.hProcess); }
        made = ut_has(d, L"ProSoccerOnline\\Saved\\precious.txt");
        if (!made) wprintf(L"    (the link could not be made on this PC - this case is skipped)\n");
        else { r = uninstall_dir(d, why, 500, &left, &gone); wprintf(L"    result %d, left %d, folder gone %d\n", r, left, gone);
            ut_expect(L"result is 1, the game folder is gone", r == 1 && gone && !ut_has(d, L""));
            ut_expect(L"outside\\precious.txt is still there", ut_has(o, L"precious.txt")); } }

    wprintf(L"6. a game file is in use by another program\n");
    swprintf(d, MAX_PATH, L"%ls\\in-use", root); ut_game(d, 1);
    {   wchar_t p[MAX_PATH * 2]; swprintf(p, MAX_PATH * 2, L"%ls\\ProSoccerOnline\\Binaries\\Win64\\ProSoccerOnline-Win64-Shipping.exe", d);
        HANDLE hold = CreateFileW(p, GENERIC_READ, FILE_SHARE_READ, NULL, OPEN_EXISTING, 0, NULL);
        r = uninstall_dir(d, why, 500, &left, &gone); wprintf(L"    result %d, left %d, folder gone %d\n", r, left, gone);
        ut_expect(L"result is 2 (some left), the file in use is still there", r == 2 && left > 0 && ut_has(d, L"ProSoccerOnline\\Binaries\\Win64\\ProSoccerOnline-Win64-Shipping.exe"));
        ut_expect(L"the marker is still there, so it can be done again", ut_has(d, GAME_MARKER));
        if (hold != INVALID_HANDLE_VALUE) CloseHandle(hold);
        r = uninstall_dir(d, why, 500, &left, &gone); wprintf(L"    again after the file was let go: result %d, left %d, folder gone %d\n", r, left, gone);
        ut_expect(L"second try: result is 1, the folder is gone", r == 1 && gone && !ut_has(d, L"")); }

    wprintf(L"7. the launcher has no list of the game's files\n");
    swprintf(d, MAX_PATH, L"%ls\\no-list", root); ut_game(d, 1);
    { int keep = g_ncache; g_ncache = 0; why[0] = 0; r = uninstall_dir(d, why, 500, &left, &gone); g_ncache = keep; }
    wprintf(L"    result %d: %ls\n", r, why);
    ut_expect(L"result is 0 (refused), nothing deleted", r == 0 && ut_has(d, GAME_MARKER) && ut_has(d, L"Engine"));

    wprintf(L"8. folders that are never accepted (only the path rule is asked - the delete routine is not called for these)\n");
    {   wchar_t list[16][MAX_PATH]; int k = 0;
        wcscpy(list[k++], L"C:\\"); wcscpy(list[k++], L"C:"); wcscpy(list[k++], L""); wcscpy(list[k++], L"Game"); wcscpy(list[k++], L"\\\\server\\share\\Game"); wcscpy(list[k++], L"C:\\Users");
        wcscpy(list[k++], L"C:\\Users\\..\\"); wcscpy(list[k++], L"C:/Games/PSO");
        if (GetEnvironmentVariableW(L"USERPROFILE", list[k], MAX_PATH)) k++;
        if (GetEnvironmentVariableW(L"LOCALAPPDATA", list[k], MAX_PATH)) k++;
        if (GetEnvironmentVariableW(L"SystemRoot", list[k], MAX_PATH)) { k++; swprintf(list[k], MAX_PATH, L"%ls\\System32\\PSO", list[k - 1]); k++; }
        if (GetEnvironmentVariableW(L"ProgramFiles", list[k], MAX_PATH)) k++;
        if (SHGetFolderPathW(NULL, CSIDL_DESKTOPDIRECTORY, NULL, 0, list[k]) == S_OK) k++;
        if (SHGetFolderPathW(NULL, CSIDL_PERSONAL, NULL, 0, list[k]) == S_OK) k++;
        wcscpy(list[k++], g_base);
        for (int i = 0; i < k; i++) { why[0] = 0; int ok = unin_path_ok(list[i], dir, why, 500);
            wprintf(L"    [%ls] -> %ls%ls\n", list[i], ok ? L"ACCEPTED" : L"refused: ", ok ? L"" : why); if (ok) ut_fails++; } }

    wprintf(L"9. the real game folder: only asked, nothing is deleted\n");
    { why[0] = 0; int ok = unin_path_ok(real, dir, why, 500);
      wprintf(L"    path rule: %ls%ls;  marker %ls there\n", ok ? L"accepted" : L"refused: ", ok ? L"" : why, ok && unin_marker_ok(dir) ? L"is" : L"is not"); }

    wprintf(L"10. build 36: the old 2023 game (its own file, fixed names, never the 1.6.4 folder)\n");
    {   wchar_t sg[MAX_PATH], so[MAX_PATH]; wcscpy(sg, g_game); wcscpy(so, g_old_game);
        int keep = g_ncache; g_ncache = 0;                               /* (the 2023 delete must not need the 1.6.4 list) */
        swprintf(o, MAX_PATH, L"%ls\\old\\PSO UE4", root); ut_game(o, 1); ut_file(o, OLD_MARKER1, 0);
        ut_file(o, L"ProSoccerOnline\\Content\\Paks\\ProSoccerOnline-WindowsNoEditor_Xmas_P.pak", 0); ut_file(o, L"my notes.txt", 0);
        swprintf(d, MAX_PATH, L"%ls\\old\\PSO 1.6.4", root); ut_game(d, 1);
        wcscpy(g_old_game, o); wcscpy(g_game, d);
        ut_expect(L"the 2023 folder is seen as the old game", old_game_there());
        ut_expect(L"the 1.6.4 folder doesn't hold the old game", !holds_old_game(d));
        wcscpy(g_game, o); ut_expect(L"not when the 1.6.4 folder is that same folder", !old_game_there());
        swprintf(g_game, MAX_PATH, L"%ls\\inner", o); ut_expect(L"not when the 1.6.4 folder lies inside it", !old_game_there());
        swprintf(g_game, MAX_PATH, L"%ls\\old", root); ut_expect(L"not when the 1.6.4 folder holds it", !old_game_there());
        wcscpy(g_game, d); swprintf(g_old_game, MAX_PATH, L"%ls\\nothing-here", root); ut_expect(L"not when the old folder isn't there", !old_game_there());
        wcscpy(g_old_game, d); swprintf(g_game, MAX_PATH, L"%ls\\other", root); ut_expect(L"not for a game without the 2023 files", !old_game_there());
        wcscpy(g_old_game, o); wcscpy(g_game, d);
        g_old_tops = 1; why[0] = 0; r = uninstall_dir(o, why, 500, &left, &gone); g_old_tops = 0;
        wprintf(L"    result %d, left %d, folder gone %d %ls\n", r, left, gone, why);
        ut_expect(L"result 1: ProSoccerOnline.exe, ProSoccerOnline, Engine gone, my notes.txt stays", r == 1 && !ut_has(o, GAME_MARKER) && !ut_has(o, L"ProSoccerOnline") && !ut_has(o, L"Engine") && ut_has(o, L"my notes.txt"));
        ut_expect(L"the 1.6.4 folder next to it is untouched", ut_has(d, GAME_MARKER) && ut_has(d, L"ProSoccerOnline\\Content\\Paks\\ProSoccerOnline-WindowsNoEditor.pak") && ut_has(d, L"Engine"));
        ut_expect(L"after the delete it isn't seen as the old game any more", !old_game_there());
        g_ncache = keep; wcscpy(g_game, sg); wcscpy(g_old_game, so); }

    /* tidy up: the test's own folder (checked again that it is ours and under TEMP) */
    left = 0; if (path_inside(tmp, root) && wcsstr(root, L"PSO-uninstall-selftest-")) rm_tree(root, &left);
    wprintf(L"\ntest folder removed: %ls\n%ls (%d check(s) failed)\n", !ut_has(root, L"") ? L"yes" : L"NO", ut_fails ? L"SELF-TEST FAILED" : L"SELF-TEST PASSED", ut_fails);
    fflush(stdout);
    return ut_fails ? 1 : 0;
}
#endif

static int pick_folder(HWND owner, wchar_t *out) {                       /* out: MAX_PATH characters */
    int ok = 0; IFileOpenDialog *d = NULL;
#ifdef PSO_SHOT
    if (g_test_pick) { wcscpy(out, g_test_pick); return 1; }
#endif
    if (SUCCEEDED(CoCreateInstance(&CLSID_FileOpenDialog, NULL, CLSCTX_INPROC_SERVER, &IID_IFileOpenDialog, (void **)&d)) && d) {
        DWORD o = 0; d->lpVtbl->GetOptions(d, &o); d->lpVtbl->SetOptions(d, o | FOS_PICKFOLDERS | FOS_FORCEFILESYSTEM | FOS_PATHMUSTEXIST);
        d->lpVtbl->SetTitle(d, L"Where should the game be installed?");
        if (SUCCEEDED(d->lpVtbl->Show(d, owner))) { IShellItem *it = NULL;
            if (SUCCEEDED(d->lpVtbl->GetResult(d, &it)) && it) { PWSTR w = NULL;
                if (SUCCEEDED(it->lpVtbl->GetDisplayName(it, SIGDN_FILESYSPATH, &w)) && w) { if (wcslen(w) < MAX_PATH) { wcscpy(out, w); ok = 1; } CoTaskMemFree(w); }
                it->lpVtbl->Release(it); } }
        d->lpVtbl->Release(d); return ok;
    }
    BROWSEINFOW bi; memset(&bi, 0, sizeof bi); bi.hwndOwner = owner; bi.lpszTitle = L"Where should the game be installed?"; bi.ulFlags = BIF_RETURNONLYFSDIRS | BIF_NEWDIALOGSTYLE;
    LPITEMIDLIST id = SHBrowseForFolderW(&bi); if (id) { ok = SHGetPathFromIDListW(id, out) != 0; CoTaskMemFree(id); }
    return ok;
}
static int dir_empty(const wchar_t *dir) {
    wchar_t q[MAX_PATH + 4]; WIN32_FIND_DATAW fd; int empty = 1; swprintf(q, MAX_PATH + 4, L"%ls\\*", dir);
    HANDLE h = FindFirstFileW(q, &fd); if (h == INVALID_HANDLE_VALUE) return 1;
    do { if (wcscmp(fd.cFileName, L".") && wcscmp(fd.cFileName, L"..")) { empty = 0; break; } } while (FindNextFileW(h, &fd));
    FindClose(h); return empty;
}
static void choose_install_dir(HWND h) {
    if (g_installed_once || g_state != ST_NEED) return;                  /* only while the launcher is waiting at "Install" */
    wchar_t dir[MAX_PATH] = L"", fin[MAX_PATH * 2], test[MAX_PATH * 2], msg[900];
    g_ui_busy = 1; int picked = pick_folder(h, dir); g_ui_busy = 0;
    if (!picked || g_updating) return;
    size_t n = wcslen(dir); while (n > 3 && dir[n - 1] == L'\\') dir[--n] = 0;
    if (n < 3 || dir[1] != L':') { MessageBoxW(h, L"Please pick a folder on one of this PC's drives (C:, D: ...), not a network place.", L"PSO UE4 Launcher", MB_ICONINFORMATION); return; }
    /* an empty folder, or one that already is a PSO 1.6.4 folder, is used as it is; anything else gets a "PSO 1.6.4" folder
       inside it, so the game's files never end up mixed with other things (build 36: "PSO 1.6.4", was "PSO UE4" - the 2023 game's) */
    const wchar_t *leaf = wcsrchr(dir, L'\\'); leaf = leaf ? leaf + 1 : dir;
    swprintf(test, MAX_PATH * 2, L"%ls\\ProSoccerOnline.exe", dir);
    if (n > 3 && (dir_empty(dir) || !_wcsicmp(leaf, L"PSO 1.6.4") || (GetFileAttributesW(test) != INVALID_FILE_ATTRIBUTES && !holds_old_game(dir)))) wcscpy(fin, dir);
    else swprintf(fin, MAX_PATH * 2, n == 3 ? L"%lsPSO 1.6.4" : L"%ls\\PSO 1.6.4", dir);
    {   /* build 36: never into the old 2023 game (its add-on files would be loaded by 1.6.4), nor into a folder around it */
        wchar_t a[MAX_PATH], b[MAX_PATH] = L"", why[300]; int bad = holds_old_game(fin);
        if (!bad && GetFullPathNameW(fin, MAX_PATH, b, NULL) && old_game_there() && unin_path_ok(g_old_game, a, why, 300) && (path_inside(a, b) || path_inside(b, a))) bad = 1;
        if (bad) { MessageBoxW(h, L"That folder holds the old PSO UE4 version (2023), or lies inside it.\n\nPro Soccer Online 1.6.4 needs a folder of its own: please pick another place.", L"PSO UE4 Launcher", MB_ICONINFORMATION); return; } }
    if (wcslen(fin) > 150) { MessageBoxW(h, L"That folder's path is too long for the game. Please pick a place with a shorter path.", L"PSO UE4 Launcher", MB_ICONINFORMATION); return; }
    swprintf(test, MAX_PATH * 2, L"%ls\\write-test.tmp", fin); make_dirs(test);
    HANDLE f = CreateFileW(test, GENERIC_WRITE, 0, NULL, CREATE_ALWAYS, FILE_ATTRIBUTE_TEMPORARY | FILE_FLAG_DELETE_ON_CLOSE, NULL);
    if (f == INVALID_HANDLE_VALUE) { swprintf(msg, 900, L"Windows doesn't let the launcher save files in\n%ls\n\nPick another folder (for example one inside Documents, or on another drive).", fin); MessageBoxW(h, msg, L"PSO UE4 Launcher", MB_ICONWARNING); return; }
    CloseHandle(f);
    wchar_t root[4] = { fin[0], L':', L'\\', 0 }; ULARGE_INTEGER fr; LONGLONG need = g_total > g_done ? g_total - g_done : 0; if (need < (5LL << 30)) need = 5LL << 30;
    if (GetDiskFreeSpaceExW(root, &fr, NULL, NULL) && (LONGLONG)fr.QuadPart < need + (512LL << 20)) {
        swprintf(msg, 900, L"Drive %lc: has %.1f GB free and the game needs about %.1f GB.\n\nUse this folder anyway?", fin[0], fr.QuadPart / 1073741824.0, need / 1073741824.0);
        if (MessageBoxW(h, msg, L"PSO UE4 Launcher", MB_YESNO | MB_ICONWARNING) != IDYES) return; }
    if (g_state != ST_NEED) return;                                      /* (something changed while the question was open) */
    wcsncpy(g_game, fin, MAX_PATH - 1); g_game[MAX_PATH - 1] = 0; save_settings();
    g_reloc = 1; g_go = 1;                                               /* the worker looks at this folder's files now */
    touch(h);
}
static void set_hot(HWND h, int hot) {
    if (hot == g_hot) return;
    int was = g_hot; g_hot = hot; touch_item(h, was); touch_item(h, hot);
    TRACKMOUSEEVENT t = { sizeof t, TME_LEAVE, h, 0 }; TrackMouseEvent(&t);
}
static int g_paint_pending, g_tracking, g_full_refresh = 1, g_last_state = -1, g_modal;
static void request_paint(HWND h) {
    if (!g_paint_pending) { g_paint_pending = 1; SetTimer(h, 1, g_state == ST_DOWNLOADING ? 100 : 33, NULL); }      /* download progress: ten times a second is plenty */
}

static LRESULT CALLBACK wndproc(HWND h, UINT msg, WPARAM w, LPARAM l) {
    switch (msg) {
    case WM_CREATE: {
        calc_layout(h); dots_setup();
        SetTimer(h, 4, 16, NULL);                                                     /* keeps things moving while the window is dragged */
        MARGINS mg = { 0, 0, 0, 1 }; DwmExtendFrameIntoClientArea(h, &mg);           /* keeps the window shadow */
        DWORD round = 2; DwmSetWindowAttribute(h, 33 /*DWMWA_WINDOW_CORNER_PREFERENCE*/, &round, sizeof round);
        BOOL dark = TRUE; DwmSetWindowAttribute(h, 20 /*DWMWA_USE_IMMERSIVE_DARK_MODE*/, &dark, sizeof dark);
        SetTimer(h, 2, 1000, NULL);
        SetTimer(h, 3, 30, NULL);                                                     /* update-arrow animation */
        {   /* crisp title-bar / taskbar / Alt-Tab icons from the embedded logo icon */
            HINSTANCE hi = GetModuleHandleW(NULL);
            HICON big = (HICON)LoadImageW(hi, MAKEINTRESOURCEW(1), IMAGE_ICON, GetSystemMetrics(SM_CXICON), GetSystemMetrics(SM_CYICON), 0);
            HICON sm = (HICON)LoadImageW(hi, MAKEINTRESOURCEW(1), IMAGE_ICON, GetSystemMetrics(SM_CXSMICON), GetSystemMetrics(SM_CYSMICON), 0);
            if (big) SendMessageW(h, WM_SETICON, ICON_BIG, (LPARAM)big);
            if (sm) SendMessageW(h, WM_SETICON, ICON_SMALL, (LPARAM)sm);
        }
        SetWindowPos(h, NULL, 0, 0, 0, 0, SWP_FRAMECHANGED | SWP_NOMOVE | SWP_NOSIZE | SWP_NOZORDER);
        return 0;
    }
    case WM_NCCALCSIZE:
        if (w) return 0;                                                         /* whole window is client area */
        break;
    case WM_NCHITTEST: {
        POINT p = { GET_X_LPARAM(l), GET_Y_LPARAM(l) }; ScreenToClient(h, &p);
        int b = S(6);
        int left = p.x < b, right = p.x >= L.W - b, top = p.y < b, bottom = p.y >= L.H - b;
        if (top && left) return HTTOPLEFT; if (top && right) return HTTOPRIGHT;
        if (bottom && left) return HTBOTTOMLEFT; if (bottom && right) return HTBOTTOMRIGHT;
        if (left) return HTLEFT; if (right) return HTRIGHT; if (top) return HTTOP; if (bottom) return HTBOTTOM;
        if (g_settings || g_outro_on) return HTCLIENT;
        if (p.y < L.tb && hit_item(p.x, p.y) == HOT_NONE) return HTCAPTION;
        if (!in_rect(&L.notes, p.x, p.y) && !in_rect(&L.server, p.x, p.y) && hit_item(p.x, p.y) == HOT_NONE) return HTCAPTION;               /* drag by the banner too */
        return HTCLIENT;
    }
    case WM_SIZE: calc_layout(h); dots_setup(); touch(h); return 0;
    case WM_GETMINMAXINFO: ((MINMAXINFO *)l)->ptMinTrackSize.x = S(900); ((MINMAXINFO *)l)->ptMinTrackSize.y = S(560); return 0;
    case WM_DPICHANGED: {
        g_dpi = HIWORD(w); make_fonts();
        RECT *r = (RECT *)l;
        SetWindowPos(h, NULL, r->left, r->top, r->right - r->left, r->bottom - r->top, SWP_NOZORDER | SWP_NOACTIVATE);
        calc_layout(h); dots_setup(); touch(h);
        return 0;
    }
    case WM_ENTERSIZEMOVE: g_modal = 1; break;
    case WM_EXITSIZEMOVE: g_modal = 0; g_frame_last = 0; break;
    case WM_ERASEBKGND: return 1;
    case WM_PAINT: paint(h); return 0;
    case WM_MOUSEMOVE:
        g_mouse.x = GET_X_LPARAM(l); g_mouse.y = GET_Y_LPARAM(l); g_mouse_in = 1;
        if (!g_tracking) { TRACKMOUSEEVENT t = { sizeof t, TME_LEAVE, h, 0 }; TrackMouseEvent(&t); g_tracking = 1; }
        set_hot(h, hit_item(GET_X_LPARAM(l), GET_Y_LPARAM(l))); return 0;
    case WM_MOUSELEAVE: g_mouse_in = 0; g_tracking = 0; if (g_hot != HOT_NONE) { int was = g_hot; g_hot = HOT_NONE; touch_item(h, was); } return 0;
    case WM_SETCURSOR:
        if (LOWORD(l) == HTCLIENT && ((g_hot == HOT_PLAY && btn_enabled()) || g_hot == HOT_CHANGE || g_hot == HOT_GEAR || g_hot == HOT_SCLOSE || g_hot == HOT_TOG1 || g_hot == HOT_TOG2 ||
                                      (g_hot >= HOT_THEME && g_hot <= HOT_THEME_LAST) || (g_hot == HOT_SUNIN && uninstall_possible()) ||
                                      (g_hot == HOT_SFOLDER && GetFileAttributesW(g_game) != INVALID_FILE_ATTRIBUTES))) { SetCursor(LoadCursor(NULL, IDC_HAND)); return TRUE; }
        break;
    case WM_LBUTTONDOWN:
        if (g_intro_on) { g_intro_on = 0; InvalidateRect(h, NULL, FALSE); return 0; }      /* a click skips the opening */
        g_pressed = hit_item(GET_X_LPARAM(l), GET_Y_LPARAM(l)); if (g_pressed) { SetCapture(h); touch_item(h, g_pressed); } return 0;
    case WM_LBUTTONUP: {
        int it = hit_item(GET_X_LPARAM(l), GET_Y_LPARAM(l)), pr = g_pressed;
        g_pressed = HOT_NONE; ReleaseCapture(); touch_item(h, pr);
        if (it != pr) return 0;
        if (it == HOT_CLOSE) PostMessage(h, WM_CLOSE, 0, 0);
        else if (it == HOT_MIN) ShowWindow(h, SW_MINIMIZE);
        else if (it == HOT_GEAR) { g_settings = 1; g_hot = HOT_NONE; touch(h); }
        else if (it == HOT_SCLOSE || it == HOT_SOUT) { g_settings = 0; g_hot = HOT_NONE; touch(h); }
        else if (it == HOT_TOG1) { g_stay_open = !g_stay_open; save_settings(); touch_rc(h, &L.set); }
        else if (it == HOT_TOG2) { g_anim_pref = !g_anim_pref; g_motion = g_sys_motion && g_anim_pref; save_settings(); touch(h); }
        else if (it >= HOT_THEME && it <= HOT_THEME_LAST) {                /* build 34: another look, at once (bg_ensure sees the new theme and colours the picture again) */
            if (g_theme != it - HOT_THEME) { g_theme = it - HOT_THEME; save_settings(); calc_layout(h); touch(h); } }      /* (a skin has boxes of its own) */
        else if (it == HOT_SUNIN) uninstall_game(h);                     /* build 34 (the button is off while that isn't possible) */
        else if (it == HOT_SFOLDER) { if (GetFileAttributesW(g_game) != INVALID_FILE_ATTRIBUTES) ShellExecuteW(h, L"open", g_game, NULL, NULL, SW_SHOWNORMAL); }
        else if (it == HOT_CHANGE && !g_updating) choose_install_dir(h);
        else if (it == HOT_PLAY && btn_enabled()) { if (g_state == ST_READY) play(); else g_go = 1; }
        return 0;
    }
    case WM_MOUSEWHEEL: {
        POINT p = { GET_X_LPARAM(l), GET_Y_LPARAM(l) }; ScreenToClient(h, &p);
        if (in_rect(&L.notes, p.x, p.y)) { g_scroll -= GET_WHEEL_DELTA_WPARAM(w) * S(60) / WHEEL_DELTA; touch_rc(h, &L.notes); }
        return 0;
    }
    case WM_KEYDOWN:
        if (g_intro_on) { g_intro_on = 0; InvalidateRect(h, NULL, FALSE); return 0; }      /* so does a key */
        if (g_settings) { if (w == VK_ESCAPE) { g_settings = 0; touch(h); } return 0; }
        if ((w == VK_RETURN || w == VK_SPACE) && btn_enabled()) { if (g_state == ST_READY) play(); else g_go = 1; }
        return 0;
    case WM_TIMER:
        if (w == 1) { KillTimer(h, 1); g_paint_pending = 0;
            if (g_state == ST_DOWNLOADING && !g_full_refresh) { touch_rc(h, &L.act); touch_rc(h, &L.server); }      /* download progress only changes these two */
            else { g_full_refresh = 0; touch(h); } }
        else if (w == 3) {
            if (spinning() && (!anim_active(h) || g_modal)) { g_spin = (float)fmod(now_s() * 300.0, 360.0); RECT pr = L.play; InflateRect(&pr, S(12), S(12)); InvalidateRect(h, &pr, FALSE); }
        }
        else if (w == 5) DestroyWindow(h);
        else if (w == 4) {
            if (g_modal && anim_active(h)) frame(h);       /* the main loop isn't running while the window is dragged or resized */
        }
        else if (w == 2) {      /* download speed, smoothed */
            LONGLONG d = g_done - g_last_done; g_last_done = g_done;
            if (g_state == ST_DOWNLOADING && d >= 0) g_speed = g_speed ? g_speed * 0.7 + d * 0.3 : (double)d;
            else g_speed = 0;
        }
        return 0;
    case WM_REFRESH:
        if (w == 1) g_scroll = 0;
        if (!(w == 2 || (w == 3 && g_state == ST_DOWNLOADING && g_last_state == ST_DOWNLOADING))) g_full_refresh = 1;      /* anything but download progress and its status line */
        g_last_state = g_state;
        request_paint(h);
        return 0;
    case WM_APP + 0x77: ShowWindow(h, SW_RESTORE); SetForegroundWindow(h); return 0;
    case WM_PLAY_NOW: if (g_state == ST_READY) play_now(); return 0;     /* build 24: the update check after Play found nothing new */
    case WM_APP + 0x78: g_settings = 0; PostMessage(h, WM_CLOSE, 0, 0); return 0;       /* the new launcher has been started: this one leaves */
    case WM_ASK_OLD: ask_old_game(h, (int)w); return 0;                                /* build 36: the old 2023 game's folder */
    case WM_CLOSE:
        /* closing: a short goodbye first (not when hidden / minimised, not with animations off, and a second close is immediate) */
        if (!g_outro_on && g_motion && IsWindowVisible(h) && !IsIconic(h)) {
            g_outro_on = 1; g_intro_on = 0; g_outro0 = now_s();
            SetWindowLongPtrW(h, GWL_EXSTYLE, GetWindowLongPtrW(h, GWL_EXSTYLE) | WS_EX_LAYERED); SetLayeredWindowAttributes(h, 0, 255, LWA_ALPHA);
            SetTimer(h, 5, 900, NULL);                                    /* whatever happens, the window is gone within a second */
            return 0;
        }
        DestroyWindow(h); return 0;
    case WM_DESTROY: PostQuitMessage(0); return 0;
    }
    return DefWindowProcW(h, msg, w, l);
}

/* banner from the server (optional, the owner can change it) */
static void fetch_banner(void) {
    HINTERNET r = open_req(L"/launcher/banner?v=3", 0);
    if (!r) return;
    if (status_code(r) != 200) {                                    /* build 29: no banner on the server = the launcher's own picture (an old saved one goes) */
        DWORD sc = status_code(r); WinHttpCloseHandle(r);
        if (sc == 404) { wchar_t p[MAX_PATH * 2]; swprintf(p, MAX_PATH * 2, L"%ls\\banner.img", g_base);
            if (GetFileAttributesW(p) != INVALID_FILE_ATTRIBUTES) { DeleteFileW(p);
                EnterCriticalSection(&g_imgcs); void *o = g_banner; g_banner = NULL; LeaveCriticalSection(&g_imgcs); if (o) GdipDisposeImage(o); PostMessage(g_wnd, WM_REFRESH, 0, 0); } }
        return; }
    size_t cap = 1 << 20, n = 0; char *buf = malloc(cap);
    for (;;) {
        DWORD got = 0;
        if (n + 65536 > cap) { if (cap > (16u << 20)) break; cap *= 2; buf = realloc(buf, cap); }
        if (!WinHttpReadData(r, buf + n, 65536, &got) || !got) break;
        n += got;
    }
    WinHttpCloseHandle(r);
    void *img = n ? load_image_mem(buf, (UINT)n) : NULL;
    if (img) {
        wchar_t p[MAX_PATH * 2]; swprintf(p, MAX_PATH * 2, L"%ls\\banner.img", g_base);
        FILE *f = _wfopen(p, L"wb"); if (f) { fwrite(buf, 1, n, f); fclose(f); }
        EnterCriticalSection(&g_imgcs); void *o = g_banner; g_banner = img; LeaveCriticalSection(&g_imgcs);
        if (o) GdipDisposeImage(o);
        PostMessage(g_wnd, WM_REFRESH, 0, 0);
    }
    free(buf);
}

static void steam_refresh(void) {
    SteamInfo keep = g_steam; memset(&g_steam, 0, sizeof g_steam);
    read_steam_info();
    if (!g_steam.ok) g_steam = keep;
    PostMessage(g_wnd, WM_REFRESH, 0, 0);
}

/* ------------------------------------------------------------ the launcher keeps itself up to date
 * In the background it fetches the launcher the server hands out (/download, the file the owner uploads in the owner panel).
 * When that one has a higher build number, and nothing is going on (no download, no game, no dialog), it is put in place of
 * this file - a running .exe can be renamed on Windows - and started; this one closes. */
static int su_build(const unsigned char *b, size_t n) {                  /* the number after the first build tag; 0 = none */
    /* the key is read from our own tag through a pointer the compiler can't see through, so the text exists only once in this
       program (a second copy in front of the real tag would make the add-on read "build 0") */
    const size_t kl = 18; const char *volatile keyp = g_build_tag; const char *key = keyp;
    for (size_t i = 0; i + kl + 1 < n; i++)
        if (b[i] == key[0] && !memcmp(b + i, key, kl)) { int v = 0; for (size_t j = i + kl; j < n && b[j] >= '0' && b[j] <= '9' && v < 100000; j++) v = v * 10 + (b[j] - '0'); return v; }
    return 0;
}
static int su_valid(const unsigned char *b, size_t n) {                  /* a whole 64-bit Windows program that is our launcher */
    static const wchar_t cls[] = L"UE4PSOLauncher";
    if (n < 300000 || n > 20000000 || b[0] != 'M' || b[1] != 'Z') return 0;
    DWORD pe; memcpy(&pe, b + 0x3C, 4);
    if (pe > n - 0x200 || memcmp(b + pe, "PE\0\0", 4)) return 0;
    WORD mach, ns, opt; memcpy(&mach, b + pe + 4, 2); memcpy(&ns, b + pe + 6, 2); memcpy(&opt, b + pe + 20, 2);
    size_t sec = (size_t)pe + 24 + opt;
    if (mach != 0x8664 || !ns || ns > 64 || sec + (size_t)ns * 40 > n) return 0;
    for (int i = 0; i < ns; i++) { DWORD rs, rp; memcpy(&rs, b + sec + i * 40 + 16, 4); memcpy(&rp, b + sec + i * 40 + 20, 4);
        if (rp && (size_t)rp + rs > n) return 0; }                       /* a cut-off file ends before its last part */
    size_t kl = sizeof cls - sizeof(wchar_t); int found = 0;
    for (size_t i = 0; i + kl < n && !found; i++) if (b[i] == 'U' && !memcmp(b + i, cls, kl)) found = 1;
    return found;
}
static unsigned char *http_get_bin(const wchar_t *path, size_t *n) {     /* the whole file, or nothing */
    HINTERNET r = open_req(path, 0); if (!r) return NULL;
    DWORD cl = 0, sz = sizeof cl; unsigned char *buf = NULL; size_t len = 0, cap = 0; int ok = 0;
    if (status_code(r) == 200 && WinHttpQueryHeaders(r, WINHTTP_QUERY_CONTENT_LENGTH | WINHTTP_QUERY_FLAG_NUMBER, NULL, &cl, &sz, NULL) && cl >= 300000 && cl <= 20000000
        && (buf = malloc((cap = (size_t)cl + 16)))) {
        for (;;) { DWORD got = 0, want = (DWORD)(cap - len > 65536 ? 65536 : cap - len);
            if (!want || !WinHttpReadData(r, buf + len, want, &got) || !got) break; len += got; }
        ok = len == cl;                                                  /* every byte the server announced */
    }
    WinHttpCloseHandle(r);
    if (!ok) { free(buf); return NULL; }
    *n = len; return buf;
}
static int su_quiet(void) {                                              /* nothing is going on that a restart would break */
    int st = g_state;
    return (st == ST_READY || st == ST_NEED || st == ST_OFFLINE || st == ST_ERROR || st == ST_WAITING) && !g_ui_busy && !g_outro_on && !g_monitoring && !game_running();
}
static DWORD WINAPI selfupd_thread(LPVOID u) {
    (void)u;
    wchar_t exe[MAX_PATH], nw[MAX_PATH + 8], old[MAX_PATH + 8];
    if (!GetModuleFileNameW(NULL, exe, MAX_PATH)) return 0;
    swprintf(nw, MAX_PATH + 8, L"%ls.new", exe); swprintf(old, MAX_PATH + 8, L"%ls.old", exe);
    for (int i = 0; i < 12 && GetFileAttributesW(old) != INVALID_FILE_ATTRIBUTES; i++) { if (DeleteFileW(old)) break; Sleep(500); }   /* the launcher we replaced may still be closing */
    DeleteFileW(nw);
    for (int round = 0;; round++) {
        for (int t = 0; !g_online && t < 600; t++) Sleep(200);
        if (!g_self_s && g_selfupd_evt) WaitForSingleObject(g_selfupd_evt, 90000);   /* build 28: the moment the signed list is in */
        LONGLONG want_s; char want_h[65];
        EnterCriticalSection(&g_selfcs); want_s = g_self_s; strcpy(want_h, g_self_h2); LeaveCriticalSection(&g_selfcs);
        size_t n = 0; unsigned char *b = g_online && want_s > 0 ? http_get_bin(L"/download", &n) : NULL;
        if (b) {                                                         /* build 26: exactly the file the owner signed, or nothing */
            unsigned char d[32]; char hx[65];
            if ((LONGLONG)n != want_s || !sha256_buf(b, n, d)) { free(b); b = NULL; }
            else { hex_of(d, 32, hx); if (strcmp(hx, want_h)) { llog("launcher update: not the signed file, ignored"); free(b); b = NULL; } }
        }
        int got = b && su_valid(b, n) ? su_build(b, n) : 0;
        if (got > PSO_BUILD) {
            for (int quiet = 0; quiet < 4; ) { quiet = su_quiet() ? quiet + 1 : 0; Sleep(250); }      /* a calm second first (and never while playing) */
            g_updating = 1; PostMessage(g_wnd, WM_REFRESH, 3, 0);
            int ok = 0; DWORD wr = 0;
            if (su_quiet()) {
                HANDLE f = CreateFileW(nw, GENERIC_WRITE, 0, NULL, CREATE_ALWAYS, 0, NULL);
                if (f != INVALID_HANDLE_VALUE) { ok = WriteFile(f, b, (DWORD)n, &wr, NULL) && wr == n && FlushFileBuffers(f); CloseHandle(f); }
                if (ok) {
                    DeleteFileW(old);
                    ok = MoveFileExW(exe, old, MOVEFILE_REPLACE_EXISTING);                 /* this running file steps aside ... */
                    if (ok && !MoveFileExW(nw, exe, MOVEFILE_REPLACE_EXISTING)) { MoveFileExW(old, exe, MOVEFILE_REPLACE_EXISTING); ok = 0; }   /* ... or goes back */
                }
                DeleteFileW(nw);
            }
            if (ok) {                                                    /* build 28: an antivirus may delete the new file at once */
                Sleep(2500);
                LONGLONG nsz, nmt;
                if (!file_info(exe, &nsz, &nmt) || nsz != (LONGLONG)n) {
                    MoveFileExW(old, exe, MOVEFILE_REPLACE_EXISTING);   /* the old launcher goes back in place */
                    llog("launcher update: the new launcher was removed (antivirus?) - old one put back");
                    set_status(-1, L"Your antivirus removed the new launcher, so this one stays. Nothing else changes.");
                    g_updating = 0; PostMessage(g_wnd, WM_REFRESH, 3, 0); free(b); return 0;
                }
            }
            if (ok) {
                set_status(-1, L"Launcher update found \x2022 build %d to build %d \x2022 restarting...", PSO_BUILD, got);
                Sleep(1300);
                wchar_t cmd[MAX_PATH + 32], dir[MAX_PATH]; swprintf(cmd, MAX_PATH + 32, L"\"%ls\" --updated", exe);
                wcscpy(dir, exe); { wchar_t *sl = wcsrchr(dir, L'\\'); if (sl) *sl = 0; }
                STARTUPINFOW si = { sizeof si }; PROCESS_INFORMATION pi;
                if (CreateProcessW(exe, cmd, NULL, NULL, FALSE, 0, NULL, dir, &si, &pi)) {
                    CloseHandle(pi.hThread);
                    /* build 28: leave only once the new launcher really runs (its window is up); if it was stopped or deleted
                       on the way, the old file goes back and this one stays open */
                    int up = 0;
                    for (int t = 0; t < 80 && !up; t++) {
                        if (WaitForSingleObject(pi.hProcess, 250) == WAIT_OBJECT_0) break;
                        HWND w = NULL; while ((w = FindWindowExW(NULL, w, L"UE4PSOLauncher", NULL))) { DWORD pid = 0; GetWindowThreadProcessId(w, &pid); if (pid == pi.dwProcessId) { up = 1; break; } }
                    }
                    CloseHandle(pi.hProcess);
                    if (up) { free(b); if (g_wnd) PostMessage(g_wnd, WM_APP + 0x78, 0, 0); else ExitProcess(0); return 0; }
                    LONGLONG nsz, nmt;
                    if (!file_info(exe, &nsz, &nmt)) MoveFileExW(old, exe, MOVEFILE_REPLACE_EXISTING);
                    llog("launcher update: the new launcher didn't start - staying on build %d", PSO_BUILD);
                    set_status(-1, L"The new launcher couldn't start (antivirus?), so this one stays. Nothing else changes.");
                    g_updating = 0; PostMessage(g_wnd, WM_REFRESH, 3, 0); free(b); return 0;
                }
                if (GetFileAttributesW(exe) == INVALID_FILE_ATTRIBUTES) MoveFileExW(old, exe, MOVEFILE_REPLACE_EXISTING);   /* no new file: the old one goes back */
                set_status(-1, L"The launcher was updated. Close it and open it again to use the new one.");
                g_updating = 0; PostMessage(g_wnd, WM_REFRESH, 3, 0); free(b); return 0;
            }
            g_updating = 0; PostMessage(g_wnd, WM_REFRESH, 3, 0);        /* (a folder Windows won't let us write in: stay as we are) */
            free(b); return 0;
        }
        int answered = b != NULL; free(b);
        /* nothing newer (or no answer): look again later, in case the launcher is left open for hours */
        WaitForSingleObject(g_selfupd_evt, (answered || round > 3 ? 30 * 60 : 60) * 1000);   /* or sooner: a new signed list */
    }
}

static int steam_running(void);
static DWORD WINAPI side_worker(LPVOID u) {
    (void)u;
    for (int t = 0; t < 1800 && !steam_running(); t++) Sleep(2000);   /* build 26: Steam's files are read only once Steam runs */
    read_steam_info();
    if (g_steam.ok) {
        void *a = load_image_file(g_steam.avatar_path);
        EnterCriticalSection(&g_imgcs); g_avatar = a; LeaveCriticalSection(&g_imgcs);
    }
    PostMessage(g_wnd, WM_REFRESH, 0, 0);
    fetch_banner();
    return 0;
}

/* ------------------------------------------------------------ main */
int WINAPI wWinMain(HINSTANCE hi, HINSTANCE prev, LPWSTR cmd, int show) {
    (void)prev; (void)cmd;
    /* crisp on scaled displays (125% / 150% ...) */
    HMODULE u32 = GetModuleHandleW(L"user32.dll");
    typedef BOOL (WINAPI *ctx_fn)(HANDLE);
    ctx_fn setctx = (ctx_fn)GetProcAddress(u32, "SetProcessDpiAwarenessContext");
    if (!setctx || !setctx((HANDLE)-4 /* PER_MONITOR_AWARE_V2 */)) SetProcessDPIAware();
    InitializeCriticalSection(&g_cs); InitializeCriticalSection(&g_imgcs); InitializeCriticalSection(&g_selfcs); InitializeCriticalSection(&g_gamecs); g_selfupd_evt = CreateEventW(NULL, FALSE, FALSE, NULL);
    { wchar_t me[MAX_PATH], old[MAX_PATH + 8]; if (GetModuleFileNameW(NULL, me, MAX_PATH)) { swprintf(old, MAX_PATH + 8, L"%ls.old", me); DeleteFileW(old); } }   /* left by an update */
    (void)g_build_tag;
    { ULONG_PTR tok; GpStartupInput gi = { 1, NULL, FALSE, FALSE }; GdiplusStartup(&tok, &gi, NULL); }
    /* folders */
    wchar_t la[MAX_PATH];
    if (!GetEnvironmentVariableW(L"LOCALAPPDATA", la, MAX_PATH)) wcscpy(la, L"C:\\");
    swprintf(g_base, MAX_PATH, L"%ls\\UE4PSO", la); CreateDirectoryW(g_base, NULL);
    swprintf(g_game, MAX_PATH, L"%ls\\Game164", g_base);                /* build 36: 1.6.4's own folder ... */
    swprintf(g_old_game, MAX_PATH, L"%ls\\Game", g_base);               /* ... and where the 2023 game was (unless the settings say another place) */
    { wchar_t p[MAX_PATH * 2]; swprintf(p, MAX_PATH * 2, L"%ls\\" STATE_NAME, g_base);
      g_installed_once = GetFileAttributesW(p) != INVALID_FILE_ATTRIBUTES; }
    { wchar_t ini[MAX_PATH]; GetModuleFileNameW(NULL, ini, MAX_PATH);
      wchar_t *s = wcsrchr(ini, L'\\'); if (s) wcscpy(s + 1, L"PSOLauncher.ini");
      FILE *f = _wfopen(ini, L"r"); char line[200];
      if (f) { while (fgets(line, sizeof line, f)) if (!strncmp(line, "server=", 7)) {
                   line[strcspn(line, "\r\n ")] = 0; MultiByteToWideChar(CP_UTF8, 0, line + 7, -1, g_server, 128); g_from_ini = 1; }
               fclose(f); } }
    {   wchar_t def[MAX_PATH]; wcscpy(def, g_game);
        load_settings();                                                 /* may move g_game to the folder the player chose */
        wchar_t droot[4] = { g_game[0], L':', L'\\', 0 };
        if (_wcsicmp(def, g_game) && GetFileAttributesW(droot) == INVALID_FILE_ATTRIBUTES) {      /* that drive is not there (unplugged?) */
            wchar_t msg[900]; swprintf(msg, 900, L"The game folder is on a drive that isn't connected right now:\n%ls\n\nPlug the drive in and start the launcher again.\n\nOr press Yes to forget that folder and install the game again in the standard place.", g_game);
            if (MessageBoxW(NULL, msg, L"PSO UE4 Launcher", MB_YESNO | MB_DEFBUTTON2 | MB_ICONWARNING) != IDYES) return 0;
            wcscpy(g_game, def); g_installed_once = 0; save_settings();
        }
        if (!_wcsicmp(def, g_game)) CreateDirectoryW(g_game, NULL); }
    CoInitializeEx(NULL, COINIT_APARTMENTTHREADED);
    load_cache();
    { wchar_t bp[MAX_PATH * 2]; swprintf(bp, MAX_PATH * 2, L"%ls\\banner.img", g_base);
      g_banner = load_image_file(bp);                                      /* the server's picture for the picture panel, if it ever sent one ... */
      g_hero_img = load_image_mem(HERO_JPG, sizeof HERO_JPG);              /* ... else the launcher's own (art.h) */
      g_logo = load_image_mem(LOGO_PNG, sizeof LOGO_PNG); }
    g_ses = WinHttpOpen(L"UE4PSOLauncher/2.0", WINHTTP_ACCESS_TYPE_AUTOMATIC_PROXY, NULL, NULL, 0);
    if (!g_ses) g_ses = WinHttpOpen(L"UE4PSOLauncher/2.0", WINHTTP_ACCESS_TYPE_DEFAULT_PROXY, NULL, NULL, 0);
    if (g_ses) { DWORD mc = 16; WinHttpSetOption(g_ses, WINHTTP_OPTION_MAX_CONNS_PER_SERVER, &mc, sizeof mc); }   /* big files come in 6 pieces at once */
    WinHttpSetTimeouts(g_ses, 10000, 10000, 15000, 30000);

    HDC sdc = GetDC(NULL); g_dpi = GetDeviceCaps(sdc, LOGPIXELSY); ReleaseDC(NULL, sdc);
    {   /* the heading font travels inside the exe; if Windows won't take it, everything falls back to Segoe UI */
        DWORD n1 = 0, n2 = 0;
        HANDLE fa = AddFontMemResourceEx((void *)FONT_SG_BOLD, sizeof FONT_SG_BOLD, NULL, &n1), fb = AddFontMemResourceEx((void *)FONT_SG_MEDIUM, sizeof FONT_SG_MEDIUM, NULL, &n2);
        g_fonts_ok = fa && fb && n1 && n2;
        BOOL an = TRUE; if (SystemParametersInfoW(0x1042 /* SPI_GETCLIENTAREAANIMATION */, 0, &an, 0)) g_sys_motion = an != 0;
        g_motion = g_sys_motion && g_anim_pref;      /* "show animations in Windows" off: no opening, still dots */
    }
    make_fonts();
#ifdef PSO_SHOT
    {   /* PSOLauncher --shot <file.bmp> <seconds into the opening, or 9 for the finished window> <state 0-8> <dpi> : draws one picture and exits */
        int argc = 0; wchar_t **argv = CommandLineToArgvW(GetCommandLineW(), &argc);
        if (argv && argc >= 2 && !wcscmp(argv[1], L"--uninstalltest")) return uninstall_selftest();      /* build 34: the uninstall rules, on throw-away folders under %TEMP% */
        if (argv && argc >= 3 && !wcscmp(argv[1], L"--settingstest")) {  /* build 34: reads a settings file the way load_settings does (old "askupdates=" lines, unknown themes): --settingstest <folder with launcher-settings.txt> */
            wcsncpy(g_base, argv[2], MAX_PATH - 1); g_base[MAX_PATH - 1] = 0; wcscpy(g_game, L"(not set)"); wcscpy(g_old_game, L"(not set)"); g_old_asked = 0; g_stay_open = 0; g_anim_pref = 1; g_theme = 0;
            load_settings();
            wprintf(L"read: game164=[%ls] old2023=[%ls] oldasked=%d stayopen=%d animations=%d theme=%hs (%d)\n", g_game, g_old_game, g_old_asked, g_stay_open, g_anim_pref, THEMES[g_theme].id, g_theme);
            if (argc > 3) { g_theme = theme_by_id("sayo"); save_settings(); g_theme = 0; load_settings(); wprintf(L"saved with theme=sayo and read again: theme=%hs\n", THEMES[g_theme].id); }
            return 0;
        }
        if (argv && argc >= 3 && !wcscmp(argv[1], L"--pick")) {          /* test of the folder rules: --pick <folder> */
            g_test_pick = argv[2]; g_state = ST_NEED; g_installed_once = 0; g_total = 4831838208LL; g_done = 0;
            wchar_t before[MAX_PATH]; wcscpy(before, g_game);
            choose_install_dir(NULL);
            wprintf(L"picked [%ls] -> game folder [%ls]%ls reloc=%d\n", argv[2], g_game, wcscmp(before, g_game) ? L"" : L" (unchanged)", g_reloc);
            wcscpy(g_game, L"?"); load_settings(); wprintf(L"  read back from the settings file: [%ls] stayopen=%d animations=%d\n", g_game, g_stay_open, g_anim_pref);
            return 0;
        }
        if (argv && argc >= 3 && !wcscmp(argv[1], L"--shot")) {
            double st = argc > 3 ? _wtof(argv[3]) : 9; int state = argc > 4 ? _wtoi(argv[4]) : ST_READY; if (argc > 5) { g_dpi = _wtoi(argv[5]); make_fonts(); }
            g_shot_t = st; g_intro_on = st < INTRO_END; g_state = state; g_online = state != ST_OFFLINE && state != ST_CONNECTING; g_lobbies = g_online ? 3 : -1; g_players = g_online ? 14 : -1; g_version = 134;
            g_notes = _wcsdup(L"Old UE4 Body option\n- New option in Customization, Body Size: Old UE4 Body\n- It loads instantly in matches and shows on your menu character\n- GK Net Transparency now works for goalkeepers\n- Fixed the old UE4 training bug\n\nIf some customization options don't work it means they weren't a part of the old character model.");
            g_steam.ok = state != ST_CONNECTING; wcscpy(g_steam.name, L"strawZ"); g_steam.minutes = 61234; g_steam.last_played = (long long)_time64(NULL) - 3600;
            if (state == ST_DOWNLOADING) { g_total = 4831838208LL; g_done = 1932735283LL; g_speed = 23.5 * 1048576; wcscpy(g_status, L"Downloading ProSoccerOnline-WindowsNoEditor.pak"); }
            else wcscpy(g_status, state == ST_READY ? L"Up to date \x2022 version 134" : state == ST_NEED ? L"Update available: version 135 (3 files, 1.2 MB)" : state == ST_OFFLINE ? L"The server didn't answer. Check your connection and press Retry." : L"Connecting to the server...");
            const wchar_t *fl = argc > 6 ? argv[6] : L"";      /* u = an update (already installed), m = mouse over the window, s = settings open, o<seconds> = closing, t<0-5> = theme, h<0-5> = mouse on that theme's swatch, a p d = see below */
            g_installed_once = state != ST_NEED || wcschr(fl, L'u') != NULL; g_settings = wcschr(fl, L's') != NULL;
            g_theme = 0; { const wchar_t *tp = wcschr(fl, L't'); if (tp && tp[1] >= L'0' && tp[1] < L'0' + NTHEMES) g_theme = tp[1] - L'0'; }      /* (the preview never takes the theme from the settings file) */
            { const wchar_t *hp = wcschr(fl, L'h'); if (hp && hp[1] >= L'0' && hp[1] < L'0' + NTHEMES) g_hot = HOT_THEME + (hp[1] - L'0'); }
            { const wchar_t *ap = wcschr(fl, L'a'); if (ap) g_amb_t = _wtof(ap + 1); }      /* a<seconds> = where the Sayo skin's hearts and orbits are; p = mouse over the main button, d = it is held down */
            if (wcschr(fl, L'p')) g_hot = HOT_PLAY; if (wcschr(fl, L'd')) g_hot = g_pressed = HOT_PLAY;
            if (state == ST_NEED && !g_installed_once) wcscpy(g_status, L"Ready to install \x2022 version 134 \x2022 212 file(s), 4.50 GB");
            if (wcschr(fl, L'o')) { g_outro_on = 1; g_shot_out = _wtof(wcschr(fl, L'o') + 1); g_intro_on = 0; }
            g_modal = wcschr(fl, L'c') != NULL;
            layout_wh(argc > 8 ? _wtoi(argv[7]) : S(1040), argc > 8 ? _wtoi(argv[8]) : S(640)); dots_setup(); g_mouse.x = S(700); g_mouse.y = S(420); g_mouse_in = wcschr(fl, L'm') != NULL; for (int i = 0; i < 90; i++) dots_step(1.0 / 60);
            BITMAPINFO bi = { { sizeof(BITMAPINFOHEADER), L.W, -L.H, 1, 32, BI_RGB, 0, 0, 0, 0, 0 } }; void *bits = NULL;
            HDC m = CreateCompatibleDC(NULL); HBITMAP bm = CreateDIBSection(m, &bi, DIB_RGB_COLORS, &bits, NULL, 0); SelectObject(m, bm);
            compose(m, (uint32_t *)bits); GdiFlush();
            BITMAPFILEHEADER fh = { 0x4D42, (DWORD)(sizeof fh + sizeof bi.bmiHeader + (DWORD)L.W * L.H * 4), 0, 0, sizeof fh + sizeof bi.bmiHeader };
            FILE *f = _wfopen(argv[2], L"wb"); if (f) { fwrite(&fh, sizeof fh, 1, f); fwrite(&bi.bmiHeader, sizeof bi.bmiHeader, 1, f); fwrite(bits, 4, (size_t)L.W * L.H, f); fclose(f); }
            return 0;
        }
    }
#endif
    WNDCLASSW wc = {0};
    wc.lpfnWndProc = wndproc; wc.hInstance = hi; wc.lpszClassName = L"UE4PSOLauncher";
    {   /* build 32: after a launcher update Windows keeps showing the old launcher's icon for this file (it remembers icons by path) - tell it to look again */
        wchar_t me[MAX_PATH];
        if (wcsstr(GetCommandLineW(), L"--updated") && GetModuleFileNameW(NULL, me, MAX_PATH)) {
            SHChangeNotify(SHCNE_UPDATEITEM, SHCNF_PATHW | SHCNF_FLUSHNOWAIT, me, NULL); SHChangeNotify(SHCNE_ASSOCCHANGED, SHCNF_IDLIST, NULL, NULL); } }
    wc.hCursor = LoadCursor(NULL, IDC_ARROW); wc.hIcon = LoadIcon(hi, MAKEINTRESOURCEW(1));
    if (!wc.hIcon) wc.hIcon = LoadIcon(NULL, IDI_APPLICATION);
    RegisterClassW(&wc);
    int ww = S(1040), wh = S(640);
    RECT wa; SystemParametersInfoW(SPI_GETWORKAREA, 0, &wa, 0);
    if (wh > wa.bottom - wa.top) wh = wa.bottom - wa.top; if (ww > wa.right - wa.left) ww = wa.right - wa.left;
    g_wnd = CreateWindowExW(WS_EX_APPWINDOW, L"UE4PSOLauncher", L"PSO UE4 Launcher",
                            WS_POPUP | WS_THICKFRAME | WS_CAPTION | WS_SYSMENU | WS_MINIMIZEBOX | WS_CLIPCHILDREN,
                            wa.left + (wa.right - wa.left - ww) / 2, wa.top + (wa.bottom - wa.top - wh) / 2, ww, wh, NULL, NULL, hi, NULL);
    /* per-monitor DPI of the monitor the window opened on */
    typedef UINT (WINAPI *dpi_fn)(HWND);
    dpi_fn getdpi = (dpi_fn)GetProcAddress(u32, "GetDpiForWindow");
    if (getdpi) { UINT d = getdpi(g_wnd); if (d && (int)d != g_dpi) { g_dpi = d; make_fonts(); calc_layout(g_wnd); } }
    g_intro0 = now_s(); g_intro_on = g_motion;
    ShowWindow(g_wnd, show); UpdateWindow(g_wnd);
    CloseHandle(CreateThread(NULL, 0, worker, NULL, 0, NULL));
    CloseHandle(CreateThread(NULL, 0, side_worker, NULL, 0, NULL));
    CloseHandle(CreateThread(NULL, 0, selfupd_thread, NULL, 0, NULL));
    MSG msg;
    for (;;) {
        while (PeekMessageW(&msg, NULL, 0, 0, PM_REMOVE)) { if (msg.message == WM_QUIT) return 0; TranslateMessage(&msg); DispatchMessageW(&msg); }
        if (anim_active(g_wnd)) {
            double t0 = now_s(); DwmFlush();                               /* wait for the screen's next refresh: one frame per refresh, evenly spaced */
            if (now_s() - t0 < 0.0015) Sleep(2);                           /* (if Windows didn't wait, don't spin) */
            frame(g_wnd);
        } else { g_frame_last = 0; MsgWaitForMultipleObjects(0, NULL, FALSE, 250, QS_ALLINPUT); }      /* nothing moving: sleep until something happens */
    }
}
