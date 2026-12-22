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
 *
 * build 35: the looks are no longer one arrangement in other colours. Every look is a design of its own - its own
 * arrangement, letters, buttons, signs, surfaces and pictures - drawn by its own routines (one file each: th_*.h),
 * behind one small table of functions (Skin). Sayo stays as it was; "Floodlight" is the new standard look; "Aurora",
 * "Dusk", "Abyss" and "Nebula" take the place of the old colour sets (a saved choice of one of those moves to the
 * look that took its place). Around them: the window is kept in layers, so a frame only redraws what changed; every
 * button has states that glide (under the mouse, pressed, chosen with the keyboard, switched off); Tab, the arrow
 * keys, Enter and Esc work everywhere; content that changes fades over; Settings opens and closes with a movement; a
 * change of look fades over. Nothing of that ever waits: a click acts at once and the movement follows. With Windows'
 * "Animation effects" off, or the launcher's own switch off, everything is simply there.
 * Nothing changed in what the launcher does: the same server, the same signed file list and checks, the same settings
 * file, the same self-update.
 * Build 36 (2026-12-08): PSO UE4 moves to Pro Soccer Online 1.6.4 - one game, no add-on. 1.6.4 goes into a FRESH folder
 * (%LOCALAPPDATA%\UE4PSO\Game164; next to a game folder the player had chosen: "<that folder>164"), from its own owner-signed
 * list (/launcher/manifest4, "sig4", signed text starts "PSO-FILES-164"), with its own records (installed164.txt,
 * files164.cache). Reason: the old launchers never delete files, so the 2023 add-on DLLs and 2023 patch paks would stay in the
 * old folder and the 1.6.4 game would load them. The 2023 folder ("gamedir=" stays in the settings for older launchers) is
 * offered for deletion once 1.6.4 is installed, or when the disk is too full for 1.6.4; "No" is remembered (oldasked=1).
 * Build 37 (2026-12-08): build 35's looks (Floodlight, Aurora, Dusk, Abyss, Nebula, Sayo on the new engine) on top of
 * build 36 (Pro Soccer Online 1.6.4 in its own folder, its own signed list). Nothing else changed.
 * Build 40 (2026-12-13): ONE game pak, updates are small downloads, like the original game. A file with "pc": 1 in the list has a
 * piece list on Cloudflare ("<sha1>.pc"); pieces the player already has are copied from his own paks, only the rest is downloaded.
 * The old add-on paks (ProSoccerOnline-WindowsNoEditor_*.pak) that the signed list no longer names are removed afterwards. */
#define PSO_BUILD 50          /* launcher build number (the self-update compares it) */
#ifndef UNICODE
#define UNICODE          /* (the build command also passes -DUNICODE) */
#endif
#define _UNICODE
#include <winsock2.h>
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
#include <immintrin.h>
#include <cpuid.h>
#define COBJMACROS
#include <d3d11.h>
#include <dxgi1_2.h>
#include <d2d1.h>
#include <dwrite_3.h>
static int g_gpu, g_gg_recreate;                 /* build 46g: the loader look drawn by the graphics card (gpu_glass.h, gpu_scene.h) */
static void gg_minimize(HWND h);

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
static int g_open_on; static wchar_t g_open_id[40]; static _Thread_local int t_open;   /* build 46g: "Playing now" = the server's count of launchers whose game is open */
#define INM_LBL (g_open_on ? L"Playing now" : L"In matches")
static volatile int g_eu = -1;                 /* build 46: the EU servers up (1) / down (0) if the server info says so; -1 = it doesn't (the hours decide) */
static volatile LONG g_play_after, g_repair;   /* build 46: start the game when the update is done; look at every file again (Repair) */
static wchar_t *g_notes;
static volatile LONGLONG g_done, g_total;
static volatile int g_installed_once;
static HWND g_wnd;
static wchar_t g_server[128] = DEFAULT_SERVER, g_base[MAX_PATH], g_game[MAX_PATH];
#define BACKUP_SERVER L"zz9ix4q4xh.execute-api.us-east-1.amazonaws.com"   /* build 46g: last-resort backup way in (AWS, not Cloudflare) for players blocked from the start; a "backup" from /launcher/info (saved as backup=) wins */
static volatile int g_onbk;                    /* build 46g: this run talks to the backup way in (answers of at most 10 MB / 30 s: files come in 8 MB pieces) */
static wchar_t g_backup[128] = BACKUP_SERVER, g_primary[128];   /* g_backup: also learned from /launcher/info "backup" and kept as backup= */
static int host_ok(const wchar_t *h) { int dot = 0; if (!h || !*h || wcslen(h) > 120) return 0;
    for (; *h; h++) { if (*h > 127 || !(iswalnum(*h) || *h == L'.' || *h == L'-')) return 0; if (*h == L'.') dot = 1; } return dot; }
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
static volatile LONG g_dx11;  /* DX12 until a player explicitly selects DX11 */
static const wchar_t *const dx_names[2] = { L"DX11", L"DX12" };
static int dx_index(void) { return g_dx11 ? 0 : 1; }
static int g_stay_open;               /* 1 = the launcher stays on screen while the game runs (0 = it hides and comes back afterwards) */
static int g_anim_pref = 1;           /* 1 = opening, closing and the moving background */
/* Local dual-client build. Never rewrite the public launcher's wallpaper or game folder to select a client. */
static volatile LONG g_ph;
/* Temporary edition availability. Restore 0 to use both clients and the previous preference. */
#define PH_ORIGINAL_PAUSED 1
static int ph_blocked(int edition) { return PH_ORIGINAL_PAUSED && !edition; }

static volatile LONG ph_busy;
static void ph_pref(int save) {
    if (PH_ORIGINAL_PAUSED) {
        if (!save) g_ph=0;
        return; /* Always show the selector first. Leave the saved choice intact. */
    }
    wchar_t path[MAX_PATH*2];
    swprintf(path, MAX_PATH*2, L"%ls\\phoenix-choice.txt", g_base);
    FILE *f = _wfopen(path, save ? L"wb" : L"rb");
    if (!save) g_ph = f && fgetc(f)=='1';
    else if (f) fputc(g_ph?'1':'0',f);
    if (f) fclose(f);
}
static int g_theme;                   /* build 34: which look (index into THEMES, 0 = Classic) */
static int g_sys_motion = 1;          /* Windows' own "show animations" switch */
static volatile int g_updating;       /* a newer launcher is being put in place: nothing else may start */
static volatile int g_ui_busy;        /* a Windows dialog of ours is open (folder choice) */

/* build 46c: the launcher's words in Turkish. The English text is the key, so a word that has no Turkish here just stays
   English. g_lang: 0 English (the standard), 1 Turkish; the player picks it in Settings ("lang=" in the settings file). */
static int g_lang;
static const wchar_t *const LANG_TR[][2] = {
    { L"it isn't a plain folder on one of this PC's drives", L"bu bilgisayarın sürücülerinden birinde normal bir klasör değil" },
    { L"its path can't be used", L"yolu kullanılamıyor" },
    { L"it is a whole drive", L"bir sürücünün tamamı" },
    { L"it is, or holds, a folder of Windows or of your user account (%ls)", L"Windows'un veya kullanıcı hesabının bir klasörü ya da onu içeriyor (%ls)" },
    { L"it is, or holds, one of your own folders (%ls)", L"kendi klasörlerinden biri ya da onu içeriyor (%ls)" },
    { L"it is inside the Windows folder", L"Windows klasörünün içinde" },
    { L"the launcher's own settings are kept in it", L"başlatıcının kendi ayarları içinde duruyor" },
    { L"Can't make a secure connection to the server (its certificate couldn't be verified). Nothing is downloaded until it can. Press Retry.", L"Sunucuyla güvenli bağlantı kurulamıyor (sertifikası doğrulanamadı). Bağlantı kurulana kadar hiçbir şey indirilmez. Tekrar Dene'ye bas." },
    { L"Your antivirus, firewall or internet provider is blocking the PSO UE4 server. Allow PSOLauncher.exe in your antivirus and firewall, then press Retry. (error %lu)", L"Antivirüsün, güvenlik duvarın veya internet sağlayıcın PSO UE4 sunucusunu engelliyor. Antivirüste ve güvenlik duvarında PSOLauncher.exe'ye izin ver, sonra Tekrar Dene'ye bas. (hata %lu)" },
    { L"Your antivirus or firewall is blocking the launcher. Allow PSOLauncher.exe in it, then press Retry. (error %lu)", L"Antivirüsün veya güvenlik duvarın başlatıcıyı engelliyor. PSOLauncher.exe'ye izin ver, sonra Tekrar Dene'ye bas. (hata %lu)" },
    { L"No internet connection. Check your connection, then press Retry.", L"İnternet bağlantısı yok. Bağlantını kontrol et, sonra Tekrar Dene'ye bas." },
    { L"The PSO UE4 server answered with an error (%lu). This is not your internet connection. Press Retry in a minute.", L"PSO UE4 sunucusu bir hatayla yanıt verdi (%lu). Sorun senin internetinde değil. Bir dakika sonra Tekrar Dene'ye bas." },
    { L"The server isn't set up for Pro Soccer Online 1.6.4 yet. Retrying automatically...", L"Sunucu henüz Pro Soccer Online 1.6.4 için hazır değil. Otomatik olarak tekrar deneniyor..." },
    { L"The server sent an unexpected answer. Press Retry.", L"Sunucu beklenmeyen bir yanıt gönderdi. Tekrar Dene'ye bas." },
    { L"This update isn't approved by strawZ yet, so it isn't downloaded (that keeps your PC safe). Trying again in a minute...", L"Bu güncelleme henüz strawZ tarafından onaylanmadı, bu yüzden indirilmiyor (bu, bilgisayarını güvende tutar). Bir dakika sonra tekrar denenecek..." },
    { L"Not enough disk space: %.1f GB free space needed. Free some space and press Retry.", L"Yeterli disk alanı yok: %.1f GB boş alan gerekiyor. Biraz yer aç ve Tekrar Dene'ye bas." },
    { L"Download interrupted. Press Retry to continue where it stopped.", L"İndirme yarıda kesildi. Kaldığı yerden devam etmek için Tekrar Dene'ye bas." },
    { L"Checking game files%ls... %d%%%ls\n%ls", L"Oyun dosyaları kontrol ediliyor%ls... %%%d%ls\n%ls" },
    { L"Checking game files%ls...", L"Oyun dosyaları kontrol ediliyor%ls..." },
    { L"Checking game files...", L"Oyun dosyaları kontrol ediliyor..." },
    { L"Checking your connection...", L"Bağlantın kontrol ediliyor..." },
    { L"Connecting to the server...", L"Sunucuya bağlanılıyor..." },
    { L"Downloading %d files", L"%d dosya indiriliyor" },
    { L"Downloading %ls", L"%ls indiriliyor" },
    { L"Downloading...", L"İndiriliyor..." },
    { L"Launcher update found \x2022 build %d to build %d \x2022 restarting...", L"Başlatıcı güncellemesi bulundu \x2022 yapı %d, yeni yapı %d \x2022 yeniden başlatılıyor..." },
    { L"Looking for updates...", L"Güncellemeler aranıyor..." },
    { L"Pro Soccer Online is running. Have fun!", L"Pro Soccer Online çalışıyor. İyi eğlenceler!" },
    { L"Repair: checking every game file...", L"Onarım: her oyun dosyası kontrol ediliyor..." },
    { L"The game was uninstalled. Looking at the server...", L"Oyun kaldırıldı. Sunucuya bakılıyor..." },
    { L"The game was uninstalled. Press Retry to look at the server again.", L"Oyun kaldırıldı. Sunucuya tekrar bakmak için Tekrar Dene'ye bas." },
    { L"The launcher was updated. Close it and open it again to use the new one.", L"Başlatıcı güncellendi. Yenisini kullanmak için kapatıp tekrar aç." },
    { L"The new launcher couldn't start (antivirus?), so this one stays. Nothing else changes.", L"Yeni başlatıcı açılamadı (antivirüs?), bu yüzden bu sürüm kalıyor. Başka hiçbir şey değişmez." },
    { L"The server is preparing the game files (the first start after an update can take a few minutes). Retrying automatically...", L"Sunucu oyun dosyalarını hazırlıyor (güncellemeden sonraki ilk açılış birkaç dakika sürebilir). Otomatik olarak tekrar deneniyor..." },
    { L"Up to date \x2022 version %d", L"Güncel \x2022 sürüm %d" },
    { L"Your antivirus removed the new launcher, so this one stays. Nothing else changes.", L"Antivirüsün yeni başlatıcıyı sildi, bu yüzden bu sürüm kalıyor. Başka hiçbir şey değişmez." },
    { L"Update available \x2022 version %d \x2022 %d file(s), %.1f MB", L"Güncelleme var \x2022 sürüm %d \x2022 %d dosya, %.1f MB" },
    { L"Ready to install \x2022 version %d \x2022 %d file(s), %.2f GB", L"Kuruluma hazır \x2022 sürüm %d \x2022 %d dosya, %.2f GB" },
    { L" - less than 1 min left", L" - 1 dakikadan az kaldı" },
    { L" - about %d min left", L" - yaklaşık %d dakika kaldı" },
    { L"First check after an update - don't close the launcher.", L"Güncellemeden sonraki ilk kontrol - başlatıcıyı kapatma." },
    { L"Don't close the launcher.", L"Başlatıcıyı kapatma." },
    { L" (1 of 2)", L" (1/2)" },
    { L" (2 of 2)", L" (2/2)" },
    { L"CONNECTING", L"BAĞLANIYOR" },
    { L"CHECKING", L"KONTROL" },
    { L"UPDATE", L"GÜNCELLE" },
    { L"INSTALL", L"KUR" },
    { L"DOWNLOADING", L"İNDİRİLİYOR" },
    { L"PLAY", L"OYNA" },
    { L"RUNNING", L"ÇALIŞIYOR" },
    { L"WAITING", L"BEKLENİYOR" },
    { L"RETRY", L"TEKRAR DENE" },
    { L"GAME STARTS AFTER THE UPDATE", L"OYUN GÜNCELLEMEDEN SONRA AÇILACAK" },
    { L"PLAY WHEN READY", L"HAZIR OLUNCA OYNA" },
    { L"%.1f MB/s  \x2022  %d sec left", L"%.1f MB/sn  \x2022  %d sn kaldı" },
    { L"%.1f MB/s  \x2022  %d min left", L"%.1f MB/sn  \x2022  %d dk kaldı" },
    { L"Paused", L"Duraklatıldı" },
    { L"Some files were in use and are still there. Close what uses them, then press Uninstall again.", L"Bazı dosyalar kullanımdaydı ve hâlâ orada. Onları kullananı kapat, sonra tekrar Kaldır'a bas." },
    { L"Deletes the game files from this PC. Your launcher settings stay.", L"Oyun dosyalarını bu bilgisayardan siler. Başlatıcı ayarların kalır." },
    { L"The game isn't installed on this PC.", L"Oyun bu bilgisayarda kurulu değil." },
    { L"Not while the game is running or its files are being checked or downloaded.", L"Oyun çalışırken ya da dosyaları kontrol edilirken veya indirilirken olmaz." },
    { L"Launcher build %d  \x2022  Updates approved by strawZ  \x2022  key %ls", L"Başlatıcı yapısı %d  \x2022  Güncellemeleri strawZ onaylar  \x2022  anahtar %ls" },
    { L"Keep the launcher open while playing", L"Oynarken başlatıcı açık kalsın" },
    { L"Animations", L"Animasyonlar" },
    { L"Off: the launcher hides when the game starts and comes back when you close the game.", L"Kapalı: oyun açılınca başlatıcı gizlenir, oyunu kapatınca geri gelir." },
    { L"The opening and closing, and everything that moves in the window.", L"Açılış, kapanış ve pencerede hareket eden her şey." },
    { L"Today", L"Bugün" },
    { L"Yesterday", L"Dün" },
    { L"Never", L"Hiç" },
    { L"Windows on this PC can't find the PSO UE4 server. That is a DNS problem, usually the internet provider's.\n\nThe launcher got around it, but the game can't.\n\nSet this PC's DNS to Cloudflare (1.1.1.1) so the game can connect? Windows will ask for permission once.\n\nYou can undo it at any time: Windows Settings > Network & internet > your connection > DNS server assignment > Automatic.", L"Bu bilgisayardaki Windows PSO UE4 sunucusunu bulamıyor. Bu bir DNS sorunu, genelde internet sağlayıcısından kaynaklanır.\n\nBaşlatıcı bunu aştı ama oyun aşamaz.\n\nOyunun bağlanabilmesi için bu bilgisayarın DNS'i Cloudflare (1.1.1.1) olarak ayarlansın mı? Windows bir kez izin isteyecek.\n\nBunu istediğin zaman geri alabilirsin: Windows Ayarları > Ağ ve internet > bağlantın > DNS sunucusu ataması > Otomatik." },
    { L"The launcher couldn't fix the DNS by itself.\n\nYou can set it by hand: Windows Settings > Network & internet > your connection > DNS server assignment > Manual > IPv4 > 1.1.1.1", L"Başlatıcı DNS'i kendisi düzeltemedi.\n\nElle ayarlayabilirsin: Windows Ayarları > Ağ ve internet > bağlantın > DNS sunucusu ataması > El ile > IPv4 > 1.1.1.1" },
    { L"Steam isn't running.\n\nYes  -  open Steam (then press Play again when it's ready)\nNo  -  play without Steam (Mac or Linux without Steam: GameHub, CrossOver, Wine)", L"Steam çalışmıyor.\n\nEvet (Yes)  -  Steam'i aç (hazır olunca tekrar Oyna'ya bas)\nHayır (No)  -  Steam olmadan oyna (Steam'siz Mac veya Linux: GameHub, CrossOver, Wine)" },
    { L"Could not start the game. Restart the launcher to repair the files.", L"Oyun başlatılamadı. Dosyaları onarmak için başlatıcıyı yeniden başlat." },
    { L"Pro Soccer Online is running.\n\nClose the game first, then uninstall.", L"Pro Soccer Online çalışıyor.\n\nÖnce oyunu kapat, sonra kaldır." },
    { L"The launcher is busy with the game files right now (checking, downloading or updating).\n\nTry again when it has finished.", L"Başlatıcı şu an oyun dosyalarıyla meşgul (kontrol, indirme veya güncelleme).\n\nBitince tekrar dene." },
    { L"The launcher is busy with the game files right now.\n\nTry again in a moment.", L"Başlatıcı şu an oyun dosyalarıyla meşgul.\n\nBiraz sonra tekrar dene." },
    { L"there is no ProSoccerOnline.exe in it, so it doesn't look like the game this launcher installed", L"içinde ProSoccerOnline.exe yok, yani bu başlatıcının kurduğu oyuna benzemiyor" },
    { L"the launcher has no list of the game's files right now", L"başlatıcının şu an oyunun dosya listesi yok" },
    { L"The launcher won't delete anything in this folder:\n\n%ls\n\nWhy: %ls.\n\nNothing was changed. If you want the game gone, delete its files there yourself.", L"Başlatıcı bu klasörde hiçbir şey silmeyecek:\n\n%ls\n\nNeden: %ls.\n\nHiçbir şey değiştirilmedi. Oyunun gitmesini istiyorsan dosyalarını oradan kendin sil." },
    { L"Uninstall Pro Soccer Online?\n\nThis deletes the game files (%ls%ls) from this folder:\n\n%ls\n\nAnything else in that folder is left alone. The launcher and your settings stay.\nTo play again, the game has to be downloaded again. This can't be undone.", L"Pro Soccer Online kaldırılsın mı?\n\nBu, oyun dosyalarını (%ls%ls) şu klasörden siler:\n\n%ls\n\nO klasördeki diğer her şeye dokunulmaz. Başlatıcı ve ayarların kalır.\nTekrar oynamak için oyunun yeniden indirilmesi gerekir. Bu geri alınamaz." },
    { L", several GB", L", birkaç GB" },
    { L"The game or the launcher started working with the game files in the meantime, so nothing was deleted.\n\nTry again when it has finished.", L"Bu arada oyun veya başlatıcı oyun dosyalarıyla çalışmaya başladı, bu yüzden hiçbir şey silinmedi.\n\nBitince tekrar dene." },
    { L"Nothing was deleted in\n\n%ls\n\nWhy: %ls.", L"Şurada hiçbir şey silinmedi:\n\n%ls\n\nNeden: %ls." },
    { L"Most of the game was deleted, but %d file(s) or folder(s) are in use by another program and are still in\n\n%ls\n\nClose what uses them and press Uninstall again (or delete them yourself).", L"Oyunun çoğu silindi ama %d dosya veya klasör başka bir program tarafından kullanılıyor ve hâlâ şurada:\n\n%ls\n\nOnları kullananı kapatıp tekrar Kaldır'a bas (ya da kendin sil)." },
    { L"The game was uninstalled. This folder is gone:\n\n%ls\n\nYour launcher settings are kept. Press Install whenever you want the game back.", L"Oyun kaldırıldı. Bu klasör silindi:\n\n%ls\n\nBaşlatıcı ayarların duruyor. Oyunu geri istediğinde Kur'a bas." },
    { L"The game was uninstalled.\n\nThe folder\n\n%ls\n\nstill holds other things that aren't the game's: they were left alone.\n\nYour launcher settings are kept. Press Install whenever you want the game back.", L"Oyun kaldırıldı.\n\n%ls\n\nklasöründe oyuna ait olmayan başka şeyler var: onlara dokunulmadı.\n\nBaşlatıcı ayarların duruyor. Oyunu geri istediğinde Kur'a bas." },
    { L"There isn't enough free space for Pro Soccer Online 1.6.4.\n\nThe old PSO UE4 version (2023) is still installed in\n\n%ls\n\nand takes several GB. The launcher doesn't use it any more. Delete it now to make room?\n\nOnly the old game's files go (ProSoccerOnline.exe, ProSoccerOnline, Engine). Anything else in that folder is left alone. This can't be undone.", L"Pro Soccer Online 1.6.4 için yeterli boş alan yok.\n\nEski PSO UE4 sürümü (2023) hâlâ şurada kurulu:\n\n%ls\n\nve birkaç GB yer kaplıyor. Başlatıcı artık onu kullanmıyor. Yer açmak için şimdi silinsin mi?\n\nSadece eski oyunun dosyaları gider (ProSoccerOnline.exe, ProSoccerOnline, Engine). O klasördeki diğer her şeye dokunulmaz. Bu geri alınamaz." },
    { L"Pro Soccer Online 1.6.4 is installed.\n\nThe old PSO UE4 version (2023) is still in\n\n%ls\n\nThe launcher doesn't use it any more. Delete it to free several GB?\n\nOnly the old game's files go (ProSoccerOnline.exe, ProSoccerOnline, Engine). Anything else in that folder is left alone. This can't be undone.", L"Pro Soccer Online 1.6.4 kurulu.\n\nEski PSO UE4 sürümü (2023) hâlâ şurada:\n\n%ls\n\nBaşlatıcı artık onu kullanmıyor. Birkaç GB yer açmak için silinsin mi?\n\nSadece eski oyunun dosyaları gider (ProSoccerOnline.exe, ProSoccerOnline, Engine). O klasördeki diğer her şeye dokunulmaz. Bu geri alınamaz." },
    { L"Pro Soccer Online is running, so nothing was deleted.\n\nClose the game; the launcher will ask again next time it starts.", L"Pro Soccer Online çalışıyor, bu yüzden hiçbir şey silinmedi.\n\nOyunu kapat; başlatıcı bir sonraki açılışta tekrar soracak." },
    { L"Most of the old version was deleted, but %d file(s) or folder(s) are in use by another program and are still in\n\n%ls\n\nYou can delete them yourself.", L"Eski sürümün çoğu silindi ama %d dosya veya klasör başka bir program tarafından kullanılıyor ve hâlâ şurada:\n\n%ls\n\nOnları kendin silebilirsin." },
    { L"The old version was deleted. This folder is gone:\n\n%ls%ls", L"Eski sürüm silindi. Bu klasör silindi:\n\n%ls%ls" },
    { L"The old version was deleted.\n\nThe folder\n\n%ls\n\nstill holds other things that aren't the game's: they were left alone.%ls", L"Eski sürüm silindi.\n\n%ls\n\nklasöründe oyuna ait olmayan başka şeyler var: onlara dokunulmadı.%ls" },
    { L"\n\nThe launcher tries the 1.6.4 install again now.", L"\n\nBaşlatıcı şimdi 1.6.4 kurulumunu tekrar deniyor." },
    { L"Please pick a folder on one of this PC's drives (C:, D: ...), not a network place.", L"Lütfen bu bilgisayarın sürücülerinden birinde (C:, D: ...) bir klasör seç, ağ konumu değil." },
    { L"That folder holds the old PSO UE4 version (2023), or lies inside it.\n\nPro Soccer Online 1.6.4 needs a folder of its own: please pick another place.", L"Bu klasör eski PSO UE4 sürümünü (2023) içeriyor ya da onun içinde.\n\nPro Soccer Online 1.6.4'ün kendine ait bir klasöre ihtiyacı var: lütfen başka bir yer seç." },
    { L"That folder's path is too long for the game. Please pick a place with a shorter path.", L"Bu klasörün yolu oyun için çok uzun. Lütfen daha kısa yollu bir yer seç." },
    { L"Windows doesn't let the launcher save files in\n%ls\n\nPick another folder (for example one inside Documents, or on another drive).", L"Windows başlatıcının şuraya dosya kaydetmesine izin vermiyor:\n%ls\n\nBaşka bir klasör seç (örneğin Belgeler içinde ya da başka bir sürücüde)." },
    { L"Drive %lc: has %.1f GB free and the game needs about %.1f GB.\n\nUse this folder anyway?", L"%lc: sürücüsünde %.1f GB boş alan var ve oyun yaklaşık %.1f GB istiyor.\n\nYine de bu klasör kullanılsın mı?" },
    { L"The game folder is on a drive that isn't connected right now:\n%ls\n\nPlug the drive in and start the launcher again.\n\nOr press Yes to forget that folder and install the game again in the standard place.", L"Oyun klasörü şu an bağlı olmayan bir sürücüde:\n%ls\n\nSürücüyü tak ve başlatıcıyı tekrar aç.\n\nYa da o klasörü unutup oyunu standart yere yeniden kurmak için Evet'e (Yes) bas." },
    { L"Play", L"Oyna" },
    { L"Patch notes", L"Yama notları" },
    { L"Servers", L"Sunucular" },
    { L"Settings", L"Ayarlar" },
    { L"LAUNCHER", L"BAŞLATICI" },
    { L"Online", L"Çevrimiçi" },
    { L"Playing PSO", L"PSO oynuyor" },
    { L"Not running", L"Çalışmıyor" },
    { L"JOIN A DISCORD", L"BİR DISCORD'A KATIL" },
    { L"Official community", L"Resmi topluluk" },
    { L"League community", L"Lig topluluğu" },
    { L"EU  \x2022  MILAN", L"AB  \x2022  MİLANO" },
    { L"NA  \x2022  VIRGINIA", L"NA  \x2022  VİRJİNYA" },
    { L"UP", L"AÇIK" },
    { L"OFF", L"KAPALI" },
    { L"until it closes", L"kapanışa kalan" },
    { L"until it opens", L"açılışa kalan" },
    { L"Open %ls to %ls your time", L"Senin saatinle %ls - %ls arası açık" },
    { L"Not answering right now", L"Şu an yanıt vermiyor" },
    { L"Open now, outside its usual hours", L"Şu an açık, normal saatleri dışında" },
    { L"ONLINE NOW", L"ŞU AN ÇEVRİMİÇİ" },
    { L"Lobbies", L"Lobi" },
    { L"In matches", L"Maçta" },
    { L"Playing now", L"Oyunda" },
    { L"Server online", L"Sunucu çevrimiçi" },
    { L"Connecting...", L"Bağlanıyor..." },
    { L"Server offline", L"Sunucu çevrimdışı" },
    { L"FRIENDS IN PSO", L"PSO'DAKİ ARKADAŞLAR" },
    { L"FRIENDS IN PSO  \x2022  %d", L"PSO'DAKİ ARKADAŞLAR  \x2022  %d" },
    { L"Open Steam to see your friends", L"Arkadaşlarını görmek için Steam'i aç" },
    { L"Install the game to see your friends", L"Arkadaşlarını görmek için oyunu kur" },
    { L"Looking...", L"Bakılıyor..." },
    { L"Your friends show here when the game is closed", L"Oyun kapanınca arkadaşların burada görünür" },
    { L"None of your friends are playing right now", L"Şu an oynayan arkadaşın yok" },
    { L"Playing PSO now", L"Şu an PSO oynuyor" },
    { L"+%d more", L"+%d kişi" },
    { L"YOU", L"SEN" },
    { L"Last played", L"Son oynama" },
    { L"Play time", L"Oynama süresi" },
    { L"LATEST UPDATE", L"SON GÜNCELLEME" },
    { L"Today", L"Bugün" },
    { L"Launcher", L"Başlatıcı" },
    { L"No patch notes yet", L"Henüz yama notu yok" },
    { L"Installs to %ls  \x2022  %.0f GB free", L"Kurulum yeri: %ls  \x2022  %.0f GB boş" },
    { L"Installs to %ls", L"Kurulum yeri: %ls" },
    { L"Change", L"Değiştir" },
    { L"Game 1.6.4  \x2022  version %d", L"Oyun 1.6.4  \x2022  sürüm %d" },
    { L"WHAT'S NEW IN PSO UE4", L"PSO UE4'TE YENİLER" },
    { L"Version %d", L"Sürüm %d" },
    { L"Loading...", L"Yükleniyor..." },
    { L"They show up here with the next update.", L"Bir sonraki güncellemeyle burada görünür." },
    { L"Can't reach the server", L"Sunucuya ulaşılamıyor" },
    { L"Open all day", L"Tüm gün açık" },
    { L"Lobbies open", L"Açık lobi" },
    { L"Game files", L"Oyun dosyaları" },
    { L"GENERAL", L"GENEL" },
    { L"GAME FILES", L"OYUN DOSYALARI" },
    { L"Language", L"Dil" },
    { L"Graphics API", L"Grafik API'si" },
    { L"Applies the next time you start Phoenix", L"Phoenix bir sonraki açılışta bu ayarı kullanır" },
    { L"The launcher's language", L"Başlatıcının dili" },
    { L"Game folder", L"Oyun klasörü" },
    { L"Open", L"Aç" },
    { L"Repair game files", L"Oyun dosyalarını onar" },
    { L"Checks every game file and downloads what's wrong. Takes a few minutes.", L"Her oyun dosyasını kontrol eder, bozuk olanları indirir. Birkaç dakika sürer." },
    { L"When the game is up to date and closed.", L"Oyun güncel ve kapalıyken." },
    { L"Repair", L"Onar" },
    { L"Uninstall the game", L"Oyunu kaldır" },
    { L"Uninstall", L"Kaldır" },
    { L"Pro Soccer Online 1.6.4", L"Pro Soccer Online 1.6.4" },
    { L"What changed in each update", L"Her güncellemede neler değişti" },
    { L"EU and NA, in your own time", L"AB ve NA, kendi saatinle" },
    { L"How the launcher behaves", L"Başlatıcının davranışı" },
    { L"Online all day", L"Tüm gün çevrimiçi" },
    { L"General", L"Genel" },
    { L"Glass", L"Cam" },
    { L"Wallpaper", L"Duvar kağıdı" },
    { L"WALLPAPER", L"DUVAR KAĞIDI" },
    { L"Sunset", L"Gün batımı" },
    { L"Pitch", L"Saha" },
    { L"Graphite", L"Grafit" },
    { L"STYLES", L"STİLLER" },
    { L"GLASS", L"CAM" },
    { L"Reset", L"Sıfırla" },
    { L"Calibrated", L"Dengeli" },
    { L"Optical", L"Optik" },
    { L"Frosted", L"Buzlu" },
    { L"Smoked", L"Füme" },
    { L"Lagoon", L"Lagün" },
    { L"Blush", L"Pudra" },
    { L"Frost", L"Buzlanma" },
    { L"Refraction", L"Kırılma" },
    { L"Highlights", L"Parlaklık" },
    { L"See-through", L"Saydamlık" },
    { L"Tint", L"Renk tonu" },
    { L"Tint strength", L"Ton gücü" },
    { L"Light follows the mouse", L"Işık fareyi izler" },
    { L"Clear", L"Şeffaf" },
    { L"Azure", L"Gök mavisi" },
    { L"Violet", L"Mor" },
    { L"Mint", L"Nane" },
    { L"Smoke", L"Duman" },
    { L"Rose", L"Gül" },
    { L"Amber", L"Kehribar" },
    { L"Ocean", L"Okyanus" },
    { L"Optical clear", L"Optik şeffaf" },
    { L"Clear glass", L"Şeffaf cam" },
    { L"Soft frost", L"Hafif buzlu" },
    { L"Deep frost", L"Yoğun buzlu" },
    { L"How much the rim bends what's behind", L"Kenarın arkadakini ne kadar büktüğü" },
    { L"Light along the glass edges", L"Cam kenarlarındaki ışık" },
    { L"How much of your desktop shows through", L"Masaüstünün ne kadarının göründüğü" },
    { L"How much colour fills the glass", L"Camı ne kadar renk dolduruyor" },
    { L"Pick a colour first", L"Önce bir renk seç" },
    { L"A glint runs along the edge under the pointer", L"İmlecin altındaki kenarda bir parıltı gezer" },
    { L"In PSO now", L"Şu an PSO’da" },
    { L"Online  \x2022  %d h", L"Çevrimiçi  \x2022  %d sa" },
    { L"Opens the PSO UE4 Discord in your browser", L"PSO UE4 Discord'u tarayıcında açılır" },
    { L"Opens the Ballers League Discord in your browser", L"Ballers League Discord'u tarayıcında açılır" },
    { L"Opens the game folder", L"Oyun klasörü açılır" },
    { L"Repair starts checking every game file", L"Onarım her oyun dosyasını kontrol etmeye başlar" },
    { L"psoac.dll missing after repair. Check protection history.", L"Onarım sonrası psoac.dll eksik. Koruma geçmişine bak." },
    { L"psoac.dll access error (%lu). Check protection history.", L"psoac.dll erişim hatası (%lu). Koruma geçmişine bak." },
    { L"psoac.dll failed verification. Press Retry.", L"psoac.dll doğrulanamadı. Tekrar Dene'ye bas." },
    { L"psoac.dll download failed. Press Retry.", L"psoac.dll indirilemedi. Tekrar Dene'ye bas." },
    { L"psoac.dll is in use (%lu). Close the game and retry.", L"psoac.dll kullanımda (%lu). Oyunu kapatıp tekrar dene." },
    { L"psoac.dll needs disk space. Free space and retry.", L"psoac.dll için diskte yer açıp tekrar dene." },
    { L"Checking psoac.dll...", L"psoac.dll kontrol ediliyor..." }
};
static const wchar_t *TR(const wchar_t *s) {
    if (!g_lang || !s || !*s) return s;
    for (unsigned i = 0; i < sizeof LANG_TR / sizeof *LANG_TR; i++) if (!wcscmp(LANG_TR[i][0], s)) return LANG_TR[i][1];
    return s;
}
static void set_status(int st, const wchar_t *fmt, ...) {
    fmt = TR(fmt);
    EnterCriticalSection(&g_cs);
    if (st >= 0) g_state = st;
    if (fmt) { va_list ap; va_start(ap, fmt); _vsnwprintf(g_status, 255, fmt, ap); va_end(ap); g_status[255] = 0; }
    LeaveCriticalSection(&g_cs);
    PostMessage(g_wnd, WM_REFRESH, 3, 0);      /* 3 = state / status line */
}

/* build 44: how far a long look at the game files is and about how long it still takes (from the speed so far; from = where this run began) */
static const wchar_t *g_ckstep = L"";
static void check_show(LONGLONG done, LONGLONG total, LONGLONG from, ULONGLONG t0) {
    static ULONGLONG last; ULONGLONG now = GetTickCount64(); wchar_t left[64] = L"";
    if (total <= 0 || (now - last < 500 && done < total)) return;
    last = now;
    if (now - t0 >= 3000 && done > from) { double s = (double)(total - done) * (double)(now - t0) / 1000.0 / (double)(done - from);
        if (s < 60) swprintf(left, 64, L"%ls", TR(L" - less than 1 min left")); else swprintf(left, 64, TR(L" - about %d min left"), (int)(s / 60 + 0.5)); }
    set_status(-1, L"Checking game files%ls... %d%%%ls\n%ls", TR(g_ckstep), (int)(done * 100 / total), left,
        TR(g_installed_once ? L"First check after an update - don't close the launcher." : L"Don't close the launcher."));
#ifdef PSO_SHOT
    if (!g_wnd) wprintf(L"  [%ls]\n", g_status);
#endif
}

/* ------------------------------------------------------------ HTTP (HTTPS, certificate checked by Windows) */
static HINTERNET g_ses; static int g_from_ini;
static volatile DWORD g_net_err;                 /* last connection error (ERROR_WINHTTP_SECURE_FAILURE etc.) */
static int tls_error(DWORD e) { return e == 12175 /* SECURE_FAILURE */ || e == 12037 || e == 12038 || e == 12044 || e == 12045 || e == 12169 || e == 12179 || e == 12157; }
/* build 40: when Windows can't look a server name up (a provider's broken DNS), the address comes from a DNS-over-HTTPS lookup instead.
   The name is still sent and its certificate is still checked by Windows - only the lookup is replaced. */
static int g_dnsfix;                                           /* 1 = connect to the looked-up addresses below */
static struct { wchar_t host[128], ip[48]; } g_dns[4];
static int doh_lookup(const wchar_t *host, wchar_t *ip);
static void dns_fix(HINTERNET r, const wchar_t *host) {
    if (!g_dnsfix) return;
    int i; for (i = 0; i < 4 && g_dns[i].host[0]; i++) if (!_wcsicmp(g_dns[i].host, host)) break;
    if (i == 4) return;
    if (!g_dns[i].host[0]) { wchar_t ip[48]; doh_lookup(host, ip); lstrcpynW(g_dns[i].ip, ip, 48); lstrcpynW(g_dns[i].host, host, 128); }
    if (g_dns[i].ip[0]) WinHttpSetOption(r, 165 /* WINHTTP_OPTION_RESOLUTION_HOSTNAME */, g_dns[i].ip, (DWORD)((wcslen(g_dns[i].ip) + 1) * sizeof(wchar_t)));
}
static HINTERNET open_req_r(const wchar_t *path, LONGLONG range_from, LONGLONG range_to);
static HINTERNET open_req(const wchar_t *path, LONGLONG range_from) { return open_req_r(path, range_from, -1); }
static HINTERNET open_req_r(const wchar_t *path, LONGLONG range_from, LONGLONG range_to) {   /* range_to: last byte wanted, -1 = to the end */
    HINTERNET c = WinHttpConnect(g_ses, g_server, PSO_PORT, 0);
    if (!c) { g_net_err = GetLastError(); return NULL; }
    HINTERNET r = WinHttpOpenRequest(c, L"GET", path, NULL, NULL, NULL, PSO_SECURE);
    if (!r) { g_net_err = GetLastError(); WinHttpCloseHandle(c); return NULL; }
    dns_fix(r, g_server);
    wchar_t hdr[64] = L"";
    if (g_onbk && !wcsncmp(path, L"/launcher/file4", 15)) { LONGLONG mx = range_from + (8LL << 20) - 1; if (range_to < 0 || range_to > mx) range_to = mx; }   /* build 46g: at most 8 MB an answer on the backup way in */
    if (range_to >= 0) swprintf(hdr, 64, L"Range: bytes=%lld-%lld", range_from, range_to);
    else if (range_from > 0) swprintf(hdr, 64, L"Range: bytes=%lld-", range_from);
    if (!hdr[0] && t_open && g_open_id[0]) swprintf(hdr, 64, L"X-PSO-Open: %ls", g_open_id);   /* build 46g: this player's game is open (a random id made for this run, nothing else) */
    if (!WinHttpSendRequest(r, hdr[0] ? hdr : WINHTTP_NO_ADDITIONAL_HEADERS, hdr[0] ? (DWORD)-1L : 0, NULL, 0, 0, 0)
        || !WinHttpReceiveResponse(r, NULL)) { g_net_err = GetLastError(); WinHttpCloseHandle(r); WinHttpCloseHandle(c); return NULL; }
    g_net_err = 0;
    return r;   /* connection handle is closed together with the session; fine for this program */
}
static HINTERNET open_req_host(const wchar_t *host, const wchar_t *path, LONGLONG range_from, LONGLONG range_to) {
    int port = 443; DWORD sec = WINHTTP_FLAG_SECURE;
#ifdef PSO_SHOT
    if (!wcscmp(host, L"127.0.0.1")) { port = 8765; sec = 0; }        /* build 40 test build only: --pctest's stand-in for Cloudflare */
#endif
    HINTERNET c = WinHttpConnect(g_ses, host, (INTERNET_PORT)port, 0); if (!c) return NULL;
    HINTERNET r = WinHttpOpenRequest(c, L"GET", path, NULL, NULL, NULL, sec);
    if (!r) { WinHttpCloseHandle(c); return NULL; }
    dns_fix(r, host);
    wchar_t hdr[64]; swprintf(hdr, 64, L"Range: bytes=%lld-%lld", range_from, range_to);
    if (!WinHttpSendRequest(r, hdr, (DWORD)-1L, NULL, 0, 0, 0) || !WinHttpReceiveResponse(r, NULL)) { WinHttpCloseHandle(r); WinHttpCloseHandle(c); return NULL; }
    return r;
}
static DWORD status_code(HINTERNET r) {
    DWORD code = 0, sz = sizeof code;
    WinHttpQueryHeaders(r, WINHTTP_QUERY_STATUS_CODE | WINHTTP_QUERY_FLAG_NUMBER, NULL, &code, &sz, NULL);
    return code;
}
/* one question to a DNS-over-HTTPS service (reached by its address, so it needs no DNS itself); 1 = it answered */
static int doh_ask(const wchar_t *srv, const wchar_t *path, char *out, int cap) {
    int n = 0;
    HINTERNET c = WinHttpConnect(g_ses, srv, 443, 0); if (!c) return 0;
    HINTERNET r = WinHttpOpenRequest(c, L"GET", path, NULL, NULL, NULL, WINHTTP_FLAG_SECURE);
    if (r) {
        WinHttpSetTimeouts(r, 4000, 4000, 5000, 5000);
        if (WinHttpSendRequest(r, L"Accept: application/dns-json", (DWORD)-1L, NULL, 0, 0, 0) && WinHttpReceiveResponse(r, NULL) && status_code(r) == 200) {
            DWORD got = 0;
            while (n < cap - 1 && WinHttpReadData(r, out + n, (DWORD)(cap - 1 - n), &got) && got) n += (int)got;
        }
        WinHttpCloseHandle(r);
    }
    WinHttpCloseHandle(c);
    out[n] = 0;
    return n > 0;
}
/* host -> its IPv4 address in ip[48] ("" = none) from 1.1.1.1, then 8.8.8.8; returns 1 when a lookup service answered at all */
static int doh_lookup(const wchar_t *host, wchar_t *ip) {
    static const wchar_t *srv[2] = { L"1.1.1.1", L"8.8.8.8" }, *ask[2] = { L"/dns-query?name=%ls&type=A", L"/resolve?name=%ls&type=A" };
    int reached = 0, letters = 0; ip[0] = 0;
    for (const wchar_t *p = host; *p; p++) {                     /* plain names only (not "127.0.0.1:8768") */
        if (*p > 127 || !(isalnum(*p) || *p == L'.' || *p == L'-')) return 0;
        if (isalpha(*p)) letters = 1;
    }
    if (!letters || wcslen(host) > 120) return 0;
    for (int k = 0; k < 2 && !ip[0]; k++) {
        wchar_t path[256]; char b[4096];
        swprintf(path, 256, ask[k], host);
        if (!doh_ask(srv[k], path, b, sizeof b)) continue;
        reached = 1;
        for (char *p = b; (p = strstr(p, "\"data\"")) != NULL; ) {
            unsigned a, c, d, e; int used = 0;
            p += 6; while (*p == ':' || *p == ' ' || *p == '"') p++;
            if (sscanf(p, "%u.%u.%u.%u%n", &a, &c, &d, &e, &used) == 4 && p[used] == '"' && a && a != 127 && a < 224 && c < 256 && d < 256 && e < 256) {
                swprintf(ip, 48, L"%u.%u.%u.%u", a, c, d, e); break; }
        }
    }
    return reached;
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
typedef struct { char p[400]; LONGLONG s; char h[41], h2[65]; int need, cdn, pc, pn; unsigned char *pw, *pmap, pid[16]; int fast; } FileEnt;   /* build 40: pc = has a piece list; pw = its hashes, pmap = pieces already in the .part, pn pieces */   /* h: SHA-1 (only names the file on Cloudflare), h2: SHA-256 (what is checked); cdn: also on the server's Cloudflare storage */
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
static void pc_free(FileEnt *e) { free(e->pw); free(e->pmap); e->pw = NULL; e->pmap = NULL; e->pn = 0; e->fast = 0; }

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
    file_info(path, &size, &mt); ULONGLONG t0 = GetTickCount64();
    while (ReadFile(f, buf, 1 << 20, &got, NULL) && got) {
        BCryptHashData(h, buf, got, 0);
        tot += got;
        if (show && size > (64 << 20)) check_show(tot, size, 0, t0);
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
    for (int i = 0; i < g_nfiles; i++) pc_free(&g_files[i]);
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
        { const char *pm = strstr(p, "\"pc\": 1"); e->pc = pm && (!nx || pm < nx); }       /* build 40: a piece list on Cloudflare */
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

/* ---- build 43: quick updates of the one pak. An update used to read the whole 5 GB twice and write it once (minutes on a hard
 * disk). Now, once the pak has been checked in full, "files164.pieces" keeps what that check found out: for every 1 MiB its
 * short hash (from the piece list) and the state SHA-256 was in at its start - valid only for exactly that file (size and time
 * stamp, as in files164.cache). The next update downloads just the changed pieces (into "<pak>.new"), takes the SHA-256 up at
 * the first changed piece and runs it to the end: that IS the whole file's SHA-256, and it must be the one in the signed list
 * before a single byte of the pak is touched. Only then the changed pieces are written into the pak. Piece lists are not
 * signed and are never trusted: a wrong one, or a wrong record, gives a wrong SHA-256 - and then everything goes the long way. */
#define PCREC_NAME L"files164.pieces"
#define PC_M (1LL << 20)
static const uint32_t S256_IV[8] = { 0x6a09e667, 0xbb67ae85, 0x3c6ef372, 0xa54ff53a, 0x510e527f, 0x9b05688c, 0x1f83d9ab, 0x5be0cd19 };
static const uint32_t S256_K[64] = {
    0x428a2f98, 0x71374491, 0xb5c0fbcf, 0xe9b5dba5, 0x3956c25b, 0x59f111f1, 0x923f82a4, 0xab1c5ed5,
    0xd807aa98, 0x12835b01, 0x243185be, 0x550c7dc3, 0x72be5d74, 0x80deb1fe, 0x9bdc06a7, 0xc19bf174,
    0xe49b69c1, 0xefbe4786, 0x0fc19dc6, 0x240ca1cc, 0x2de92c6f, 0x4a7484aa, 0x5cb0a9dc, 0x76f988da,
    0x983e5152, 0xa831c66d, 0xb00327c8, 0xbf597fc7, 0xc6e00bf3, 0xd5a79147, 0x06ca6351, 0x14292967,
    0x27b70a85, 0x2e1b2138, 0x4d2c6dfc, 0x53380d13, 0x650a7354, 0x766a0abb, 0x81c2c92e, 0x92722c85,
    0xa2bfe8a1, 0xa81a664b, 0xc24b8b70, 0xc76c51a3, 0xd192e819, 0xd6990624, 0xf40e3585, 0x106aa070,
    0x19a4c116, 0x1e376c08, 0x2748774c, 0x34b0bcb5, 0x391c0cb3, 0x4ed8aa4a, 0x5b9cca4f, 0x682e6ff3,
    0x748f82ee, 0x78a5636f, 0x84c87814, 0x8cc70208, 0x90befffa, 0xa4506ceb, 0xbef9a3f7, 0xc67178f2 };
static void s256_c(uint32_t h[8], const unsigned char *p, size_t blocks) {
#define RR(x, n) (((x) >> (n)) | ((x) << (32 - (n))))
    for (; blocks; blocks--, p += 64) { uint32_t w[64], a = h[0], b = h[1], c = h[2], d = h[3], e = h[4], f = h[5], g = h[6], k = h[7];
        for (int i = 0; i < 16; i++) w[i] = (uint32_t)p[4 * i] << 24 | (uint32_t)p[4 * i + 1] << 16 | (uint32_t)p[4 * i + 2] << 8 | p[4 * i + 3];
        for (int i = 16; i < 64; i++) w[i] = w[i - 16] + w[i - 7] + (RR(w[i - 15], 7) ^ RR(w[i - 15], 18) ^ (w[i - 15] >> 3)) + (RR(w[i - 2], 17) ^ RR(w[i - 2], 19) ^ (w[i - 2] >> 10));
        for (int i = 0; i < 64; i++) { uint32_t t1 = k + (RR(e, 6) ^ RR(e, 11) ^ RR(e, 25)) + ((e & f) ^ (~e & g)) + S256_K[i] + w[i], t2 = (RR(a, 2) ^ RR(a, 13) ^ RR(a, 22)) + ((a & b) ^ (a & c) ^ (b & c));
            k = g; g = f; f = e; e = d + t1; d = c; c = b; b = a; a = t1 + t2; }
        h[0] += a; h[1] += b; h[2] += c; h[3] += d; h[4] += e; h[5] += f; h[6] += g; h[7] += k; }
#undef RR
}
__attribute__((target("sha,sse4.1,ssse3"))) static void s256_ni(uint32_t h[8], const unsigned char *p, size_t blocks) {      /* the same with the processor's own SHA instructions */
    const __m128i mask = _mm_set_epi64x(0x0c0d0e0f08090a0bLL, 0x0405060700010203LL);
    __m128i t = _mm_shuffle_epi32(_mm_loadu_si128((const __m128i *)h), 0xB1), s1 = _mm_shuffle_epi32(_mm_loadu_si128((const __m128i *)(h + 4)), 0x1B), s0 = _mm_alignr_epi8(t, s1, 8), m[4];
    s1 = _mm_blend_epi16(s1, t, 0xF0);
    for (; blocks; blocks--, p += 64) { __m128i a = s0, b = s1;
        for (int r = 0; r < 16; r++) { __m128i w;
            if (r < 4) w = _mm_shuffle_epi8(_mm_loadu_si128((const __m128i *)(p + 16 * r)), mask);
            else w = _mm_sha256msg2_epu32(_mm_add_epi32(_mm_sha256msg1_epu32(m[r & 3], m[(r + 1) & 3]), _mm_alignr_epi8(m[(r + 3) & 3], m[(r + 2) & 3], 4)), m[(r + 3) & 3]);
            m[r & 3] = w; t = _mm_add_epi32(w, _mm_loadu_si128((const __m128i *)(S256_K + 4 * r)));
            s1 = _mm_sha256rnds2_epu32(s1, s0, t); s0 = _mm_sha256rnds2_epu32(s0, s1, _mm_shuffle_epi32(t, 0x0E)); }
        s0 = _mm_add_epi32(s0, a); s1 = _mm_add_epi32(s1, b); }
    t = _mm_shuffle_epi32(s0, 0x1B); s1 = _mm_shuffle_epi32(s1, 0xB1);
    _mm_storeu_si128((__m128i *)h, _mm_blend_epi16(t, s1, 0xF0)); _mm_storeu_si128((__m128i *)(h + 4), _mm_alignr_epi8(s1, t, 8));
}
static void (*g_s256)(uint32_t *, const unsigned char *, size_t);
static void s256_end(uint32_t h[8], const unsigned char *b, size_t n, LONGLONG total, unsigned char dig[32]) {      /* the last part (any length), then the length */
    unsigned char t[128] = { 0 }; size_t r = n & 63, l = r < 56 ? 64 : 128; uint64_t bits = (uint64_t)total * 8;
    g_s256(h, b, n / 64); memcpy(t, b + (n - r), r); t[r] = 0x80;
    for (int i = 0; i < 8; i++) t[l - 1 - i] = (unsigned char)(bits >> (8 * i));
    g_s256(h, t, l / 64);
    for (int i = 0; i < 32; i++) dig[i] = (unsigned char)(h[i / 4] >> (24 - 8 * (i % 4)));
}
static int s256_ready(void) {                                   /* picks the quick or the plain one - and only one that agrees with Windows' own SHA-256 */
    static int st = -1; static unsigned char t[5000]; unsigned char a[32], b[32]; uint32_t h[8]; unsigned r[4] = { 0 }; int ni = 0;
    if (st >= 0) return st;
    if (__get_cpuid_count(7, 0, &r[0], &r[1], &r[2], &r[3]) && (r[1] >> 29 & 1) && __get_cpuid(1, &r[0], &r[1], &r[2], &r[3])) ni = (r[2] >> 19 & 1) && (r[2] >> 9 & 1);
    for (int i = 0; i < 5000; i++) t[i] = (unsigned char)(i * 31 + (i >> 5));
    for (st = 0; ni >= 0 && !st; ni--) { g_s256 = ni ? s256_ni : s256_c; memcpy(h, S256_IV, 32); s256_end(h, t, 5000, 5000, a); st = sha256_buf(t, 5000, b) && !memcmp(a, b, 32); }
    return st;
}
typedef struct { LONGLONG s, mt; int n; unsigned char *pw; uint32_t (*st)[8]; } PcRec;
static PcRec g_rec;                                             /* (only the worker uses this, inside g_gamecs) */
static uint32_t (*g_hst)[8]; static int g_hstn;                 /* the states of the last full check */
static void rec_path(wchar_t *o) { swprintf(o, MAX_PATH * 2, L"%ls\\" PCREC_NAME, g_base); }
static void rec_delete(void) { wchar_t rp[MAX_PATH * 2]; rec_path(rp); DeleteFileW(rp); }
static int rec_load(const FileEnt *e, const wchar_t *fp) {      /* 1 = g_rec is about the file that is there now */
    wchar_t rp[MAX_PATH * 2]; char line[600], p[400] = ""; LONGLONG s, mt; int ok = 0; FILE *f;
    free(g_rec.pw); free(g_rec.st); memset(&g_rec, 0, sizeof g_rec); rec_path(rp);
    if (!s256_ready() || !file_info(fp, &s, &mt) || !(f = _wfopen(rp, L"rb"))) return 0;
    if (fgets(line, sizeof line, f) && sscanf(line, "PSOPC1|%lld|%lld|%d|%399[^\r\n]", &g_rec.s, &g_rec.mt, &g_rec.n, p) == 4 && g_rec.s == s && g_rec.mt == mt && !strcmp(p, e->p) && s > 0 && g_rec.n == (int)((s + PC_M - 1) / PC_M)) {
        size_t n = (size_t)g_rec.n; g_rec.pw = malloc(n * 16); g_rec.st = malloc(n * 32);
        ok = g_rec.pw && g_rec.st && fread(g_rec.pw, 16, n, f) == n && fread(g_rec.st, 32, n, f) == n; }
    fclose(f);
    return ok;
}
static int pc_fetch1(const FileEnt *e, unsigned char *w, size_t wn) {      /* the file's piece list from Cloudflare */
    wchar_t cu[64]; size_t got = 0; HINTERNET r; swprintf(cu, 64, L"/%hs.pc", e->h);
    r = g_cdn[0] ? open_req_host(g_cdn, cu, 0, (LONGLONG)wn - 1) : NULL;
    if (r && (status_code(r) == 206 || status_code(r) == 200)) { DWORD k; while (got < wn && WinHttpReadData(r, w + got, (DWORD)(wn - got), &k) && k) got += k; }
    if (r) WinHttpCloseHandle(r);
    if (got != wn) llog("%s: no piece list (%d of %d bytes)", e->p, (int)got, (int)wn);
    return got == wn;
}
static int pc_fetch(const FileEnt *e, unsigned char *w, size_t wn) { for (int t = 0; t < 3; t++) { if (t) Sleep(1000); if (pc_fetch1(e, w, wn)) return 1; } return 0; }
/* fp has just proven to be the signed file: keep what the check found out (pw = its piece list, NULL = fetch it) */
static void rec_save(const FileEnt *e, const wchar_t *fp, const unsigned char *pw, uint32_t (*st)[8], int n) {
    wchar_t rp[MAX_PATH * 2]; LONGLONG s, mt; unsigned char *own = NULL; FILE *f; int ok;
    if (!st || n != (int)((e->s + PC_M - 1) / PC_M)) return;
    rec_path(rp); DeleteFileW(rp);
    if (!pw) { own = malloc((size_t)n * 16); if (!own || !pc_fetch(e, own, (size_t)n * 16)) { free(own); return; } pw = own; }
    if (file_info(fp, &s, &mt) && s == e->s && (f = _wfopen(rp, L"wb"))) {
        ok = fprintf(f, "PSOPC1|%lld|%lld|%d|%s\n", s, mt, n, e->p) > 0 && fwrite(pw, 16, (size_t)n, f) == (size_t)n && fwrite(st, 32, (size_t)n, f) == (size_t)n;
        if (fclose(f) || !ok) DeleteFileW(rp); }
    free(own);
}
/* build 44: a check that was stopped (launcher closed, PC restarted) goes on where it was: every 3 s the states so far are kept in
 * "files164.check", good only for this file with this size and time stamp and this signed hash. */
static void ck_path(wchar_t *o) { swprintf(o, MAX_PATH * 2, L"%ls\\files164.check", g_base); }
static void ck_delete(void) { wchar_t cp[MAX_PATH * 2]; ck_path(cp); DeleteFileW(cp); }
static void ck_save(const FileEnt *e, const wchar_t *path, LONGLONG s, LONGLONG mt, int cnt) {
    wchar_t cp[MAX_PATH * 2]; FILE *f; ck_path(cp); if (!(f = _wfopen(cp, L"wb"))) return;
    fprintf(f, "PSOCK1|%lld|%lld|%d|%s|%ls\n", s, mt, cnt, e->h2, wcsrchr(path, L'\\') + 1);
    int ok = fwrite(g_hst, 32, (size_t)cnt, f) == (size_t)cnt; if (fclose(f) || !ok) DeleteFileW(cp);
}
static int ck_load(const FileEnt *e, const wchar_t *path, LONGLONG s, LONGLONG mt, int n) {      /* how many states (the last one = where to go on) */
    wchar_t cp[MAX_PATH * 2]; char line[700], want[700]; LONGLONG a, b; int cnt = 0; FILE *f; ck_path(cp);
    if (!(f = _wfopen(cp, L"rb"))) return 0;
    if (fgets(line, sizeof line, f) && sscanf(line, "PSOCK1|%lld|%lld|%d|", &a, &b, &cnt) == 3 && cnt > 0 && cnt <= n) {
        snprintf(want, sizeof want, "PSOCK1|%lld|%lld|%d|%s|%ls\n", s, mt, cnt, e->h2, wcsrchr(path, L'\\') + 1);
        if (strcmp(line, want) || fread(g_hst, 32, (size_t)cnt, f) != (size_t)cnt) cnt = 0;
    } else cnt = 0;
    fclose(f);
    return cnt;
}
/* SHA-256 of a whole file as sha256_file; for a pak with a piece list it also leaves the states in g_hst */
static int sha256_big(const FileEnt *e, const wchar_t *path, char out[65], int show) {
    free(g_hst); g_hst = NULL; g_hstn = 0;
    if (!e->pc || e->s < (64LL << 20) || !s256_ready()) return sha256_file(path, out, show);
    LONGLONG s, mt, at = 0; uint32_t h[8]; unsigned char dig[32], *buf; int n, i = 0; DWORD got; HANDLE f;
    if (!file_info(path, &s, &mt) || s != e->s) return sha256_file(path, out, show);
    f = CreateFileW(path, GENERIC_READ, FILE_SHARE_READ, NULL, OPEN_EXISTING, FILE_FLAG_SEQUENTIAL_SCAN, NULL);
    if (f == INVALID_HANDLE_VALUE) return 0;
    n = (int)((s + PC_M - 1) / PC_M); g_hst = malloc((size_t)n * 32); buf = malloc(PC_M); memcpy(h, S256_IV, 32);
    ULONGLONG t0 = GetTickCount64(), sv = t0; int from = g_hst && buf ? ck_load(e, path, s, mt, n) - 1 : -1;
    if (from > 0) { LARGE_INTEGER z; z.QuadPart = (LONGLONG)from * PC_M;
        if (SetFilePointerEx(f, z, NULL, FILE_BEGIN)) { i = from; at = z.QuadPart; memcpy(h, g_hst[i], 32); llog("%s: the check goes on at %d%%", e->p, (int)(at * 100 / s)); } else from = 0; }
    else from = 0;
again:
    while (g_hst && buf && i < n) { DWORD want = (DWORD)(s - at < PC_M ? s - at : PC_M);
        if (!ReadFile(f, buf, want, &got, NULL) || got != want) break;
        memcpy(g_hst[i], h, 32); at += got; i++;
        if (GetTickCount64() - sv >= 3000) { ck_save(e, path, s, mt, i); sv = GetTickCount64(); }
        if (i < n) g_s256(h, buf, got / 64); else s256_end(h, buf, got, s, dig);
        if (show) check_show(at, s, (LONGLONG)from * PC_M, t0); }
    if (i == n) { hex_of(dig, 32, out); ck_delete();
        LARGE_INTEGER z; z.QuadPart = 0;
        if (from > 0 && strcmp(out, e->h2) && SetFilePointerEx(f, z, NULL, FILE_BEGIN)) {      /* not the signed file after going on: look at all of it before saying so */
            llog("%s: checking again from the start", e->p); from = i = 0; at = 0; memcpy(h, S256_IV, 32); t0 = GetTickCount64(); goto again; } }
    free(buf); CloseHandle(f);
    if (i != n) { free(g_hst); g_hst = NULL; return 0; }
    g_hstn = n;
    return 1;
}

#include "ac_repair.h"
static LONGLONG pc_plan(FileEnt *e);
/* mark which files must be downloaded; returns bytes needed */
static LONGLONG check_files(void) {
    LONGLONG need = 0;
    for (int i = 0; i < g_nfiles; i++) {
        FileEnt *e = &g_files[i];
        wchar_t fp[MAX_PATH * 2]; LONGLONG s, mt;
        path_of(e->p, fp);
        e->need = 1;
        if (ac_file(e)) {
            /* The DLL can change independently of the cached size and timestamp. */
            e->need = ac_needs_download(e);
            if (e->need) need += e->s;
            continue;
        }
        if (file_info(fp, &s, &mt) && s == e->s) {
            const char *known = NULL;
            for (int k = 0; k < g_ncache; k++)
                if (g_cache[k].s == s && g_cache[k].mt == mt && !strcmp(g_cache[k].p, e->p)) { known = g_cache[k].h; break; }
            char h[65];
            if (known && !g_repair) e->need = strcmp(known, e->h2) != 0;      /* build 46: Repair looks at every file itself */
            else if (g_ckstep = L"", sha256_big(e, fp, h, 1)) { e->need = strcmp(h, e->h2) != 0; if (!e->need && g_hst && g_signed) rec_save(e, fp, NULL, g_hst, g_hstn); }      /* build 43: and remember it for the next update */
        }
        if (e->need) { LONGLONG m = pc_plan(e); need += m > 0 ? m : m == 0 ? 1 : e->s; }      /* build 40: only what this PC doesn't have yet */
        else pc_free(e);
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
        if (g->start + g->done < g->end && !(g_onbk && g->done > before)) llog("piece %lld-%lld: %s stopped after %lld MB this time (error %lu), at %lld of %lld MB", g->start, g->end, cdn ? "Cloudflare" : "server", (g->done - before) >> 20, le, g->done >> 20, (g->end - g->start) >> 20);
        if (cdn) { if (g->done > before) g->cdn_fails = 0; else g->cdn_fails++; if (g->cdn_fails == 8) llog("piece %lld-%lld: moves to the server", g->start, g->end); }   /* it was moving: a hiccup, not a broken Cloudflare */
        if (g->done > before) tries = 0;                           /* progress: keep going as long as it moves */
    }
    g->ok = g->start + g->done >= g->end;
    free(buf);
    return 0;
}
static void par_save(const wchar_t *prog, const FileEnt *e, ParSeg *sg, int n) {
    FILE *f = _wfopen(prog, L"w"); if (!f) return;
    fprintf(f, "%lld %d %s\n", e->s, n, e->h);              /* (build 44: and which version) */
    for (int i = 0; i < n; i++) fprintf(f, "%lld %lld %lld\n", sg[i].start, sg[i].end, (LONGLONG)sg[i].done);
    fclose(f);
}
/* what "<file>.part.prog" says: how many pieces (0 = nothing usable), the size it is for; *mine = it is for this version of the file */
static int par_load(const wchar_t *prog, const FileEnt *e, ParSeg *sg, LONGLONG *sz, int *mine) {
    char line[128] = "", sha[64] = ""; int k = 0, n = 0; FILE *pf = _wfopen(prog, L"r"); *sz = 0; *mine = 0;
    if (!pf) return 0;
    if (fgets(line, sizeof line, pf) && sscanf(line, "%lld %d %63s", sz, &k, sha) >= 2 && k > 0 && k <= PAR_N) {
        for (n = 0; n < k; n++) { LONGLONG a, b, d; if (fscanf(pf, "%lld %lld %lld", &a, &b, &d) != 3 || a < 0 || b > *sz || a > b || d < 0 || d > b - a) break; sg[n].start = a; sg[n].end = b; sg[n].done = d; }
        if (n != k) n = 0; }
    fclose(pf);
    *mine = *sz == e->s && (!sha[0] || !strcmp(sha, e->h));
    return n;
}
/* 1 = done (the .part is complete), 0 = not finished (try again later), -1 = the server doesn't send pieces */
static int download_parallel(FileEnt *e, const wchar_t *url, const wchar_t *part, const wchar_t *curl) {
    wchar_t prog[MAX_PATH * 2 + 8]; swprintf(prog, MAX_PATH * 2 + 8, L"%ls.prog", part);
    ParSeg sg[PAR_N]; memset(sg, 0, sizeof sg); int n = 0;
    LONGLONG have = 0, mt; int have_part = file_info(part, &have, &mt);
    wchar_t mp[MAX_PATH * 2 + 8], sc[MAX_PATH * 2 + 8]; swprintf(mp, MAX_PATH * 2 + 8, L"%ls.pcmap", part); swprintf(sc, MAX_PATH * 2 + 8, L"%ls.pcscan", part);
    LONGLONG psz; int mine, pf = GetFileAttributesW(prog) != INVALID_FILE_ATTRIBUTES || GetFileAttributesW(mp) != INVALID_FILE_ATTRIBUTES || GetFileAttributesW(sc) != INVALID_FILE_ATTRIBUTES;   /* pieces from last time? */
    n = par_load(prog, e, sg, &psz, &mine); if (!mine || !have_part || have != e->s) { n = 0; memset(sg, 0, sizeof sg); }
    if (!n && have_part && have == e->s && !pf) return 1;    /* a complete .part from before: the hash check decides */
    if (!n) {                                                /* new (or an old one-connection .part: keep what it has) */
        DeleteFileW(mp); DeleteFileW(sc);
        LONGLONG from = (have_part && have < e->s && !pf) ? have : 0, rest = e->s - from;
        HANDLE f = CreateFileW(part, GENERIC_WRITE, 0, NULL, from ? OPEN_ALWAYS : CREATE_ALWAYS, 0, NULL);
        if (f == INVALID_HANDLE_VALUE) return 0;
        LARGE_INTEGER z; z.QuadPart = e->s; SetFilePointerEx(f, z, NULL, FILE_BEGIN); SetEndOfFile(f); CloseHandle(f);   /* the whole size now: the pieces write into it */
        n = PAR_N; LONGLONG per = (rest + n - 1) / n;
        for (int i = 0; i < n; i++) { sg[i].start = from + per * i; sg[i].end = from + per * (i + 1); if (sg[i].end > e->s) sg[i].end = e->s; if (sg[i].start > e->s) sg[i].start = e->s; }
        g_done += from;
    }
    for (int i = 0; i < n; i++) { sg[i].url = url; sg[i].part = part; sg[i].curl = curl; g_done += sg[i].done; }
    par_save(prog, e, sg, n);
    HANDLE th[PAR_N]; int nt = 0;
    for (int i = 0; i < n; i++) if (sg[i].done < sg[i].end - sg[i].start) { th[nt] = CreateThread(NULL, 0, par_thread, &sg[i], 0, NULL); if (th[nt]) nt++; } else sg[i].ok = 1;
    while (nt && WaitForMultipleObjects(nt, th, TRUE, 1000) == WAIT_TIMEOUT) par_save(prog, e, sg, n);
    for (int i = 0; i < nt; i++) CloseHandle(th[i]);
    par_save(prog, e, sg, n);
    int all = 1, nopieces = 0; for (int i = 0; i < n; i++) { if (!sg[i].ok) all = 0; if (sg[i].fail) nopieces = 1; }
    if (nopieces) { DeleteFileW(prog); DeleteFileW(part); return -1; }
    return all;                                              /* (build 44: the .prog stays until the hash check is through, so a restart in between loses nothing) */
}

/* ---- build 40: ONE game pak, updates are small downloads (owner 2026-12-13: "like the original game, 1 pak and updates are
 * small downloads"). A file with "pc": 1 in the signed list has a piece list on Cloudflare, "<sha1>.pc": for every 1 MiB of
 * the file the first 16 bytes of that MiB's SHA-256. Pieces this PC already has - in the old copy of the file or in any
 * other .pak next to it (the old add-on paks) - are copied from the disk; only the rest is downloaded. The whole-file SHA-256
 * from the signed list still decides at the end: a wrong piece list can only cost a normal download, never a wrong file.
 * Where it is is kept in "<file>.part.pcmap" (which piece list, then one byte a piece), so closing the launcher loses nothing. */
typedef struct { unsigned char h[16]; int i; } PcKey;
static int pck_cmp(const void *a, const void *b) { int c = memcmp(((const PcKey *)a)->h, ((const PcKey *)b)->h, 16); return c ? c : ((const PcKey *)a)->i - ((const PcKey *)b)->i; }
static LONGLONG pc_len(const FileEnt *e, int i) { LONGLONG r = e->s - (LONGLONG)i * PC_M; return r < PC_M ? r : PC_M; }
static LONGLONG pc_missing(const FileEnt *e) { LONGLONG m = 0; for (int i = 0; i < e->pn; i++) if (!e->pmap[i]) m += pc_len(e, i); return m; }
static void pc_paths(const FileEnt *e, wchar_t *fp, wchar_t *part, wchar_t *mp) {
    path_of(e->p, fp); swprintf(part, MAX_PATH * 2, e->fast ? L"%ls.new" : L"%ls.part", fp); swprintf(mp, MAX_PATH * 2 + 8, L"%ls.pcmap", part);
}
static void pc_save(const FileEnt *e, const wchar_t *mp) {
    FILE *f = _wfopen(mp, L"wb"); if (!f) return;
    fwrite(e->pid, 1, 16, f); fwrite(e->pmap, 1, (size_t)e->pn, f); fclose(f);
}
static void pc_drop(FileEnt *e) {                           /* back to the normal download (nothing of the pieces is kept) */
    wchar_t fp[MAX_PATH * 2], part[MAX_PATH * 2], mp[MAX_PATH * 2 + 8]; pc_paths(e, fp, part, mp);
    wchar_t x[MAX_PATH * 2 + 8]; swprintf(x, MAX_PATH * 2 + 8, L"%ls.pcscan", part); DeleteFileW(x);
    DeleteFileW(mp); DeleteFileW(part); pc_free(e);
}
static int pc_same(const FileEnt *e, int i) {               /* build 43: this piece of the new version is the one the installed pak has in the same place */
    LONGLONG o = g_rec.s - (LONGLONG)i * PC_M; if (o > PC_M) o = PC_M;
    return i < g_rec.n && o == pc_len(e, i) && !memcmp(g_rec.pw + (size_t)i * 16, e->pw + (size_t)i * 16, 16);
}
static int rd_at(HANDLE h, LONGLONG at, void *b, DWORD n) { LARGE_INTEGER z; DWORD g; z.QuadPart = at; return SetFilePointerEx(h, z, NULL, FILE_BEGIN) && ReadFile(h, b, n, &g, NULL) && g == n; }
static int wr_at(HANDLE h, LONGLONG at, const void *b, DWORD n) { LARGE_INTEGER z; DWORD g; z.QuadPart = at; return SetFilePointerEx(h, z, NULL, FILE_BEGIN) && WriteFile(h, b, n, &g, NULL) && g == n; }
/* build 44: the owner published while a download was under way: what is already in the .part (or .new) stays. Every piece it holds is
 * compared with the NEW piece list, in place; only the others are downloaded. all = look at every piece, not just the ones it is
 * known to hold. Returns how many pieces could stay (they are then in pmap and in the map file). */
static int pc_salvage(FileEnt *e, const wchar_t *part, const wchar_t *mp, int all) {
    unsigned char *cand = calloc((size_t)e->pn, 1), *buf = malloc(PC_M), d[32]; wchar_t prog[MAX_PATH * 2 + 8]; int kept = 0, total = 0, at = 0; FILE *f;
    swprintf(prog, MAX_PATH * 2 + 8, L"%ls.prog", part);
    if (!cand || !buf) { free(cand); free(buf); return 0; }
    if (all) memset(cand, 1, (size_t)e->pn);
    else {
        ParSeg sg[PAR_N]; LONGLONG sz; int mine, n; memset(sg, 0, sizeof sg); n = par_load(prog, e, sg, &sz, &mine);
        for (int k = 0; k < n; k++) for (int i = (int)((sg[k].start + PC_M - 1) / PC_M); i < e->pn && (LONGLONG)i * PC_M + pc_len(e, i) <= sg[k].start + sg[k].done; i++) cand[i] = 1;
        if (!n && (f = _wfopen(mp, L"rb"))) { unsigned char id[16]; if (fread(id, 1, 16, f) == 16 && fread(cand, 1, (size_t)e->pn, f)) {} fclose(f); } }
    for (int i = 0; i < e->pn; i++) { if (e->pmap[i]) cand[i] = 0; total += cand[i] != 0; }
    HANDLE h = total ? CreateFileW(part, GENERIC_READ | GENERIC_WRITE, 0, NULL, OPEN_EXISTING, 0, NULL) : INVALID_HANDLE_VALUE; LARGE_INTEGER z; z.QuadPart = e->s;
    if (h != INVALID_HANDLE_VALUE) { ULONGLONG t0 = GetTickCount64();
        if (SetFilePointerEx(h, z, NULL, FILE_BEGIN) && SetEndOfFile(h))
            for (int i = 0; i < e->pn; i++) if (cand[i]) { DWORD l = (DWORD)pc_len(e, i);
                if (rd_at(h, (LONGLONG)i * PC_M, buf, l) && sha256_buf(buf, l, d) && !memcmp(d, e->pw + (size_t)i * 16, 16)) { e->pmap[i] = 1; kept++; }
                check_show(++at, total, 0, t0); }
        CloseHandle(h); }
    free(cand); free(buf);
    if (kept) { pc_save(e, mp); DeleteFileW(prog); llog(all ? "%s: not the signed file: %d of %d MB are right and stay" : "%s: a new version came out: %d of %d MB downloaded before can stay", e->p, kept, total); }
    return kept;
}
/* build 43: the quick way - the changed pieces go into "<pak>.new" (a sparse file: it takes only their room), the pak itself is
 * not read. Returns the bytes to download, or -1 = the long way (no record of this pak, or too much is new). */
static LONGLONG pc_plan_fast(FileEnt *e, const wchar_t *fp) {
    wchar_t f2[MAX_PATH * 2], part[MAX_PATH * 2], mp[MAX_PATH * 2 + 8]; LONGLONG miss = 0, have, mt; DWORD k; int resumed = 0; FILE *f;
    if (e->s < PAR_MIN || !rec_load(e, fp)) return -1;
    for (int i = 0; i < e->pn; i++) if (!(e->pmap[i] = (unsigned char)pc_same(e, i))) miss += pc_len(e, i);
    if (miss > e->s / 4) { memset(e->pmap, 0, (size_t)e->pn); return -1; }
    pc_paths(e, f2, part, mp); DeleteFileW(mp); DeleteFileW(part);                   /* (an older update that was left half done) */
    e->fast = 1; pc_paths(e, f2, part, mp);
    if ((f = _wfopen(mp, L"rb"))) { unsigned char id[16], *m = malloc((size_t)e->pn);  /* from last time? */
        resumed = m && fread(id, 1, 16, f) == 16 && !memcmp(id, e->pid, 16) && fread(m, 1, (size_t)e->pn, f) == (size_t)e->pn && file_info(part, &have, &mt) && have == e->s;
        fclose(f); if (resumed) for (int i = 0; i < e->pn; i++) e->pmap[i] |= m[i];
        free(m); if (!resumed) resumed = pc_salvage(e, part, mp, 0) > 0; }
    if (!resumed) {
        HANDLE pf = CreateFileW(part, GENERIC_READ | GENERIC_WRITE, 0, NULL, CREATE_ALWAYS, 0, NULL); LARGE_INTEGER z; z.QuadPart = e->s;
        int ok = pf != INVALID_HANDLE_VALUE && DeviceIoControl(pf, 0x000900C4 /* FSCTL_SET_SPARSE */, NULL, 0, NULL, 0, &k, NULL) && SetFilePointerEx(pf, z, NULL, FILE_BEGIN) && SetEndOfFile(pf);
        if (pf != INVALID_HANDLE_VALUE) CloseHandle(pf);
        if (!ok) { DeleteFileW(part); e->fast = 0; memset(e->pmap, 0, (size_t)e->pn); return -1; } }
    miss = pc_missing(e); pc_save(e, mp);
    llog("%s: quick update%s, %lld KB to download", e->p, resumed ? " goes on" : "", miss >> 10);
    return miss;
}
/* build 43: all changed pieces are in "<pak>.new". 1 = the pak is the new version, 0 = not possible now (try again), -1 = the long way */
static int pc_apply(FileEnt *e) {
    wchar_t fp[MAX_PATH * 2], part[MAX_PATH * 2], mp[MAX_PATH * 2 + 8], cp[MAX_PATH * 2]; pc_paths(e, fp, part, mp);
    if (!rec_load(e, fp)) return -1;
    int n = e->pn, k = 0, r = -1; uint32_t (*st)[8] = malloc((size_t)n * 32), cur[8]; unsigned char *buf = malloc(PC_M), dig[32]; char h[65] = ""; LARGE_INTEGER z;
    while (k < n && pc_same(e, k)) k++;
    if (k > g_rec.n - 1) k = g_rec.n - 1; if (k > n - 1) k = n - 1;                  /* the first piece that is not as it was */
    SetFileAttributesW(fp, FILE_ATTRIBUTE_NORMAL);
    HANDLE o = CreateFileW(fp, GENERIC_READ | GENERIC_WRITE, FILE_SHARE_READ, NULL, OPEN_EXISTING, 0, NULL), w = CreateFileW(part, GENERIC_READ, FILE_SHARE_READ, NULL, OPEN_EXISTING, 0, NULL);
    if (o == INVALID_HANDLE_VALUE) { llog("%s: can't be opened for the update (error %lu)", e->p, GetLastError()); r = 0; goto out; }
    if (w == INVALID_HANDLE_VALUE || !st || !buf) goto out;
    memcpy(st, g_rec.st, (size_t)(k + 1) * 32); memcpy(cur, st[k], 32);
    for (int i = k; i < n; i++) { DWORD l = (DWORD)pc_len(e, i);
        if (!rd_at(pc_same(e, i) ? o : w, (LONGLONG)i * PC_M, buf, l)) goto out;
        memcpy(st[i], cur, 32);
        if (i < n - 1) g_s256(cur, buf, l / 64); else { s256_end(cur, buf, l, e->s, dig); hex_of(dig, 32, h); } }
    if (strcmp(h, e->h2)) { llog("%s: quick update doesn't give the signed file, the long way", e->p); goto out; }
    /* it is the file the owner signed: now - and only now - into the pak. What was remembered about the old one goes first. */
    z.QuadPart = e->s;
    if (e->s > g_rec.s && (!SetFilePointerEx(o, z, NULL, FILE_BEGIN) || !SetEndOfFile(o))) { llog("%s: no room to grow (error %lu)", e->p, GetLastError()); goto out; }
    rec_delete(); swprintf(cp, MAX_PATH * 2, L"%ls\\" CACHE_NAME, g_base); DeleteFileW(cp);
    for (int i = k; i < n; i++) { DWORD l = (DWORD)pc_len(e, i);
        if (!pc_same(e, i) && (!rd_at(w, (LONGLONG)i * PC_M, buf, l) || !wr_at(o, (LONGLONG)i * PC_M, buf, l))) { llog("%s: couldn't be written (error %lu)", e->p, GetLastError()); goto out; } }
    if (e->s < g_rec.s && (!SetFilePointerEx(o, z, NULL, FILE_BEGIN) || !SetEndOfFile(o))) goto out;
    if (!FlushFileBuffers(o)) goto out;
    r = 1;
out:
    if (o != INVALID_HANDLE_VALUE) CloseHandle(o); if (w != INVALID_HANDLE_VALUE) CloseHandle(w);
    if (r == 1) { rec_save(e, fp, e->pw, st, n); DeleteFileW(mp); DeleteFileW(part); llog("%s: quick update done, signed SHA-256 matches", e->p); }
    free(st); free(buf);
    return r;
}
/* the bytes still to download, or -1 = the normal download (no piece list, a normal download is under way, or most of it is new) */
static int pc_begin(FileEnt *e) {                            /* the piece list of this version; nothing there yet */
    int n = (int)((e->s + PC_M - 1) / PC_M); size_t wn = (size_t)n * 16; unsigned char *w = malloc(wn), d[32]; pc_free(e);
    if (!w || !pc_fetch(e, w, wn)) { free(w); return 0; }
    sha256_buf(w, wn, d); e->pw = w; e->pn = n; memcpy(e->pid, d, 16); e->pmap = calloc((size_t)n, 1);
    if (!e->pmap) { pc_free(e); return 0; }
    return 1;
}
/* build 44: how far the look through this PC's paks is ("<file>.part.pcscan"): the piece list, the paks (size, time), the place, the pieces found */
static int scan_io(const FileEnt *e, const wchar_t *sc, const LONGLONG *id, int ns, int *s, LONGLONG *off, int save) {
    FILE *f = _wfopen(sc, save ? L"wb" : L"rb"); unsigned char p[16]; LONGLONG q[128]; int k = 0, ok; if (!f) return 0;
    if (save) { ok = fwrite(e->pid, 16, 1, f) && fwrite(&ns, 4, 1, f) && fwrite(id, 16, (size_t)ns, f) == (size_t)ns && fwrite(s, 4, 1, f) && fwrite(off, 8, 1, f) && fwrite(e->pmap, 1, (size_t)e->pn, f) == (size_t)e->pn;
        if (fclose(f) || !ok) DeleteFileW(sc); return ok; }
    ok = fread(p, 16, 1, f) && !memcmp(p, e->pid, 16) && fread(&k, 4, 1, f) && k == ns && fread(q, 16, (size_t)ns, f) == (size_t)ns && !memcmp(q, id, (size_t)ns * 16)
        && fread(s, 4, 1, f) && fread(off, 8, 1, f) && *s >= 0 && *s < ns && *off >= 0 && !(*off % PC_M) && fread(e->pmap, 1, (size_t)e->pn, f) == (size_t)e->pn;
    fclose(f);
    if (!ok) { memset(e->pmap, 0, (size_t)e->pn); *s = 0; *off = 0; }
    return ok;
}
static LONGLONG pc_plan(FileEnt *e) {
    pc_free(e);
    if (!e->pc || !g_signed || !g_cdn[0] || e->s <= 0) return -1;
    wchar_t fp[MAX_PATH * 2], part[MAX_PATH * 2], mp[MAX_PATH * 2 + 8], prog[MAX_PATH * 2 + 8], dir[MAX_PATH * 2], pat[MAX_PATH * 2 + 8];
    pc_paths(e, fp, part, mp); swprintf(prog, MAX_PATH * 2 + 8, L"%ls.prog", part);
    int stale = 0;
    if (GetFileAttributesW(prog) != INVALID_FILE_ATTRIBUTES) { ParSeg sg[PAR_N]; LONGLONG psz; int mine; par_load(prog, e, sg, &psz, &mine);
        if (mine) return -1;                                                         /* a 6-piece download is half done: let it finish */
        stale = 1; }                                                                 /* build 44: ... of an older version: keep what still fits */
    wcscpy(dir, fp); { wchar_t *sl = wcsrchr(dir, L'\\'); if (!sl) return -1; *sl = 0; }
    /* what this PC has to copy from: the old copy of the file, then the other .pak files in its folder */
    wchar_t (*src)[MAX_PATH * 2] = malloc(64 * sizeof *src); int ns = 0; LONGLONG tot = 0, sz, mt, sid[128];
    if (!src) return -1;
    if (file_info(fp, &sz, &mt)) { sid[0] = sz; sid[1] = mt; wcscpy(src[ns++], fp); tot += sz; }
    { WIN32_FIND_DATAW fd; swprintf(pat, MAX_PATH * 2 + 8, L"%ls\\*.pak", dir); HANDLE h = FindFirstFileW(pat, &fd);
      if (h != INVALID_HANDLE_VALUE) { do { size_t l = wcslen(fd.cFileName);
            if (ns >= 64 || l < 5 || _wcsicmp(fd.cFileName + l - 4, L".pak") || (fd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY)) continue;
            swprintf(src[ns], MAX_PATH * 2, L"%ls\\%ls", dir, fd.cFileName);
            if (!_wcsicmp(src[ns], fp)) continue;
            if (!file_info(src[ns], &sz, &mt)) continue;
            sid[2 * ns] = sz; sid[2 * ns + 1] = mt; tot += sz; ns++; } while (FindNextFileW(h, &fd)); FindClose(h); } }
    if (!ns && !stale && GetFileAttributesW(mp) == INVALID_FILE_ATTRIBUTES) { free(src); return -1; }      /* a first install: the normal download, 6 at once */
    if (!pc_begin(e)) { free(src); return -1; }
    int n = e->pn; unsigned char *w = e->pw, d[32]; g_ckstep = L"";
    if (stale && pc_salvage(e, part, mp, 0)) { free(src); return pc_missing(e); }
    FILE *f = _wfopen(mp, L"rb");                                                    /* from last time? */
    if (f) { unsigned char id[16]; LONGLONG have;
        int ok = fread(id, 1, 16, f) == 16 && !memcmp(id, e->pid, 16) && fread(e->pmap, 1, (size_t)n, f) == (size_t)n && file_info(part, &have, &mt) && have == e->s;
        fclose(f);
        if (ok) { free(src); LONGLONG m = pc_missing(e); llog("%s: piece update goes on, %lld MB to download", e->p, m >> 20); return m; }
        memset(e->pmap, 0, (size_t)n);
        if (pc_salvage(e, part, mp, 0)) { free(src); return pc_missing(e); } }       /* build 44: of an older version */
    if (!ns) { free(src); pc_free(e); return -1; }
    { LONGLONG m = pc_plan_fast(e, fp); if (m >= 0) { free(src); return m; } }       /* build 43 */
    { wchar_t np[MAX_PATH * 2 + 16]; swprintf(np, MAX_PATH * 2 + 16, L"%ls.new", fp); DeleteFileW(np); wcscat(np, L".pcmap"); DeleteFileW(np); }
    wchar_t sc[MAX_PATH * 2 + 8]; int s0 = 0; LONGLONG off0 = 0, done = 0; swprintf(sc, MAX_PATH * 2 + 8, L"%ls.pcscan", part);
    int goon = file_info(part, &sz, &mt) && sz == e->s && scan_io(e, sc, sid, ns, &s0, &off0, 0);      /* build 44: the look was stopped half way */
    if (!goon) { DeleteFileW(sc); DeleteFileW(mp); DeleteFileW(prog); }
    for (int i = 0; i < s0; i++) done += sid[2 * i];
    done += off0; if (goon) llog("%s: the check goes on at %d%%", e->p, (int)(done * 100 / (tot ? tot : 1)));
    HANDLE pf = CreateFileW(part, GENERIC_WRITE, FILE_SHARE_READ, NULL, goon ? OPEN_EXISTING : CREATE_ALWAYS, 0, NULL);
    LARGE_INTEGER z; z.QuadPart = e->s;
    if (pf == INVALID_HANDLE_VALUE || !SetFilePointerEx(pf, z, NULL, FILE_BEGIN) || !SetEndOfFile(pf)) {    /* (not enough room: the normal way says so) */
        if (pf != INVALID_HANDLE_VALUE) { CloseHandle(pf); DeleteFileW(part); } free(src); pc_free(e); return -1; }
    PcKey *ks = malloc((size_t)n * sizeof(PcKey)); unsigned char *buf = malloc(PC_M); LONGLONG from = done; ULONGLONG t0 = GetTickCount64(), sv = t0; g_ckstep = L" (1 of 2)";
    if (!ks || !buf) { free(ks); free(buf); CloseHandle(pf); free(src); pc_drop(e); return -1; }
    for (int i = 0; i < n; i++) { memcpy(ks[i].h, w + (size_t)i * 16, 16); ks[i].i = i; }
    qsort(ks, (size_t)n, sizeof(PcKey), pck_cmp);
    for (int s = s0; s < ns; s++) {
        LONGLONG off = s == s0 ? off0 : 0;
        HANDLE h = CreateFileW(src[s], GENERIC_READ, FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE, NULL, OPEN_EXISTING, FILE_FLAG_SEQUENTIAL_SCAN, NULL);
        if (h == INVALID_HANDLE_VALUE) continue;
        DWORD k; z.QuadPart = off; SetFilePointerEx(h, z, NULL, FILE_BEGIN);
        while (ReadFile(h, buf, (DWORD)PC_M, &k, NULL) && k) {
            sha256_buf(buf, k, d);
            int lo = 0, hi = n;                                                      /* the first key with this hash */
            while (lo < hi) { int m = (lo + hi) / 2; if (memcmp(ks[m].h, d, 16) < 0) lo = m + 1; else hi = m; }
            for (int j = lo; j < n && !memcmp(ks[j].h, d, 16); j++) {
                int i = ks[j].i; DWORD wr;
                if (e->pmap[i] || pc_len(e, i) != (LONGLONG)k) continue;
                z.QuadPart = (LONGLONG)i * PC_M;
                if (SetFilePointerEx(pf, z, NULL, FILE_BEGIN) && WriteFile(pf, buf, k, &wr, NULL) && wr == k) e->pmap[i] = 1;
            }
            done += k; off += k;
            if (k == PC_M && GetTickCount64() - sv >= 3000 && FlushFileBuffers(pf)) { scan_io(e, sc, sid, ns, &s, &off, 1); sv = GetTickCount64(); }      /* (on the disk first, then noted) */
            check_show(done, tot, from, t0);
        }
        CloseHandle(h);
    }
    CloseHandle(pf); free(ks); free(buf); free(src);
    LONGLONG miss = pc_missing(e);
    llog("%s: %lld of %lld MB already on this PC, %lld MB to download", e->p, (e->s - miss) >> 20, e->s >> 20, miss >> 20);
    if (miss > e->s / 2) { pc_drop(e); return -1; }                                  /* mostly new: the normal download is faster */
    pc_save(e, mp); DeleteFileW(sc);
    return miss;
}
typedef struct { FileEnt *e; const wchar_t *url; HANDLE pf; CRITICAL_SECTION cs; int *runs, nruns; volatile LONG next, fail, bad; } PcJob;
static DWORD WINAPI pc_thread(LPVOID u) {
    PcJob *j = (PcJob *)u; FileEnt *e = j->e; unsigned char *buf = malloc(PC_M), d[32]; wchar_t cu[64]; swprintf(cu, 64, L"/%hs", e->h);
    if (!buf) { j->fail = 1; return 0; }
    for (;;) {
        LONG k = InterlockedIncrement(&j->next) - 1; if (k >= j->nruns || j->bad) break;
        int a = j->runs[2 * k], c = j->runs[2 * k + 1], ok = 0;
        for (int tries = 0; tries < 8 && !ok && !j->bad; tries++) {
            while (c > 0 && e->pmap[a]) { a++; c--; }                                /* (what came in on the last try stays) */
            if (!c) { ok = 1; break; }
            if (tries) Sleep(700 * tries);
            int cc = g_onbk && c > 8 ? 8 : c;                                       /* build 46g: 8 MB an answer on the backup way in */
            LONGLONG from = (LONGLONG)a * PC_M, to = from - 1; for (int i = a; i < a + cc; i++) to += pc_len(e, i);
            int cdn = tries < 4 && e->cdn;
            HINTERNET r = cdn ? open_req_host(g_cdn, cu, from, to) : open_req_r(j->url, from, to);
            if (!r) continue;
            if (status_code(r) != 206) { llog("%s pieces %d-%d: %s answered %lu", e->p, a, a + c - 1, cdn ? "Cloudflare" : "server", status_code(r)); WinHttpCloseHandle(r); continue; }
            ok = 1;
            for (int i = a; i < a + cc; i++) {
                LONGLONG L = pc_len(e, i), g = 0; DWORD n, wr;
                while (g < L && WinHttpReadData(r, buf + g, (DWORD)(L - g), &n) && n) g += n;
                if (g != L) { ok = 0; break; }
                sha256_buf(buf, (size_t)L, d);
                if (memcmp(d, e->pw + (size_t)i * 16, 16)) { llog("%s piece %d doesn't match the piece list (%s)", e->p, i, cdn ? "Cloudflare" : "server"); if (cdn) j->bad = 1; ok = 0; break; }      /* (build 44: the server may already have a newer version: no reason to throw everything away) */
                EnterCriticalSection(&j->cs);
                LARGE_INTEGER z; z.QuadPart = (LONGLONG)i * PC_M;
                int wok = SetFilePointerEx(j->pf, z, NULL, FILE_BEGIN) && WriteFile(j->pf, buf, (DWORD)L, &wr, NULL) && wr == L;
                if (wok) e->pmap[i] = 1;
                LeaveCriticalSection(&j->cs);
                if (!wok) { ok = 0; break; }
                InterlockedExchangeAdd64(&g_done, L); PostMessage(g_wnd, WM_REFRESH, 2, 0);
            }
            WinHttpCloseHandle(r);
            if (ok && cc < c) { ok = 0; tries = -1; }                               /* build 46g: the next 8 MB (not a failed try) */
        }
        if (!ok) j->fail = 1;
    }
    free(buf);
    return 0;
}
/* 1 = the .part is complete, 0 = not finished (later goes on where it is), -1 = the pieces don't work: the normal download */
static int pc_download(FileEnt *e, const wchar_t *url) {
    wchar_t fp[MAX_PATH * 2], part[MAX_PATH * 2], mp[MAX_PATH * 2 + 8]; pc_paths(e, fp, part, mp);
    PcJob j; memset(&j, 0, sizeof j); j.e = e; j.url = url;
    j.runs = malloc((size_t)e->pn * 2 * sizeof(int)); if (!j.runs) return 0;
    for (int i = 0; i < e->pn;) {                                                    /* missing pieces in runs of up to 32 MB */
        if (e->pmap[i]) { i++; continue; }
        int a = i; while (i < e->pn && !e->pmap[i] && i - a < 32) i++;
        j.runs[2 * j.nruns] = a; j.runs[2 * j.nruns + 1] = i - a; j.nruns++;
    }
    j.pf = CreateFileW(part, GENERIC_WRITE, FILE_SHARE_READ, NULL, OPEN_EXISTING, 0, NULL);
    if (j.pf == INVALID_HANDLE_VALUE) { free(j.runs); pc_drop(e); return -1; }
    InitializeCriticalSection(&j.cs);
    HANDLE th[PAR_N]; int nt = 0;
    for (int k = 0; k < PAR_N && k < j.nruns; k++) { th[nt] = CreateThread(NULL, 0, pc_thread, &j, 0, NULL); if (th[nt]) nt++; }
    while (nt && WaitForMultipleObjects(nt, th, TRUE, 1000) == WAIT_TIMEOUT) { EnterCriticalSection(&j.cs); pc_save(e, mp); LeaveCriticalSection(&j.cs); }
    for (int k = 0; k < nt; k++) CloseHandle(th[k]);
    CloseHandle(j.pf); DeleteCriticalSection(&j.cs); free(j.runs);
    if (j.bad) { pc_drop(e); return -1; }
    pc_save(e, mp);
    return !pc_missing(e);                                                           /* (build 44: the map stays until the hash check is through) */
}
/* the old add-on paks must go once the one pak is in, or the game would still load them over it. Only our own names
   (ProSoccerOnline-WindowsNoEditor_*.pak in the folder of a file with a piece list) that the signed list doesn't name,
   and ZZZ_PSO_3_P.pak - the add-on's name in the first 1.6.4 lists (8-9 Dec 2026), left on those PCs ever since. */
static void drop_old_paks(void) {
    if (!g_signed) return;
    for (int i = 0; i < g_nfiles; i++) {
        if (!g_files[i].pc || g_files[i].need) continue;
        const char *sl = strrchr(g_files[i].p, '/'); if (!sl) continue;
        int dl = (int)(sl - g_files[i].p) + 1;
        wchar_t fp[MAX_PATH * 2], pat[MAX_PATH * 2 + 48]; path_of(g_files[i].p, fp);
        wchar_t *ws = wcsrchr(fp, L'\\'); if (!ws) continue; *ws = 0;
        for (int q = 0; q < 2; q++) {
        swprintf(pat, MAX_PATH * 2 + 48, q ? L"%ls\\ZZZ_PSO_3_P.pak" : L"%ls\\ProSoccerOnline-WindowsNoEditor_*.pak", fp);
        WIN32_FIND_DATAW fd; HANDLE h = FindFirstFileW(pat, &fd); if (h == INVALID_HANDLE_VALUE) continue;
        do {
            size_t l = wcslen(fd.cFileName); char nm[300], rel[700]; int listed = 0;
            if (l < 5 || _wcsicmp(fd.cFileName + l - 4, L".pak") || (fd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY)) continue;
            if (!WideCharToMultiByte(CP_UTF8, 0, fd.cFileName, -1, nm, sizeof nm, NULL, NULL)) continue;
            snprintf(rel, sizeof rel, "%.*s%s", dl, g_files[i].p, nm);
            for (int k = 0; k < g_nfiles && !listed; k++) listed = !_stricmp(g_files[k].p, rel);
            if (listed) continue;
            wchar_t old[MAX_PATH * 2 + 300]; swprintf(old, MAX_PATH * 2 + 300, L"%ls\\%ls", fp, fd.cFileName);
            SetFileAttributesW(old, FILE_ATTRIBUTE_NORMAL);
            llog("old add-on pak %s: %s", nm, DeleteFileW(old) ? "removed" : "couldn't be removed");
        } while (FindNextFileW(h, &fd));
        FindClose(h);
        }
    }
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
    if (e->pmap) {                                           /* build 40: only the pieces this PC doesn't have */
        int pr = pc_download(e, url);
        if (pr == 1 && e->fast) {                            /* build 43: the quick way */
            g_ckstep = L""; set_status(ST_CHECKING, L"Checking game files...");
            pr = pc_apply(e);
            if (pr == 1) { pc_free(e); e->need = 0; set_status(ST_DOWNLOADING, L"Downloading..."); return 1; }
            if (pr < 0) { LONGLONG m; rec_delete(); pc_drop(e); m = pc_plan(e); set_status(ST_DOWNLOADING, L"Downloading...");      /* it didn't work out: the pieces the long way */
                if (m >= 0) { InterlockedExchangeAdd64(&g_total, m); pr = pc_download(e, url); } }
        }
        if (pr == 0) return 0;
        if (pr == 1) goto check;
        InterlockedExchangeAdd64(&g_total, e->s);            /* (the normal download after all: the bar counts the whole file) */
    }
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
    while (have < e->s) {                                     /* (build 46g: once, or 8 MB at a time on the backup way in) */
        HINTERNET r = NULL; LONGLONG h0 = have;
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
        if (f == INVALID_HANDLE_VALUE) {
            if (ac_file(e)) ac_failed("create temporary file", GetLastError());
            WinHttpCloseHandle(r); return 0;
        }
        LARGE_INTEGER z; z.QuadPart = have; SetFilePointerEx(f, z, NULL, FILE_BEGIN); SetEndOfFile(f);
        char *buf = (char *)malloc(1 << 18); DWORD got, wr; int ok = 1;     /* (own buffer: 8 files at once) */
        if (!buf) { CloseHandle(f); WinHttpCloseHandle(r); return 0; }
        for (;;) {
            if (!WinHttpReadData(r, buf, 1 << 18, &got)) { ok = 0; break; }
            if (!got) break;
            if (!WriteFile(f, buf, got, &wr, NULL) || wr != got) {
                if (ac_file(e)) ac_failed("write temporary file", GetLastError());
                ok = 0; break;
            }
            have += got; gd_add(got);
            PostMessage(g_wnd, WM_REFRESH, 2, 0);      /* 2 = download progress only */
        }
        free(buf);
        CloseHandle(f); WinHttpCloseHandle(r);
        if (!ok || (have != e->s && !(g_onbk && code == 206 && have > h0))) return 0;
    }
check:;
    char h[65]; int big = e->s >= PAR_MIN, good; wchar_t mp[MAX_PATH * 2 + 8], prog[MAX_PATH * 2 + 8]; swprintf(mp, MAX_PATH * 2 + 8, L"%ls.pcmap", part); swprintf(prog, MAX_PATH * 2 + 8, L"%ls.prog", part);
    if (big) {                                               /* build 44: this takes a while on a hard disk: say so */
        g_ckstep = e->pmap ? L" (2 of 2)" : L""; set_status(ST_CHECKING, L"Checking game files%ls...", TR(g_ckstep));
        HANDLE pf = CreateFileW(part, GENERIC_WRITE, FILE_SHARE_READ, NULL, OPEN_EXISTING, 0, NULL); if (pf != INVALID_HANDLE_VALUE) { FlushFileBuffers(pf); CloseHandle(pf); } }
    good = g_signed && sha256_big(e, part, h, big) && !strcmp(h, e->h2);
    if (!good && ac_file(e)) ac_failed("verify download", ERROR_CRC);
    if (big) set_status(ST_DOWNLOADING, L"Downloading...");
    if (!good && g_signed && big && e->pc && g_cdn[0] && pc_begin(e)) {      /* build 44: not the signed file: only the wrong pieces again, not all of it */
        if (pc_salvage(e, part, mp, 1) && pc_missing(e)) return 0;
        if (!e->pmap || pc_missing(e)) pc_free(e); }                                /* (every piece is right and the file still isn't: the piece list is wrong, the normal download) */
    if (!good) { DeleteFileW(prog); if (e->pmap) { llog("%s: pieces put together but the file doesn't match", e->p); e->pc = 0; } pc_drop(e); DeleteFileW(part); if (from_cdn) e->cdn = 0; return 0; }
    unsigned char *pw = e->pw; e->pw = NULL; pc_free(e);
    SetFileAttributesW(fp, FILE_ATTRIBUTE_NORMAL);
    if (!MoveFileExW(part, fp, MOVEFILE_REPLACE_EXISTING)) {
        if (ac_file(e)) ac_failed("install", GetLastError());
        free(pw); return 0;
    }
    if (ac_file(e)) {
        DWORD err = ac_probe(e);
        if (err) { ac_failed("verify installed file", err); free(pw); return 0; }
        strcpy(ac_installed_hash, e->h2);
        InterlockedExchange(&ac_installed, 1);
        llog("psoac.dll: installed and verified against signed list");
    }
    if (big) { DeleteFileW(mp); DeleteFileW(prog); }
    if (big && g_hst) rec_save(e, fp, pw, g_hst, g_hstn);           /* build 43: what this check found out, for the next update */
    free(pw);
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
            if (!ok) {
                InterlockedExchangeAdd64(&g_done, -t_gd);
                if (ac_file(&g_files[i]) && ac_error) break;
                Sleep(1500);
            }
        }
        if (!ok) {
            if (ac_file(&g_files[i]) && !ac_error) ac_failed("download", ERROR_BAD_NET_RESP);
            g_sm_fail = 1; return 0;
        }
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
#include "phoenix.h"

/* wait for a click, or (auto > 0) retry by itself after that many seconds */
static void wait_click(int auto_secs) {
    for (int t = 0; !g_go; t++) {
        Sleep(100);
        if (auto_secs > 0 && t >= auto_secs * 10) break;
    }
    g_go = 0;
}

/* ------------------------------------------------------------ build 40: "can't reach the server" checks itself why */
static int net_reach(const wchar_t *host) {                      /* any HTTPS answer from this host */
    int ok = 0;
    HINTERNET c = WinHttpConnect(g_ses, host, 443, 0); if (!c) return 0;
    HINTERNET r = WinHttpOpenRequest(c, L"HEAD", L"/", NULL, NULL, NULL, WINHTTP_FLAG_SECURE);
    if (r) { WinHttpSetTimeouts(r, 4000, 4000, 5000, 5000); ok = WinHttpSendRequest(r, WINHTTP_NO_ADDITIONAL_HEADERS, 0, NULL, 0, 0, 0) && WinHttpReceiveResponse(r, NULL); WinHttpCloseHandle(r); }
    WinHttpCloseHandle(c);
    return ok;
}
static int windows_online(void) {                                /* what Windows says about this PC: 1 internet, 0 none, -1 unknown */
    static const GUID clsid = { 0xDCB00C01, 0x570F, 0x4A9B, { 0x8D, 0x69, 0x19, 0x9F, 0xDB, 0xA5, 0x72, 0x3B } };   /* NetworkListManager */
    static const GUID iid   = { 0xDCB00000, 0x570F, 0x4A9B, { 0x8D, 0x69, 0x19, 0x9F, 0xDB, 0xA5, 0x72, 0x3B } };   /* INetworkListManager */
    int res = -1; void **nlm = NULL;
    HRESULT hi = CoInitializeEx(NULL, COINIT_MULTITHREADED);
    if (SUCCEEDED(CoCreateInstance(&clsid, NULL, CLSCTX_ALL, &iid, (void **)&nlm)) && nlm) {
        void **vt = *(void ***)nlm; VARIANT_BOOL on = 0;
        if (SUCCEEDED(((HRESULT (STDMETHODCALLTYPE *)(void *, VARIANT_BOOL *))vt[11])(nlm, &on))) res = on ? 1 : 0;      /* IsConnectedToInternet */
        ((ULONG (STDMETHODCALLTYPE *)(void *))vt[2])(nlm);                                                             /* Release */
    }
    if (SUCCEEDED(hi)) CoUninitialize();
    return res;
}
/* build 40: this PC's DNS can't find the server. The launcher gets around it by itself (dns_fix) but the game can't, so the player is
   asked whether the launcher may set this PC's DNS to Cloudflare's 1.1.1.1. On Yes the launcher starts itself once more with Windows'
   own permission question ("--setdns"); that copy changes the DNS of the adapter the internet goes through and ends. */
typedef struct { ULONG Version; ULONG64 Flags; PWSTR Domain, NameServer, SearchList; ULONG RegistrationEnabled, RegisterAdapterName, EnableLLMNR, QueryAdapterName; PWSTR ProfileNameServer; } PsoDnsSet;   /* Windows' DNS_INTERFACE_SETTINGS */
static DWORD run_netsh(const wchar_t *args) {
    wchar_t cmd[600]; STARTUPINFOW si; PROCESS_INFORMATION pi; DWORD ec = 1; UINT n;
    cmd[0] = L'"'; n = GetSystemDirectoryW(cmd + 1, MAX_PATH); if (!n || n >= MAX_PATH) return 1;
    swprintf(cmd + 1 + n, 600 - 1 - n, L"\\netsh.exe\" %ls", args);
    memset(&si, 0, sizeof si); si.cb = sizeof si; si.dwFlags = STARTF_USESHOWWINDOW; si.wShowWindow = SW_HIDE;
    if (!CreateProcessW(NULL, cmd, NULL, NULL, FALSE, CREATE_NO_WINDOW, NULL, NULL, &si, &pi)) return 1;
    WaitForSingleObject(pi.hProcess, 15000); GetExitCodeProcess(pi.hProcess, &ec); CloseHandle(pi.hProcess); CloseHandle(pi.hThread);
    return ec;
}
static int set_dns_now(void) {                                   /* the "--setdns" copy (has Windows' permission); 0 = done */
    HMODULE ip = LoadLibraryExW(L"iphlpapi.dll", NULL, LOAD_LIBRARY_SEARCH_SYSTEM32), da = LoadLibraryExW(L"dnsapi.dll", NULL, LOAD_LIBRARY_SEARCH_SYSTEM32);
    if (!ip) return 2;
    DWORD (WINAPI *best)(DWORD, DWORD *) = (void *)GetProcAddress(ip, "GetBestInterface");
    DWORD (WINAPI *best6)(void *, DWORD *) = (void *)GetProcAddress(ip, "GetBestInterfaceEx");
    DWORD (WINAPI *to_luid)(ULONG, ULONG64 *) = (void *)GetProcAddress(ip, "ConvertInterfaceIndexToLuid");
    DWORD (WINAPI *to_guid)(const ULONG64 *, GUID *) = (void *)GetProcAddress(ip, "ConvertInterfaceLuidToGuid");
    DWORD (WINAPI *set)(GUID, const PsoDnsSet *) = (void *)GetProcAddress(ip, "SetInterfaceDnsSettings");      /* Windows 10 2004 and newer */
    BOOL (WINAPI *flush)(void) = da ? (void *)GetProcAddress(da, "DnsFlushResolverCache") : NULL;
    struct { short fam; unsigned short port; ULONG flow; unsigned char a[16]; ULONG scope; } v6 = { 23, 0, 0, { 0x26, 0x06, 0x47, 0x00, 0x47, 0x00, 0, 0, 0, 0, 0, 0, 0, 0, 0x11, 0x11 }, 0 };   /* 2606:4700:4700::1111 */
    wchar_t ns4[] = L"1.1.1.1,1.0.0.1", ns6[] = L"2606:4700:4700::1111,2606:4700:4700::1001", a[200];
    DWORD idx = 0, idx6 = 0; ULONG64 luid = 0; GUID g; int done = 0, has6;
    if (!best || best(0x01010101, &idx) || !idx) return 3;       /* the adapter the way to 1.1.1.1 goes through */
    has6 = best6 && !best6(&v6, &idx6) && idx6 == idx;           /* it has IPv6 too: Windows asks an IPv6 DNS first, so that one is set as well */
    if (set && to_luid && to_guid && !to_luid(idx, &luid) && !to_guid(&luid, &g)) {
        PsoDnsSet st; memset(&st, 0, sizeof st); st.Version = 1; st.Flags = 0x0002 /* DNS_SETTING_NAMESERVER */; st.NameServer = ns4;
        done = set(g, &st) == 0;
        if (done && has6) { st.Flags = 0x0003 /* + DNS_SETTING_IPV6 */; st.NameServer = ns6; set(g, &st); }
    }
    if (!done) {                                                 /* older Windows, or the call refused: the same with Windows' netsh */
        swprintf(a, 200, L"interface ipv4 set dnsservers name=%lu source=static address=1.1.1.1 validate=no", idx);
        done = run_netsh(a) == 0;
        if (done) {
            swprintf(a, 200, L"interface ipv4 add dnsservers name=%lu address=1.0.0.1 index=2 validate=no", idx); run_netsh(a);
            if (has6) { swprintf(a, 200, L"interface ipv6 set dnsservers name=%lu source=static address=2606:4700:4700::1111 validate=no", idx); run_netsh(a); }
        }
    }
    if (flush) flush();
    return done ? 0 : 4;
}
static void dns_offer(void) {
    static int asked;                                            /* once a run */
    wchar_t me[MAX_PATH]; SHELLEXECUTEINFOW se; DWORD ec = 1; int ok = 0;
    if (asked) return;
    asked = 1;
    if (MessageBoxW(g_wnd, TR(L"Windows on this PC can't find the PSO UE4 server. That is a DNS problem, usually the internet provider's.\n\n"
                           L"The launcher got around it, but the game can't.\n\n"
                           L"Set this PC's DNS to Cloudflare (1.1.1.1) so the game can connect? Windows will ask for permission once.\n\n"
                           L"You can undo it at any time: Windows Settings > Network & internet > your connection > DNS server assignment > Automatic."),
                    L"PSO UE4 Launcher", MB_YESNO | MB_ICONQUESTION) != IDYES) { llog("DNS question: No"); return; }
    memset(&se, 0, sizeof se); se.cbSize = sizeof se; se.fMask = SEE_MASK_NOCLOSEPROCESS; se.hwnd = g_wnd; se.lpVerb = L"runas"; se.lpParameters = L"--setdns"; se.nShow = SW_HIDE;
    if (!GetModuleFileNameW(NULL, me, MAX_PATH)) return;
    se.lpFile = me;
    if (!ShellExecuteExW(&se) || !se.hProcess) { llog("DNS question: Yes, but Windows' permission question was not accepted"); return; }
    WaitForSingleObject(se.hProcess, 60000); GetExitCodeProcess(se.hProcess, &ec); CloseHandle(se.hProcess);
    for (int t = 0; !ec && t < 3 && !ok; t++) {                  /* does Windows find the server by itself now? */
        DWORD c2 = 0; char *i2;
        Sleep(t ? 4000 : 1500);
        g_dnsfix = 0; i2 = http_get(L"/launcher/info", &c2); ok = i2 && c2 == 200; free(i2);
        if (!ok) g_dnsfix = 1;
    }
    llog("DNS question: Yes -> setting it %s (code %lu); Windows %s the server by itself now", ec ? "failed" : "done", ec, ok ? "finds" : "still doesn't find");
    if (!ok) MessageBoxW(g_wnd, TR(L"The launcher couldn't fix the DNS by itself.\n\nYou can set it by hand: Windows Settings > Network & internet > your connection > DNS server assignment > Manual > IPv4 > 1.1.1.1"),
                         L"PSO UE4 Launcher", MB_ICONINFORMATION);
}
/* /launcher/info got no answer (connection error e0). Returns the answer when the DNS-over-HTTPS route gets through
   (the player sees no error), else NULL with the offline text saying what is wrong. */
static char *offline_check(DWORD e0, DWORD *code) {
    wchar_t ip[48]; int others, on = -1;
    set_status(ST_CONNECTING, L"Checking your connection...");
    g_onbk = 0; if (!g_primary[0]) wcscpy(g_primary, g_server); else if (wcscmp(g_server, g_primary)) wcscpy(g_server, g_primary);   /* build 46g: (the normal way first, also after a run on the backup) */
    g_dnsfix = 0; memset(g_dns, 0, sizeof g_dns);
    others = doh_lookup(g_server, ip);
    if (ip[0]) {
        lstrcpynW(g_dns[0].ip, ip, 48); lstrcpynW(g_dns[0].host, g_server, 128); g_dnsfix = 1;
        char *info = http_get(L"/launcher/info", code);
        if (info && *code == 200) { llog("the server couldn't be reached the normal way (error %lu); connected through a 1.1.1.1 / 8.8.8.8 lookup of its address", e0);
            if (e0 == 12007 /* Windows couldn't look the name up */) dns_offer();
            return info; }
        free(info);
        g_dnsfix = 0; memset(g_dns, 0, sizeof g_dns);
    }
    if (host_ok(g_backup) && _wcsicmp(g_backup, g_primary)) {     /* build 46g: then the backup way in (its own domain, not through Cloudflare), first by Windows' lookup, then 1.1.1.1 / 8.8.8.8 */
        wcscpy(g_server, g_backup);
        for (int k = 0; k < 2; k++) {
            if (k) { if (!doh_lookup(g_server, ip) || !ip[0]) break; lstrcpynW(g_dns[0].ip, ip, 48); lstrcpynW(g_dns[0].host, g_server, 128); g_dnsfix = 1; }
            char *info = http_get(L"/launcher/info", code);
            if (info && *code == 200) { llog("the server couldn't be reached the normal way (error %lu); connected through the backup %ls%s", e0, g_server, k ? " (1.1.1.1 / 8.8.8.8 lookup)" : ""); g_onbk = 1; return info; }
            free(info); g_dnsfix = 0; memset(g_dns, 0, sizeof g_dns);
        }
        llog("the backup %ls couldn't be reached either", g_backup);
        wcscpy(g_server, g_primary);
    }
    if (!others) others = net_reach(L"pso-ue4.com");
    if (!others) on = windows_online();
    llog("can't reach the server: error %lu, other sites %s, Windows says %s", e0, others ? "reachable" : "not reachable", others ? "-" : on == 1 ? "internet" : on == 0 ? "no internet" : "unknown");
    if (tls_error(e0))
        set_status(ST_OFFLINE, L"Can't make a secure connection to the server (its certificate couldn't be verified). Nothing is downloaded until it can. Press Retry.");
    else if (others)
        set_status(ST_OFFLINE, L"Your antivirus, firewall or internet provider is blocking the PSO UE4 server. Allow PSOLauncher.exe in your antivirus and firewall, then press Retry. (error %lu)", e0);
    else if (on == 1 || (on < 0 && e0 != 12007))
        set_status(ST_OFFLINE, L"Your antivirus or firewall is blocking the launcher. Allow PSOLauncher.exe in it, then press Retry. (error %lu)", e0);
    else
        set_status(ST_OFFLINE, L"No internet connection. Check your connection, then press Retry.");
    return NULL;
}

static void save_settings(void);
static void open_id(void) {                     /* build 46g: a random id for this run of the launcher, so the server counts each open game once */
    unsigned char b[16]; if (BCryptGenRandom(NULL, b, 16, BCRYPT_USE_SYSTEM_PREFERRED_RNG)) return;
    for (int i = 0; i < 16; i++) swprintf(g_open_id + 2 * i, 3, L"%02x", b[i]);
}
/* build 46g: the game reads the backup host from ProjectSavedDir()/PsoBackupHost.txt (PsoDns.cpp) = %LOCALAPPDATA%\ProSoccerOnline\Saved
   (PSO Game confirmed), so a player who is blocked from the start still has it. Host only, no newline; written only when it changed. */
static void bk_write(const wchar_t *dir, const char *want) {
    wchar_t fp[MAX_PATH * 2 + 32]; char have[256] = ""; swprintf(fp, MAX_PATH * 2 + 32, L"%ls\\PsoBackupHost.txt", dir);
    FILE *f = _wfopen(fp, L"rb"); if (f) { size_t k = fread(have, 1, sizeof have - 1, f); have[k] = 0; fclose(f); if (!strcmp(have, want)) return; }
    SHCreateDirectoryExW(NULL, dir, NULL);
    f = _wfopen(fp, L"wb"); if (!f) return; fputs(want, f); fclose(f); llog("backup way in written for the game: %ls", fp);
}
static void game_backup(void) {
    wchar_t dir[MAX_PATH * 2]; char want[256]; DWORD n;
    if (!host_ok(g_backup)) return;
    WideCharToMultiByte(CP_UTF8, 0, g_backup, -1, want, sizeof want, NULL, NULL);
    n = GetEnvironmentVariableW(L"LOCALAPPDATA", dir, MAX_PATH);
    if (n && n < MAX_PATH) { wcscat(dir, L"\\ProSoccerOnline\\Saved"); bk_write(dir, want); }
}
/* Called with the game lock held and all download threads joined. */
static void ac_wait_retry(void) {
    g_auto_retry = 0;
    g_go = 0;
    InterlockedExchange(&g_play_pending, 0);
    ac_show_error();
    LeaveCriticalSection(&g_gamecs);
    wait_click(0);
    InterlockedExchange(&ac_installed, 0);
    InterlockedExchange(&ac_error, 0);
}
static DWORD WINAPI worker(LPVOID u) {
    (void)u;
    game_backup();
    for (;;) {
        set_status(ST_CONNECTING, L"Connecting to the server...");
        DWORD code = 0;
        char *info = http_get(L"/launcher/info", &code);
        double ver = 0;
        if (!info || code != 200) {
            DWORD e0 = g_net_err; int answered = info != NULL;
            free(info); info = NULL;
            if (answered) {                                          /* the server (or Cloudflare in front of it) answered with an error */
                llog("the server answered /launcher/info with error %lu", code);
                set_status(ST_OFFLINE, L"The PSO UE4 server answered with an error (%lu). This is not your internet connection. Press Retry in a minute.", code);
            } else info = offline_check(e0, &code);
            if (!info) { g_online = 0; wait_click(30); continue; }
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
        { double op = -1; g_open_on = json_num(info, "open", &op) && op >= 0; if (g_open_on) pl = op; }      /* build 46g: "open" from the server = games open */
        { double eu = -1; g_eu = json_num(info, "eu", &eu) ? eu > 0 : -1; }      /* build 46 */
        wchar_t *notes = json_wstr(info, "notes");
        { wchar_t *bk = json_wstr(info, "backup"); if (bk && host_ok(bk) && wcscmp(bk, g_backup)) { lstrcpynW(g_backup, bk, 128); save_settings(); llog("backup way in: %ls", g_backup); game_backup(); } free(bk); }   /* build 46g */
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
        if (g_repair) InterlockedExchange(&ac_installed, 0);
        if (!ac_entry()) {
            ac_failed("required entry missing or invalid", ERROR_CRC);
            InterlockedExchange(&g_repair, 0);
            ac_wait_retry(); continue;
        }
        LONGLONG need = check_files();
        if (InterlockedExchange(&g_repair, 0)) llog("launcher build %d: repair: %lld bytes to fetch", PSO_BUILD, need);
        if (ac_error) { ac_wait_retry(); continue; }
        if (need && !g_signed) {                 /* build 26: nothing is downloaded from a list the owner didn't sign */
            set_status(ST_ERROR, L"This update isn't approved by " APPROVER_NAME L" yet, so it isn't downloaded (that keeps your PC safe). Trying again in a minute...");
            LeaveCriticalSection(&g_gamecs);
            wait_click(60);
            continue;
        }
        if (!need) {
            g_installed_once = 1;                    /* (also when the chosen folder already had the whole game in it) */
            save_state(); save_cache();
            drop_old_paks();                         /* build 40: the old add-on paks, now in the one pak */
            set_status(ST_READY, L"Up to date \x2022 version %d", g_version);
            if (!game_running()) queue_client(&g_play_after);
            LeaveCriticalSection(&g_gamecs);         /* ... to here */
            if (!g_old_asked && old_game_there() && !InterlockedExchange(&g_old_posted, 1)) PostMessage(g_wnd, WM_ASK_OLD, 0, 0);   /* build 36: 1.6.4 is in: the old 2023 game? (once a run, until answered) */
            if (game_running()) start_monitor();

            /* keep the numbers fresh, and notice a new update while the launcher is open (like Steam) */
            for (int t = 0;; t++) {
                for (int w = 0; w < 200 && !g_recheck; w++) Sleep(100);   /* every 20 s, or at once when the game closes */
                InterlockedExchange(&g_recheck, 0);
                if (g_rescan) break;                 /* build 34: the game was uninstalled: start again from the top */
                t_open = g_state == ST_RUNNING; if (t_open && !g_open_id[0]) open_id();   /* build 46g: while the game runs, this check says so */
                char *i2 = http_get(L"/launcher/info", &code);
                t_open = 0;
                double nv = 0;
                if (i2 && code == 200 && json_num(i2, "lobbies", &lob) && json_num(i2, "players", &pl)) {
                    { double op = -1; g_open_on = json_num(i2, "open", &op) && op >= 0; if (g_open_on) pl = op; }
                    g_lobbies = (int)lob; g_players = (int)pl; g_online = 1;
                    { double eu = -1; g_eu = json_num(i2, "eu", &eu) ? eu > 0 : -1; }
                    PostMessage(g_wnd, WM_REFRESH, 0, 0);
                }
                int newer = i2 && code == 200 && json_num(i2, "version4", &nv) && (int)nv != g_version;
                free(i2);
                EnterCriticalSection(&g_gamecs);     /* build 34: (an uninstall can't slip in between this look and the new state) */
                int again = g_rescan != 0;
                if (!again && newer && (g_state == ST_READY || g_state == ST_CHECKING)) { if (InterlockedExchange(&g_play_pending, 0)) InterlockedExchange(&g_play_after, 1); again = 1; }      /* build 46: Play found an update: the game starts when it is in */     /* re-check files -> update */
                if (!again && g_state == ST_CHECKING) {     /* build 24: the check after the game closed / after Play: nothing new */
                    set_status(ST_READY, L"Up to date \x2022 version %d", g_version);
                    queue_client(&g_play_pending);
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
            while (!(ok = download_file(&g_files[i])) && !ac_error && ++tries < 3) { g_done = before; Sleep(2000); }
            if (!ok && ac_file(&g_files[i]) && !ac_error) ac_failed("download", ERROR_BAD_NET_RESP);
        }
        save_cache();
        free(g_cache); g_cache = NULL; g_ncache = 0; load_cache();   /* remember what was just verified */
        if (ac_error) { ac_wait_retry(); continue; }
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
    return proc_exists(L"ProSoccerOnline-Win64-Shipping.exe") || proc_exists(L"ProSoccerOnline.exe") || proc_exists(L"Phoenix.exe");
#endif
}
static void steam_refresh(void);
static volatile int g_monitoring;
#include "eu_check.h"
/* RUNNING while the game is open; back to PLAY when it closes */
static DWORD WINAPI monitor(LPVOID u) {
    (void)u;
    int seen = 0;
    InterlockedExchange(&eu_delay, 3);
    set_status(ST_RUNNING, L"Pro Soccer Online is running. Have fun!");
    for (int t = 0;; t++) {
        Sleep(1500);
        int r = game_running();
        if (r) { seen = 1; eu_tick(); }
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
static void play_now(int edition,int dx11);
static void play(void) {                          /* build 24: Play looks for an update first (the worker answers with WM_PLAY_NOW or an update) */
    if (ph_blocked(g_ph)) return;
    if (g_state == ST_READY && !game_running() && !g_monitoring) {
        InterlockedExchange(&g_play_pending, 1); set_status(ST_CHECKING, L"Looking for updates..."); InterlockedExchange(&g_recheck, 1); return; }
    if (game_running() && !g_monitoring) start_monitor();
}
static void fr_let_go(void);
/* Both Play and "start after update" come here. A rescan uses the normal
   signed updater, including any server override in PSOLauncher.ini. */
static int ac_before_play(void) {
    if (g_state != ST_READY) return 0;
    if (!TryEnterCriticalSection(&g_gamecs)) {
        InterlockedExchange(&g_play_pending, 1);
        set_status(ST_CHECKING, L"Checking psoac.dll...");
        InterlockedExchange(&g_recheck, 1);
        return 0;
    }
    DWORD err = ac_probe(ac_entry());
    if (err) {
        llog("psoac.dll: pre-launch check failed (error %lu), rescanning", err);
        set_status(ST_CHECKING, L"Checking psoac.dll...");
        InterlockedExchange(&g_play_after, 1);
        InterlockedExchange(&g_rescan, 1);
        InterlockedExchange(&g_recheck, 1);
    }
    LeaveCriticalSection(&g_gamecs);
    return !err;
}
static void play_now(int edition,int dx11) {
    if (ph_blocked(edition) || edition!=g_ph) return;
    fr_let_go();                                  /* build 46: the friends list lets go of Steam before the game starts */
    if (game_running()) { if (!g_stay_open) ShowWindow(g_wnd, SW_HIDE); start_monitor(); return; }
    if (!steam_running()) {
        int a = MessageBoxW(g_wnd, TR(L"Steam isn't running.\n\n"
                                   L"Yes  -  open Steam (then press Play again when it's ready)\n"
                                   L"No  -  play without Steam (Mac or Linux without Steam: GameHub, CrossOver, Wine)"),
                            L"PSO UE4 Launcher", MB_YESNOCANCEL | MB_ICONQUESTION);
        if (a == IDYES) { ShellExecuteW(NULL, L"open", L"steam://open/main", NULL, NULL, SW_SHOWNORMAL); return; }
        if (a != IDNO) return;
    }
    if (edition!=g_ph || g_updating || !ac_before_play()) return;
    wchar_t exe[MAX_PATH * 2];
    wchar_t cmd[PH_CMD_CAP];
    const wchar_t *dir=client_path(edition,dx11,exe);
    if (!team_kit_before_play(dir)) { MessageBoxW(g_wnd,L"Close the game and check access to your team saves before trying again.",L"Team Customization",MB_ICONERROR); return; }
    STARTUPINFOW si = { sizeof si }; PROCESS_INFORMATION pi;
    if (edition) si.dwFlags = STARTF_FORCEOFFFEEDBACK;
    if (!CreateProcessW(exe, ph_command(edition,dx11,exe,cmd), NULL, NULL, FALSE, 0, NULL, dir, &si, &pi)) {
        if (edition) {
            MessageBoxW(g_wnd,L"Could not start Phoenix. Repair the game files and try again.",L"PSO Phoenix",MB_ICONERROR);
            return;
        }
        MessageBoxW(g_wnd, TR(L"Could not start the game. Restart the launcher to repair the files."), L"PSO UE4 Launcher", MB_ICONERROR);
        return;
    }
    CloseHandle(pi.hThread); CloseHandle(pi.hProcess);
    InterlockedExchange(&ac_installed, 0);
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

/* build 35: the rest of the GDI+ flat API the looks draw with (in one place now) */
typedef struct { float X, Y; } GpPointF;
typedef struct { float X, Y, Width, Height; } GpRectF;
int WINAPI GdipFillEllipse(void *, void *, float, float, float, float);
int WINAPI GdipCreateBitmapFromScan0(INT, INT, INT, INT, BYTE *, void **);
int WINAPI GdipGetImageGraphicsContext(void *, void **);
int WINAPI GdipDrawImageRectI(void *, void *, INT, INT, INT, INT);
int WINAPI GdipSetClipRectI(void *, INT, INT, INT, INT, int);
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

#define ARGB(a, r, g, b) ((DWORD)(((a) << 24) | ((r) << 16) | ((g) << 8) | (b)))
static void *ph_icon;
static void *g_banner, *g_avatar, *g_backdrop, *g_logo, *g_bl;
enum { WALL_OBSIDIAN = 5, WALL_GLACIER, WALL_EMBER, WALL_CRIMSON, WALL_COUNT };
static void *g_pso_bg, *g_pso_emblem, *g_pso_ic[3];      /* build 39, the PSO UE4 look: the game's stadium picture, its logo, three of its menu signs (gears, back, play) */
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

/* ------------------------------------------------------------ DPI + fonts
 * Space Grotesk (carried inside this exe) for the opening and for the looks that want it; everything else is Windows' own.
 * Each look makes its own fonts (its fonts routine), again whenever the screen's scale changes. */
#include "fonts.h"
static int g_dpi = 96;
#define S(v) MulDiv((v), g_dpi, 96)
static int g_fonts_ok;
static int g_mont_ok;                                                    /* build 39: Montserrat (the game's own menu font, carried in this exe) was taken by Windows */
static int g_bg_theme = -1;                                              /* the look the kept background was made for (-1 = make it again) */
static HFONT f_small, f_splash, f_splash2;                               /* a small line; the two lines of the opening */
static HFONT k_lbl, k_tag, k_chip, k_sub, k_val, k_title, k_btn, k_btnb, k_btns, k_big, k_h2, k_text, k_hand, k_pct;      /* the Sayo skin's own (see sy_fonts) */
static void skins_fonts(void);
static HFONT mkfont(int px, int weight, const wchar_t *face) {
    return CreateFontW(-S(px), 0, 0, 0, weight, 0, 0, 0, DEFAULT_CHARSET, OUT_TT_PRECIS, CLIP_DEFAULT_PRECIS,
                       CLEARTYPE_QUALITY, DEFAULT_PITCH, face);
}
#define F_BODY L"Segoe UI"
static const wchar_t *f_disp(int bold) { return !g_fonts_ok ? F_BODY : bold ? L"Space Grotesk" : L"Space Grotesk Medium"; }
static void make_fonts(void) {
    HFONT *all[] = { &f_small, &f_splash, &f_splash2 };
    for (unsigned i = 0; i < sizeof all / sizeof *all; i++) if (*all[i]) DeleteObject(*all[i]);
    g_bg_theme = -1;
    f_small = mkfont(12, 400, F_BODY); f_splash = mkfont(30, 700, f_disp(1)); f_splash2 = mkfont(12, g_fonts_ok ? 500 : 600, f_disp(0));
    skins_fonts();
}
#include "ui_kit.h"

/* ------------------------------------------------------------ looks
 * build 35: every look is a skin - its own arrangement of the window, its own letters, buttons, signs, surfaces, pictures
 * and movement - drawn by its own routines (th_*.h; Sayo, the first one, further down in this file). What they share is
 * what the launcher knows and does (the View below), the boxes that can be clicked (Layout) and the machinery that keeps
 * the finished pictures and moves things (the kept pictures and a frame, further down).
 *   PSO UE4    - build 39: the game's own menus in its dark (Moon) dress - its stadium, light on dark grey, Montserrat, its signs (the standard look for new players)
 *   Floodlight - a night match under the lights: black and red, slanted edges, tall narrow letters (the standard look until build 38)
 *   Aurora     - northern lights over frosted glass: thin light letters, round soft shapes
 *   Dusk       - the last light over the stadium: a sunset sky, a low sun, warm frosted glass
 *   Abyss      - deep water: light falling from the surface, clear glass with a cool rim, drifting sparks
 *   Nebula     - deep space: gas clouds and stars at three depths, dark glass with a travelling glow
 *   Sayo       - polka dots and hearts (the skin of build 34, as it was)
 * The colours that say something (online green, offline red) keep their meaning in every look. */
#define NTHEMES 8
typedef struct {
    void (*fonts)(void);                                    /* its fonts, made again for this screen's scale */
    void (*layout)(void);                                   /* fills L from L.W and L.H */
    void (*backdrop)(HDC m, void *G, Surf *s, int phase);   /* what never changes at this window size (kept). phase 0: what lies behind everything (the wall); phase 1: on it, the pictures and the panels' bare surfaces */
    void (*paint)(HDC m, void *G, Surf *s, const RECT *clip);      /* on top of that: text, buttons, signs (kept until something changes; clip = only this part did) */
    void (*settings)(HDC m, void *G, Surf *s);              /* the Settings card (its own kept picture, so it can arrive and leave) */
    void (*fx)(HDC m, Surf *s, float fade);                 /* per frame: what moves (fade 0 .. 1: softly in after the opening, out when closing) */
    void (*chip)(void *G, RECT r);                          /* this look as a small square sign, for the picker in Settings */
    float fps;                                              /* how often its slow movement needs a new frame (0 = it has none) */
    int card;                                               /* how the Settings card arrives: 0 rises and fades in, 1 grows and fades in, 2 in steps (the pixel look) */
    int (*stage)(HDC m, Surf *f, const uint32_t *ui, int kind, double t);      /* optional (NULL = none): the look's own part in the opening and the closing. ui = the kept window. kind 0: the opening at t seconds, on the wall, before the parts rise; 1: the same frame after they did; 2: the closing at t seconds - returns 1 if it made the whole frame itself */
} Skin;
typedef struct {
    const char *id; const wchar_t *name, *about;            /* id: the word in launcher-settings.txt; about: a few words for the settings card */
    DWORD bg, ink, dim;                                     /* the window's own colour, and the two text colours of the opening */
    DWORD veil; float veil_a;                               /* what lies over the window behind Settings */
    const char *was[2];                                     /* looks of build 34 that now mean this one */
    const Skin *skin;
} Theme;
static const Skin SK_PSO, SK_FLOOD, SK_AURORA, SK_DUSK, SK_ABYSS, SK_NEBULA, SK_SAYO, SK_LOADER;
enum { T_PSO, T_FLOOD, T_AURORA, T_DUSK, T_ABYSS, T_NEBULA, T_SAYO, T_LOADER };
static const Theme THEMES[NTHEMES] = {
    { "pso", L"PSO UE4", L"The look of the game itself", 0x1A1A1D, 0xFFFFFF, 0xA6A6AE, 0x000000, 0.62f, { NULL, NULL }, &SK_PSO },
    { "floodlight", L"Floodlight", L"A night match under the lights", 0x050506, 0xFFFFFF, 0xA3A3AD, 0x000000, 0.66f, { "classic", NULL }, &SK_FLOOD },
    { "aurora", L"Aurora", L"Northern lights on frosted glass", 0x050A14, 0xF2F8FF, 0xA9BBD0, 0x03070E, 0.58f, { "midnight", "frost" }, &SK_AURORA },
    { "dusk", L"Dusk", L"The last light over the stadium", 0x0A080C, 0xFFF3E8, 0xC9BCBC, 0x050306, 0.64f, { "sunset", NULL }, &SK_DUSK },
    { "abyss", L"Abyss", L"Light falling into deep water", 0x02101A, 0xEAF8FF, 0x9DBFCC, 0x010A12, 0.60f, { "pitch", NULL }, &SK_ABYSS },
    { "nebula", L"Nebula", L"Drifting through deep space", 0x07070C, 0xF4F3FA, 0xA9A6B9, 0x040408, 0.60f, { NULL, NULL }, &SK_NEBULA },
    { "sayo", L"Sayo", L"Polka dots and hearts", 0x1D0F1B, 0xFFEAF3, 0xC79BB1, 0x12070F, 0.59f, { NULL, NULL }, &SK_SAYO },
    { "loader", L"Loader", L"Black and white glass", 0x070708, 0xF0F0F2, 0x8E8E8E, 0x000000, 0.0f, { NULL, NULL }, &SK_LOADER },      /* build 46: the only look */
};
#define TH (&THEMES[g_theme])
#define IS_LOADER (TH->skin == &SK_LOADER)
static void skins_fonts(void) { for (int i = 0; i < NTHEMES; i++) { int same = 0; for (int k = 0; k < i; k++) same |= THEMES[k].skin->fonts == THEMES[i].skin->fonts; if (!same) THEMES[i].skin->fonts(); } }
#define XA(a, rgb) ((DWORD)(((DWORD)(a) << 24) | ((DWORD)(rgb) & 0xFFFFFFu)))                    /* a colour at a strength 0 .. 255, for GDI+ */
#define XC(rgb) RGB(((rgb) >> 16) & 255, ((rgb) >> 8) & 255, (rgb) & 255)                        /* a colour for text */
#define C_INK   XC(TH->ink)
#define C_DIM   XC(TH->dim)
#define C_GREEN RGB(120, 226, 140)            /* online (every look) */
#define C_RED   RGB(255, 59, 59)              /* offline (every look) */
static int theme_by_id(const char *id) {                                 /* a name it doesn't know = the standard look */
    for (int i = 0; i < NTHEMES; i++) if (!strcmp(THEMES[i].id, id)) return i;
    for (int i = 0; i < NTHEMES; i++) for (int k = 0; k < 2; k++) if (THEMES[i].was[k] && !strcmp(THEMES[i].was[k], id)) return i;
    return T_PSO;
}
/* the Sayo skin's colours (its routines are further down) */
enum { SY_A1 = 0xFF5C9A, SY_A2 = 0xFF9AC1, SY_INK = 0xFFEAF3, SY_MUTED = 0xC79BB1, SY_PLUM = 0x2A1426,      /* pink, rose, text, second lines, a plum for small backgrounds */
       SY_DEEP = 0xD7457F, SY_SHADE = 0x8A2C5C,                          /* the solid edge under the main button; the solid shadow of the headline */
       SY_GOOD = 0x3DDC97, SY_BAD = 0xFF4F7B,                            /* fine / not fine */
       SY_OV = 0x12070F, SY_OV_A = 150 };                                /* (build 34's veil behind Settings; the skin's routines still know it) */
static void sy_heart(void *G, float x, float y, float s, float rot, DWORD argb);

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
static int text_h(HDC dc, HFONT f, const wchar_t *s, int w) {            /* how high s gets when it is broken into lines w wide */
    RECT r = { 0, 0, w, 0 }; SelectObject(dc, f); DrawTextW(dc, s, -1, &r, DT_WORDBREAK | DT_NOPREFIX | DT_CALCRECT | DT_EDITCONTROL); return r.bottom;
}
static void fmt_hours(long long minutes, wchar_t *out, int cap) {
    double h = minutes / 60.0; long long whole = (long long)h; int dec = (int)((h - whole) * 10 + 0.5);
    if (dec == 10) { whole++; dec = 0; }
    wchar_t num[32]; swprintf(num, 32, L"%lld", whole);
    wchar_t grp[48]; int n = (int)wcslen(num), j = 0;
    for (int i = 0; i < n; i++) { grp[j++] = num[i]; if ((n - i - 1) % 3 == 0 && i != n - 1) grp[j++] = L','; }
    grp[j] = 0;
    if (g_lang) { for (wchar_t *q = grp; *q; q++) if (*q == L',') *q = L'.'; swprintf(out, cap, L"%ls,%d saat", grp, dec); }
    else swprintf(out, cap, L"%ls.%d hours", grp, dec);
}
static void fmt_last(long long t, wchar_t *out, int cap) {
    if (t <= 0) { wcscpy(out, TR(L"Never")); return; }
    __time64_t now = _time64(NULL), tt = t; struct tm a, b;
    _localtime64_s(&a, &tt); _localtime64_s(&b, &now);
    static const wchar_t *mtr[] = { L"Oca", L"\x015Eub", L"Mar", L"Nis", L"May", L"Haz", L"Tem", L"A\x011Fu", L"Eyl", L"Eki", L"Kas", L"Ara" };
    static const wchar_t *mon[] = { L"Jan", L"Feb", L"Mar", L"Apr", L"May", L"Jun", L"Jul", L"Aug", L"Sep", L"Oct", L"Nov", L"Dec" };
    __time64_t mid = now - (b.tm_hour * 3600 + b.tm_min * 60 + b.tm_sec);
    if (tt >= mid) wcscpy(out, TR(L"Today"));
    else if (tt >= mid - 86400) wcscpy(out, TR(L"Yesterday"));
    else if (g_lang) { if (a.tm_year == b.tm_year) swprintf(out, cap, L"%d %ls", a.tm_mday, mtr[a.tm_mon]); else swprintf(out, cap, L"%d %ls %d", a.tm_mday, mtr[a.tm_mon], a.tm_year + 1900); }
    else if (a.tm_year == b.tm_year) swprintf(out, cap, L"%ls %d", mon[a.tm_mon], a.tm_mday);
    else swprintf(out, cap, L"%ls %d, %d", mon[a.tm_mon], a.tm_mday, a.tm_year + 1900);
}

/* ------------------------------------------------------------ layout
 * The boxes of everything that can be clicked, and of the window's parts. Each look fills them in its own way (its layout
 * routine); the clicks, the keyboard and the pictures that are kept only ever look at these boxes, so what a look draws
 * for a thing must stay inside that thing's box.
 * part[]: the pieces of the window, each with everything that belongs to it (shadows too). They are what is drawn again
 * when something in them changes, what fades over when their content changes, and what rises one after the other in the
 * opening. part[0] is the title bar. */
#define NPARTS 8
typedef struct { int W, H, M, tb, srow, nparts, setpad, ipad; unsigned dlmask;      /* ipad: how far a button's glow or shadow reaches beyond its box; dlmask: the parts a download's progress changes (bit k = part k) */
                 RECT hero, act, play, bmin, bclose, notes, server, title, gear, change, set, sclose, tog[2], sw[NTHEMES], sfolder, sunin;
                 RECT logo, ntext, part[NPARTS];
                 RECT tab[4], steam, bdisc, bleag, dmenu, drow[2], lang[2], dx[2], play_dx[2], eu, eu2, na, srvrow, friends, you, nlink, status, brepair;      /* build 46: the loader's own boxes */
                 RECT secseg[2], greset, gsty[6], gsl[5], gtn[8], gtog;      /* build 46d: Settings > General / Glass, and the Glass controls */
                 int pdx[NPARTS], pdy[NPARTS], fly; unsigned norise; } Layout;      /* fly: parts come in from pdx/pdy (-1, 0, 1); norise: parts that only fade */
static Layout L;
static int g_rr_cap_dummy;
static void calc_layout_wh(int cw, int ch) {
    memset(&L, 0, sizeof L); L.W = cw; L.H = ch; g_rr_max = S(96); L.setpad = S(40); L.ipad = S(24);
    TH->skin->layout();
    (void)g_rr_cap_dummy;
}
static void calc_layout(HWND h) { RECT rc; GetClientRect(h, &rc); calc_layout_wh(rc.right, rc.bottom); }
static void layout_wh(int cw, int ch) { calc_layout_wh(cw, ch); }
static int in_rect(const RECT *r, int x, int y) { return x >= r->left && x < r->right && y >= r->top && y < r->bottom; }
static RECT rc_make(int x, int y, int w, int h) { RECT r = { x, y, x + w, y + h }; return r; }
static RECT rc_grow(RECT r, int dx, int dy) { InflateRect(&r, dx, dy); return r; }
/* the Settings card in the middle of the window: a heading (head high), five rows (row high: the two switches, the look,
   the game folder, uninstall) and a footer (foot high). Returns where the first row begins; L.set and L.srow are set. */
static int set_card(int cw, int head, int row, int foot) {
    int ch = head + 5 * row + foot; if (cw > L.W - 2 * S(16)) cw = L.W - 2 * S(16); if (ch > L.H - 2 * S(12)) ch = L.H - 2 * S(12);
    int x = (L.W - cw) / 2, y = (L.H - ch) / 2; L.srow = row; SetRect(&L.set, x, y, x + cw, y + ch); return y + head;
}

/* ------------------------------------------------------------ interaction state */
enum { HOT_NONE, HOT_PLAY, HOT_MIN, HOT_CLOSE, HOT_GEAR, HOT_CHANGE, HOT_TAB0, HOT_TAB1, HOT_TAB2, HOT_TAB3, HOT_DISC, HOT_DUE4, HOT_LEAG, HOT_NLINK,
       HOT_SCLOSE, HOT_TOG1, HOT_TOG2, HOT_SFOLDER, HOT_SUNIN, HOT_REPAIR, HOT_DX11, HOT_DX12, HOT_LANG0, HOT_LANG1,
       HOT_SEC0, HOT_SEC1, HOT_GRESET, HOT_GSTY0, HOT_GSTY_LAST = HOT_GSTY0 + 5, HOT_GSL0, HOT_GSL_LAST = HOT_GSL0 + 4, HOT_GTN0, HOT_GTN_LAST = HOT_GTN0 + 7, HOT_GGLINT, HOT_SEC2, HOT_WAL0, HOT_WAL_LAST = HOT_WAL0 + WALL_COUNT - 1,      /* build 46d; 46g: Settings > Wallpaper */
       HOT_THEME, HOT_THEME_LAST = HOT_THEME + NTHEMES - 1, HOT_SOUT, HOT_ORIGINAL, HOT_PHOENIX, HOT_COUNT };      /* HOT_THEME + i = the sign of look i in the picker */
static int g_settings;               /* the settings card is open */
static int g_page;                   /* build 46: the tab shown: 0 Play, 1 Patch notes, 2 Servers, 3 Settings */
static int g_dmenu; static float av_dm;
typedef struct { float frost, refr, rim, see, tinta; int tint, glint; } GlassOpt;      /* build 46d: the liquid glass the player set (th_loader.h) */
static const GlassOpt LG_DEF = { 0.30f, 1.0f, 1.0f, 0.85f, 0.55f, 0, 0 };      /* build 46e: Apple - clear, a little frost, the light stays still */
static GlassOpt g_glo = { 0.25f, 1.0f, 1.0f, 0.75f, 0.55f, 0, 1 };
static int g_setsec, g_drag, g_wall;                                             /* Settings: 0 General, 1 Glass; the Glass slider held (its HOT_ number, 0 = none) */      /* build 46b: the Discord choice is open; how far it has come */
/* before the first install the play bar shows where the game will go, with a button to change it */
static int loc_shown(void) { return !g_installed_once && g_state != ST_DOWNLOADING && !(g_state == ST_NEED && g_done > 0); }
static int g_hot, g_pressed, g_scroll, g_content_h, g_scroll_max;
static int g_focus, g_kbd;           /* build 35: the thing the keyboard is on, and whether to show that (only after Tab or an arrow key was used) */
#ifdef PSO_SHOT
static int g_demo;                   /* test build: the launcher with made-up states (no server, no game files, its own settings folder) */
static int g_robot;                  /* test build: a script moves the mouse and presses keys; the clock is the script's */
static double g_fake_now = -1;       /* test build: the time, when it is not the real one */
static int g_live;                   /* test build: the script runs in the real window on the screen (the real mouse and keys do nothing in it) */
#else
#define g_demo 0
#define g_robot 0
#endif
static int g_have_dir; static double g_free_gb = -1;      /* the game folder is there; free room on its drive (looked at once a second, not for every frame) */
static void slow_facts(void) {
    wchar_t root[4] = { g_game[0], L':', L'\\', 0 }; ULARGE_INTEGER fb;
    if (g_demo) return;                                                  /* (the made-up launcher keeps its made-up facts) */
    g_have_dir = GetFileAttributesW(g_game) != INVALID_FILE_ATTRIBUTES;
    g_free_gb = (g_game[1] == L':' && GetDiskFreeSpaceExW(root, &fb, NULL, NULL)) ? (double)fb.QuadPart / 1073741824.0 : -1;
}
static double g_speed;
static LONGLONG g_last_done;
static float g_spin;                 /* the busy sign's angle (degrees) */
static int spinning(void) { return g_state == ST_DOWNLOADING || g_state == ST_CHECKING || g_state == ST_CONNECTING || g_state == ST_WAITING; }
static POINT g_mouse = { -10000, -10000 }; static int g_mouse_in;

/* ------------------------------------------------------------ time and movement */
static double now_s(void) {
    static LARGE_INTEGER f, t0; LARGE_INTEGER t;
#ifdef PSO_SHOT
    if (g_fake_now >= 0) return g_fake_now;
#endif
    if (!f.QuadPart) { QueryPerformanceFrequency(&f); QueryPerformanceCounter(&t0); }
    QueryPerformanceCounter(&t); return (double)(t.QuadPart - t0.QuadPart) / (double)f.QuadPart;
}
#define INTRO_END 1.90                /* seconds: logo in, name in, logo flies to its place, the parts rise */
#define OUTRO_END 0.40                /* closing: the parts sink away one after the other while the window fades */
static int g_motion = 1, g_intro_on, g_outro_on; static double g_intro0, g_outro0, g_shot_out = -1;
static double outro_t(void) { return g_shot_out >= 0 ? g_shot_out : now_s() - g_outro0; }
static double g_shot_t = -1;          /* preview builds only: a fixed moment of the opening */
static double intro_t(void) { return g_shot_t >= 0 ? g_shot_t : g_intro_on ? now_s() - g_intro0 : 99.0; }
static float ease(double p) { if (p <= 0) return 0; if (p >= 1) return 1; double q = 1 - p; return (float)(1 - q * q * q * q); }
static float seg(double t, double start, double dur) { return ease((t - start) / dur); }

/* build 35: nothing jumps. Every thing that can be pointed at has three values that travel between 0 and 1 - the mouse is
 * over it, it is held down, the keyboard is on it - and the looks draw from those, so a button lights up and settles
 * instead of switching. The same for the switches' knobs, the picker's mark, Settings arriving, the notes scrolling, the
 * download bar and the two numbers of the server. With Animations off (ours or Windows' own) they simply are where they
 * should be. Nothing here ever waits: a click acts at once, the values only follow. */
static float av_hot[HOT_COUNT], av_dn[HOT_COUNT], av_foc[HOT_COUNT], av_tog[2], av_sel[NTHEMES], av_set, av_prog, av_scroll, av_thumb, av_num[2] = { -1, -1 };
static double g_state_t0 = -100, g_pulse_t0 = -100, g_theme_t0 = -100, g_scroll_t0 = -100, g_num_t0 = -100;
static double g_click_t0 = -100; static POINT g_click;                  /* when and where the mouse was last pressed (a look may answer it with light; nothing else reads it) */
static int g_anim_busy = 1;           /* something is still on its way: frames are needed */
static void kick(void) { g_anim_busy = 1; }
static double g_amb_t = 2.0, g_fx_since = -100.0;      /* the clock of a look's own slow movement (it stands still with Animations off); when it may begin to show */
static int g_fx_dyn = 1;              /* 0 = a look's fx draws only its slow movement, not the busy sign and the like (while the window closes) */
static int hits(const RECT *a, const RECT *clip) { RECT t; return !clip || IntersectRect(&t, a, clip); }
static void *graphics_on(HDC m) {
    void *G; GdipCreateFromHDC(m, &G); GdipSetSmoothingMode(G, 4); GdipSetPixelOffsetMode(G, 4); GdipSetInterpolationMode(G, 7); return G;
}

/* ------------------------------------------------------------ what the launcher knows, as the looks show it */
static int g_unin_left;                                                  /* in this run an uninstall left files behind (in use): it can be pressed again */
static int uninstall_possible(void) {
    int st = g_state;
    return (g_installed_once || g_unin_left) && !g_updating && !g_monitoring && !g_play_pending
        && (st == ST_READY || st == ST_NEED || st == ST_OFFLINE || st == ST_ERROR || st == ST_WAITING);
}
static const wchar_t *btn_text(void) {
    if (ph_blocked(g_ph)) return g_lang ? L"Ge\u00e7ici olarak kullan\u0131lam\u0131yor" : L"Temporarily Unavailable";
    switch (g_state) {
    case ST_CONNECTING: return TR(L"CONNECTING");
    case ST_CHECKING:   return TR(L"CHECKING");
    case ST_NEED:       return TR(g_installed_once ? L"UPDATE" : L"INSTALL");
    case ST_DOWNLOADING:return TR(L"DOWNLOADING");
    case ST_READY:      return TR(L"PLAY");
    case ST_RUNNING:    return TR(L"RUNNING");
    case ST_WAITING:    return TR(L"WAITING");
    default:            return TR(L"RETRY");
    }
}
static int btn_enabled(void) { return !ph_blocked(g_ph) && !ph_busy && !g_updating && (g_state == ST_NEED || g_state == ST_READY || g_state == ST_OFFLINE || g_state == ST_ERROR || g_state == ST_WAITING); }
/* does this thing answer to the mouse and the keyboard right now */
static int item_live(int it) {
    if (g_theme == T_LOADER) {                                           /* build 46d: Settings shows General or Glass */
        if (it == HOT_DX11 || it == HOT_DX12)
            return g_settings ? g_setsec == 0 : g_page == 0;
        if (it == HOT_SEC0 || it == HOT_SEC1) return g_settings;
        if (it == HOT_SEC2) return g_settings && g_gpu;                 /* build 46g: Wallpaper (the card's look only) */
        if (it >= HOT_WAL0 && it <= HOT_WAL_LAST) return g_settings && g_gpu && g_setsec == 2;
        if (it >= HOT_GRESET && it <= HOT_GGLINT) return g_settings && g_setsec == 1 && (it != HOT_GSL_LAST || g_glo.tint != 0);
        if (it >= HOT_TOG1 && it <= HOT_LANG1 && g_setsec != 0) return 0; }
    switch (it) {
    case HOT_NONE: case HOT_SOUT: return 0;
    case HOT_PLAY: return !ph_blocked(g_ph) && (btn_enabled() || (IS_LOADER && g_state == ST_DOWNLOADING));      /* build 46: during an update it arms "start the game when it's in" */
    case HOT_REPAIR: return !ph_busy && g_state == ST_READY && g_installed_once && !g_updating && !g_monitoring && !g_play_pending && !game_running();
    case HOT_ORIGINAL: case HOT_PHOENIX:
        return IS_LOADER && g_page==0 && !g_settings && !g_monitoring && g_state!=ST_RUNNING
            && !ph_busy && !g_play_pending && !g_play_after;
    case HOT_NLINK: return g_page == 0 && !g_settings && !IsRectEmpty(&L.nlink);
    case HOT_DUE4: case HOT_LEAG: return g_dmenu;
    case HOT_CHANGE: return loc_shown() && g_state == ST_NEED && !g_updating;
    case HOT_SFOLDER: return g_have_dir;
    case HOT_SUNIN: return uninstall_possible();
    default: return 1; }
}
enum { IC_PLAY, IC_INSTALL, IC_ARROW, IC_BUSY, IC_RUNNING };            /* the main button's sign */
typedef struct {
    int st, en, busy, kind, icon;        /* kind: 0 = go (Play, Install), 1 = Update, 2 = quiet (busy, Retry) */
    int mode;                            /* what the play bar tells: 0 = last played and play time, 1 = the download, 2 = where the game will be installed */
    int on, conn, steam, can_change, have_dir, can_unin, ver, empty, loading;
    const wchar_t *btn, *acct2, *srv, *unin_sub;
    double fr, free_gb;
    wchar_t status[256], sp[96], amt[64], pct[16], loc[96], last[64], hours[64], num[2][16], vtxt[32], name[64], foot[160];
} View;
static void view_get(View *v) {
    memset(v, 0, sizeof *v);
    EnterCriticalSection(&g_cs);
    v->st = g_state; wcsncpy(v->status, g_status, 255); v->empty = !g_notes || !g_notes[0]; v->loading = !g_notes && (g_state == ST_CONNECTING);
    LeaveCriticalSection(&g_cs);
    int st = v->st;
    v->en = btn_enabled(); v->btn = btn_text();
    v->busy = st == ST_RUNNING || st == ST_DOWNLOADING || st == ST_CHECKING || st == ST_CONNECTING;
    v->kind = (st == ST_READY || (st == ST_NEED && !g_installed_once)) ? 0 : (st == ST_NEED) ? 1 : 2;
    v->icon = st == ST_READY ? IC_PLAY : st == ST_RUNNING ? IC_RUNNING : (st == ST_NEED && !g_installed_once) ? IC_INSTALL : spinning() ? IC_BUSY : IC_ARROW;
    if (ph_blocked(g_ph)) {
        v->kind=2; v->icon=0;
        if (st==ST_READY) wcscpy(v->status,g_lang ? L"Oynamak i\u00e7in Phoenix'e ge\u00e7." : L"Switch to Phoenix to play.");
    }
    v->mode = (st == ST_DOWNLOADING || (st == ST_NEED && g_done > 0)) ? 1 : loc_shown() ? 2 : 0;
    if (v->mode == 1) {
        LONGLONG done = g_done, total = g_total; double fr = total ? (double)done / (double)total : 0; if (fr > 1) fr = 1; if (fr < 0) fr = 0;
        v->fr = fr;
        if (st == ST_DOWNLOADING && g_speed > 1) { double left = (double)(total - done) / g_speed;
            if (left < 60) swprintf(v->sp, 96, TR(L"%.1f MB/s  \x2022  %d sec left"), g_speed / 1048576.0, (int)left + 1);
            else swprintf(v->sp, 96, TR(L"%.1f MB/s  \x2022  %d min left"), g_speed / 1048576.0, (int)(left / 60) + 1); }
        swprintf(v->amt, 64, L"%.2f / %.2f GB", (double)done / 1073741824.0, (double)total / 1073741824.0);
        swprintf(v->pct, 16, L"%d%%", (int)(fr * 100));
    }
    v->free_gb = -1; wcscpy(v->loc, L"INSTALL LOCATION");
    if (v->mode == 2) { v->free_gb = g_free_gb; if (g_free_gb >= 0) swprintf(v->loc, 96, L"INSTALL LOCATION  \x2022  %.0f GB FREE", g_free_gb);
        v->can_change = st == ST_NEED && !g_updating; }
    v->steam = g_steam.ok; wcsncpy(v->name, g_steam.name, 63);
    if (g_steam.ok) fmt_last(g_steam.last_played, v->last, 64); else wcscpy(v->last, L"\x2014");
    if (g_steam.ok && g_steam.minutes >= 0) fmt_hours(g_steam.minutes, v->hours, 64); else wcscpy(v->hours, L"\x2014");
    v->acct2 = st == ST_RUNNING ? L"In game" : L"Your Steam account";
    v->on = g_online && st != ST_OFFLINE; v->conn = st == ST_CONNECTING;
    v->srv = v->on ? L"ONLINE" : v->conn ? L"CONNECTING" : L"OFFLINE";
    {   int val[2] = { g_lobbies, g_players };
        for (int i = 0; i < 2; i++) { if (val[i] < 0) wcscpy(v->num[i], L"\x2014"); else swprintf(v->num[i], 16, L"%d", av_num[i] < 0 ? val[i] : (int)(av_num[i] + 0.5f)); } }
    v->ver = g_version; if (g_version) swprintf(v->vtxt, 32, L"VERSION %d", g_version);
    v->have_dir = g_have_dir;
    v->can_unin = uninstall_possible();
    v->unin_sub = TR(v->can_unin ? (g_unin_left && !g_installed_once ? L"Some files were in use and are still there. Close what uses them, then press Uninstall again."
                                                                  : L"Deletes the game files from this PC. Your launcher settings stay.")
                              : !g_installed_once ? L"The game isn't installed on this PC."
                              : L"Not while the game is running or its files are being checked or downloaded.");
    {   static wchar_t fpw[24]; if (!fpw[0]) { unsigned char d[32]; char hx[65]; if (sha256_buf(FILES_PUB, 64, d)) { hex_of(d, 8, hx);
            for (int i = 0, k = 0; i < 16; i++) { if (i && !(i % 4)) fpw[k++] = L' '; fpw[k++] = (wchar_t)toupper((unsigned char)hx[i]); fpw[k] = 0; } } }
        swprintf(v->foot, 160, TR(L"Launcher build %d  \x2022  Updates approved by " APPROVER_NAME L"  \x2022  key %ls"), PSO_BUILD, fpw); }
}
/* the words of the Settings card (the same in every look) */
static const wchar_t *SET_T[2] = { L"Keep the launcher open while playing", L"Animations" };
static const wchar_t *SET_S[2] = { L"Off: the launcher hides when the game starts and comes back when you close the game.",
                                   L"The opening and closing, and everything that moves in the window." };
static int set_on(int i) { return i ? g_anim_pref : g_stay_open; }
/* the look whose name the Settings card shows: the one under the mouse or the keyboard, otherwise the one in use */
static int theme_shown(void) {
    if (g_hot >= HOT_THEME && g_hot <= HOT_THEME_LAST) return g_hot - HOT_THEME;
    if (g_kbd && g_focus >= HOT_THEME && g_focus <= HOT_THEME_LAST) return g_focus - HOT_THEME;
    return g_theme;
}

static void px_add(uint32_t *q, int v) {
    uint32_t c = *q; int b = (int)(c & 255) + v, g = (int)((c >> 8) & 255) + v, r = (int)((c >> 16) & 255) + v;
    if (b > 255) b = 255; if (g > 255) g = 255; if (r > 255) r = 255;
    *q = 0xFF000000u | ((uint32_t)r << 16) | ((uint32_t)g << 8) | (uint32_t)b;
}
static void glow_px(uint32_t *px, int W, int H, float cx, float cy, float R, float peak) {      /* a soft round light, brightest in the middle */
    if (!px || peak < 0.5f || R < 2) return;
    int x0 = (int)(cx - R), x1 = (int)(cx + R) + 1, y0 = (int)(cy - R), y1 = (int)(cy + R) + 1;
    if (x0 < 0) x0 = 0; if (y0 < 0) y0 = 0; if (x1 > W) x1 = W; if (y1 > H) y1 = H;
    for (int y = y0; y < y1; y++) for (int x = x0; x < x1; x++) { float dx = (float)x + 0.5f - cx, dy = (float)y + 0.5f - cy, d = sqrtf(dx * dx + dy * dy) / R;
        if (d >= 1) continue; float f = 1 - d; int v = (int)(peak * f * f + 0.5f); if (v > 0) px_add(px + (size_t)y * W + x, v); }
}

/* circular "refresh" arrow, rotated by deg, centred at cx,cy */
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
static void dot(void *G, int x, int y, int d, DWORD c) { void *b; GdipCreateSolidFill(c, &b); GdipFillEllipseI(G, b, x, y, d, d); GdipDeleteBrush(b); }
static COLORREF fade_col(COLORREF c, float a) {                       /* a colour on the window's own colour at strength a */
    DWORD bg = TH->bg; int br = (int)((bg >> 16) & 255), bgn = (int)((bg >> 8) & 255), bb = (int)(bg & 255);
    int r = br + (int)((GetRValue(c) - br) * a), g = bgn + (int)((GetGValue(c) - bgn) * a), b = bb + (int)((GetBValue(c) - bb) * a);
    return RGB(r, g, b);
}

/* ------------------------------------------------------------ patch notes
 * First line = title, "- " / "* " lines = points, an empty line = a little room. Each look gives its own fonts, colours,
 * distances and the sign in front of a point. measure = 1 only returns the height. */
typedef struct { HFONT title, body; COLORREF c_title, c_body; int gap_title, gap_line, gap_blank, indent;
                 void (*bullet)(void *G, int x, int y, int lh); } NoteStyle;
static int notes_text(HDC m, void *G, const NoteStyle *ns, int x, int y, int w, int measure) {
    EnterCriticalSection(&g_cs);
    const wchar_t *s = g_notes && g_notes[0] ? g_notes : L"";
    int cy = y, first = 1;
    while (*s) {
        const wchar_t *e = s; while (*e && *e != L'\r' && *e != L'\n') e++;
        int n = (int)(e - s);
        wchar_t line[2048]; if (n > 2047) n = 2047; wcsncpy(line, s, n); line[n] = 0;
        wchar_t *t = line; while (*t == L' ') t++;
        if (!*t) cy += ns->gap_blank;
        else {
            int bullet = (t[0] == L'-' || t[0] == L'*' || t[0] == 0x2022) && t[1] == L' ';
            HFONT f = first ? ns->title : ns->body;
            int ix = bullet ? ns->indent : 0;
            const wchar_t *body = bullet ? t + 2 : t;
            RECT r = { x + ix, cy, x + w, cy + 10000 };
            SelectObject(m, f);
            DrawTextW(m, body, -1, &r, DT_WORDBREAK | DT_NOPREFIX | DT_CALCRECT);
            int lh = r.bottom - r.top;
            if (!measure) {
                if (bullet && ns->bullet && G) { TEXTMETRICW tm; GetTextMetricsW(m, &tm); ns->bullet(G, x, cy, tm.tmHeight); }
                r.right = x + w; SetTextColor(m, first ? ns->c_title : ns->c_body);
                DrawTextW(m, body, -1, &r, DT_WORDBREAK | DT_NOPREFIX);
            }
            cy += lh + (first ? ns->gap_title : ns->gap_line);
            first = 0;
        }
        s = e; if (*s == L'\r') s++; if (*s == L'\n') s++;
    }
    LeaveCriticalSection(&g_cs);
    return cy - y;
}
/* the notes in their box: measured, kept inside it, moved by how far they are scrolled. Returns how far they can be
   scrolled (0 = all of it fits). g_scroll is where they should be, av_scroll where they are on their way there. */
static int notes_box(HDC m, void *G, const NoteStyle *ns, RECT box) {
    int w = box.right - box.left, h = box.bottom - box.top; if (w < 8 || h < 8) return 0;
    g_content_h = notes_text(m, NULL, ns, box.left, 0, w, 1);
    int maxs = g_content_h - h; if (maxs < 0) maxs = 0;
    g_scroll_max = maxs;
    if (g_scroll > maxs) g_scroll = maxs; if (g_scroll < 0) g_scroll = 0;
    if (av_scroll > (float)maxs) av_scroll = (float)maxs; if (av_scroll < 0) av_scroll = 0;
    gflush(G);
    SaveDC(m); IntersectClipRect(m, box.left, box.top, box.right, box.bottom);
    GdipSetClipRectI(G, box.left, box.top, w, h, 0);
    notes_text(m, G, ns, box.left, box.top - (int)(av_scroll + 0.5f), w, 0);
    gflush(G); GdipResetClip(G);
    RestoreDC(m, -1);
    return maxs;
}
/* where the scroll bar's thumb is: track from top, th high in all; returns 0 when nothing can be scrolled */
static int notes_thumb(int maxs, int top, int th, int min_len, int *pos, int *len) {
    if (maxs <= 0 || g_content_h <= 0) return 0;
    int t = (int)((double)th * th / g_content_h); if (t < min_len) t = min_len; if (t > th) t = th;
    *len = t; *pos = top + (int)((double)(th - t) * (double)av_scroll / (double)maxs + 0.5); return 1;
}
/* the notes' top and bottom edge melt into the panel while there is more to scroll to: the pixels there go back towards the
   kept background (which holds the panel's bare surface), fully at the edge and not at all fh pixels in */
static const uint32_t *g_bgpx_ro;                                        /* the kept background's pixels (same size as the window) */
static void notes_fades(Surf *s, RECT box, int maxs, int fh) {
    if (maxs <= 0 || !g_bgpx_ro || fh < 2) return;
    float topf = clamp01(av_scroll / (float)fh), botf = clamp01(((float)maxs - av_scroll) / (float)fh);
    for (int k = 0; k < 2; k++) { float f = k ? botf : topf; if (f <= 0.01f) continue;
        for (int i = 0; i < fh; i++) { int yy = k ? box.bottom - 1 - i : box.top + i; if (yy < s->y0 || yy >= s->y1) continue;
            float a = (1.0f - (float)i / (float)fh); a = a * a * f; int ka = (int)(a * 256.0f), ik = 256 - ka;
            uint32_t *q = s->px + (size_t)yy * s->W; const uint32_t *b = g_bgpx_ro + (size_t)yy * s->W;
            for (int xx = imax(box.left, s->x0); xx < imin(box.right, s->x1); xx++) { uint32_t c = q[xx], n = b[xx];
                q[xx] = 0xFF000000u | ((((c >> 16) & 255) * ik + ((n >> 16) & 255) * ka) >> 8 << 16) | ((((c >> 8) & 255) * ik + ((n >> 8) & 255) * ka) >> 8 << 8) | (((c & 255) * ik + (n & 255) * ka) >> 8); } } }
}

/* ------------------------------------------------------------ the server's own picture
 * The server can send a picture for the picture panel (the owner changes it in his panel). Every look shows it in its own
 * frame, in its own way; this keeps it scaled to the size a look asks for (scaling the big picture again for every
 * drawing would be slow). NULL = the server has none: the look shows its own picture. */
static uint32_t *g_ban_px; static int g_ban_w, g_ban_h; static void *g_ban_src;
static const uint32_t *banner_px(int w, int h) {
    const uint32_t *out = NULL;
    if (w <= 0 || h <= 0) return NULL;
    EnterCriticalSection(&g_imgcs);
    if (!g_banner) { free(g_ban_px); g_ban_px = NULL; g_ban_src = NULL; }
    else if (!g_ban_px || g_ban_w != w || g_ban_h != h || g_ban_src != g_banner) {
        void *bmp = NULL, *g2 = NULL;
        free(g_ban_px); g_ban_px = malloc((size_t)w * h * 4); g_ban_w = w; g_ban_h = h; g_ban_src = g_banner;
        if (g_ban_px) { memset(g_ban_px, 0, (size_t)w * h * 4);
            if (GdipCreateBitmapFromScan0(w, h, w * 4, 0x00022009 /* 32-bit, no alpha */, (BYTE *)g_ban_px, &bmp) == 0 && bmp) {
                if (GdipGetImageGraphicsContext(bmp, &g2) == 0 && g2) { GdipSetInterpolationMode(g2, 7); GdipSetPixelOffsetMode(g2, 4);
                    draw_img(g2, g_banner, 0, 0, w, h); GdipFlush(g2, 1); GdipDeleteGraphics(g2); }
                GdipDisposeImage(bmp); } } }
    out = g_ban_px;
    LeaveCriticalSection(&g_imgcs);
    return out;
}
static int banner_there(void) { int b; EnterCriticalSection(&g_imgcs); b = g_banner != NULL; LeaveCriticalSection(&g_imgcs); return b; }
/* the Steam picture, scaled once to the size a look asks for (kept; NULL = none) */
static uint32_t *g_av_px; static int g_av_w; static void *g_av_src;
static const uint32_t *avatar_px(int w) {
    const uint32_t *out = NULL; if (w <= 0) return NULL;
    EnterCriticalSection(&g_imgcs);
    if (!g_avatar) { free(g_av_px); g_av_px = NULL; g_av_src = NULL; }
    else if (!g_av_px || g_av_w != w || g_av_src != g_avatar) {
        void *bmp = NULL, *g2 = NULL;
        free(g_av_px); g_av_px = malloc((size_t)w * w * 4); g_av_w = w; g_av_src = g_avatar;
        if (g_av_px) { memset(g_av_px, 0, (size_t)w * w * 4);
            if (GdipCreateBitmapFromScan0(w, w, w * 4, 0x00022009, (BYTE *)g_av_px, &bmp) == 0 && bmp) {
                if (GdipGetImageGraphicsContext(bmp, &g2) == 0 && g2) { GdipSetInterpolationMode(g2, 7); GdipSetPixelOffsetMode(g2, 4);
                    draw_img(g2, g_avatar, 0, 0, w, w); GdipFlush(g2, 1); GdipDeleteGraphics(g2); }
                GdipDisposeImage(bmp); } } }
    out = g_av_px;
    LeaveCriticalSection(&g_imgcs);
    return out;
}
/* the Steam picture inside a shape (the caller has set the clip), or nothing when there is none */
static void avatar_draw(void *G, int x, int y, int d) {
    EnterCriticalSection(&g_imgcs); draw_img(G, g_avatar, x, y, d, d); LeaveCriticalSection(&g_imgcs);
}

/* ------------------------------------------------------------ the looks */
/* build 39: a look's sign in Settings is a piece of that look's own picture (art.h); the signs drawn by hand (builds 35 to 38) stay
   in the looks' files for the case that a picture does not load */
static void *g_look_pic[NTHEMES];
static void look_pics_load(void) {                                       /* unpacked once: left as JPEGs they would be unpacked again at every drawing */
    static const struct { const unsigned char *d; UINT n; } src[NTHEMES] = { { LOOK_PIC_PSO_JPG, sizeof LOOK_PIC_PSO_JPG }, { LOOK_PIC_FLOOD_JPG, sizeof LOOK_PIC_FLOOD_JPG }, { LOOK_PIC_AURORA_JPG, sizeof LOOK_PIC_AURORA_JPG },
        { LOOK_PIC_DUSK_JPG, sizeof LOOK_PIC_DUSK_JPG }, { LOOK_PIC_ABYSS_JPG, sizeof LOOK_PIC_ABYSS_JPG }, { LOOK_PIC_NEBULA_JPG, sizeof LOOK_PIC_NEBULA_JPG }, { LOOK_PIC_SAYO_JPG, sizeof LOOK_PIC_SAYO_JPG } };
    for (int i = 0; i < NTHEMES; i++) { void *img = load_image_mem(src[i].d, src[i].n), *bmp = NULL, *g2 = NULL; UINT w = 0, h = 0;
        if (!img) continue;
        GdipGetImageWidth(img, &w); GdipGetImageHeight(img, &h);
        if (w && h && GdipCreateBitmapFromScan0((int)w, (int)h, 0, 0x00022009 /* 32-bit, no alpha */, NULL, &bmp) == 0 && bmp) {
            if (GdipGetImageGraphicsContext(bmp, &g2) == 0 && g2) { GdipDrawImageRectI(g2, img, 0, 0, (int)w, (int)h); GdipDeleteGraphics(g2); g_look_pic[i] = bmp; } else GdipDisposeImage(bmp); }
        GdipDisposeImage(img); }
}
static int look_pic(void *G, RECT r, int i) {                            /* look i's sign into r (who calls has set the outline); 0 = there is no picture */
    if (i < 0 || i >= NTHEMES || !g_look_pic[i]) return 0;
    draw_img(G, g_look_pic[i], r.left - 1, r.top - 1, r.right - r.left + 2, r.bottom - r.top + 2); return 1;      /* (a pixel over every edge: no edge that fades out) */
}
#include "th_pso.h"
#include "th_floodlight.h"
#include "th_aurora.h"
#include "th_dusk.h"
#include "th_abyss.h"
#include "th_nebula.h"
/* build 46: the glass (the screen behind the window, blurred) and the friends playing PSO, for the loader look */
static CRITICAL_SECTION g_glcs; static uint32_t *g_gl; static int g_glw, g_glh; static RECT g_glmon; static POINT g_wpos; static unsigned g_gl_seq;      /* (build 46d: one more with each new picture) */
static const uint32_t *g_wallpx_ro;                                      /* the kept wall's pixels */
static CRITICAL_SECTION g_frcs; static wchar_t g_fr_names[8][48]; static int g_fr_n, g_fr_more, g_fr_state;      /* state: 0 looking, 1 read, 2 no Steam, 3 no game */
#include "th_loader.h"

/* ------------------------------------------------------------ the Sayo skin (build 34; since build 35 behind the same table as the other looks)
 * Sayo is not a set of colours for the flat look, it is a look of its own - the night mode of the owner's other app:
 * no picture; a dark plum background with soft pink lights in the corners, a grid of big polka dots and small hearts that
 * drift upward; a glowing ball with a bow, a dashed circle and two orbits with a dot travelling on each; the headline as a
 * sticker (heavy letters, thick outline with round corners, a solid shadow); a main button that is a full pill with a white
 * badge and a solid edge it stands on; chips; round see-through cards. A theme with skin = 1 is drawn by the sy_... routines
 * below instead of the ones every other theme shares, in the same four places (layout_wh gives it a taller play bar for
 * its taller button; its picture panel holds the headline and the ball). Everything is drawn by the
 * launcher itself (GDI+ shapes and Windows' own fonts): no picture files, no new fonts. */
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
    for (int i = 0; i < 2; i++) { float x, y; DWORD core = i ? SY_A2 : SY_A1; int al = (int)(255.0f * fade);
        if (!i) { float a = (float)(t * 6.2831853 / 9.0); x = cx + 0.97f * R * sinf(a); y = cy - 0.97f * R * 0.309f * cosf(a); }      /* once round in 9 seconds */
        else { float a = 3.72f - (float)(t * 6.2831853 / 14.0), qx = 0.82f * R * sinf(a), qy = -0.82f * R * cosf(a); x = cx + 0.375f * qx + 0.377f * qy; y = cy + 0.914f * qy; }   /* the other way, in 14 */
        GdipCreateSolidFill(XA((int)(30.0f * keep), SY_A1), &b); GdipFillEllipse(G, b, x - 2.7f * r, y - 2.7f * r, 5.4f * r, 5.4f * r); GdipDeleteBrush(b);
        GdipCreateSolidFill(XA((int)(52.0f * keep), SY_A1), &b); GdipFillEllipse(G, b, x - 1.8f * r, y - 1.8f * r, 3.6f * r, 3.6f * r); GdipDeleteBrush(b);
        GdipCreateSolidFill(XA(al, sy_dim(0xFFFFFF, ova)), &b); GdipFillEllipse(G, b, x - r, y - r, 2 * r, 2 * r); GdipDeleteBrush(b);
        GdipCreateSolidFill(XA(al, sy_dim(core, ova)), &b); GdipFillEllipse(G, b, x - 0.58f * r, y - 0.58f * r, 1.16f * r, 1.16f * r); GdipDeleteBrush(b); }
    GdipResetClip(G);
}

/* ---- the background: everything soft goes straight into the pixels - the plum gradient, a pink light in two corners and
   one behind the ball, darker edges, the polka dots. */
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
/* ---- build 35: the skin in the new machinery. Its look is the one of build 34. What is new: its boxes are its own
   (sy_layout); what the mouse does travels instead of switching; the keyboard's place shows as a white ring; the busy sign,
   the hearts, the dots on the orbits and the light on the button are its per-frame part (sy_fx); Settings is drawn on its
   own so it can arrive and leave, and its picker shows every look as a small round sign. */
static void sy_backdrop(HDC m, void *G, Surf *s, int phase) { (void)m; (void)G; if (!phase) { sy_orb_place(); sy_soft(s->px, s->W, s->H); } }
static void sy_focus(void *G, RECT r, int rad, float a) {               /* where the keyboard is: a white ring a little outside the thing */
    int o = S(4); if (a <= 0.01f) return;
    rr_pen(G, r.left - o, r.top - o, r.right - r.left + 2 * o, r.bottom - r.top + 2 * o, rad + o, XA((int)(235.0f * a), 0xFFFFFF), 2.0f * SY_DP);
}
/* small pill buttons: kind 0 = pink (the thing to do), 1 = a quiet outline, 2 = an outline that turns red under the mouse (it deletes) */
static void sy_small_button(HDC m, void *G, RECT b, const wchar_t *label, int en, int id, int kind) {
    int w = b.right - b.left, h = b.bottom - b.top; COLORREF tc = RGB(255, 255, 255); float hot = en ? av_hot[id] : 0, dn = en ? av_dn[id] : 0;
    if (kind == 0 && en) { rr_fill(G, b.left + S(4), b.top + S(5), w - S(8), h, h / 2, XA(60 + (int)(36.0f * hot), SY_A1));
        rr_grad_dir(G, b.left, b.top, w, h, h / 2, XA(255, rgb_mix(SY_A1, 0xFF72A8, hot)), XA(255, rgb_mix(SY_A2, 0xFFB0CF, hot)), 1);
        if (dn > 0.01f) rr_fill(G, b.left, b.top, w, h, h / 2, ARGB((int)(46.0f * dn), 120, 20, 70)); }
    else { float red = kind == 2 ? hot : 0;
        rr_fill(G, b.left, b.top, w, h, h / 2, ARGB(en ? 20 + (int)(24.0f * hot) - (int)(10.0f * dn) : 8, 255, 255, 255));
        rr_pen(G, b.left, b.top, w, h, h / 2, en ? XA(130 + (int)(100.0f * hot), kind == 2 ? SY_BAD : SY_A2) : ARGB(26, 255, 255, 255), 1.5f * SY_DP);
        if (red > 0.01f) rr_fill(G, b.left, b.top, w, h, h / 2, XA((int)(240.0f * red), SY_BAD));
        tc = en ? XC(rgb_mix(SY_INK, 0xFFFFFF, red)) : XC(0x9E768C); }
    text_sp(m, k_lbl, tc, b.left + S(1), b.top - S(1), w, h, label, DT_CENTER | DT_VCENTER | DT_SINGLELINE, S(1));
    sy_focus(G, b, h / 2, av_foc[id]);
}
static void sy_toggle(void *G, RECT r, float on, int id) {             /* a fat pill with a white knob that travels */
    int w = r.right - r.left, h = r.bottom - r.top, k = h - S(6); float hot = av_hot[id], kx = (float)(r.left + S(3)) + on * (float)(w - S(6) - k), kr = (float)k * 0.5f;
    rr_fill(G, r.left, r.top, w, h, h / 2, XA(80 + (int)(40.0f * hot), SY_MUTED));
    if (on > 0.01f) { rr_fill(G, r.left + S(4), r.top + S(5), w - S(8), h, h / 2, XA((int)((66.0f + 34.0f * hot) * on), SY_A1));
        rr_grad_dir(G, r.left, r.top, w, h, h / 2, XA((int)(255.0f * on), rgb_mix(SY_A1, 0xFF72A8, hot)), XA((int)(255.0f * on), rgb_mix(SY_A2, 0xFFB0CF, hot)), 1); }
    g_disc(G, kx + kr, (float)(r.top + S(4)) + kr, kr, ARGB(70, 120, 40, 80)); g_disc(G, kx + kr, (float)(r.top + S(3)) + kr, kr, SY_WHITE);
    sy_focus(G, r, h / 2, av_foc[id]);
}
/* a look in the picker: its sign in a white ring; the one in use gets a second ring */
static void sy_pick(void *G, RECT r, int i) {
    float sel = av_sel[i], hot = av_hot[HOT_THEME + i], foc = av_foc[HOT_THEME + i], g = (float)S(2) * hot * (1 - sel), d = (float)(r.right - r.left) + 2 * g, x = (float)r.left - g, y = (float)r.top - g; void *p, *pen;
    g_disc(G, x + d * 0.5f + SF(1), y + d * 0.5f + SF(3), d * 0.5f, ARGB(80, 0, 0, 0));
    GdipCreatePath(0, &p); GdipAddPathEllipse(p, x, y, d, d); GdipSetClipPath(G, p, 0); GdipDeletePath(p);
    { RECT q = { (int)floorf(x), (int)floorf(y), (int)ceilf(x + d), (int)ceilf(y + d) }; THEMES[i].skin->chip(G, q); }
    GdipResetClip(G);
    GdipCreatePen1(SY_WHITE, 2.4f * SY_DP, 2, &pen); GdipDrawEllipse(G, pen, x + 1.2f * SY_DP, y + 1.2f * SY_DP, d - 2.4f * SY_DP, d - 2.4f * SY_DP); GdipDeletePen(pen);
    if (sel > 0.01f) { float o = SF(5) * (0.35f + 0.65f * sel); GdipCreatePen1(XA((int)(255.0f * sel), 0xFFFFFF), 1.7f * SY_DP, 2, &pen); GdipDrawEllipse(G, pen, x - o, y - o, d + 2 * o, d + 2 * o); GdipDeletePen(pen); }
    if (foc > 0.01f) { float o = SF(9); GdipCreatePen1(XA((int)(220.0f * foc), SY_A2), 1.8f * SY_DP, 2, &pen); GdipDrawEllipse(G, pen, x - o, y - o, d + 2 * o, d + 2 * o); GdipDeletePen(pen); }
}
/* this look as a small sign: plum, polka dots, a pink heart */
static void sy_emblem(void *G, RECT r) {
    if (look_pic(G, r, T_SAYO)) return;                                  /* build 39 */
    int w = r.right - r.left, h = r.bottom - r.top; float u = (float)w / 28.0f, cx = (float)(r.left + r.right) * 0.5f, cy = (float)(r.top + r.bottom) * 0.5f;
    vgrad(G, r.left, r.top, w, h, XA(255, 0x3C1B38), XA(255, 0x241021));
    g_disc(G, (float)r.left + 5.0f * u, (float)r.top + 6.0f * u, 4.4f * u, XA(64, 0xFF96C3)); g_disc(G, (float)r.left + 23.5f * u, (float)r.top + 22.0f * u, 4.8f * u, XA(64, 0xFF96C3));
    g_disc(G, (float)r.left + 24.0f * u, (float)r.top + 5.0f * u, 2.6f * u, XA(48, 0xFF96C3)); g_disc(G, (float)r.left + 4.0f * u, (float)r.top + 23.0f * u, 2.4f * u, XA(48, 0xFF96C3));
    sy_heart(G, cx, cy + 0.8f * u, 6.0f * u, 0, XA(255, SY_A1)); sy_heart(G, cx - 1.9f * u, cy - 1.2f * u, 1.5f * u, -0.3f, ARGB(150, 255, 255, 255));
}

/* ---- the top bar */
static void sy_title(HDC m, void *G) {
    RECT t = L.title, lr = L.logo; int h = t.bottom - t.top, sp = S(3), cy = t.top + h / 2, lg = lr.right - lr.left;
    EnterCriticalSection(&g_imgcs);
    if (g_logo) GdipDrawImageRectRectI(G, g_logo, lr.left, lr.top, lg, lg, 0, 0, 128, 128, 2, NULL, NULL, NULL);
    LeaveCriticalSection(&g_imgcs);
    int bs = S(22), bx = lr.right + S(9), tx = bx + bs + S(8), w1 = text_w_sp(m, k_title, L"PSO UE4", sp);
    sy_bow(G, (float)bx + (float)bs * 0.5f, (float)cy, (float)bs);
    text_sp(m, k_title, XC(SY_A1), tx, t.top - S(1), w1 + S(8), h, L"PSO UE4", DT_SINGLELINE | DT_VCENTER, sp);
    {   int sp2 = S(1), w2 = text_w_sp(m, k_tag, L"LAUNCHER", sp2), px0 = tx + w1 + S(12), pw = w2 + S(18), ph = S(18), py = cy - ph / 2;      /* a pink pill tag */
        rr_grad_dir(G, px0, py, pw, ph, ph / 2, XA(255, SY_A1), XA(255, SY_A2), 1);
        text_sp(m, k_tag, RGB(255, 255, 255), px0 + S(9), py - S(1), w2 + S(8), ph, L"LAUNCHER", DT_SINGLELINE | DT_VCENTER, sp2); }
}
static void sy_window_buttons(void *G) {                                /* settings, minimise, close */
    RECT bs[3] = { L.gear, L.bmin, L.bclose }; int ids[3] = { HOT_GEAR, HOT_MIN, HOT_CLOSE };
    for (int i = 0; i < 3; i++) {
        RECT r = bs[i]; int w = r.right - r.left, h = r.bottom - r.top, cx = (r.left + r.right) / 2, cy = (r.top + r.bottom) / 2, k = S(4); float hot = av_hot[ids[i]], dn = av_dn[ids[i]];
        DWORD c = XA(240 + (int)(15.0f * hot), rgb_mix(SY_MUTED, i == 2 ? 0xFFFFFF : SY_A1, hot)); void *pen;
        if (hot > 0.01f) rr_fill(G, r.left, r.top, w, h, S(11), i == 2 ? XA((int)((255.0f - 50.0f * dn) * hot), SY_BAD) : ARGB((int)((40.0f + 34.0f * dn) * hot), 255, 130, 180));
        GdipCreatePen1(c, (float)S(2) * 0.7f, 2, &pen);
        if (i == 0) { int q = S(6); GdipDrawLineI(G, pen, cx - q, cy - S(3), cx + q, cy - S(3)); GdipDrawLineI(G, pen, cx - q, cy + S(3), cx + q, cy + S(3));
            dot(G, cx + S(1), cy - S(6), S(6), c); dot(G, cx - S(6), cy, S(6), c); }
        else if (i == 1) GdipDrawLineI(G, pen, cx - k, cy, cx + k, cy);
        else { GdipDrawLineI(G, pen, cx - k, cy - k, cx + k, cy + k); GdipDrawLineI(G, pen, cx - k, cy + k, cx + k, cy - k); }
        GdipDeletePen(pen);
        sy_focus(G, r, S(11), av_foc[ids[i]]);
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
static int sy_busy_on; static float sy_busy_cx, sy_busy_cy;             /* where the turning ring goes (drawn per frame, see sy_fx) */
static void sy_play(HDC m, void *G) {
    sy_busy_on = 0;
    RECT r = L.play; int w = r.right - r.left, h = r.bottom - r.top, en = btn_enabled(), rad = h / 2; float dp = SY_DP;
    float hot = en ? av_hot[HOT_PLAY] : 0, down = en ? av_dn[HOT_PLAY] : 0, lift = hot * (1 - down);
    int busy = g_state == ST_RUNNING || g_state == ST_DOWNLOADING || g_state == ST_CHECKING || g_state == ST_CONNECTING;
    int kind = (g_state == ST_READY || (g_state == ST_NEED && !g_installed_once)) ? 0 : (g_state == ST_NEED) ? 1 : 2;
    int y = r.top + (int)floorf((float)S(4) * down - (float)S(2) * lift + 0.5f), bd = S(44), bx = r.left + S(11), by = y + (h - bd) / 2, cxb = bx + bd / 2, cyb = by + bd / 2, tx = bx + bd + S(14), tw = r.right - tx - S(12);
    const wchar_t *t = btn_text(); DWORD ic = XA(255, SY_A1); void *pen, *b;
    if (kind != 2) {
        for (int i = 7; i >= 1; i--) rr_fill(G, r.left + S(8) - S(i * 3), r.top + S(10) - S(i * 2), w - S(16) + S(i * 6), h - S(8) + S(i * 4), rad + S(i * 2), XA((60 + (int)(26.0f * hot)) / (i + 1), SY_A1));
        rr_fill(G, r.left, r.top + S(7), w, h, rad, XA(255, SY_DEEP));                                     /* the solid edge it stands on */
        rr_grad_dir(G, r.left, y, w, h, rad, XA(255, rgb_mix(SY_A1, 0xFF6CA5, lift)), XA(255, rgb_mix(SY_A2, 0xFFAACC, lift)), 1);
        { int x0 = r.left + rad, x1 = r.right - rad, mid = (x0 + x1) / 2, a = 150 - (int)(90.0f * down), hy = y + S(5), hh = S(2) > 1 ? S(2) - 1 : 1;
          hgrad(G, x0, hy, mid - x0, hh, ARGB(0, 255, 255, 255), ARGB(a, 255, 255, 255)); hgrad(G, mid, hy, x1 - mid, hh, ARGB(a, 255, 255, 255), ARGB(0, 255, 255, 255)); }
        rr_pen(G, r.left + S(1), y + S(1), w - S(2), h - S(2), rad - S(1), SY_WHITE, 2.7f * dp);            /* the white ring */
        dot(G, bx + S(1), by + S(3), bd, ARGB(80, 130, 20, 76)); dot(G, bx, by, bd, SY_WHITE);
        text_sp(m, k_btn, RGB(224, 88, 142), tx, y + S(9), tw, S(40), t, DT_SINGLELINE | DT_END_ELLIPSIS, S(2));      /* (a solid shadow two pixels under the letters) */
        text_sp(m, k_btn, RGB(255, 255, 255), tx, y + S(7), tw, S(40), t, DT_SINGLELINE | DT_END_ELLIPSIS, S(2));
        text(m, k_btns, RGB(255, 242, 247), tx + S(1), y + S(39), tw, S(18), L"Pro Soccer Online", DT_SINGLELINE | DT_END_ELLIPSIS);
    } else {
        sy_shadow(G, r.left, y, w, h, rad, 80);
        rr_fill(G, r.left, y, w, h, rad, ARGB(en ? 24 + (int)(16.0f * lift) - (int)(6.0f * down) : 20, 255, 255, 255));
        if (g_state == ST_DOWNLOADING && g_total > 0) {                  /* how far the download is, also along the pill's bottom edge */
            double fr = (double)g_done / (double)g_total; if (fr > 1) fr = 1; if (fr < 0) fr = 0;
            void *clip = rr_path(r.left, y, w, h, rad); GdipSetClipPath(G, clip, 0);
            hgrad(G, r.left, y + h - S(5), (int)((double)w * fr), S(5), XA(255, SY_A1), XA(255, SY_A2));
            GdipResetClip(G); GdipDeletePath(clip); }
        rr_pen(G, r.left + S(1), y + S(1), w - S(2), h - S(2), rad - S(1), XA(50 + (int)(160.0f * hot), rgb_mix(0xFFD6E8, SY_A2, hot)), 1.8f * dp);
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
    } else {                                                             /* update, retry: the round arrow; working: a ring that turns (drawn per frame, see sy_fx) */
        sy_busy_on = 1; sy_busy_cx = (float)cxb; sy_busy_cy = (float)cyb;
        if (!spinning()) draw_update_arrow(G, sy_busy_cx, sy_busy_cy, (float)S(9), 0.0f, ic);
    }
    { RECT fr = { r.left, y, r.right, y + h }; sy_focus(G, fr, rad, av_foc[HOT_PLAY]); }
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
        int can = g_state == ST_NEED && !g_updating, ix = sx, iy = cyc - S(12), tw = L.change.left - S(14) - (sx + S(36));
        wchar_t lbl[96] = L"INSTALL LOCATION"; void *pen, *p;
        if (g_free_gb >= 0) swprintf(lbl, 96, L"INSTALL LOCATION  \x2022  %.0f GB FREE", g_free_gb);
        if (text_w_sp(m, k_tag, lbl, S(1)) > tw) wcscpy(lbl, L"INSTALL LOCATION");      /* (a narrow window: say less rather than cut it off) */
        if (text_w_sp(m, k_tag, lbl, S(1)) > tw) wcscpy(lbl, L"LOCATION");
        GdipCreatePen1(XA(255, SY_A2), (float)S(2) * 0.85f, 2, &pen);
        p = rr_path(ix, iy + S(5), S(24), S(18), S(4)); GdipDrawPath(G, pen, p); GdipDeletePath(p);
        GdipDrawLineI(G, pen, ix + S(3), iy + S(5), ix + S(3), iy + S(2)); GdipDrawLineI(G, pen, ix + S(3), iy + S(2), ix + S(10), iy + S(2)); GdipDrawLineI(G, pen, ix + S(10), iy + S(2), ix + S(13), iy + S(5));
        GdipDeletePen(pen);
        text_sp(m, k_tag, XC(SY_A1), sx + S(36), cyc - S(19), tw, S(18), lbl, DT_SINGLELINE | DT_END_ELLIPSIS, S(1));
        text(m, k_val, XC(SY_INK), sx + S(36), cyc - S(2), tw, S(24), g_game, DT_SINGLELINE | DT_PATH_ELLIPSIS);
        sy_small_button(m, G, L.change, L"CHANGE", can, HOT_CHANGE, 1);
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
static void sy_note_heart(void *G, int x, int y, int lh) { (void)lh; sy_heart(G, (float)(x + S(8)), (float)(y + S(10)), SY_DP * 4.4f, 0, XA(255, SY_A1)); }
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
        wchar_t v[16]; if (val[i] >= 0) swprintf(v, 16, L"%d", av_num[i] < 0 ? val[i] : (int)(av_num[i] + 0.5f)); else wcscpy(v, L"\x2014");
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
    if (L.ntext.bottom - L.ntext.top > S(30)) {
        NoteStyle ns = { k_h2, k_text, XC(SY_INK), RGB(212, 194, 202), S(12), S(6), S(10), S(20), sy_note_heart }; int none;
        EnterCriticalSection(&g_cs); none = !g_notes || !g_notes[0]; LeaveCriticalSection(&g_cs);
        if (none) text(m, k_h2, XC(SY_INK), L.ntext.left, L.ntext.top, L.ntext.right - L.ntext.left, S(26), L"No patch notes yet.", DT_SINGLELINE | DT_END_ELLIPSIS);
        else { int maxs = notes_box(m, G, &ns, L.ntext), pos, len;
            if (notes_thumb(maxs, L.ntext.top, L.ntext.bottom - L.ntext.top, S(30), &pos, &len)) rr_fill(G, n.right - S(14), pos, S(5), len, S(3), XA(96 + (int)(100.0f * av_thumb), SY_A2)); }
    }
}

/* ---- Settings: its card (the veil behind it is the machinery's) */
static void sy_settings(HDC m, void *G, Surf *sf) {
    RECT s = L.set; int sw = s.right - s.left, x = s.left + S(24), top = s.top + S(54) + S(17), row = L.srow; float dp = SY_DP; View v; view_get(&v); (void)sf;
    sy_glass(G, s, S(24), 1);
    sy_bow(G, (float)(x + S(10)), (float)(s.top + S(28)), (float)S(21));
    text_sp(m, k_lbl, XC(SY_A1), x + S(28), s.top + S(16), S(200), S(22), L"SETTINGS", DT_SINGLELINE | DT_VCENTER, S(2));
    {   RECT r = L.sclose; int w = r.right - r.left, h = r.bottom - r.top, cx = (r.left + r.right) / 2, cy = (r.top + r.bottom) / 2, k = S(4); float hot = av_hot[HOT_SCLOSE]; void *pen;
        rr_fill(G, r.left, r.top, w, h, h / 2, ARGB(22, 255, 255, 255)); if (hot > 0.01f) rr_fill(G, r.left, r.top, w, h, h / 2, ARGB((int)(40.0f * hot), 255, 130, 180));
        rr_pen(G, r.left, r.top, w, h, h / 2, XA(44 + (int)(156.0f * hot), rgb_mix(0xFFD6E8, SY_A2, hot)), 1.4f * dp);
        GdipCreatePen1(XA(255, rgb_mix(SY_INK, SY_A1, hot)), (float)S(2) * 0.75f, 2, &pen);
        GdipDrawLineI(G, pen, cx - k, cy - k, cx + k, cy + k); GdipDrawLineI(G, pen, cx - k, cy + k, cx + k, cy - k); GdipDeletePen(pen);
        sy_focus(G, r, h / 2, av_foc[HOT_SCLOSE]); }
    { void *b; GdipCreateSolidFill(XA(44, 0xFF96C3), &b);                 /* a pink hairline under the heading, between the rows and above the footer */
      for (int i = 0; i <= 5; i++) GdipFillRectangleI(G, b, s.left + S(22), s.top + S(54) + i * row, sw - S(44), 1);
      GdipDeleteBrush(b); }
    for (int i = 0; i < 2; i++) { RECT t = L.tog[i]; int by = top + i * row, tw = t.left - S(18) - x;
        text(m, k_val, XC(SY_INK), x, by - S(5), tw, S(22), SET_T[i], DT_SINGLELINE | DT_END_ELLIPSIS);
        text(m, k_sub, XC(SY_MUTED), x, by + S(19), tw, S(36), SET_S[i], DT_WORDBREAK);
        sy_toggle(G, t, av_tog[i], i ? HOT_TOG2 : HOT_TOG1); }
    {   int by = top + 2 * row, tw = L.sw[0].left - S(24) - x, show = theme_shown();
        wchar_t line[96]; swprintf(line, 96, L"%ls  \x2022  %ls", THEMES[show].name, THEMES[show].about);
        text(m, k_val, XC(SY_INK), x, by - S(5), tw, S(22), L"Theme", DT_SINGLELINE);
        text(m, k_sub, XC(SY_MUTED), x, by + S(19), tw, S(36), line, DT_WORDBREAK);
        for (int i = 0; i < NTHEMES; i++) sy_pick(G, L.sw[i], i); }
    {   RECT b = L.sfolder; int by = top + 3 * row, tw = b.left - S(18) - x;
        text(m, k_val, XC(SY_INK), x, by - S(5), tw, S(22), L"Game folder", DT_SINGLELINE);
        text(m, k_sub, XC(SY_MUTED), x, by + S(19), tw, S(18), g_game, DT_SINGLELINE | DT_PATH_ELLIPSIS);
        sy_small_button(m, G, b, L"OPEN", v.have_dir, HOT_SFOLDER, 0); }
    {   RECT b = L.sunin; int by = top + 4 * row, tw = b.left - S(18) - x;
        text(m, k_val, XC(SY_INK), x, by - S(5), tw, S(22), L"Uninstall the game", DT_SINGLELINE);
        text(m, k_sub, XC(SY_MUTED), x, by + S(19), tw, S(36), v.unin_sub, DT_WORDBREAK);
        sy_small_button(m, G, b, L"UNINSTALL", v.can_unin, HOT_SUNIN, 2); }
    text(m, f_small, XC(0x9E768C), x, s.bottom - S(34), sw - S(48), S(18), v.foot, DT_SINGLELINE | DT_END_ELLIPSIS);
}

/* ---- the skin's boxes: the arrangement of build 34 (title bar, picture card, play bar, patch notes beside the server card) */
static void sy_layout(void) {
    int gap = S(14), acth = S(104), rw = S(330);
    L.M = S(20); L.tb = S(58); g_rr_max = S(64); L.ipad = S(30);
    int heroH = (L.W - 2 * L.M) * 10 / 38, maxH = L.H - L.tb - gap - acth - gap - S(200) - L.M;
    if (heroH > maxH) heroH = maxH; if (heroH > S(380)) heroH = S(380); if (heroH < S(160)) heroH = S(160);
    SetRect(&L.hero, L.M, L.tb, L.W - L.M, L.tb + heroH);
    SetRect(&L.act, L.M, L.hero.bottom + gap, L.W - L.M, L.hero.bottom + gap + acth);
    SetRect(&L.play, L.act.left + S(18), L.act.top + S(16), L.act.left + S(18) + S(252), L.act.top + S(16) + S(66));
    SetRect(&L.bclose, L.W - L.M - S(32), S(13), L.W - L.M, S(45));
    SetRect(&L.bmin, L.W - L.M - S(72), S(13), L.W - L.M - S(40), S(45));
    SetRect(&L.gear, L.W - L.M - S(112), S(13), L.W - L.M - S(80), S(45));
    SetRect(&L.title, L.M, S(13), L.M + S(260), S(45));
    { int lg = S(20), th = L.title.bottom - L.title.top; SetRect(&L.logo, L.title.left + S(12), L.title.top + (th - lg) / 2, L.title.left + S(12) + lg, L.title.top + (th - lg) / 2 + lg); }
    { int r = L.act.right - S(274) - S(22), w = S(92), hh = S(30), y = L.act.top + (acth - hh) / 2; SetRect(&L.change, r - w, y, r, y + hh); }
    { int cy = L.act.bottom + gap; SetRect(&L.notes, L.M, cy, L.W - L.M - rw - gap, L.H - L.M); SetRect(&L.server, L.W - L.M - rw, cy, L.W - L.M, L.H - L.M); }
    SetRect(&L.ntext, L.notes.left + S(24), L.notes.top + S(52), L.notes.right - S(28), L.notes.bottom - S(20));
    L.nparts = 4; SetRect(&L.part[0], 0, 0, L.W, L.tb - S(6)); L.part[1] = rc_grow(L.hero, S(6), S(12)); L.part[2] = rc_grow(L.act, S(6), S(12));
    { RECT c; UnionRect(&c, &L.notes, &L.server); L.part[3] = rc_grow(c, S(6), S(12)); }
    L.dlmask = (1u << 2) | (1u << 3);
    {   int top = set_card(S(520), S(54), S(76), S(50)) + S(17), row = L.srow, x = L.set.left, y = L.set.top, cw = L.set.right - L.set.left, rx = x + cw - S(24);
        SetRect(&L.sclose, x + cw - S(48), y + S(13), x + cw - S(18), y + S(43));
        for (int i = 0; i < 2; i++) SetRect(&L.tog[i], rx - S(50), top + i * row - S(2), rx, top + i * row + S(26));
        { int d = S(28), g2 = S(12), x0 = rx - (NTHEMES * d + (NTHEMES - 1) * g2), sy = top + 2 * row - S(2); for (int i = 0; i < NTHEMES; i++) SetRect(&L.sw[i], x0 + i * (d + g2), sy, x0 + i * (d + g2) + d, sy + d); }
        SetRect(&L.sfolder, rx - S(118), top + 3 * row - S(3), rx, top + 3 * row + S(27));
        SetRect(&L.sunin, rx - S(118), top + 4 * row - S(3), rx, top + 4 * row + S(27)); }
}
static void sy_paint(HDC m, void *G, Surf *s, const RECT *clip) {
    (void)s;
    if (hits(&L.part[0], clip)) { sy_title(m, G); sy_window_buttons(G); }
    if (hits(&L.part[1], clip)) sy_hero(m, G);
    if (hits(&L.part[2], clip)) sy_action(m, G);
    if (hits(&L.part[3], clip)) sy_cards(m, G);
}
/* now and then a light runs over the main button */
static void sy_sheen(Surf *s) {
    if (!(g_motion && g_state == ST_READY && !g_updating && g_hot != HOT_PLAY) || fmod(now_s(), 6.5) >= 0.95) return;
    RECT r = L.play; int w = r.right - r.left, h = r.bottom - r.top, rad = g_rr_max < h / 2 ? g_rr_max : h / 2;
    float p = (float)(fmod(now_s(), 6.5) / 0.95), half = (float)S(34); p = p * p * (3 - 2 * p);
    float cxs = (float)r.left - half * 2 + ((float)w + half * 4) * p;
    for (int y = imax(r.top, s->y0); y < imin(r.bottom, s->y1); y++) {
        int dy = y < r.top + rad ? r.top + rad - y : y >= r.bottom - rad ? y - (r.bottom - rad - 1) : 0;
        for (int x = imax(r.left, s->x0); x < imin(r.right, s->x1); x++) {
            int dx = x < r.left + rad ? r.left + rad - x : x >= r.right - rad ? x - (r.right - rad - 1) : 0;
            if (dx && dy && dx * dx + dy * dy > rad * rad) continue;
            float d = fabsf(((float)x + (float)(y - r.top) * 0.5f) - cxs) / half; if (d >= 1) continue;
            float k = (1 - d) * (1 - d) * 0.34f; uint32_t c = s->px[(size_t)y * s->W + x];
            int rr = (c >> 16) & 255, gg = (c >> 8) & 255, bb = c & 255;
            rr += (int)((255 - rr) * k); gg += (int)((255 - gg) * k); bb += (int)((255 - bb) * k);
            s->px[(size_t)y * s->W + x] = 0xFF000000u | ((uint32_t)rr << 16) | ((uint32_t)gg << 8) | (uint32_t)bb; } }
}
/* what the skin adds to every frame: the hearts and the two dots on the orbits (g_amb_t = the time they are at; it only runs
   while Animations are on and the window is the one in use, so with Animations off the same things are there, standing
   still), the light over the button, the turning ring */
static void sy_fx(HDC m, Surf *s, float fade) {
    if (!g_bgpx_ro || !s->px) return;
    if (fade > 0.0f) sy_hearts_px(s->px, g_bgpx_ro, L.W, L.H, g_amb_t, fade, 0, NULL);
    if (g_fx_dyn) sy_sheen(s);
    if (fade > 0.0f || (g_fx_dyn && spinning() && sy_busy_on)) { void *G = graphics_on(m);
        if (fade > 0.0f) sy_orb_dots(G, g_amb_t, fade, 0);
        if (g_fx_dyn && spinning() && sy_busy_on) sy_spinner(G, sy_busy_cx, sy_busy_cy, (float)S(15), g_spin);
        gflush(G); GdipDeleteGraphics(G); }
}
static const Skin SK_SAYO = { sy_fonts, sy_layout, sy_backdrop, sy_paint, sy_settings, sy_fx, sy_emblem, 60.0f, 0 };

/* ------------------------------------------------------------ the kept pictures and a frame
 * Drawing every panel, picture and line of text afresh for each frame would be slow. So three pictures are kept:
 *   the background (g_lbg)  - what a look never changes at this window size: its backdrop, its art, the panels' bare surfaces;
 *   the window (g_lui)      - the background with text, buttons and signs on it; drawn again, and only the part concerned,
 *                             when something in it changes (the mouse, the state, progress, the size);
 *   the Settings card (g_lset) - on its own, so that it can arrive and leave over the window.
 * A frame is then: copy the window, let what changed fade over from how it was (g_lold), add what moves (the look's fx),
 * lay the veil and the Settings card over it, and - right after another look was picked - let the old look fade away
 * (g_ltr). During the opening the window's parts are copied from the same kept picture at their rising positions.
 * build 35: all of this is done on the pixels themselves, so it costs the same on every PC and nothing waits for anything. */
typedef struct { HDC dc; HBITMAP bm; HGDIOBJ old; uint32_t *px; int w, h; } Layer;      /* a picture whose pixels can be reached directly */
static Layer g_lwall, g_lbg, g_lui, g_lset, g_lold, g_ltr, g_lbb;      /* the wall; the background (wall + pictures + panels); the window; the Settings card; the window as it was (content fading over); the last frame of the look before (looks fading over); a frame */
static void *g_bg_banner;                                                /* the server's picture the kept background was made with */
static int layer_fit(Layer *l, HDC ref, int w, int h) {                  /* 1 = it was made anew (what it held is gone) */
    if (w < 1) w = 1; if (h < 1) h = 1;
    if (l->dc && l->w == w && l->h == h) return 0;
    if (l->dc) { SelectObject(l->dc, l->old); DeleteObject(l->bm); DeleteDC(l->dc); }
    BITMAPINFO bi = { { sizeof(BITMAPINFOHEADER), w, -h, 1, 32, BI_RGB, 0, 0, 0, 0, 0 } }; void *p = NULL;
    l->dc = CreateCompatibleDC(ref); l->bm = CreateDIBSection(ref, &bi, DIB_RGB_COLORS, &p, NULL, 0); l->old = SelectObject(l->dc, l->bm);
    l->px = (uint32_t *)p; l->w = w; l->h = h; SetBkMode(l->dc, TRANSPARENT);
    return 1;
}
static int g_ui_dirty = 1, g_dirty_all = 1, g_set_dirty = 1; static RECT g_dirty_rc;
static float g_pf[NPARTS];                                               /* per part: how much of its old content still shows (1 -> 0) */
#define TR_LEN 0.34                                                      /* seconds another look takes to fade over */
static void bg_fill(HDC m, int x, int y, int w, int h) {                /* the window's own colour */
    void *G, *b;
    GdipCreateFromHDC(m, &G); GdipCreateSolidFill(XA(255, TH->bg), &b);
    GdipFillRectangleI(G, b, x, y, w, h); GdipDeleteBrush(b); GdipDeleteGraphics(G);
}
static void bg_ensure(HDC ref) {
    void *ban; EnterCriticalSection(&g_imgcs); ban = g_banner; LeaveCriticalSection(&g_imgcs);
    if (g_lbg.dc && g_lbg.w == L.W && g_lbg.h == L.H && g_bg_theme == g_theme && ban == g_bg_banner) return;
    layer_fit(&g_lbg, ref, L.W, L.H); layer_fit(&g_lwall, ref, L.W, L.H); g_bg_theme = g_theme; g_bg_banner = ban; g_bgpx_ro = g_lbg.px; g_wallpx_ro = g_lwall.px;
    if (!g_lbg.px || !g_lwall.px) return;
    for (size_t i = 0, n = (size_t)(L.W > 0 ? L.W : 1) * (size_t)(L.H > 0 ? L.H : 1); i < n; i++) g_lbg.px[i] = 0xFF000000u | TH->bg;
    if (L.W >= 64 && L.H >= 64) { Surf s = surf_make(g_lbg.px, L.W, L.H, NULL); void *G = graphics_on(g_lbg.dc);
        TH->skin->backdrop(g_lbg.dc, G, &s, 0); gflush(G); memcpy(g_lwall.px, g_lbg.px, (size_t)L.W * L.H * 4);
        TH->skin->backdrop(g_lbg.dc, G, &s, 1); gflush(G); GdipDeleteGraphics(G); }
    else memcpy(g_lwall.px, g_lbg.px, (size_t)g_lwall.w * g_lwall.h * 4);
    GdiFlush();
    g_ui_dirty = g_dirty_all = 1; g_set_dirty = 1;
}
static void render_static(const RECT *clip) {                           /* everything that doesn't move; clip = only this part changed */
    HDC m = g_lui.dc; RECT full = { 0, 0, L.W, L.H }; int saved = SaveDC(m);
    if (clip) IntersectClipRect(m, clip->left, clip->top, clip->right, clip->bottom);
    SetBkMode(m, TRANSPARENT);
    Surf s = surf_make(g_lui.px, L.W, L.H, clip);
    sf_from(&s, g_lbg.px, clip ? *clip : full, 0, 0, 1.0f);
    void *G = graphics_on(m);
    TH->skin->paint(m, G, &s, clip);
    gflush(G); GdipDeleteGraphics(G);
    RestoreDC(m, saved);
}
static RECT set_region(void) { RECT r = rc_grow(L.set, L.setpad, L.setpad), w = { 0, 0, L.W, L.H }, o; IntersectRect(&o, &r, &w); return o; }
static void render_set(void) {                                          /* the Settings card on the veiled window, into its own picture */
    HDC m = g_lset.dc; RECT r = set_region(); int saved = SaveDC(m);
    IntersectClipRect(m, r.left, r.top, r.right, r.bottom); SetBkMode(m, TRANSPARENT);
    Surf s = surf_make(g_lset.px, L.W, L.H, &r);
    sf_from(&s, g_lui.px, r, 0, 0, 1.0f); sf_veil(&s, TH->veil, TH->veil_a);
    void *G = graphics_on(m);
    TH->skin->settings(m, G, &s);
    gflush(G); GdipDeleteGraphics(G);
    RestoreDC(m, saved);
}
static int g_heavy;                  /* the frame being made drew the whole window anew (new state, size or look): that is not what a frame costs */
static void ui_ensure(HDC ref) {
    bg_ensure(ref);
    if (layer_fit(&g_lui, ref, L.W, L.H)) g_ui_dirty = g_dirty_all = 1;
    if (g_ui_dirty) { int all = g_dirty_all; RECT rc = g_dirty_rc; g_ui_dirty = g_dirty_all = 0; SetRectEmpty(&g_dirty_rc); render_static(all ? NULL : &rc); if (all) g_heavy = 1; if (g_settings) g_set_dirty = 1; }
    if (g_settings || av_set > 0.002f) {
        if (layer_fit(&g_lset, ref, L.W, L.H)) { g_set_dirty = 1; if (!g_settings) av_set = 0; }
        if (g_set_dirty && g_settings) { g_set_dirty = 0; render_set(); }
    }
}
/* the veil and the Settings card over a frame. p = how far the card has arrived (0 .. 1) */
static void settings_over(Surf *f) {
    float p = av_set; if (p <= 0.002f || !g_lset.px || g_lset.w != L.W || g_lset.h != L.H) return;
    int style = TH->skin->card; float e = ease_out(p), a, sc = 1, dy = 0, ev = e;
    if (style == 2) { float q = floorf(p * 4.0f + 0.01f) / 4.0f; int unit = imax(1, (int)(2.0f * DP + 0.25f)); ev = q; a = q > 0 ? 1.0f : 0.0f; dy = (float)(((int)((1 - q) * SF(40)) / unit) * unit); }
    else if (style == 1) { a = ease_out(clamp01(p * 1.7f)); sc = 0.95f + 0.05f * ease_back(p); dy = (1 - e) * SF(8); }
    else { a = ease_out(clamp01(p * 1.6f)); dy = (1 - e) * SF(20); }
    sf_veil(f, TH->veil, TH->veil_a * ev);
    if (a <= 0) return;
    {   /* the card's shadow reaches beyond its box: there only the difference it makes is laid over the frame, so what moves behind the veil stays whole */
        RECT r = set_region(), c = L.set; int vk = (int)(TH->veil_a * 256.0f), vr = (int)((TH->veil >> 16) & 255), vg = (int)((TH->veil >> 8) & 255), vb = (int)(TH->veil & 255), ka = (int)(a * 256.0f);
        for (int yy = imax(r.top, f->y0); yy < imin(r.bottom, f->y1); yy++) { uint32_t *q = f->px + (size_t)yy * f->W; const uint32_t *sp = g_lset.px + (size_t)yy * f->W, *up = g_lui.px + (size_t)yy * f->W;
            for (int xx = imax(r.left, f->x0); xx < imin(r.right, f->x1); xx++) {
                if (yy >= c.top && yy < c.bottom && xx >= c.left && xx < c.right) { xx = c.right - 1; continue; }
                uint32_t sv = sp[xx], uv = up[xx]; int ur = (int)((uv >> 16) & 255), ug = (int)((uv >> 8) & 255), ub = (int)(uv & 255);
                ur += ((vr - ur) * vk) >> 8; ug += ((vg - ug) * vk) >> 8; ub += ((vb - ub) * vk) >> 8;
                int dr = (((int)((sv >> 16) & 255) - ur) * ka) >> 8, dg = (((int)((sv >> 8) & 255) - ug) * ka) >> 8, db = (((int)(sv & 255) - ub) * ka) >> 8;
                if (dr | dg | db) px_plus(q + xx, dr, dg, db); } } }
    sf_from_scaled(f, g_lset.px, L.set, sc, dy, a);
}
static void gl_blur(uint32_t *p, int w, int h, int r);
/* ---- build 46e: Apple's motion for the loader look. What moves is only what lies on the window's picture (the glass, the
   words): each is laid over the picture as the difference it makes, so the silk itself never slides or tears. */
static double g_tr_page_t0 = -1;                                         /* this page fade is a page change */
static void ap_delta(Surf *f, const uint32_t *src, const uint32_t *wl, RECT r, float sc, float dx, float dy, float a) {
    if (!src || !wl || a <= 0.003f || sc <= 0.05f) return;
    float cx = (float)(r.left + r.right) * 0.5f, cy = (float)(r.top + r.bottom) * 0.5f, inv = 1.0f / sc, hw = (float)(r.right - r.left) * 0.5f * sc, hh = (float)(r.bottom - r.top) * 0.5f * sc;
    int X0 = imax(f->x0, (int)floorf(cx + dx - hw)), X1 = imin(f->x1, (int)ceilf(cx + dx + hw)), Y0 = imax(f->y0, (int)floorf(cy + dy - hh)), Y1 = imin(f->y1, (int)ceilf(cy + dy + hh)), ka = a >= 1 ? 256 : (int)(a * 256.0f);
    if (r.right - r.left < 2 || r.bottom - r.top < 2) return;
    for (int yy = Y0; yy < Y1; yy++) { float sy = cy + ((float)yy + 0.5f - cy - dy) * inv - 0.5f; int y0 = (int)floorf(sy), fy = (int)((sy - (float)y0) * 256.0f);
        if (y0 < r.top) { y0 = r.top; fy = 0; } if (y0 >= r.bottom - 1) { y0 = r.bottom - 2; fy = 256; } if (y0 < 0 || y0 + 1 >= f->H) continue;
        uint32_t *q = f->px + (size_t)yy * f->W; size_t o0 = (size_t)y0 * f->W, o1 = o0 + f->W;
        for (int xx = X0; xx < X1; xx++) { float sx = cx + ((float)xx + 0.5f - cx - dx) * inv - 0.5f; int x0 = (int)floorf(sx), fx = (int)((sx - (float)x0) * 256.0f);
            if (x0 < r.left) { x0 = r.left; fx = 0; } if (x0 >= r.right - 1) { x0 = r.right - 2; fx = 256; } if (x0 < 0 || x0 + 1 >= f->W) continue;
            uint32_t s00 = src[o0 + x0], s01 = src[o0 + x0 + 1], s10 = src[o1 + x0], s11 = src[o1 + x0 + 1], w00 = wl[o0 + x0], w01 = wl[o0 + x0 + 1], w10 = wl[o1 + x0], w11 = wl[o1 + x0 + 1], c = q[xx]; int ch[3];
            for (int i = 0; i < 3; i++) { int sh = i * 8;
                int sv = ((int)((s00 >> sh) & 255) * (256 - fx) + (int)((s01 >> sh) & 255) * fx) * (256 - fy) + ((int)((s10 >> sh) & 255) * (256 - fx) + (int)((s11 >> sh) & 255) * fx) * fy;
                int wv = ((int)((w00 >> sh) & 255) * (256 - fx) + (int)((w01 >> sh) & 255) * fx) * (256 - fy) + ((int)((w10 >> sh) & 255) * (256 - fx) + (int)((w11 >> sh) & 255) * fx) * fy;
                int v = (int)((c >> sh) & 255) + ((((sv - wv) >> 16) * ka) >> 8); ch[i] = v < 0 ? 0 : v > 255 ? 255 : v; }
            q[xx] = 0xFF000000u | ((uint32_t)ch[2] << 16) | ((uint32_t)ch[1] << 8) | (uint32_t)ch[0]; } }
}
static uint32_t *ap_ib, *ap_wb; static int ap_ibw, ap_ibh;               /* the opening: the window and its picture, blurred - the glass forms out of them */
static void ap_intro(HDC m, Surf *f) {
    double t = intro_t(); RECT full = { 0, 0, L.W, L.H }; size_t n = (size_t)L.W * L.H;
    g_fx_since = now_s();
    if (!ap_ib || ap_ibw != L.W || ap_ibh != L.H) { free(ap_ib); free(ap_wb); ap_ib = (uint32_t *)malloc(n * 4); ap_wb = (uint32_t *)malloc(n * 4); ap_ibw = L.W; ap_ibh = L.H;
        if (ap_ib && ap_wb) { memcpy(ap_ib, g_lui.px, n * 4); memcpy(ap_wb, g_lwall.px, n * 4); gl_blur(ap_ib, L.W, L.H, imax(2, S(10))); gl_blur(ap_wb, L.W, L.H, imax(2, S(10))); }
        else { free(ap_ib); free(ap_wb); ap_ib = ap_wb = NULL; } }
    for (size_t i = 0; i < n; i++) f->px[i] = 0xFF000000u;
    {   float e = seg(t, 0.0, 0.62); sf_from_scaled(f, g_lwall.px, full, 1.06f - 0.06f * e, 0, e); }      /* the picture comes up out of the dark, settling */
    for (int k = 0; k < L.nparts; k++) { if (L.norise >> k & 1) continue;
        RECT pr = L.part[k]; int hero = g_page != 1 && g_page != 2 && k == 6, card = k >= 2 && !hero;
        double st = k == 0 ? 0.10 : k == 1 ? 0.24 : hero ? 0.30 : 0.40 + 0.07 * (k - 2);
        float lin = (float)((t - st) / 0.62); lin = lin < 0 ? 0 : lin > 1 ? 1 : lin; if (lin <= 0.002f) continue;
        float al = ease_out(fminf(1, lin * 1.8f)), sh = ease_out(lin), sc = card ? 0.90f + 0.10f * ease_back(lin) : 1.0f;
        float dx = k == 0 ? -(1 - ease_out(lin)) * SF(18) : 0, dy = k == 0 ? 0 : (1 - ease_out(lin)) * (card ? SF(10) : SF(14));
        if (ap_ib && sh < 0.999f) ap_delta(f, ap_ib, ap_wb, pr, sc, dx, dy, al * (1 - sh));      /* first blurred, then sharp: the glass forms */
        ap_delta(f, g_lui.px, g_lwall.px, pr, sc, dx, dy, al * sh); }
    sf_from(f, g_lui.px, full, 0, 0, seg(t, 1.06, 0.26));
    if (t > 0.9) { g_fx_dyn = 1; TH->skin->fx(m, f, 0.0f); }
    GdiFlush();
    if (t >= 1.34) { g_intro_on = 0; free(ap_ib); free(ap_wb); ap_ib = ap_wb = NULL; }
}
/* a press: light spreads from the finger across the glass, and its edge swells (Liquid Glass) */
static int ap_pr_item; static float ap_pr_x, ap_pr_y, ap_pr_rad; static double ap_pr_t0, ap_pr_up = -1; static RECT ap_pr_rc;
static int ap_press_box(int it, RECT *r, float *rad) {
    if (it == HOT_PLAY) { *r = L.play; *rad = (float)(r->bottom - r->top) * 0.5f; return 1; }
    if ((it == HOT_NLINK || it == HOT_ORIGINAL || it == HOT_PHOENIX) && !IsRectEmpty(&L.nlink)) { *r = L.nlink;
        if (it==HOT_ORIGINAL) r->right=r->left+S(92);
        if (it==HOT_PHOENIX) r->left+=S(92); *rad = (float)(r->bottom - r->top) * 0.5f; return 1; }
    if (it >= HOT_TAB0 && it <= HOT_TAB3) { *r = L.tab[it - HOT_TAB0]; *rad = SF(10); return 1; }
    if (it == HOT_DISC) { *r = L.bdisc; *rad = SF(10); return 1; }
    if (it == HOT_DUE4 || it == HOT_LEAG) { *r = L.drow[it == HOT_LEAG]; *rad = SF(10); return 1; }
    if (it == HOT_SEC0 || it == HOT_SEC1) { *r = L.secseg[it - HOT_SEC0]; *rad = SF(8); return 1; }
    return 0;
}
static int ap_press_live(RECT *out) {
    double now = now_s();
    if (IS_LOADER && g_motion && g_pressed && g_pressed != ap_pr_item) { RECT r; float rad; if (ap_press_box(g_pressed, &r, &rad)) { ap_pr_item = g_pressed; ap_pr_rc = r; ap_pr_rad = rad; ap_pr_x = (float)g_mouse.x; ap_pr_y = (float)g_mouse.y; ap_pr_t0 = now; ap_pr_up = -1; } }
    if (ap_pr_item && g_pressed != ap_pr_item && ap_pr_up < 0) ap_pr_up = now;
    if (ap_pr_item && ap_pr_up >= 0 && now - ap_pr_up > 0.55) ap_pr_item = 0;
    if (!ap_pr_item) return 0; *out = rc_grow(ap_pr_rc, S(10), S(10)); return 1;
}
static void ap_press(Surf *f) {
    if (!ap_pr_item) return;
    double now = now_s(); float age = (float)(now - ap_pr_t0), fade = ap_pr_up < 0 ? 1.0f : 1.0f - (float)((now - ap_pr_up) / 0.55), in = ease_out(fminf(1, age / 0.14f));
    fade = fade < 0 ? 0 : fade; if (fade * in <= 0.003f) return;
    const float D = SF(1); RECT r = ap_pr_rc; float hw = (float)(r.right - r.left) * 0.5f, hh = (float)(r.bottom - r.top) * 0.5f, cx = (float)r.left + hw, cy = (float)r.top + hh, rad = fminf(ap_pr_rad, fminf(hw, hh));
    float R = 16 * D + 300 * D * ease_out(fminf(1, age / 0.7f)), I = (ap_pr_item == HOT_PLAY ? 0.32f : 0.20f) * fade * in, sw = 0.30f * fade * in; uint32_t col = ap_pr_item == HOT_PLAY ? 0xB8D4FF : 0xFFFFFF;
    for (int yy = imax(f->y0, r.top - S(8)); yy < imin(f->y1, r.bottom + S(8)); yy++) { uint32_t *row = f->px + (size_t)yy * f->W; float fy = (float)yy + 0.5f;
        for (int xx = imax(f->x0, r.left - S(8)); xx < imin(f->x1, r.right + S(8)); xx++) { float fx = (float)xx + 0.5f, d = lg_sdf(fx - cx, fy - cy, hw, hh, rad, NULL, NULL);
            if (d < 0.75f * D) { float cov = 1 - lg_ss(-0.75f * D, 0.75f * D, d), ddx = fx - ap_pr_x, ddy = fy - ap_pr_y, dist = sqrtf(ddx * ddx + ddy * ddy), q = (dist - R) / (12 * D);
                float a = I * (0.8f * expf(-dist * dist / (2 * 0.3f * R * R)) + (fabsf(q) < 3 ? 0.55f * expf(-q * q) : 0)) + sw * 0.5f * lg_ss(-3 * D, 0, d);
                if (a > 0.003f) px_over(row + xx, col, fminf(1, a) * cov); }
            else if (d < 8 * D) { float a = sw * expf(-d / (2.2f * D)); if (a > 0.003f) px_over(row + xx, 0xFFFFFF, a); } } }      /* (the edge swells: a soft light just outside it) */
}
/* another look was picked: the old one, as it was on screen, fades away over the new one - in the pixel look in small squares */
static void theme_over(Surf *f) {
    double p = (now_s() - g_theme_t0) / TR_LEN;
    if (p < 0 || p >= 1 || !g_ltr.px || g_ltr.w != L.W || g_ltr.h != L.H) return;
    if (IS_LOADER && g_tr_page_t0 == g_theme_t0) return;                 /* build 46e: a page change is drawn in compose */
    if (TH->skin->card == 2) {
        static const unsigned char bayer[16] = { 0, 8, 2, 10, 12, 4, 14, 6, 3, 11, 1, 9, 15, 7, 13, 5 };
        int unit = imax(1, (int)(2.0f * DP + 0.25f)) * 2, lim = (int)(p * 17.0);
        for (int yy = f->y0; yy < f->y1; yy++) { uint32_t *q = f->px + (size_t)yy * f->W; const uint32_t *o = g_ltr.px + (size_t)yy * f->W; int by = (yy / unit) & 3;
            for (int xx = f->x0; xx < f->x1; xx++) if (bayer[by * 4 + ((xx / unit) & 3)] >= lim) q[xx] = o[xx]; }
        return; }
    RECT full = { 0, 0, L.W, L.H }; sf_from(f, g_ltr.px, full, 0, 0, 1.0f - ease_io((float)p));
}
static void compose_intro(HDC m, Surf *f) {                             /* the opening: the logo arrives in the middle with the name under it, flies to its place, the parts rise */
    if (IS_LOADER) { ap_intro(m, f); return; }                          /* build 46e */
    double t = intro_t(); void *G; RECT full = { 0, 0, L.W, L.H }, tl = L.logo;
    int dark = (((TH->bg >> 16) & 255) * 77 + ((TH->bg >> 8) & 255) * 150 + (TH->bg & 255) * 29) >> 8 < 128;
    g_fx_since = now_s();                                                /* (a look's slow movement comes in when the opening is over) */
    float in = seg(t, 0.06, 0.46), fly = seg(t, 0.84, 0.52), name = seg(t, 0.28, 0.42), out = seg(t, 0.76, 0.28), line = seg(t, 0.36, 0.46);
    float big = (float)S(112) * (0.84f + 0.16f * in), small = (float)(tl.right - tl.left), sz = big + (small - big) * fly;
    float cx0 = L.W / 2.0f, cy0 = L.H / 2.0f - (float)S(34), cx1 = (tl.left + tl.right) / 2.0f, cy1 = (tl.top + tl.bottom) / 2.0f;
    float cx = cx0 + (cx1 - cx0) * fly, cy = cy0 + (cy1 - cy0) * fly;
    for (size_t i = 0, n = (size_t)L.W * L.H; i < n; i++) f->px[i] = 0xFF000000u | TH->bg;
    sf_from(f, g_lwall.px, full, 0, 0, seg(t, 0.84, 0.74));              /* the look's wall comes out of its plain colour */
    if (TH->skin->stage) TH->skin->stage(m, f, g_lui.px, 0, t);
    if (dark && t < 1.42) glow_px(f->px, L.W, L.H, cx, cy, sz * 0.5f + (float)S(120) * (1 - fly), 46.0f * in * (1 - fly));      /* the soft light behind the logo */
    int all_in = 0;
    double gapk = L.nparts > 5 ? 0.34 / (double)(L.nparts - 1) : 0.085;
    if (L.fly) { int last = L.nparts - 1; while (last > 0 && (L.norise >> last & 1)) last--;      /* (the last part that moves decides when all are in) */
        if (seg(t, 0.96 + gapk * last, 0.60) > 0.985f) all_in = 1; }
    for (int k = 0; k < L.nparts; k++) {                                 /* each part rises into place and comes out of the dark, one after the other */
        float e = seg(t, 0.96 + gapk * k, 0.60); if (e <= 0.004f) continue;
        int dy = (int)((1 - e) * (float)S(30));
        if (L.fly) { if (L.norise >> k & 1) continue;                    /* build 46: from its own side */
            int dx = (int)((1 - e) * (float)S(44)) * L.pdx[k]; dy = (int)((1 - e) * (float)S(30)) * L.pdy[k];
            sf_from(f, g_lui.px, L.part[k], dx, dy, e);
            if (k == 0 && t < 1.40) sf_from(f, g_lbg.px, rc_grow(tl, S(8), S(8)), dx, dy, e);
            if (k == L.nparts - 1 && e > 0.985f) all_in = 1; continue; }
        if (TH->skin == &SK_PSO) ps_rise(f, g_lui.px, g_lwall.px, k, dy, e, t);      /* build 39: its parts lie open on the stadium - only what is not stadium rises, and its logo waits for the opening's */
        else { sf_from(f, g_lui.px, L.part[k], 0, dy, e);
            if (k == 0 && t < 1.40) sf_from(f, g_lbg.px, rc_grow(tl, 1, 1), 0, dy, e); }      /* the logo is still on its way to this spot */
        if (k == L.nparts - 1 && e > 0.985f) all_in = 1;
    }
    sf_from(f, g_lui.px, full, 0, 0, seg(t, INTRO_END - 0.26, 0.26));     /* what lies between the parts (their shadows) comes last, so nothing jumps when the opening ends */
    if (TH->skin->stage) TH->skin->stage(m, f, g_lui.px, 1, t);
    if (all_in) { g_fx_dyn = 1; TH->skin->fx(m, f, 0.0f); }             /* (the busy sign is there as soon as its button is) */
    GdiFlush();
    G = graphics_on(m);
    if (t < 1.40) {
        int lx = (int)(cx - sz / 2), ly = (int)(cy - sz / 2), ls = (int)sz;
        EnterCriticalSection(&g_imgcs);
        if (TH->skin == &SK_PSO && g_pso_emblem && in > 0.01f) { int lh = ps_em_w > 0 ? ls * ps_em_h / ps_em_w : ls; img_alpha(G, g_pso_emblem, lx, (int)(cy - (float)lh / 2), ls, lh, in); }      /* build 39: the PSO UE4 look's logo in the middle is the game's own - that one flies, and lands on itself */
        else if (g_logo && in > 0.01f) { if (dark) img_alpha(G, g_logo, lx, ly, ls, ls, in); else img_tint(G, g_logo, lx, ly, ls, ls, TH->ink, in); }      /* (the logo is white: on a light look it is printed in the look's ink) */
        LeaveCriticalSection(&g_imgcs);
        float na = name * (1 - out);
        if (na > 0.01f) {
            int ny = (int)(cy0 + (float)S(112) / 2 + (float)S(30) + (1 - name) * (float)S(12)), sp1 = S(4), sp2 = S(7);
            int w1 = text_w_sp(m, f_splash, L"PSO UE4", sp1), w2 = text_w_sp(m, f_splash2, L"LAUNCHER", sp2);
            gflush(G);
            text_sp(m, f_splash, fade_col(C_INK, na), (L.W - w1) / 2, ny, w1 + S(12), S(42), L"PSO UE4", DT_SINGLELINE, sp1);
            text_sp(m, f_splash2, fade_col(C_DIM, na), (L.W - w2) / 2, ny + S(46), w2 + S(14), S(20), L"LAUNCHER", DT_SINGLELINE, sp2);
            int lw = (int)((float)S(210) * line), la = (int)(150 * (1 - out)), lyy = ny + S(78);
            if (lw > 2 && la > 0) { hgrad(G, L.W / 2 - lw / 2, lyy, lw / 2, 1, XA(0, TH->ink), XA(la, TH->ink)); hgrad(G, L.W / 2, lyy, lw / 2, 1, XA(la, TH->ink), XA(0, TH->ink)); }
        }
    }
    gflush(G); GdipDeleteGraphics(G);
    if (t >= INTRO_END) g_intro_on = 0;
}
static void compose(HDC m, uint32_t *px) {                              /* one frame into m (px = m's pixels) */
    ui_ensure(m);
    Surf f = surf_make(px, L.W, L.H, NULL); RECT full = { 0, 0, L.W, L.H };
    if (!px || !g_lui.px || !g_lbg.px || !g_lwall.px || g_lwall.w != L.W || g_lwall.h != L.H) return;
    SetBkMode(m, TRANSPARENT);
    if (g_intro_on && !g_outro_on) { compose_intro(m, &f); return; }
    float fade = (float)((now_s() - g_fx_since) / 0.9); fade = fade >= 1 ? 1.0f : fade <= 0 ? 0.0f : fade;
    if (g_outro_on && av_set < 0.5f) {                                   /* closing: the reverse of the opening, quick. The last part first, the title bar last */
        double ot = outro_t();
        if (TH->skin->stage && TH->skin->stage(m, &f, g_lui.px, 2, ot)) return;
        for (size_t i = 0, n = (size_t)L.W * L.H; i < n; i++) px[i] = 0xFF000000u | TH->bg;
        sf_from(&f, g_lwall.px, full, 0, 0, 1.0f - seg(ot, 0.08, 0.28));
        for (int k = 0; k < L.nparts; k++) {
            double p = (ot - 0.028 * (L.nparts - 1 - k)) / 0.25; if (p < 0) p = 0; if (p > 1) p = 1;
            float e = 1.0f - (float)(p * p * p);
            if (L.fly) { if (!(L.norise >> k & 1)) sf_from(&f, g_lui.px, L.part[k], (int)((1 - e) * (float)S(36)) * L.pdx[k], (int)((1 - e) * (float)S(24)) * L.pdy[k], e); }
            else if (TH->skin == &SK_PSO) ps_rise(&f, g_lui.px, g_lwall.px, k, (int)((1 - e) * (float)S(24)), e, -1.0);      /* build 39: as in the opening */
            else sf_from(&f, g_lui.px, L.part[k], 0, (int)((1 - e) * (float)S(24)), e);
        }
        g_fx_dyn = 0; TH->skin->fx(m, &f, fade * (1.0f - seg(ot, 0.0, 0.12))); g_fx_dyn = 1;      /* (what drifts goes first) */
        return;
    }
    sf_from(&f, g_lui.px, full, 0, 0, 1.0f);
    if (IS_LOADER && g_tr_page_t0 == g_theme_t0 && g_ltr.px && g_ltr.w == L.W && g_ltr.h == L.H) {      /* build 46e: a page change - the old page shrinks a little and fades, the new one rises in */
        double p = (now_s() - g_theme_t0) / TR_LEN;
        if (p >= 0 && p < 1) { RECT pg = { S(LO_SB), 0, L.W, L.H }; float e = ease_out((float)p);
            sf_from(&f, g_lwall.px, pg, 0, 0, 1.0f);
            ap_delta(&f, g_ltr.px, g_lwall.px, pg, 1.0f - 0.025f * e, 0, 0, 1 - e);
            ap_delta(&f, g_lui.px, g_lwall.px, pg, 0.985f + 0.015f * e, 0, (1 - e) * SF(16), e); } }
    if (g_lold.px && g_lold.w == L.W && g_lold.h == L.H)
        for (int k = 0; k < L.nparts; k++) if (g_pf[k] > 0.004f) sf_from(&f, g_lold.px, L.part[k], 0, 0, smooth01(g_pf[k]));
    g_fx_dyn = 1; TH->skin->fx(m, &f, fade);
    GdiFlush();
    settings_over(&f);
    if (IS_LOADER) { lo_glint(&f); ap_press(&f); }                       /* build 46d; 46e: the press */
    theme_over(&f);
    if (g_outro_on) sf_veil(&f, TH->bg, seg(outro_t(), 0.0, 0.30));       /* closing with Settings open: everything fades together */
}
static double real_now(void) { static LARGE_INTEGER fq; LARGE_INTEGER t; if (!fq.QuadPart) QueryPerformanceFrequency(&fq); QueryPerformanceCounter(&t); return (double)t.QuadPart / (double)fq.QuadPart; }
static double g_cost;                                                    /* how long a frame takes to make (seconds, smoothed): slow PCs get their slow movement less often */
#ifdef PSO_SHOT
static unsigned g_stat_drawn; static double g_stat_cost; static int g_stat_heavy;      /* (test build: frames made; the last one's time, to the window and all; did it draw everything anew) */
#endif
static void draw_to(HDC dc) {
    if (L.W <= 0 || L.H <= 0) return;
    layer_fit(&g_lbb, dc, L.W, L.H);
    double t0 = real_now();
    compose(g_lbb.dc, g_lbb.px);
    double c = real_now() - t0; int heavy = g_heavy; g_heavy = 0;
    if (!heavy) g_cost = g_cost > 0 ? g_cost * 0.92 + c * 0.08 : c;
    BitBlt(dc, 0, 0, L.W, L.H, g_lbb.dc, 0, 0, SRCCOPY);
#ifdef PSO_SHOT
    g_stat_drawn++; g_stat_cost = real_now() - t0; g_stat_heavy = heavy;
#endif
}
static void paint(HWND h) { PAINTSTRUCT ps; HDC dc = BeginPaint(h, &ps); draw_to(dc); EndPaint(h, &ps); }
/* Is anything moving? The opening and closing always; a look's own slow movement only while Animations are on, this window
 * is the one in use and the game isn't running. */
static int win_shown(HWND h) { return g_robot || (IsWindowVisible(h) && !IsIconic(h)); }
static int amb_on(HWND h) { return g_motion && TH->skin->fps > 0 && g_state != ST_RUNNING && win_shown(h) && (g_robot || GetForegroundWindow() == h); }
static int anim_active(HWND h) { return g_intro_on || g_outro_on || g_anim_busy || (spinning() && win_shown(h)) || amb_on(h); }

/* ------------------------------------------------------------ window */
static void touch(HWND h) { g_ui_dirty = g_dirty_all = 1; g_set_dirty = 1; if (h) InvalidateRect(h, NULL, FALSE); }      /* the kept pictures must be drawn again */
static void touch_rc(HWND h, const RECT *rc) {                          /* ... only this part of the window */
    if (!g_dirty_all) { RECT u; UnionRect(&u, &g_dirty_rc, rc); g_dirty_rc = u; }
    g_ui_dirty = 1; if (h) InvalidateRect(h, rc, FALSE);
}
static void touch_set(HWND h) { g_set_dirty = 1; if (h) { RECT r = set_region(); InvalidateRect(h, &r, FALSE); } }      /* ... only the Settings card */
static void touch_part_of(HWND h, const RECT *r) {                      /* the part (or parts) of the window this box lies in */
    RECT t; int any = 0;
    for (int k = 0; k < L.nparts; k++) if (IntersectRect(&t, &L.part[k], r)) { touch_rc(h, &L.part[k]); any = 1; }
    if (!any) touch_rc(h, r);
}
static void touch_item(HWND h, int item) {                              /* a thing that can be pointed at: its box and what reaches beyond it */
    const RECT *r = !g_settings && (item == HOT_DX11 || item == HOT_DX12) ? &L.play_dx[item - HOT_DX11]
                  : item == HOT_PLAY ? &L.play : item == HOT_CHANGE ? &L.change : item == HOT_MIN ? &L.bmin : item == HOT_CLOSE ? &L.bclose : item == HOT_GEAR ? &L.gear
                  : item >= HOT_TAB0 && item <= HOT_TAB3 ? &L.tab[item - HOT_TAB0] : item == HOT_DISC ? &L.bdisc : item == HOT_DUE4 ? &L.drow[0] : item == HOT_LEAG ? &L.drow[1] : (item == HOT_NLINK || item == HOT_ORIGINAL || item == HOT_PHOENIX) ? &L.nlink
                  : item == HOT_SEC0 ? &L.secseg[0] : item == HOT_SEC1 ? &L.secseg[1] : NULL;
    if (r) { RECT g = rc_grow(*r, L.ipad, L.ipad); touch_rc(h, &g); }
    else if (item >= HOT_SCLOSE && item < HOT_SOUT) touch_set(h);
    if (g_settings && (item == HOT_DUE4 || item == HOT_LEAG)) touch_set(h);      /* build 46c: the Discord choice lies over the Settings card */
}
/* what the window says has changed (the state, the notes, the numbers, the Steam account): its parts fade over from how they were */
static void content_changed(HWND h) {
    if (g_motion && h && g_lui.px && !g_intro_on && !g_outro_on && g_lui.w == L.W && g_lui.h == L.H && win_shown(h)) {
        HDC dc = GetDC(h); layer_fit(&g_lold, dc, L.W, L.H); ReleaseDC(h, dc);
        if (g_lold.px) { memcpy(g_lold.px, g_lui.px, (size_t)L.W * L.H * 4); for (int k = 0; k < L.nparts; k++) g_pf[k] = 1.0f; kick(); }
    }
    touch(h);
}
static int hit_item(int x, int y) {
    if (IS_LOADER) {                                                     /* build 46: the side bar and the window buttons always count; Settings is a page */
        if (in_rect(&L.bclose, x, y)) return HOT_CLOSE;
        if (in_rect(&L.bmin, x, y)) return HOT_MIN;
        if (g_dmenu) { if (in_rect(&L.drow[0], x, y)) return HOT_DUE4; if (in_rect(&L.drow[1], x, y)) return HOT_LEAG; if (in_rect(&L.dmenu, x, y)) return HOT_NONE; }
        for (int i = 0; i < 4; i++) if (in_rect(&L.tab[i], x, y)) return HOT_TAB0 + i;
        if (in_rect(&L.bdisc, x, y)) return HOT_DISC;
        if (g_settings) {
            if (in_rect(&L.secseg[0], x, y)) return HOT_SEC0;
            if (in_rect(&L.secseg[1], x, y)) return HOT_SEC1;
            if (g_setsec == 1) {                                         /* build 46d: Settings > Glass */
                if (in_rect(&L.greset, x, y)) return HOT_GRESET;
                for (int i = 0; i < 6; i++) if (in_rect(&L.gsty[i], x, y)) return HOT_GSTY0 + i;
                for (int i = 0; i < 5; i++) { RECT r = L.gsl[i]; InflateRect(&r, 0, S(6)); if (in_rect(&r, x, y) && (i < 4 || g_glo.tint)) return HOT_GSL0 + i; }
                for (int i = 0; i < 8; i++) if (in_rect(&L.gtn[i], x, y)) return HOT_GTN0 + i;
                if (in_rect(&L.gtog, x, y)) return HOT_GGLINT;
                return HOT_NONE; }
            if (in_rect(&L.lang[0], x, y)) return HOT_LANG0;
            if (in_rect(&L.lang[1], x, y)) return HOT_LANG1;
            if (in_rect(&L.dx[0], x, y)) return HOT_DX11;
            if (in_rect(&L.dx[1], x, y)) return HOT_DX12;
            if (in_rect(&L.tog[0], x, y)) return HOT_TOG1;
            if (in_rect(&L.tog[1], x, y)) return HOT_TOG2;
            if (in_rect(&L.sfolder, x, y)) return HOT_SFOLDER;
            if (in_rect(&L.brepair, x, y)) return HOT_REPAIR;
            if (in_rect(&L.sunin, x, y)) return HOT_SUNIN;
            return HOT_NONE; }
        if (g_page == 0) {
            if (in_rect(&L.play, x, y)) return HOT_PLAY;
            if (in_rect(&L.play_dx[0], x, y)) return HOT_DX11;
            if (in_rect(&L.play_dx[1], x, y)) return HOT_DX12;
            if (loc_shown() && g_state == ST_NEED && in_rect(&L.change, x, y)) return HOT_CHANGE;
            if (!IsRectEmpty(&L.nlink) && in_rect(&L.nlink, x, y)) return x < L.nlink.left + S(92) ? HOT_ORIGINAL : HOT_PHOENIX; }
        return HOT_NONE;
    }
    if (g_settings) {                                                    /* the card is on top: only its own controls count */
        if (in_rect(&L.sclose, x, y)) return HOT_SCLOSE;
        if (in_rect(&L.tog[0], x, y)) return HOT_TOG1;
        if (in_rect(&L.tog[1], x, y)) return HOT_TOG2;
        for (int i = 0; i < NTHEMES; i++) { RECT r = L.sw[i]; InflateRect(&r, S(3), S(3)); if (in_rect(&r, x, y)) return HOT_THEME + i; }      /* (the ring counts too) */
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
/* every travelling value a frame further (see "nothing jumps" above). Returns 1 while something is still on its way */
static int av_go(float *v, float target, double dt, float tau) {
    if (!g_motion) { if (*v == target) return 0; *v = target; return 1; }
    return approach(v, target, dt, tau);
}
static int anim_step(HWND h, double dt) {
    int moving = 0; double now = now_s();
    for (int i = 1; i < HOT_COUNT; i++) {
        float th = (g_hot == i && item_live(i)) ? 1.0f : 0.0f, td = (g_pressed == i && th > 0) ? 1.0f : 0.0f, tf = (g_kbd && g_focus == i) ? 1.0f : 0.0f; int ch = 0;
        ch |= av_go(&av_hot[i], th, dt, th > av_hot[i] ? 0.050f : 0.105f);
        ch |= av_go(&av_dn[i], td, dt, td > av_dn[i] ? 0.028f : 0.095f);
        ch |= av_go(&av_foc[i], tf, dt, 0.055f);
        if (ch) { touch_item(h, i); moving = 1; } }
    for (int i = 0; i < 2; i++) if (av_go(&av_tog[i], set_on(i) ? 1.0f : 0.0f, dt, 0.055f)) { touch_set(h); moving = 1; }
    for (int i = 0; i < NTHEMES; i++) if (av_go(&av_sel[i], g_theme == i ? 1.0f : 0.0f, dt, 0.06f)) { touch_set(h); moving = 1; }
    if (IS_LOADER) {                                                     /* build 46d: the Glass knobs glide to a style's values; the switch; the light under the pointer */
        for (int i = 0; i < 5; i++) { float tv = lg_norm(i); if (av_gsl[i] < 0 || g_drag == HOT_GSL0 + i) av_gsl[i] = tv; else if (av_go(&av_gsl[i], tv, dt, 0.07f)) { touch_set(h); moving = 1; } }
        if (av_gtog < 0) av_gtog = (float)g_glo.glint; else if (av_go(&av_gtog, g_glo.glint ? 1.0f : 0.0f, dt, 0.055f)) { touch_set(h); moving = 1; }
        if (!g_glo.glint || !g_motion || !g_mouse_in || g_drag) lg_on = 0;
        if (av_go(&av_glint, lg_on ? 1.0f : 0.0f, dt, lg_on ? 0.07f : 0.14f)) moving = 1; }
    if (IS_LOADER && g_page >= 0 && g_page < 4) {                       /* build 46e: the side bar's highlight - an Apple spring (0.38 s, damping 0.8) */
        float ty = (float)L.tab[g_page].top; RECT sbr = rc_make(0, 0, S(LO_SB), L.H);
        if (av_sely < 0 || !g_motion) { if (av_sely != ty) { av_sely = ty; av_selv = 0; touch_rc(h, &sbr); } }
        else if (fabsf(av_sely - ty) > 0.25f || fabsf(av_selv) > 2) {
            for (int k = 0; k < 4; k++) { float d = (float)dt / 4, a = -273.0f * (av_sely - ty) - 26.4f * av_selv; av_selv += a * d; av_sely += av_selv * d; }
            touch_rc(h, &sbr); moving = 1; }
        else if (av_sely != ty) { av_sely = ty; av_selv = 0; touch_rc(h, &sbr); moving = 1; } }
    if (IS_LOADER) { RECT pr;                                            /* build 46e: a press's light; the clock's rolling digits */
        if (ap_press_live(&pr)) { InvalidateRect(h, &pr, FALSE); moving = 1; }
        if (now - lo_roll_t0 < 0.45 && !g_settings) { touch_rc(h, g_page == 2 ? &L.eu2 : &L.eu); moving = 1; } }
    {   float t = g_settings ? 1.0f : 0.0f;
        if (av_set != t) { if (!g_motion) av_set = t; else { float sp = (float)dt / (t > av_set ? 0.26f : 0.17f); av_set = t > av_set ? fminf(t, av_set + sp) : fmaxf(t, av_set - sp); } moving = 1; } }
    {   int dl = g_state == ST_DOWNLOADING || (g_state == ST_NEED && g_done > 0); float fr = dl && g_total > 0 ? clamp01((float)((double)g_done / (double)g_total)) : 0.0f;
        if (!dl || !g_motion || fr < av_prog) av_prog = fr; else approach(&av_prog, fr, dt, 0.20f); }
    if (av_go(&av_scroll, (float)g_scroll, dt, 0.075f)) { touch_rc(h, &L.notes); moving = 1; }
    if (av_go(&av_dm, g_dmenu ? 1.0f : 0.0f, dt, g_dmenu ? 0.07f : 0.05f)) { RECT g = rc_grow(L.dmenu, S(24), S(24)), u; UnionRect(&u, &g, &L.bdisc); touch_rc(h, &u); if (g_settings) touch_set(h); moving = 1; }
    {   int want = (!g_settings && g_mouse_in && in_rect(&L.notes, g_mouse.x, g_mouse.y)) || now - g_scroll_t0 < 0.9;
        if (av_go(&av_thumb, want ? 1.0f : 0.0f, dt, want ? 0.07f : 0.16f)) { touch_rc(h, &L.notes); moving = 1; }
        if (now - g_scroll_t0 < 0.9) moving = 1; }
    {   int val[2] = { g_lobbies, g_players };
        for (int i = 0; i < 2; i++) { if (val[i] < 0) { av_num[i] = -1; continue; }
            if (av_num[i] < 0) { av_num[i] = g_motion && !g_intro_on ? 0.0f : (float)val[i]; touch_rc(h, &L.server); moving = 1; }
            int before = (int)(av_num[i] + 0.5f);
            if (av_go(&av_num[i], (float)val[i], dt, 0.20f)) moving = 1;
            if ((int)(av_num[i] + 0.5f) != before) touch_rc(h, &L.server); } }
    for (int k = 0; k < NPARTS; k++) if (g_pf[k] > 0) { g_pf[k] = g_motion ? g_pf[k] - (float)dt / 0.22f : 0; if (g_pf[k] < 0) g_pf[k] = 0; moving = 1; }
    if (now - g_theme_t0 < TR_LEN || now - g_state_t0 < 0.7 || now - g_pulse_t0 < 0.8) moving = 1;
    return moving;
}
/* One frame of movement. Called once per screen refresh from the main loop (see wWinMain), so everything that moves runs
 * at the monitor's own rate (60, 144, 240 ...) with even spacing, instead of at the uneven pace of a Windows timer.
 * Short things (a button lighting up, the opening) get every refresh; long ones (a look's slow movement, the busy sign) are
 * drawn sixty-odd times a second at most however fast the screen is - and less often on a PC where a frame takes long. */
static double g_frame_last;
static void frame(HWND h) {
    double now = now_s(), dt = g_frame_last > 0 ? now - g_frame_last : 1.0 / 60; g_frame_last = now;
    if (dt > 0.05) dt = 0.05; if (dt < 0) dt = 0;
    g_spin = (float)fmod(now * 300.0, 360.0);
    int moving = anim_step(h, dt); g_anim_busy = moving;
    int amb = amb_on(h);
    if (amb) g_amb_t += dt;
    if (!moving && !g_intro_on && !g_outro_on) {
        static double shown; double fps = spinning() ? 62.0 : amb ? (double)TH->skin->fps : 62.0;
        if (!spinning() && amb) { if (g_cost > 0.024) fps = 8; else if (g_cost > 0.012) fps *= 0.5; }
        if (now - shown < 1.0 / fps - 0.0015 && now >= shown) return;
        shown = now; }
    HDC dc = GetDC(h); draw_to(dc); ReleaseDC(h, dc); ValidateRect(h, NULL);
    if (g_outro_on) {                                                   /* closing: the whole window fades with it, then it is gone */
        double ot = outro_t(), a = 1.0 - (ot - 0.14) / 0.25; if (a > 1) a = 1; if (a < 0) a = 0;
        SetLayeredWindowAttributes(h, 0, (BYTE)(a * 255.0), LWA_ALPHA);
        if (ot >= OUTRO_END) DestroyWindow(h);
    }
}

/* ---- the player's choices: one small text file */
static void settings_file(wchar_t *p) { swprintf(p, MAX_PATH * 2, L"%ls\\launcher-settings.txt", g_base); }
#define LOOK_GEN 39                                                      /* the build that last changed the standard look; written into the settings as "lookgen=" */
static int g_look_gen;                                                   /* the one the settings file was written under (0 = build 38 or older, or no file) */
static void save_settings(void) {
    wchar_t p[MAX_PATH * 2]; char dir[MAX_PATH * 4] = "", old[MAX_PATH * 4] = ""; settings_file(p);
    if (g_robot) return;                                                 /* (test build: a scripted session leaves no file behind) */
    WideCharToMultiByte(CP_UTF8, 0, g_game, -1, dir, sizeof dir, NULL, NULL);
    WideCharToMultiByte(CP_UTF8, 0, g_old_game, -1, old, sizeof old, NULL, NULL);
    FILE *f = _wfopen(p, L"wb"); if (!f) return;
    /* build 36: "gamedir=" is the 2023 game's folder (older launchers still read it), "gamedir164=" is 1.6.4's */
    if (old[0]) fprintf(f, "gamedir=%s\r\n", old);
    fprintf(f, "gamedir164=%s\r\noldasked=%d\r\nstayopen=%d\r\nanimations=%d\r\ntheme=%s\r\nlookgen=%d\r\nlang=%s\r\n", dir, g_old_asked, g_stay_open, g_anim_pref, THEMES[g_theme].id, LOOK_GEN, g_lang ? "tr" : "en");
    fprintf(f, "graphicsapi=%d\r\n", g_dx11 ? 11 : 12);
    fprintf(f, "wallpaper=%d\r\n", g_wall);      /* build 46g */
    if (g_backup[0]) { char bk[256]; WideCharToMultiByte(CP_UTF8, 0, g_backup, -1, bk, sizeof bk, NULL, NULL); fprintf(f, "backup=%s\r\n", bk); }   /* build 46g */
    fprintf(f, "glass3=%d,%d,%d,%d,%d,%d,%d\r\n", (int)(g_glo.frost * 1000 + 0.5f), (int)(g_glo.refr * 1000 + 0.5f), (int)(g_glo.rim * 1000 + 0.5f), (int)(g_glo.see * 1000 + 0.5f), (int)(g_glo.tinta * 1000 + 0.5f), g_glo.tint, g_glo.glint); fclose(f);      /* build 46d */      /* build 39: "lookgen=" - see first_look */
}
static void load_settings(void);
/* build 39: the look at the start. The standard look is PSO UE4 (the game's own menus). A look the player chose stays - with one
   exception: "floodlight" in a file from build 38 or older. Floodlight was the standard look then and every such file names it,
   chosen or not (the file is written when the game's folder is set), so it counts as "none chosen" and becomes PSO UE4. Who then
   picks Floodlight in Settings keeps it: from this build on the file says under which standard look it was written. */
static void first_look(void) {
    g_theme = T_PSO; g_look_gen = 0; load_settings(); ph_pref(0);
    if (g_look_gen < LOOK_GEN && g_theme == T_FLOOD) g_theme = T_PSO;
    g_look_gen = LOOK_GEN;
    g_theme = T_LOADER;                                                  /* build 46: the only look */
}
static void load_settings(void) {
    wchar_t p[MAX_PATH * 2], old[MAX_PATH] = L"", def_old[MAX_PATH]; char line[MAX_PATH * 4]; int have164 = 0; settings_file(p);
    g_dx11 = 0;
    FILE *f = _wfopen(p, L"rb"); if (!f) return;
    while (fgets(line, sizeof line, f)) { line[strcspn(line, "\r\n")] = 0;
        if (!strncmp(line, "gamedir=", 8) && line[8]) { wchar_t w[MAX_PATH]; if (MultiByteToWideChar(CP_UTF8, 0, line + 8, -1, w, MAX_PATH) > 3 && w[1] == L':') wcscpy(old, w); }
        else if (!strncmp(line, "gamedir164=", 11) && line[11]) { wchar_t w[MAX_PATH]; if (MultiByteToWideChar(CP_UTF8, 0, line + 11, -1, w, MAX_PATH) > 3 && w[1] == L':') { wcscpy(g_game, w); have164 = 1; } }
        else if (!strncmp(line, "oldasked=", 9)) g_old_asked = line[9] == '1';
        else if (!strncmp(line, "graphicsapi=", 12)) g_dx11 = !strcmp(line + 12, "11");
        else if (!strncmp(line, "stayopen=", 9)) g_stay_open = line[9] == '1';
        else if (!strncmp(line, "animations=", 11)) g_anim_pref = line[11] != '0';
        else if (!strncmp(line, "lookgen=", 8)) g_look_gen = atoi(line + 8);
        else if (!strncmp(line, "lang=", 5)) g_lang = !strcmp(line + 5, "tr");
        else if (!strncmp(line, "backup=", 7)) { wchar_t w[128]; MultiByteToWideChar(CP_UTF8, 0, line + 7, -1, w, 128); if (host_ok(w)) wcscpy(g_backup, w); }   /* build 46g */
        else if (!strncmp(line, "wallpaper=", 10)) { int w = atoi(line + 10); g_wall = w >= 0 && w < WALL_COUNT ? w : WALL_OBSIDIAN; }      /* build 46g */
        else if (!strncmp(line, "glass3=", 7)) { int a[7]; if (sscanf(line + 7, "%d,%d,%d,%d,%d,%d,%d", &a[0], &a[1], &a[2], &a[3], &a[4], &a[5], &a[6]) == 7) {      /* build 46d */
            float *v[5] = { &g_glo.frost, &g_glo.refr, &g_glo.rim, &g_glo.see, &g_glo.tinta }; for (int i = 0; i < 5; i++) { float x = (float)a[i] / 1000.0f; *v[i] = x < LG_LO[i] ? LG_LO[i] : x > LG_HI[i] ? LG_HI[i] : x; }
            g_glo.tint = a[5] >= 0 && a[5] < LG_NTINT ? a[5] : 0; g_glo.glint = a[6] != 0; } }      /* build 46c */      /* build 39 */
        else if (!strncmp(line, "theme=", 6)) g_theme = theme_by_id(line + 6); }      /* build 35: a look of build 34 means the one that took its place; a name it doesn't know (or no line) = the standard look */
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
        swprintf(why, cap, TR(L"it isn't a plain folder on one of this PC's drives")); return 0; }
    DWORD n = GetFullPathNameW(in, MAX_PATH, dir, NULL);
    if (!n || n >= MAX_PATH || dir[1] != L':' || dir[2] != L'\\') { dir[0] = 0; swprintf(why, cap, TR(L"its path can't be used")); return 0; }
    while (n > 3 && dir[n - 1] == L'\\') dir[--n] = 0;
    if (n <= 3) { swprintf(why, cap, TR(L"it is a whole drive")); return 0; }
    static const wchar_t *env[] = { L"USERPROFILE", L"LOCALAPPDATA", L"APPDATA", L"PUBLIC", L"ProgramData", L"ProgramFiles", L"ProgramFiles(x86)", L"ProgramW6432", L"SystemRoot", L"OneDrive" };
    for (unsigned i = 0; i < sizeof env / sizeof *env; i++) { DWORD k = GetEnvironmentVariableW(env[i], p, MAX_PATH);
        if (k && k < MAX_PATH && path_inside(dir, p)) { swprintf(why, cap, TR(L"it is, or holds, a folder of Windows or of your user account (%ls)"), p); return 0; } }
    static const int ids[] = { CSIDL_DESKTOPDIRECTORY, CSIDL_PERSONAL, CSIDL_MYPICTURES, CSIDL_MYMUSIC, CSIDL_MYVIDEO, CSIDL_COMMON_DESKTOPDIRECTORY, CSIDL_COMMON_DOCUMENTS, CSIDL_PROFILE, CSIDL_WINDOWS };
    for (unsigned i = 0; i < sizeof ids / sizeof *ids; i++)
        if (SHGetFolderPathW(NULL, ids[i], NULL, 0, p) == S_OK && p[0] && path_inside(dir, p)) { swprintf(why, cap, TR(L"it is, or holds, one of your own folders (%ls)"), p); return 0; }
    { DWORD k = GetEnvironmentVariableW(L"USERPROFILE", p, MAX_PATH - 12);
      if (k && k < MAX_PATH - 12) { wcscat(p, L"\\Downloads"); if (path_inside(dir, p)) { swprintf(why, cap, TR(L"it is, or holds, one of your own folders (%ls)"), p); return 0; } } }
    { DWORD k = GetEnvironmentVariableW(L"SystemRoot", p, MAX_PATH);
      if (k && k < MAX_PATH && path_inside(p, dir)) { swprintf(why, cap, TR(L"it is inside the Windows folder")); return 0; } }
    if (g_base[0] && path_inside(dir, g_base)) { swprintf(why, cap, TR(L"the launcher's own settings are kept in it")); return 0; }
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
    if (!unin_marker_ok(dir)) { swprintf(why, cap, TR(L"there is no " GAME_MARKER L" in it, so it doesn't look like the game this launcher installed")); return 0; }
    int n = game_tops(tops);
    if (!n) { swprintf(why, cap, TR(L"the launcher has no list of the game's files right now")); return 0; }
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
        MessageBoxW(h, TR(game_running() || g_monitoring ? L"Pro Soccer Online is running.\n\nClose the game first, then uninstall."
                                                      : L"The launcher is busy with the game files right now (checking, downloading or updating).\n\nTry again when it has finished."), T, MB_ICONINFORMATION);
        return; }
    if (!game_lock_try()) { MessageBoxW(h, TR(L"The launcher is busy with the game files right now.\n\nTry again in a moment."), T, MB_ICONINFORMATION); return; }      /* (the lists are the worker's) */
    int ok = unin_path_ok(g_game, dir, why, 500), nt = 0; LONGLONG bytes = 0;
    if (ok && !unin_marker_ok(dir)) { ok = 0; swprintf(why, 500, TR(L"there is no " GAME_MARKER L" in it, so it doesn't look like the game this launcher installed")); }
    if (ok) { nt = game_tops(tops); for (int i = 0; i < g_ncache; i++) bytes += g_cache[i].s;
        if (!nt) { ok = 0; swprintf(why, 500, TR(L"the launcher has no list of the game's files right now")); } }
    LeaveCriticalSection(&g_gamecs);
    if (!ok) {
        swprintf(msg, 1600, TR(L"The launcher won't delete anything in this folder:\n\n%ls\n\nWhy: %ls.\n\nNothing was changed. If you want the game gone, delete its files there yourself."), dir[0] ? dir : g_game, why);
        MessageBoxW(h, msg, T, MB_ICONWARNING); return; }
    for (int i = 0; i < nt && wcslen(names) < 300; i++) { if (i) wcscat(names, L", "); wcscat(names, tops[i]); }
    swprintf(msg, 1600, TR(L"Uninstall Pro Soccer Online?\n\nThis deletes the game files (%ls%ls) from this folder:\n\n%ls\n\n"
                        L"Anything else in that folder is left alone. The launcher and your settings stay.\n"
                        L"To play again, the game has to be downloaded again. This can't be undone."),
             names, bytes > (64LL << 20) ? TR(L", several GB") : L"", dir);
    g_ui_busy = 1;                                                       /* (a launcher update waits while this is open) */
    if (MessageBoxW(h, msg, T, MB_YESNO | MB_DEFBUTTON2 | MB_ICONWARNING) != IDYES) { g_ui_busy = 0; return; }
    int got = game_lock_try();
    wchar_t now[MAX_PATH] = L""; wchar_t why2[500] = L"";
    if (!got || !uninstall_possible() || game_running() || !unin_path_ok(g_game, now, why2, 500) || _wcsicmp(now, dir)) {      /* something started while the question was open */
        if (got) LeaveCriticalSection(&g_gamecs);
        g_ui_busy = 0;
        MessageBoxW(h, TR(L"The game or the launcher started working with the game files in the meantime, so nothing was deleted.\n\nTry again when it has finished."), T, MB_ICONINFORMATION);
        return; }
    HCURSOR oldc = SetCursor(LoadCursor(NULL, IDC_WAIT));
    int left = 0, gone = 0, r = uninstall_dir(dir, why, 500, &left, &gone);
    if (r) {                                                             /* the game is gone (or mostly): back to "not installed", and the worker starts from the top */
        wchar_t p[MAX_PATH * 2];
    g_installed_once = 0; g_auto_retry = 0; g_unin_left = r == 2;
    InterlockedExchange(&ac_installed, 0);
        swprintf(p, MAX_PATH * 2, L"%ls\\" STATE_NAME, g_base); DeleteFileW(p);
        swprintf(p, MAX_PATH * 2, L"%ls\\" CACHE_NAME, g_base); DeleteFileW(p); rec_delete(); ck_delete();
        free(g_cache); g_cache = NULL; g_ncache = 0;
        g_total = 0; g_done = 0; g_speed = 0; InterlockedExchange(&g_play_pending, 0); InterlockedExchange(&g_play_after, 0);
        InterlockedExchange(&g_rescan, 1);
        if (g_state == ST_READY || g_state == ST_NEED) set_status(ST_CHECKING, L"The game was uninstalled. Looking at the server...");
        else set_status(-1, L"The game was uninstalled. Press Retry to look at the server again.");
        InterlockedExchange(&g_recheck, 1);
    }
    LeaveCriticalSection(&g_gamecs);
    SetCursor(oldc); g_ui_busy = 0;
    if (r) llog("uninstall: game files deleted from the game folder (result %d, %d left, folder %s)", r, left, gone ? "removed" : "kept");
    touch(h);
    if (!r) swprintf(msg, 1600, TR(L"Nothing was deleted in\n\n%ls\n\nWhy: %ls."), dir, why);
    else if (r == 2) swprintf(msg, 1600, TR(L"Most of the game was deleted, but %d file(s) or folder(s) are in use by another program and are still in\n\n%ls\n\n"
                                         L"Close what uses them and press Uninstall again (or delete them yourself)."), left, dir);
    else swprintf(msg, 1600, TR(gone ? L"The game was uninstalled. This folder is gone:\n\n%ls\n\nYour launcher settings are kept. Press Install whenever you want the game back."
                                  : L"The game was uninstalled.\n\nThe folder\n\n%ls\n\nstill holds other things that aren't the game's: they were left alone.\n\nYour launcher settings are kept. Press Install whenever you want the game back."), dir);
    MessageBoxW(h, msg, T, r == 1 ? MB_ICONINFORMATION : MB_ICONWARNING);
}
/* build 36: "delete the old 2023 version?" - once 1.6.4 is installed (disk = 0), or when there is no room for 1.6.4 (disk = 1).
   Same rules as the uninstall (safe folder, marker, only the game's own top names; anything else stays). The answer is kept
   (oldasked=1), so the question after an install comes once; the disk-full one comes once a run. */
static void ask_old_game(HWND h, int disk) {
    static const wchar_t *T = L"PSO UE4 Launcher \x2022 old version";
    wchar_t dir[MAX_PATH], why[500] = L"", msg[1600];
    if (g_ui_busy || (!disk && g_old_asked) || !old_game_there() || !unin_path_ok(g_old_game, dir, why, 500)) return;
    swprintf(msg, 1600, TR(disk
        ? L"There isn't enough free space for Pro Soccer Online 1.6.4.\n\nThe old PSO UE4 version (2023) is still installed in\n\n%ls\n\n"
          L"and takes several GB. The launcher doesn't use it any more. Delete it now to make room?\n\n"
          L"Only the old game's files go (ProSoccerOnline.exe, ProSoccerOnline, Engine). Anything else in that folder is left alone. This can't be undone."
        : L"Pro Soccer Online 1.6.4 is installed.\n\nThe old PSO UE4 version (2023) is still in\n\n%ls\n\n"
          L"The launcher doesn't use it any more. Delete it to free several GB?\n\n"
          L"Only the old game's files go (ProSoccerOnline.exe, ProSoccerOnline, Engine). Anything else in that folder is left alone. This can't be undone."), dir);
    g_ui_busy = 1;
    int yes = MessageBoxW(h, msg, T, MB_YESNO | MB_DEFBUTTON2 | MB_ICONQUESTION) == IDYES;
    g_old_asked = 1; save_settings();
    if (!yes) { g_ui_busy = 0; return; }
    if (game_running()) { g_ui_busy = 0; MessageBoxW(h, TR(L"Pro Soccer Online is running, so nothing was deleted.\n\nClose the game; the launcher will ask again next time it starts."), T, MB_ICONINFORMATION); g_old_asked = 0; save_settings(); return; }
    wchar_t now[MAX_PATH], why2[300];
    if (!old_game_there() || !unin_path_ok(g_old_game, now, why2, 300) || _wcsicmp(now, dir)) { g_ui_busy = 0; return; }   /* (gone or changed meanwhile) */
    HCURSOR oldc = SetCursor(LoadCursor(NULL, IDC_WAIT));
    int left = 0, gone = 0; g_old_tops = 1; int r = uninstall_dir(dir, why, 500, &left, &gone); g_old_tops = 0;
    if (r == 1) { wchar_t p[MAX_PATH * 2];                                  /* the 2023 game's own records go too */
        swprintf(p, MAX_PATH * 2, L"%ls\\" OLD_STATE_NAME, g_base); DeleteFileW(p);
        swprintf(p, MAX_PATH * 2, L"%ls\\" OLD_CACHE_NAME, g_base); DeleteFileW(p); }
    SetCursor(oldc); g_ui_busy = 0;
    llog("old 2023 game: delete result %d, %d left, folder %s", r, left, gone ? "removed" : "kept");
    if (!r) swprintf(msg, 1600, TR(L"Nothing was deleted in\n\n%ls\n\nWhy: %ls."), dir, why);
    else if (r == 2) swprintf(msg, 1600, TR(L"Most of the old version was deleted, but %d file(s) or folder(s) are in use by another program and are still in\n\n%ls\n\nYou can delete them yourself."), left, dir);
    else swprintf(msg, 1600, TR(gone ? L"The old version was deleted. This folder is gone:\n\n%ls%ls"
                                  : L"The old version was deleted.\n\nThe folder\n\n%ls\n\nstill holds other things that aren't the game's: they were left alone.%ls"),
                  dir, disk ? TR(L"\n\nThe launcher tries the 1.6.4 install again now.") : L"");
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
    if (n < 3 || dir[1] != L':') { MessageBoxW(h, TR(L"Please pick a folder on one of this PC's drives (C:, D: ...), not a network place."), L"PSO UE4 Launcher", MB_ICONINFORMATION); return; }
    /* an empty folder, or one that already is a PSO 1.6.4 folder, is used as it is; anything else gets a "PSO 1.6.4" folder
       inside it, so the game's files never end up mixed with other things (build 36: "PSO 1.6.4", was "PSO UE4" - the 2023 game's) */
    const wchar_t *leaf = wcsrchr(dir, L'\\'); leaf = leaf ? leaf + 1 : dir;
    swprintf(test, MAX_PATH * 2, L"%ls\\ProSoccerOnline.exe", dir);
    if (n > 3 && (dir_empty(dir) || !_wcsicmp(leaf, L"PSO 1.6.4") || (GetFileAttributesW(test) != INVALID_FILE_ATTRIBUTES && !holds_old_game(dir)))) wcscpy(fin, dir);
    else swprintf(fin, MAX_PATH * 2, n == 3 ? L"%lsPSO 1.6.4" : L"%ls\\PSO 1.6.4", dir);
    
    {   /* build 36: never into the old 2023 game (its add-on files would be loaded by 1.6.4), nor into a folder around it */
        wchar_t a[MAX_PATH], b[MAX_PATH] = L"", why[300]; int bad = holds_old_game(fin);
        if (!bad && GetFullPathNameW(fin, MAX_PATH, b, NULL) && old_game_there() && unin_path_ok(g_old_game, a, why, 300) && (path_inside(a, b) || path_inside(b, a))) bad = 1;
        if (bad) { MessageBoxW(h, TR(L"That folder holds the old PSO UE4 version (2023), or lies inside it.\n\nPro Soccer Online 1.6.4 needs a folder of its own: please pick another place."), L"PSO UE4 Launcher", MB_ICONINFORMATION); return; } }
    if (wcslen(fin) > 150) { MessageBoxW(h, TR(L"That folder's path is too long for the game. Please pick a place with a shorter path."), L"PSO UE4 Launcher", MB_ICONINFORMATION); return; }
    swprintf(test, MAX_PATH * 2, L"%ls\\write-test.tmp", fin); make_dirs(test);
    HANDLE f = CreateFileW(test, GENERIC_WRITE, 0, NULL, CREATE_ALWAYS, FILE_ATTRIBUTE_TEMPORARY | FILE_FLAG_DELETE_ON_CLOSE, NULL);
    if (f == INVALID_HANDLE_VALUE) { swprintf(msg, 900, TR(L"Windows doesn't let the launcher save files in\n%ls\n\nPick another folder (for example one inside Documents, or on another drive)."), fin); MessageBoxW(h, msg, L"PSO UE4 Launcher", MB_ICONWARNING); return; }
    CloseHandle(f);
    wchar_t root[4] = { fin[0], L':', L'\\', 0 }; ULARGE_INTEGER fr; LONGLONG need = g_total > g_done ? g_total - g_done : 0; if (need < (5LL << 30)) need = 5LL << 30;
    if (GetDiskFreeSpaceExW(root, &fr, NULL, NULL) && (LONGLONG)fr.QuadPart < need + (512LL << 20)) {
        swprintf(msg, 900, TR(L"Drive %lc: has %.1f GB free and the game needs about %.1f GB.\n\nUse this folder anyway?"), fin[0], fr.QuadPart / 1073741824.0, need / 1073741824.0);
        if (MessageBoxW(h, msg, L"PSO UE4 Launcher", MB_YESNO | MB_ICONWARNING) != IDYES) return; }
    if (g_state != ST_NEED) return;                                      /* (something changed while the question was open) */
    wcsncpy(g_game, fin, MAX_PATH - 1); g_game[MAX_PATH - 1] = 0; save_settings();
    g_reloc = 1; g_go = 1;                                               /* the worker looks at this folder's files now */
    touch(h);
}
static int g_paint_pending, g_tracking, g_full_refresh = 1, g_last_state = -1, g_modal;
#ifdef PSO_SHOT
/* ------------------------------------------------------------ test build only: the launcher with made-up states
 * --demo opens the real window with nothing behind it: no server is asked and no file is downloaded, checked, started or
 * deleted; its settings live in a folder of their own under %TEMP%. Play, Install, Update and Retry walk through the
 * states they would lead to, F1 .. F9 jump to one (F11: Steam found or not, F12: other patch notes). The looks are
 * reviewed with this, by hand or by the script of --tour. It is never part of the launcher players get. */
static const wchar_t *DEMO_NOTES[2] = {
    L"Old UE4 Body option\n- New option in Customization, Body Size: Old UE4 Body\n- It loads instantly in matches and shows on your menu character\n- GK Net Transparency now works for goalkeepers\n- Fixed the old UE4 training bug\n\nIf some customization options don't work it means they weren't a part of the old character model.",
    L"Winter update\n- New option in Customization, Body Size: Old UE4 Body\n- It loads instantly in matches and shows on your menu character\n- GK Net Transparency now works for goalkeepers\n- Fixed the old UE4 training bug\n- Snow on every stadium until January, with a setting to turn it off\n- Four new goal effects in the shop\n- The ball no longer sticks to the post after a very hard shot\n- Lobby list: full lobbies are shown again, greyed out\n- Fixed a crash when leaving a match during the replay\n- Fixed names with special letters showing as boxes\n\nKnown issues\n- The crowd is silent in the first seconds of a match\n- Some customization options don't work with the old body: they weren't a part of the old character model\n\nThanks to everyone who reported bugs on Discord. Have fun!" };
static int g_demo_notes, g_demo_then = -1; static double g_demo_t0;      /* which notes; the state that follows on its own, and when the one now began */
static void demo_notes(int kind) {                                       /* 0 = short, 1 = long, 2 = none */
    EnterCriticalSection(&g_cs); free(g_notes); g_notes = kind == 2 ? NULL : _wcsdup(DEMO_NOTES[kind == 1]); LeaveCriticalSection(&g_cs); g_demo_notes = kind; g_scroll = 0; av_scroll = 0;
}
static void demo_steam(int on) {
    memset(&g_steam, 0, sizeof g_steam); g_steam.ok = on;
    /* The preview has no Steam worker. Use sample friends to show the card. */
    g_fr_state = on ? 1 : 2; g_fr_n = on ? 3 : 0;
    wcscpy(g_fr_names[0], L"Alex"); wcscpy(g_fr_names[1], L"Jordan"); wcscpy(g_fr_names[2], L"Leo");
    if (on) { wcscpy(g_steam.name, L"strawZ"); g_steam.minutes = 61234; g_steam.last_played = (long long)_time64(NULL) - 3600; }
}
static void demo_refresh(HWND h, int progress_only) {                   /* what WM_REFRESH and its timer do, at once */
    if (g_state != g_last_state) { g_state_t0 = now_s(); kick(); } g_last_state = g_state;
    if (progress_only && L.dlmask) { for (int k = 0; k < L.nparts; k++) if (L.dlmask >> k & 1) touch_rc(h, &L.part[k]); }
    else content_changed(h);
}
static void demo_state(HWND h, int st, int installed) {
    g_state = st; g_installed_once = installed; g_demo_t0 = now_s(); g_demo_then = -1;
    g_online = st != ST_OFFLINE && st != ST_CONNECTING; g_lobbies = g_online ? 3 : -1; g_players = g_online ? 14 : -1; g_version = st == ST_CONNECTING ? 0 : 134;
    g_total = 4831838208LL; g_done = 0; g_speed = 0;
    EnterCriticalSection(&g_cs);
    switch (st) {
    case ST_CONNECTING: wcscpy(g_status, L"Connecting to the server..."); break;
    case ST_CHECKING: wcscpy(g_status, L"Checking game files..."); break;
    case ST_NEED: wcscpy(g_status, installed ? L"Update available \x2022 version 135 \x2022 3 file(s), 1.2 MB" : L"Ready to install \x2022 version 134 \x2022 212 file(s), 4.50 GB"); if (installed) g_total = 1258291LL; break;
    case ST_DOWNLOADING: wcscpy(g_status, L"Downloading..."); g_speed = 23.5 * 1048576; break;
    case ST_READY: wcscpy(g_status, L"Up to date \x2022 version 134"); break;
    case ST_RUNNING: wcscpy(g_status, L"Pro Soccer Online is running. Have fun!"); break;
    case ST_WAITING: wcscpy(g_status, L"The server is preparing the game files (the first start after an update can take a few minutes). Retrying automatically..."); break;
    case ST_OFFLINE: wcscpy(g_status, L"Can't reach the server. Check your internet connection, then press Retry."); break;
    default: wcscpy(g_status, L"This update isn't approved by " APPROVER_NAME L" yet, so it isn't downloaded (that keeps your PC safe). Trying again in a minute..."); break;
    }
    LeaveCriticalSection(&g_cs);
    demo_refresh(h, 0);
}
static void demo_activate(HWND h, int it) {
    if (it != HOT_PLAY) return;                                          /* (Uninstall, Open and Change do nothing here) */
    g_pulse_t0 = now_s(); kick();
    if (g_state == ST_READY) { demo_state(h, ST_RUNNING, 1); g_demo_then = ST_READY; }
    else if (g_state == ST_NEED) { int inst = g_installed_once; LONGLONG tot = g_total; demo_state(h, ST_DOWNLOADING, inst); g_total = tot; g_demo_then = ST_CHECKING; }
    else { demo_state(h, ST_CONNECTING, g_installed_once); g_demo_then = ST_CHECKING; }
}
static void demo_tick(HWND h) {                                          /* twenty times a second (or once a frame under the script) */
    double age = now_s() - g_demo_t0;
    if (g_state == ST_DOWNLOADING) { double p = age / 6.0; if (p > 1) p = 1; p = p * p * (3 - 2 * p) * 0.35 + p * 0.65;
        LONGLONG d = (LONGLONG)((double)g_total * p); if (d != g_done) { g_done = d; demo_refresh(h, 1); }
        if (age >= 6.0) { demo_state(h, ST_CHECKING, g_installed_once); g_demo_then = ST_READY; } }
    else if (g_demo_then >= 0 && age >= (g_state == ST_RUNNING ? 2.6 : g_state == ST_CONNECTING ? 1.2 : 0.9)) { int nx = g_demo_then; demo_state(h, nx, nx == ST_READY ? 1 : g_installed_once); if (nx == ST_CHECKING) g_demo_then = ST_READY; }
}
static void demo_key(HWND h, int key) {
    switch (key) {
    case VK_F1: demo_state(h, ST_CONNECTING, 1); break;   case VK_F2: demo_state(h, ST_CHECKING, 1); break;
    case VK_F3: demo_state(h, ST_NEED, 0); break;         case VK_F4: demo_state(h, ST_NEED, 1); break;
    case VK_F5: demo_state(h, ST_DOWNLOADING, 0); g_demo_then = ST_CHECKING; break;
    case VK_F6: demo_state(h, ST_READY, 1); break;        case VK_F7: demo_state(h, ST_RUNNING, 1); break;
    case VK_F8: demo_state(h, ST_OFFLINE, 1); break;      case VK_F9: demo_state(h, ST_ERROR, 1); break;
    case VK_F11: demo_steam(!g_steam.ok); demo_refresh(h, 0); break;
    case VK_F12: demo_notes((g_demo_notes + 1) % 3); demo_refresh(h, 0); break;
    }
}
#endif

/* ------------------------------------------------------------ what the player does
 * build 35: the mouse, the keyboard and the test build's script all come through the same few routines (on_...), and every
 * thing that can be pointed at is set off by the same one (activate). Nothing here waits for a picture: a click acts at
 * once and the window's travelling values follow it. */
static void request_paint(HWND h) {
    if (!g_paint_pending) { g_paint_pending = 1; SetTimer(h, 1, g_state == ST_DOWNLOADING ? 100 : 33, NULL); }      /* download progress: ten times a second is plenty */
}
static void set_hot(HWND h, int hot) {
    if (hot == g_hot) return;
    int was = g_hot; g_hot = hot; kick();
    if ((was >= HOT_THEME && was <= HOT_THEME_LAST) || (hot >= HOT_THEME && hot <= HOT_THEME_LAST)) touch_set(h);      /* (the card names the look the mouse is on) */
}
static void apply_chrome(HWND h) {                                       /* the thin line Windows 11 draws round the window: in the look's own colour */
    DWORD bg = TH->bg; int r = (int)((bg >> 16) & 255), g = (int)((bg >> 8) & 255), b = (int)(bg & 255), dark = (r * 77 + g * 150 + b * 29) >> 8 < 128;
    COLORREF c = dark ? RGB(imin(255, r + 26), imin(255, g + 26), imin(255, b + 28)) : RGB(r * 4 / 5, g * 4 / 5, b * 4 / 5); BOOL dk = dark;
    if (!h || g_gpu) return;
    DwmSetWindowAttribute(h, 34 /*DWMWA_BORDER_COLOR*/, &c, sizeof c); DwmSetWindowAttribute(h, 20 /*DWMWA_USE_IMMERSIVE_DARK_MODE*/, &dk, sizeof dk);
}
static void open_settings(HWND h, int on) {
    if (g_settings == !!on) return;
    g_settings = !!on; g_pressed = HOT_NONE; g_set_dirty = 1; slow_facts();
    g_focus = !g_kbd ? HOT_NONE : on ? HOT_TOG1 : HOT_GEAR;
    g_hot = g_mouse_in ? hit_item(g_mouse.x, g_mouse.y) : HOT_NONE;
    kick(); if (h) InvalidateRect(h, NULL, FALSE);
}
/* another look: at once. The picture that was on screen is kept for a moment and fades away over the new look. */
static void set_theme(HWND h, int i) {
    if (i < 0 || i >= NTHEMES || i == g_theme) return;
    if (g_motion && h && g_lbb.px && g_lbb.w == L.W && g_lbb.h == L.H && !g_intro_on && !g_outro_on) {
        HDC dc = GetDC(h); layer_fit(&g_ltr, dc, L.W, L.H); ReleaseDC(h, dc);
        if (g_ltr.px) { memcpy(g_ltr.px, g_lbb.px, (size_t)L.W * L.H * 4); g_theme_t0 = now_s(); } }
    g_theme = i; save_settings();
    if (h) { calc_layout(h); apply_chrome(h); }
    for (int k = 0; k < NPARTS; k++) g_pf[k] = 0;                        /* (nothing of the old look may fade over the new one part by part) */
    g_hot = g_mouse_in ? hit_item(g_mouse.x, g_mouse.y) : HOT_NONE;      /* the boxes have moved: what is under the mouse now */
    kick(); touch(h);
}
static void dmenu_set(HWND h, int on) { if (g_dmenu == !!on) return; g_dmenu = !!on; if (!on && (g_focus == HOT_DUE4 || g_focus == HOT_LEAG)) g_focus = HOT_DISC;
    g_hot = g_mouse_in ? hit_item(g_mouse.x, g_mouse.y) : HOT_NONE; kick(); touch_item(h, HOT_DISC); }      /* build 46b: the Discord choice */
/* build 46: another tab. The window as it was fades over the new page (like another look); Settings is the page with the card */
static void set_page(HWND h, int p) {
    if (p == g_page && (p == 3) == (g_settings != 0)) return;
    if (g_motion && h && g_lbb.px && g_lbb.w == L.W && g_lbb.h == L.H && !g_intro_on && !g_outro_on) {
        HDC dc = GetDC(h); layer_fit(&g_ltr, dc, L.W, L.H); ReleaseDC(h, dc);
        if (g_ltr.px) { memcpy(g_ltr.px, g_lbb.px, (size_t)L.W * L.H * 4); g_theme_t0 = now_s(); g_tr_page_t0 = g_theme_t0; } }
    g_page = p; g_scroll = 0; av_scroll = 0; g_dmenu = 0; av_dm = 0; g_drag = 0; lg_on = 0; av_glint = 0;
    if (h) calc_layout(h);
    g_bg_theme = -1;                                                     /* (each page has its own panels) */
    open_settings(h, p == 3);
    if (p == 3 && g_motion) av_set = 1.0f;                               /* (the fade above already brings it) */
    if (p != 3 && g_motion) av_set = 0.0f;
    for (int k = 0; k < NPARTS; k++) g_pf[k] = 0;
    g_hot = g_mouse_in ? hit_item(g_mouse.x, g_mouse.y) : HOT_NONE;
    kick(); touch(h);
}
/* build 46d: a Glass setting changed - the glass is made again (the window as it was fading over it when asked) */
static void glass_snap(HWND h) {
    if (g_motion && h && g_lbb.px && g_lbb.w == L.W && g_lbb.h == L.H && !g_intro_on && !g_outro_on) {
        HDC dc = GetDC(h); layer_fit(&g_ltr, dc, L.W, L.H); ReleaseDC(h, dc);
        if (g_ltr.px) { memcpy(g_ltr.px, g_lbb.px, (size_t)L.W * L.H * 4); g_theme_t0 = now_s(); } }
}
static void glass_changed(HWND h, int fade) { save_settings(); if (fade) glass_snap(h); g_bg_theme = -1; kick(); touch(h); }
static void glass_slide(HWND h, int x) {                                 /* a Glass slider held: its value follows the pointer */
    int i = g_drag - HOT_GSL0; if (i < 0 || i > 4) return;
    RECT r = L.gsl[i]; float x0 = (float)r.left + SF(12), x1 = (float)r.right - SF(12), before = *lg_val(i);
    lg_set_norm(i, ((float)x - x0) / (x1 - x0)); av_gsl[i] = lg_norm(i);
    if (*lg_val(i) != before) { g_bg_theme = -1; touch(h); kick(); }
}
static void glass_drop(HWND h) { if (!g_drag) return; g_drag = 0; save_settings(); g_bg_theme = -1; touch(h); kick(); }      /* ... let go */
static void set_setsec(HWND h, int sec) {                               /* Settings: General or Glass */
    if (g_setsec == sec) return;
    glass_snap(h); g_setsec = sec; g_drag = 0;
    if (g_kbd) g_focus = sec == 2 ? HOT_SEC2 : HOT_SEC0 + sec;
    g_hot = g_mouse_in ? hit_item(g_mouse.x, g_mouse.y) : HOT_NONE; kick(); touch(h);
}
/* build 46c: the launcher's language. The status line is written again in the new language when it is one of the calm ones */
static void set_lang(HWND h, int l) {
    if (g_lang == l) return;
    g_lang = l; save_settings();
    if (g_state == ST_READY && !g_updating && !g_play_pending && g_version) set_status(-1, L"Up to date \x2022 version %d", g_version);
    else if (g_state == ST_RUNNING) set_status(-1, L"Pro Soccer Online is running. Have fun!");
    content_changed(h); touch_set(h); kick();
}
static void activate(HWND h, int it) {
    if (it == HOT_SOUT) { open_settings(h, 0); return; }
    if (!item_live(it)) return;
#ifdef PSO_SHOT
    if (g_demo && (it == HOT_REPAIR || it == HOT_DUE4 || it == HOT_LEAG)) return;
    if (g_demo && (it == HOT_PLAY || it == HOT_SUNIN || it == HOT_SFOLDER || it == HOT_CHANGE)) { demo_activate(h, it); return; }      /* the test build never touches the game */
#endif
    if (it == HOT_CLOSE) PostMessage(h, WM_CLOSE, 0, 0);
    else if (it == HOT_MIN) { if (g_gpu) gg_minimize(h); else ShowWindow(h, SW_MINIMIZE); }
    else if (it == HOT_GEAR) open_settings(h, 1);
    else if (it == HOT_SCLOSE) open_settings(h, 0);
    else if (it == HOT_LANG0 || it == HOT_LANG1) set_lang(h, it - HOT_LANG0);
    else if (it == HOT_DX11 || it == HOT_DX12) {
        if (InterlockedExchange(&g_dx11,it == HOT_DX11) != (it == HOT_DX11)) {
            save_settings();
            if (g_settings) touch_set(h);
            else { touch_item(h,HOT_DX11); touch_item(h,HOT_DX12); }
            kick();
        }
    }
    else if (it == HOT_SEC0 || it == HOT_SEC1) set_setsec(h, it - HOT_SEC0);
    else if (it == HOT_SEC2) set_setsec(h, 2);
    else if (it >= HOT_WAL0 && it <= HOT_WAL_LAST) { if (g_wall != it - HOT_WAL0) { g_wall = it - HOT_WAL0; save_settings(); kick(); touch(h); } }      /* build 46g */
    else if (it >= HOT_GSTY0 && it <= HOT_GSTY_LAST) { const LgStyle *t = &LG_STY[it - HOT_GSTY0]; g_glo.frost = t->frost; g_glo.refr = t->refr; g_glo.rim = t->rim; g_glo.tint = t->tint; glass_changed(h, 1); }
    else if (it >= HOT_GTN0 && it <= HOT_GTN_LAST) { if (g_glo.tint != it - HOT_GTN0) { g_glo.tint = it - HOT_GTN0; glass_changed(h, 1); } }
    else if (it == HOT_GGLINT) { g_glo.glint = !g_glo.glint; if (!g_glo.glint) lg_on = 0; save_settings(); touch_set(h); kick(); }
    else if (it == HOT_GRESET) { g_glo = LG_DEF; glass_changed(h, 1); }
    else if (it == HOT_TOG1) { g_stay_open = !g_stay_open; save_settings(); touch_set(h); kick(); }
    else if (it == HOT_TOG2) { g_anim_pref = !g_anim_pref; g_motion = g_sys_motion && g_anim_pref; save_settings(); touch(h); kick(); }
    else if (it >= HOT_THEME && it <= HOT_THEME_LAST) set_theme(h, it - HOT_THEME);
    else if (it == HOT_SUNIN) uninstall_game(h);
    else if (it == HOT_SFOLDER) { if (GetFileAttributesW(g_game) != INVALID_FILE_ATTRIBUTES) ShellExecuteW(h, L"open", g_game, NULL, NULL, SW_SHOWNORMAL); }
    else if (it == HOT_CHANGE) { if (!g_updating) choose_install_dir(h); slow_facts(); }
    else if (it >= HOT_TAB0 && it <= HOT_TAB3) set_page(h, it - HOT_TAB0);
    else if (it == HOT_ORIGINAL || it == HOT_PHOENIX) {
        int next = it==HOT_PHOENIX;
        if (g_ph!=next) {
            g_ph=next; ph_pref(1); g_bg_theme=-1; kick(); touch(h);
        }
    }
    else if (it == HOT_NLINK) set_page(h, 1);
    else if (it == HOT_DISC) { dmenu_set(h, !g_dmenu); if (g_kbd && g_dmenu) g_focus = HOT_DUE4; }
    else if (it == HOT_DUE4) { dmenu_set(h, 0); ShellExecuteW(h, L"open", L"https://discord.gg/ue4", NULL, NULL, SW_SHOWNORMAL); }
    else if (it == HOT_LEAG) { dmenu_set(h, 0); ShellExecuteW(h, L"open", L"https://discord.com/invite/DbbCaFVJs", NULL, NULL, SW_SHOWNORMAL); }
    else if (it == HOT_REPAIR) { InterlockedExchange(&g_repair, 1); InterlockedExchange(&g_rescan, 1); InterlockedExchange(&g_recheck, 1);
        set_status(ST_CHECKING, L"Repair: checking every game file..."); set_page(h, 0); }
    else if (it == HOT_PLAY && g_state == ST_DOWNLOADING) { InterlockedExchange(&g_play_after, !g_play_after); g_pulse_t0 = now_s(); touch_item(h, HOT_PLAY); kick(); }
    else if (it == HOT_PLAY) { g_pulse_t0 = now_s(); kick(); if (g_state == ST_READY) play(); else g_go = 1; }
}
static void on_mouse_move(HWND h, int x, int y) {
    g_mouse.x = x; g_mouse.y = y; g_mouse_in = 1;
    if (!g_tracking && !g_robot) { TRACKMOUSEEVENT t = { sizeof t, TME_LEAVE, h, 0 }; TrackMouseEvent(&t); g_tracking = 1; }
    if (g_drag) { glass_slide(h, x); return; }                           /* build 46d: a Glass slider is held */
    set_hot(h, hit_item(x, y));
    if (IS_LOADER) { lg_on = g_glo.glint && g_motion && !g_intro_on && !g_outro_on && lg_pick(x, y);      /* build 46d: the light that follows the pointer */
        if (lg_on || av_glint > 0.004f) { kick(); InvalidateRect(h, NULL, FALSE); } }
}
static void on_mouse_leave(HWND h) { g_mouse_in = 0; g_tracking = 0; lg_on = 0; if (!g_drag) set_hot(h, HOT_NONE); kick(); }
static void skip_intro(HWND h) { g_intro_on = 0; g_fx_since = now_s(); kick(); InvalidateRect(h, NULL, FALSE); }
static void on_down(HWND h, int x, int y) {
    if (g_intro_on) { skip_intro(h); return; }                           /* a click skips the opening */
    if (g_outro_on) return;
    g_click_t0 = now_s(); g_click.x = x; g_click.y = y;
    if (g_kbd) { g_kbd = 0; if (g_settings) touch_set(h); }
    g_pressed = hit_item(x, y); if (g_pressed && !g_robot) SetCapture(h); kick();
    if (IS_LOADER && g_pressed >= HOT_GSL0 && g_pressed <= HOT_GSL_LAST) { g_drag = g_pressed; lg_on = 0; glass_slide(h, x); }      /* build 46d */
    if (g_dmenu && g_pressed != HOT_DISC && g_pressed != HOT_DUE4 && g_pressed != HOT_LEAG && !in_rect(&L.dmenu, x, y)) dmenu_set(h, 0);      /* build 46b: a click elsewhere closes the Discord choice */
}
static void on_up(HWND h, int x, int y) {
    int it = hit_item(x, y), pr = g_pressed;
    g_pressed = HOT_NONE; if (!g_robot) ReleaseCapture(); kick();
    if (g_drag) { glass_drop(h); set_hot(h, it); return; }
    if (it == pr && it != HOT_NONE) activate(h, it);
}
static void scroll_by(HWND h, int d) {
    g_scroll += d; if (g_scroll > g_scroll_max) g_scroll = g_scroll_max; if (g_scroll < 0) g_scroll = 0;
    g_scroll_t0 = now_s(); kick(); touch_rc(h, &L.notes);
}
static void on_wheel(HWND h, int x, int y, int delta) { if (!g_settings && in_rect(&L.notes, x, y)) scroll_by(h, -delta * S(60) / WHEEL_DELTA); }
/* the keyboard: Tab and Shift+Tab go from thing to thing (a ring shows where), Enter or Space presses it, the arrow keys
   walk through the looks in the picker, Esc closes Settings. Without Tab, Enter and Space mean the main button as before. */
static void focus_move(HWND h, int dir) {
    static const int main_list[] = { HOT_PLAY, HOT_CHANGE, HOT_GEAR, HOT_MIN, HOT_CLOSE }, set_list[] = { HOT_TOG1, HOT_TOG2, HOT_THEME, HOT_SFOLDER, HOT_SUNIN, HOT_SCLOSE };
    static const int lo_main[] = { HOT_PLAY, HOT_CHANGE, HOT_ORIGINAL, HOT_PHOENIX, HOT_DX11, HOT_DX12, HOT_TAB0, HOT_TAB1, HOT_TAB2, HOT_TAB3, HOT_DISC, HOT_DUE4, HOT_LEAG, HOT_MIN, HOT_CLOSE },
                     lo_set[] = { HOT_SEC0, HOT_SEC1, HOT_LANG0, HOT_LANG1, HOT_DX11, HOT_DX12, HOT_TOG1, HOT_TOG2, HOT_SFOLDER, HOT_REPAIR, HOT_SUNIN,
                                  HOT_GRESET, HOT_GSTY0, HOT_GSTY0 + 1, HOT_GSTY0 + 2, HOT_GSTY0 + 3, HOT_GSTY0 + 4, HOT_GSTY0 + 5, HOT_GSL0, HOT_GSL0 + 1, HOT_GSL0 + 2, HOT_GSL0 + 3, HOT_GTN0, HOT_GSL0 + 4, HOT_GGLINT,
                                  HOT_TAB0, HOT_TAB1, HOT_TAB2, HOT_TAB3, HOT_DISC, HOT_DUE4, HOT_LEAG, HOT_MIN, HOT_CLOSE };
    const int *list = g_settings ? set_list : main_list; int n = g_settings ? 6 : 5, at = -1, cur = g_focus;
    if (IS_LOADER) { list = g_settings ? lo_set : lo_main; n = g_settings ? (int)(sizeof lo_set / sizeof lo_set[0]) : (int)(sizeof lo_main / sizeof lo_main[0]); }
    if (cur >= HOT_THEME && cur <= HOT_THEME_LAST) cur = HOT_THEME;
    if (cur >= HOT_GTN0 && cur <= HOT_GTN_LAST) cur = HOT_GTN0;
    if (g_kbd) for (int i = 0; i < n; i++) if (list[i] == cur) at = i;
    for (int tries = 0; tries < n; tries++) {
        at = at < 0 ? (dir > 0 ? 0 : n - 1) : (at + dir + n) % n;
        int it = list[at] == HOT_THEME ? HOT_THEME + g_theme : list[at] == HOT_GTN0 ? HOT_GTN0 + g_glo.tint : list[at];
        if (item_live(it)) { g_focus = it; break; } }
    g_kbd = 1; kick(); if (g_settings) touch_set(h);
}
static void on_key(HWND h, int key, int shift) {
    if (g_intro_on) { skip_intro(h); return; }                           /* a key skips the opening too */
    if (g_outro_on) return;
    if (key == VK_TAB) { focus_move(h, shift ? -1 : 1); return; }
    if (key == VK_ESCAPE && g_dmenu) { dmenu_set(h, 0); return; }
    if (g_settings) {
        if (key == VK_ESCAPE) { if (IS_LOADER) set_page(h, 0); else open_settings(h, 0); return; }
        if (IS_LOADER && g_kbd && g_focus >= HOT_GSL0 && g_focus <= HOT_GSL_LAST && (key == VK_LEFT || key == VK_RIGHT)) {      /* build 46d: a Glass slider, 5% a step */
            int i = g_focus - HOT_GSL0; if (item_live(g_focus)) { lg_set_norm(i, lg_norm(i) + (key == VK_RIGHT ? 0.05f : -0.05f)); glass_changed(h, 0); } return; }
        if (IS_LOADER && g_kbd && g_focus >= HOT_GTN0 && g_focus <= HOT_GTN_LAST && (key == VK_LEFT || key == VK_RIGHT)) {      /* ... the tints */
            int j = (g_focus - HOT_GTN0 + (key == VK_RIGHT ? 1 : LG_NTINT - 1)) % LG_NTINT; g_focus = HOT_GTN0 + j; g_glo.tint = j; glass_changed(h, 1); return; }
        if (g_kbd && g_focus >= HOT_THEME && g_focus <= HOT_THEME_LAST && (key == VK_LEFT || key == VK_RIGHT || key == VK_UP || key == VK_DOWN)) {
            int i = (g_focus - HOT_THEME + ((key == VK_RIGHT || key == VK_DOWN) ? 1 : NTHEMES - 1)) % NTHEMES;
            g_focus = HOT_THEME + i; set_theme(h, i); touch_set(h); kick(); return; }
        if ((key == VK_RETURN || key == VK_SPACE) && g_kbd && g_focus && item_live(g_focus)) { if (g_motion) av_dn[g_focus] = 1.0f; kick(); activate(h, g_focus); }
        return;
    }
    if (key == VK_RETURN || key == VK_SPACE) { int it = g_kbd && g_focus ? g_focus : HOT_PLAY;
        if (item_live(it)) { if (g_motion) av_dn[it] = 1.0f; kick(); activate(h, it); } return; }
    if (key == VK_DOWN) scroll_by(h, S(60)); else if (key == VK_UP) scroll_by(h, -S(60));
    else if (key == VK_NEXT) scroll_by(h, L.ntext.bottom - L.ntext.top - S(30)); else if (key == VK_PRIOR) scroll_by(h, -(L.ntext.bottom - L.ntext.top - S(30)));
    else if (key == VK_HOME) scroll_by(h, -1000000); else if (key == VK_END) scroll_by(h, 1000000);
}
static void motion_reread(HWND h) {                                      /* Windows' own "show animations" switch may have been changed while the launcher is open */
    BOOL an = TRUE; if (SystemParametersInfoW(0x1042 /* SPI_GETCLIENTAREAANIMATION */, 0, &an, 0)) g_sys_motion = an != 0;
    int m = g_sys_motion && g_anim_pref; if (m != g_motion) { g_motion = m; kick(); touch(h); }
}

/* ------------------------------------------------------------ build 46: the glass and the friends playing PSO */
#define WM_FRIENDS   (WM_APP + 0x7B)
#define WM_GLASS     (WM_APP + 0x7C)
#define WM_GLASS_AFF (WM_APP + 0x7D)
typedef BOOL (WINAPI *aff_fn)(HWND, DWORD);
static aff_fn pSetAffinity;
static HANDLE g_gl_evt;
/* the screen behind the window, a quarter of its size, blurred. hide: the window keeps itself out of the picture (Windows 10
   2004 and newer; where that doesn't work there is no new picture). Returns 1 when it is new (not almost the same as before) */
static void gl_blur(uint32_t *p, int w, int h, int r) {
    uint32_t *t = (uint32_t *)malloc((size_t)(w > h ? w : h) * 4); if (!t) return;
    for (int pass = 0; pass < 3; pass++) {
        for (int y = 0; y < h; y++) { uint32_t *row = p + (size_t)y * w; int sr = 0, sg = 0, sb = 0, n = 0;
            for (int x = -r; x < w + r; x++) { int a = x + r, b = x - r - 1;
                if (a >= 0 && a < w) { uint32_t c = row[a]; sr += c >> 16 & 255; sg += c >> 8 & 255; sb += c & 255; n++; }
                if (b >= 0 && b < w) { uint32_t c = row[b]; sr -= c >> 16 & 255; sg -= c >> 8 & 255; sb -= c & 255; n--; }
                if (x >= 0 && x < w && n) t[x] = 0xFF000000u | (uint32_t)(sr / n) << 16 | (uint32_t)(sg / n) << 8 | (uint32_t)(sb / n); }
            memcpy(row, t, (size_t)w * 4); }
        for (int x = 0; x < w; x++) { int sr = 0, sg = 0, sb = 0, n = 0;
            for (int y = -r; y < h + r; y++) { int a = y + r, b = y - r - 1;
                if (a >= 0 && a < h) { uint32_t c = p[(size_t)a * w + x]; sr += c >> 16 & 255; sg += c >> 8 & 255; sb += c & 255; n++; }
                if (b >= 0 && b < h) { uint32_t c = p[(size_t)b * w + x]; sr -= c >> 16 & 255; sg -= c >> 8 & 255; sb -= c & 255; n--; }
                if (y >= 0 && y < h && n) t[y] = 0xFF000000u | (uint32_t)(sr / n) << 16 | (uint32_t)(sg / n) << 8 | (uint32_t)(sb / n); }
            for (int y = 0; y < h; y++) p[(size_t)y * w + x] = t[y]; } }
    free(t);
}
static int glass_grab(HWND h, int hide) {
    RECT wr; MONITORINFO mi = { sizeof mi }; int changed = 0;
    if (!pSetAffinity) pSetAffinity = (aff_fn)GetProcAddress(GetModuleHandleW(L"user32.dll"), "SetWindowDisplayAffinity");
    if (!h || !GetWindowRect(h, &wr) || !GetMonitorInfoW(MonitorFromRect(&wr, MONITOR_DEFAULTTONEAREST), &mi)) return 0;
    RECT m = mi.rcMonitor; int mw = m.right - m.left, mh = m.bottom - m.top, w = (mw + 1) / 2, hh = (mh + 1) / 2;      /* build 46d: half its size, sharp (the glass blurs it as it needs) */
    if (w < 8 || hh < 8) return 0;
    if (hide) { if (!SendMessageW(h, WM_GLASS_AFF, 0x11 /* WDA_EXCLUDEFROMCAPTURE */, 0)) return 0; DwmFlush(); DwmFlush(); }
    HDC sdc = GetDC(NULL), mdc = CreateCompatibleDC(sdc); BITMAPINFO bi = { { sizeof(BITMAPINFOHEADER), w, -hh, 1, 32, BI_RGB, 0, 0, 0, 0, 0 } }; void *px = NULL;
    HBITMAP bm = CreateDIBSection(sdc, &bi, DIB_RGB_COLORS, &px, NULL, 0); HGDIOBJ old = bm ? SelectObject(mdc, bm) : NULL; int ok = 0;
    if (bm && px) { SetStretchBltMode(mdc, HALFTONE); SetBrushOrgEx(mdc, 0, 0, NULL); ok = StretchBlt(mdc, 0, 0, w, hh, sdc, m.left, m.top, mw, mh, SRCCOPY | CAPTUREBLT); GdiFlush(); }
    if (hide) SendMessageW(h, WM_GLASS_AFF, 0, 0);
    uint32_t *img = ok ? (uint32_t *)malloc((size_t)w * hh * 4) : NULL;
    if (img) { memcpy(img, px, (size_t)w * hh * 4);
        EnterCriticalSection(&g_glcs);
        if (g_gl && g_glw == w && g_glh == hh && EqualRect(&g_glmon, &m)) {      /* almost the same as before: keep that one */
            LONGLONG d = 0; size_t n = (size_t)w * hh, k = 0;
            for (size_t i = 0; i < n; i += 7, k++) { uint32_t a = g_gl[i], b = img[i]; d += abs((int)(a >> 16 & 255) - (int)(b >> 16 & 255)) + abs((int)(a >> 8 & 255) - (int)(b >> 8 & 255)) + abs((int)(a & 255) - (int)(b & 255)); }
            if (k && d / (LONGLONG)k < 9) { free(img); img = NULL; } }
        if (img) { free(g_gl); g_gl = img; g_glw = w; g_glh = hh; g_glmon = m; g_gl_seq++; changed = 1; }
        LeaveCriticalSection(&g_glcs); }
    if (old) SelectObject(mdc, old); if (bm) DeleteObject(bm); DeleteDC(mdc); ReleaseDC(NULL, sdc);
    return changed;
}
static void glass_take_pos(HWND h) { RECT wr; if (GetWindowRect(h, &wr)) { EnterCriticalSection(&g_glcs); g_wpos.x = wr.left; g_wpos.y = wr.top; LeaveCriticalSection(&g_glcs); } }
static void glass_kick(void) { if (g_gl_evt) SetEvent(g_gl_evt); }
static void glass_apply(HWND h) {                                        /* a new picture behind, or the window was moved: the wall again, fading over */
    if (!IS_LOADER || g_modal) return;
    glass_take_pos(h);
    if (g_motion && g_lbb.px && g_lbb.w == L.W && g_lbb.h == L.H && !g_intro_on && !g_outro_on && win_shown(h)) {
        HDC dc = GetDC(h); layer_fit(&g_ltr, dc, L.W, L.H); ReleaseDC(h, dc);
        if (g_ltr.px) { memcpy(g_ltr.px, g_lbb.px, (size_t)L.W * L.H * 4); g_theme_t0 = now_s(); } }
    g_bg_theme = -1; kick(); touch(h);
}
static DWORD WINAPI glass_thread(void *arg) {
    (void)arg; g_gl_evt = CreateEventW(NULL, FALSE, FALSE, NULL); if (!g_gl_evt) return 0;
    for (;;) {
        WaitForSingleObject(g_gl_evt, INFINITE);
        Sleep(120);                                                      /* (a window that was behind may still be going away) */
        HWND h = g_wnd; RECT wr;
        if (!h || !IsWindowVisible(h) || IsIconic(h) || g_modal || g_intro_on || g_outro_on || g_state == ST_RUNNING) continue;
        int moved = 0; if (GetWindowRect(h, &wr)) { EnterCriticalSection(&g_glcs); moved = wr.left != g_wpos.x || wr.top != g_wpos.y; LeaveCriticalSection(&g_glcs); }
        if (glass_grab(h, 1) || moved) PostMessage(h, WM_GLASS, 0, 0);
    }
}

/* Friends playing PSO now. Read from the Steam app on this PC, like the game does: the launcher talks to Steam as PSO
   (app 1583320) while its window is open - so Steam shows the player in PSO and counts the time, as the owner chose. It lets
   go while the game runs (the game talks to Steam itself), while the launcher is hidden or minimised, and before Play. */
static HANDLE g_fr_th, g_fr_evt, g_fr_free; static volatile LONG g_fr_quit, g_fr_conn; static volatile ULONGLONG g_fr_hold;
#pragma pack(push, 8)
typedef struct { uint64_t game; uint32_t ip; uint16_t port, qport; uint64_t lobby; } FrGame;
#pragma pack(pop)
static void fr_let_go(void) {                                            /* Play: Steam is let go of first (at most a second and a half) */
    g_fr_hold = GetTickCount64() + 60000;
    if (g_fr_conn && g_fr_evt && g_fr_free) { ResetEvent(g_fr_free); SetEvent(g_fr_evt); if (g_fr_conn) WaitForSingleObject(g_fr_free, 1500); }
}
static void fr_quit(void) { InterlockedExchange(&g_fr_quit, 1); if (g_fr_evt) SetEvent(g_fr_evt); if (g_fr_th) { WaitForSingleObject(g_fr_th, 1500); CloseHandle(g_fr_th); g_fr_th = NULL; } }
static void fr_set(int state, wchar_t names[8][48], int n, int more) {
    int same; EnterCriticalSection(&g_frcs);
    same = g_fr_state == state && g_fr_n == n && g_fr_more == more; for (int i = 0; same && i < n; i++) same = !wcscmp(g_fr_names[i], names[i]);
    g_fr_state = state; g_fr_n = n; g_fr_more = more; for (int i = 0; i < n; i++) wcscpy(g_fr_names[i], names[i]);
    LeaveCriticalSection(&g_frcs);
    if (!same && g_wnd) PostMessage(g_wnd, WM_FRIENDS, 0, 0);
}
static DWORD WINAPI fr_thread(void *arg) {
    typedef void *(*ci_fn)(const char *, int *); typedef int (*pipe_fn)(void *); typedef int (*user_fn)(void *, int); typedef void *(*fr_fn)(void *, int, int, const char *);
    typedef int (*cnt_fn)(void *, int); typedef uint64_t (*idx_fn)(void *, int, int); typedef const char *(*name_fn)(void *, uint64_t); typedef int (*gp_fn)(void *, uint64_t, FrGame *);
    typedef int (*rel_fn)(void *, int); typedef void (*relu_fn)(void *, int, int); typedef int (*bgc_fn)(int, void *, int *); typedef int (*flc_fn)(int);
    HMODULE sc = NULL, sa = NULL; void *cl = NULL, *fr = NULL; int pipe = 0, user = 0; ULONGLONG next_read = 0, retry = 0;
    pipe_fn mkpipe = NULL; user_fn conn = NULL; fr_fn getfr = NULL; cnt_fn fcount = NULL; idx_fn fbyidx = NULL; name_fn fname = NULL; gp_fn fgame = NULL; rel_fn relpipe = NULL; relu_fn reluser = NULL; bgc_fn bgc = NULL; flc_fn flc = NULL;
    (void)arg; g_fr_evt = CreateEventW(NULL, FALSE, FALSE, NULL); g_fr_free = CreateEventW(NULL, TRUE, TRUE, NULL);
    while (!g_fr_quit) {
        int run = steam_running(), want = run && GetTickCount64() > g_fr_hold && g_state != ST_RUNNING && !g_monitoring && g_wnd && IsWindowVisible(g_wnd) && !IsIconic(g_wnd);
        if (want && !pipe && GetTickCount64() >= retry) {
            retry = GetTickCount64() + 15000;
            if (!sa) {                                                   /* the game's steam_api64.dll, used from a copy (the game's own file stays free for updates) */
                wchar_t src[MAX_PATH * 2], dst[MAX_PATH * 2]; LONGLONG s1 = -1, s2 = -2, m1, m2;
                swprintf(src, MAX_PATH * 2, L"%ls\\Engine\\Binaries\\ThirdParty\\Steamworks\\Steamv151\\Win64\\steam_api64.dll", g_game);
                swprintf(dst, MAX_PATH * 2, L"%ls\\steam_api64.dll", g_base);
                if (file_info(src, &s1, &m1) && (!file_info(dst, &s2, &m2) || s1 != s2)) CopyFileW(src, dst, FALSE);
                if (file_info(dst, &s2, &m2)) sa = LoadLibraryExW(dst, NULL, LOAD_WITH_ALTERED_SEARCH_PATH);
                if (sa) { mkpipe = (pipe_fn)GetProcAddress(sa, "SteamAPI_ISteamClient_CreateSteamPipe"); conn = (user_fn)GetProcAddress(sa, "SteamAPI_ISteamClient_ConnectToGlobalUser");
                    getfr = (fr_fn)GetProcAddress(sa, "SteamAPI_ISteamClient_GetISteamFriends"); fcount = (cnt_fn)GetProcAddress(sa, "SteamAPI_ISteamFriends_GetFriendCount");
                    fbyidx = (idx_fn)GetProcAddress(sa, "SteamAPI_ISteamFriends_GetFriendByIndex"); fname = (name_fn)GetProcAddress(sa, "SteamAPI_ISteamFriends_GetFriendPersonaName");
                    fgame = (gp_fn)GetProcAddress(sa, "SteamAPI_ISteamFriends_GetFriendGamePlayed"); relpipe = (rel_fn)GetProcAddress(sa, "SteamAPI_ISteamClient_BReleaseSteamPipe");
                    reluser = (relu_fn)GetProcAddress(sa, "SteamAPI_ISteamClient_ReleaseUser");
                    if (!mkpipe || !conn || !getfr || !fcount || !fbyidx || !fname || !fgame || !relpipe || !reluser) { FreeLibrary(sa); sa = NULL; } } }
            if (!sa) fr_set(3, NULL, 0, 0);
            else {
                if (!sc) { HKEY k; wchar_t sp[MAX_PATH] = L"", p[MAX_PATH * 2]; DWORD n = sizeof sp - sizeof(wchar_t);
                    if (!RegOpenKeyExW(HKEY_CURRENT_USER, L"Software\\Valve\\Steam", 0, KEY_READ, &k)) { RegQueryValueExW(k, L"SteamPath", NULL, NULL, (BYTE *)sp, &n); RegCloseKey(k); }
                    for (wchar_t *q = sp; *q; q++) if (*q == L'/') *q = L'\\';
                    if (sp[0]) { swprintf(p, MAX_PATH * 2, L"%ls\\steamclient64.dll", sp); sc = LoadLibraryExW(p, NULL, LOAD_WITH_ALTERED_SEARCH_PATH); }
                    if (sc) { ci_fn ci = (ci_fn)GetProcAddress(sc, "CreateInterface"); cl = ci ? ci("SteamClient020", NULL) : NULL;
                        bgc = (bgc_fn)GetProcAddress(sc, "Steam_BGetCallback"); flc = (flc_fn)GetProcAddress(sc, "Steam_FreeLastCallback"); } }
                if (cl) {
                    SetEnvironmentVariableW(L"SteamAppId", L"1583320"); SetEnvironmentVariableW(L"SteamGameId", L"1583320");
                    pipe = mkpipe(cl); user = pipe ? conn(cl, pipe) : 0;
                    SetEnvironmentVariableW(L"SteamAppId", NULL); SetEnvironmentVariableW(L"SteamGameId", NULL);
                    if (pipe && !user) { relpipe(cl, pipe); pipe = 0; }
                    fr = pipe ? getfr(cl, user, pipe, "SteamFriends017") : NULL;
                    if (pipe && !fr) { reluser(cl, pipe, user); relpipe(cl, pipe); pipe = user = 0; }
                    if (pipe) { InterlockedExchange(&g_fr_conn, 1); ResetEvent(g_fr_free); next_read = GetTickCount64() + 1500; llog("launcher build %d: friends: connected to Steam", PSO_BUILD); } }
                if (!pipe) fr_set(2, NULL, 0, 0);
            }
        }
        if (pipe && (!want || g_fr_quit)) {                              /* let go of Steam */
            if (bgc && flc) { struct { int user, id; void *p; int sz; } m; int hc = 0; while (bgc(pipe, &m, &hc)) flc(pipe); }
            reluser(cl, pipe, user); relpipe(cl, pipe); pipe = user = 0; fr = NULL;
            InterlockedExchange(&g_fr_conn, 0); SetEvent(g_fr_free); retry = 0;
            if (!run) fr_set(2, NULL, 0, 0);
        }
        if (!run && !pipe && g_fr_state != 2 && g_fr_state != 3) fr_set(2, NULL, 0, 0);
        if (run && !pipe && (g_state == ST_RUNNING || g_monitoring) && g_fr_state == 0) fr_set(4, NULL, 0, 0);   /* build 46g: the game is open (it has Steam): say so, not "Looking..." */
        if (pipe) {
            if (bgc && flc) { struct { int user, id; void *p; int sz; } m; int hc = 0; for (int k = 0; k < 200 && bgc(pipe, &m, &hc); k++) flc(pipe); }      /* Steam's news for this connection */
            if (GetTickCount64() >= next_read) {
                static int said; if (!said) llog("friends: reading Steam's friend list");
                wchar_t names[8][48]; int n = 0, more = 0, cnt = fcount(fr, 4 /* k_EFriendFlagImmediate */);
                for (int i = 0; i < cnt && i < 2000; i++) { uint64_t id = fbyidx(fr, i, 4); FrGame g; memset(&g, 0, sizeof g);
                    if (!fgame(fr, id, &g) || (g.game & 0xFFFFFF) != 1583320) continue;
                    if (n < 8) { const char *nm = fname(fr, id); if (!nm || !nm[0]) nm = "?"; if (!MultiByteToWideChar(CP_UTF8, 0, nm, -1, names[n], 48)) wcscpy(names[n], L"?"); names[n][47] = 0; n++; }
                    else more++; }
                fr_set(1, names, n, more); next_read = GetTickCount64() + 10000; if (!said) { said = 1; llog("friends: %d on the list, %d in PSO", cnt, n + more); } }
        }
        WaitForSingleObject(g_fr_evt, pipe ? 1000 : 2000);
    }
    if (pipe) { reluser(cl, pipe, user); relpipe(cl, pipe); InterlockedExchange(&g_fr_conn, 0); SetEvent(g_fr_free); }
    return 0;
}

#include "gpu_glass.h"
#if defined(PSO_SHOT) && defined(OBSIDIAN_TEST)
static int test_theme(void);
#endif

static LRESULT CALLBACK wndproc(HWND h, UINT msg, WPARAM w, LPARAM l) {
#ifdef PSO_SHOT
    if (g_live) switch (msg) {                                           /* the scripted review on the screen: the real mouse and keyboard are no part of it */
    case WM_MOUSEMOVE: case WM_MOUSELEAVE: case WM_LBUTTONDOWN: case WM_LBUTTONUP: case WM_LBUTTONDBLCLK: case WM_RBUTTONDOWN: case WM_RBUTTONUP:
    case WM_MOUSEWHEEL: case WM_KEYDOWN: case WM_KEYUP: case WM_CHAR: return 0;
    case WM_NCHITTEST: return HTCLIENT;
    case WM_MOUSEACTIVATE: return MA_NOACTIVATE;
    }
#endif
    if (msg==WM_KEYDOWN && (w=='1' || w=='2') && (GetKeyState(VK_CONTROL)&0x8000)
        && !g_settings && g_page==0 && !g_dmenu) {
        activate(h,w=='2' ? HOT_PHOENIX : HOT_ORIGINAL);
        return 0;
    }
    if (g_gpu) { LRESULT r_; if (gg_wndproc(h, msg, w, l, &r_)) return r_; }      /* build 46g: the card's picture answers the mouse, its size and its closing itself */
    switch (msg) {
    case WM_CREATE: {
        calc_layout(h); slow_facts();
        SetTimer(h, 4, 16, NULL);                                                     /* keeps things moving while the window is dragged */
        MARGINS mg = { 0, 0, 0, 1 }; DwmExtendFrameIntoClientArea(h, &mg);           /* keeps the window shadow */
        DWORD round = 2; DwmSetWindowAttribute(h, 33 /*DWMWA_WINDOW_CORNER_PREFERENCE*/, &round, sizeof round);
        apply_chrome(h);
        SetTimer(h, 2, 1000, NULL);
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
        if (g_outro_on) return HTCLIENT;
        if (g_dmenu && in_rect(&L.dmenu, p.x, p.y)) return HTCLIENT;
        if (g_settings && (!IS_LOADER || in_rect(&L.set, p.x, p.y))) return HTCLIENT;      /* build 46: with Settings open the side bar still moves the window */
        if (!in_rect(&L.notes, p.x, p.y) && hit_item(p.x, p.y) == HOT_NONE) return HTCAPTION;      /* the window can be dragged by anything that isn't a button or the notes */
        return HTCLIENT;
    }
    case WM_SIZE: calc_layout(h); touch(h); kick(); return 0;
    case WM_GETMINMAXINFO: ((MINMAXINFO *)l)->ptMinTrackSize.x = S(860); ((MINMAXINFO *)l)->ptMinTrackSize.y = S(540); return 0;
    case WM_DPICHANGED: {
        g_dpi = HIWORD(w); make_fonts();
        RECT *r = (RECT *)l;
        SetWindowPos(h, NULL, r->left, r->top, r->right - r->left, r->bottom - r->top, SWP_NOZORDER | SWP_NOACTIVATE);
        calc_layout(h); touch(h);
        return 0;
    }
    case WM_SETTINGCHANGE: motion_reread(h); break;
    case WM_ENTERSIZEMOVE: g_modal = 1; break;
    case WM_EXITSIZEMOVE: g_modal = 0; g_frame_last = 0; glass_kick(); break;
    case WM_ERASEBKGND: return 1;
    case WM_PAINT: paint(h); return 0;
    case WM_MOUSEMOVE: on_mouse_move(h, GET_X_LPARAM(l), GET_Y_LPARAM(l)); return 0;
    case WM_MOUSELEAVE: on_mouse_leave(h); return 0;
    case WM_SETCURSOR:
        if (LOWORD(l) == HTCLIENT && g_hot != HOT_NONE && g_hot != HOT_SOUT && g_hot != HOT_MIN && g_hot != HOT_CLOSE && item_live(g_hot)) { SetCursor(LoadCursor(NULL, IDC_HAND)); return TRUE; }
        break;
    case WM_LBUTTONDOWN: on_down(h, GET_X_LPARAM(l), GET_Y_LPARAM(l)); return 0;
    case WM_LBUTTONUP: on_up(h, GET_X_LPARAM(l), GET_Y_LPARAM(l)); return 0;
    case WM_CAPTURECHANGED: if (g_pressed) { g_pressed = HOT_NONE; kick(); } glass_drop(h); return 0;
    case WM_MOUSEWHEEL: { POINT p = { GET_X_LPARAM(l), GET_Y_LPARAM(l) }; ScreenToClient(h, &p); on_wheel(h, p.x, p.y, GET_WHEEL_DELTA_WPARAM(w)); return 0; }
    case WM_KEYDOWN:
#ifdef PSO_SHOT
        if (g_demo && w >= VK_F1 && w <= VK_F12) { demo_key(h, (int)w); return 0; }
#endif
        on_key(h, (int)w, GetKeyState(VK_SHIFT) < 0); return 0;
    case WM_ACTIVATE: kick(); if (LOWORD(w) != WA_INACTIVE) glass_kick(); else dmenu_set(h, 0); break;
    case WM_NCLBUTTONDOWN: dmenu_set(h, 0); break;
    case WM_TIMER:
        if (w == 1) { KillTimer(h, 1); g_paint_pending = 0;
            if (g_state == ST_DOWNLOADING && !g_full_refresh && L.dlmask) { for (int k = 0; k < L.nparts; k++) if (L.dlmask >> k & 1) touch_rc(h, &L.part[k]); }      /* download progress only changes these parts */
            else { g_full_refresh = 0; content_changed(h); } }
        else if (w == 5) DestroyWindow(h);
        else if (w == 4) {
            if (g_modal && anim_active(h)) frame(h);       /* the main loop isn't running while the window is dragged or resized */
        }
        else if (w == 2) {      /* once a second: download speed, smoothed; is the game folder there */
            LONGLONG d = g_done - g_last_done; g_last_done = g_done; int had = g_have_dir; double fg = g_free_gb;
            if (!g_demo) { if (g_state == ST_DOWNLOADING && d >= 0) g_speed = g_speed ? g_speed * 0.7 + d * 0.3 : (double)d; else g_speed = 0; }
            slow_facts(); if (had != g_have_dir || (loc_shown() && (int)fg != (int)g_free_gb)) touch(h);
            if (IS_LOADER && !g_settings && !g_intro_on && win_shown(h)) { if (g_page == 0) touch_rc(h, &L.eu); else if (g_page == 2) touch_rc(h, &L.eu2); }      /* build 46: the EU clock */
            {   static int n; if (++n % 3 == 0 && GetForegroundWindow() == h && !g_modal) glass_kick(); }      /* build 46: the glass follows what is behind */
        }
#ifdef PSO_SHOT
        else if (w == 6) demo_tick(h);
#endif
        return 0;
    case WM_REFRESH:
        if (w == 1) { g_scroll = 0; av_scroll = 0; }
        if (!(w == 2 || (w == 3 && g_state == ST_DOWNLOADING && g_last_state == ST_DOWNLOADING))) g_full_refresh = 1;      /* anything but download progress and its status line */
        if (g_state != g_last_state) { g_state_t0 = now_s(); kick(); }
        g_last_state = g_state;
        request_paint(h);
        return 0;
    case WM_APP + 0x77: ShowWindow(h, SW_RESTORE); SetForegroundWindow(h); return 0;
    case WM_PLAY_NOW:
        if (InterlockedCompareExchange(&ph_busy,3,2)!=2) return 0;
        if (!ph_blocked((int)w) && g_state==ST_READY && (int)w==g_ph && !g_updating) {
            if (ph_problem) MessageBoxW(h,ph_problem,L"PSO Phoenix",MB_ICONWARNING);
            else play_now((int)w,(int)l);
        }
        InterlockedExchange(&ph_busy,0);
        kick(); touch(h); return 0;     /* build 24: the update check after Play found nothing new */
    case WM_APP + 0x78: g_settings = 0; PostMessage(h, WM_CLOSE, 0, 0); return 0;       /* the new launcher has been started: this one leaves */
    case WM_ASK_OLD: ask_old_game(h, (int)w); return 0;                                /* build 36: the old 2023 game's folder */
    case WM_FRIENDS: if (g_page == 0) touch_rc(h, &L.friends); return 0;               /* build 46 */
    case WM_GLASS_AFF: return pSetAffinity ? pSetAffinity(h, (DWORD)w) : 0;
    case WM_GLASS: glass_apply(h); return 0;
    case WM_CLOSE:
        /* closing: a short goodbye first (not when hidden / minimised, not with animations off, and a second close is immediate) */
        if (!g_outro_on && g_motion && IsWindowVisible(h) && !IsIconic(h)) {
            g_outro_on = 1; g_intro_on = 0; g_outro0 = now_s();
            SetWindowLongPtrW(h, GWL_EXSTYLE, GetWindowLongPtrW(h, GWL_EXSTYLE) | WS_EX_LAYERED); SetLayeredWindowAttributes(h, 0, 255, LWA_ALPHA);
            SetTimer(h, 5, 900, NULL);                                    /* whatever happens, the window is gone within a second */
            return 0;
        }
        DestroyWindow(h); return 0;
    case WM_DESTROY: if (g_gg_recreate) return 0; fr_quit(); PostQuitMessage(0); return 0;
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
    return !ph_busy && (st == ST_READY || st == ST_NEED || st == ST_OFFLINE || st == ST_ERROR || st == ST_WAITING) && !g_ui_busy && !g_outro_on && !g_monitoring && !game_running();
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

#ifdef PSO_SHOT
#include <io.h>
#include <fcntl.h>
/* ------------------------------------------------------------ test build only: pictures, a script, a stopwatch
 * --shot <file.png> key=value ...   one picture of the window in a made-up state, without opening a window
 * --tour <folder> key=value ...     the real window (not shown), a script that moves the mouse and presses keys through
 *                                   every state, on a clock of its own (60 frames a second however long a frame takes);
 *                                   the frame at the end of each named step is saved, and with raw=1 every frame is written
 *                                   to standard output (for a video)
 * --bench <file.txt> key=value ...  how long the pieces of a frame take in every look
 * --demo                            the real window with made-up states, to try by hand (see above) */
static void png_save(const wchar_t *path, uint32_t *px, int w, int h) {
    static const CLSID png = { 0x557CF406, 0x1A04, 0x11D3, { 0x9A, 0x73, 0x00, 0x00, 0xF8, 0x1E, 0xF3, 0x2E } }; void *bmp = NULL;
    if (GdipCreateBitmapFromScan0(w, h, w * 4, 0x00022009, (BYTE *)px, &bmp) == 0 && bmp) { GdipSaveImageToFile(bmp, path, &png, NULL); GdipDisposeImage(bmp); }
}
static const wchar_t *arg_s(int argc, wchar_t **argv, const wchar_t *key, const wchar_t *def) {      /* the value of "key=value" */
    size_t n = wcslen(key);
    for (int i = 2; i < argc; i++) if (!wcsncmp(argv[i], key, n) && argv[i][n] == L'=') return argv[i] + n + 1;
    return def;
}
static int arg_i(int argc, wchar_t **argv, const wchar_t *key, int def) { const wchar_t *v = arg_s(argc, argv, key, NULL); return v ? _wtoi(v) : def; }
static double arg_f(int argc, wchar_t **argv, const wchar_t *key, double def) { const wchar_t *v = arg_s(argc, argv, key, NULL); return v ? _wtof(v) : def; }
static int item_by_name(const wchar_t *s) {
    static const struct { const wchar_t *n; int id; } t[] = { { L"play", HOT_PLAY }, { L"min", HOT_MIN }, { L"close", HOT_CLOSE }, { L"gear", HOT_GEAR }, { L"change", HOT_CHANGE },
        { L"sclose", HOT_SCLOSE }, { L"tog1", HOT_TOG1 }, { L"tog2", HOT_TOG2 }, { L"folder", HOT_SFOLDER }, { L"unin", HOT_SUNIN } };
    if (!s) return HOT_NONE;
    for (unsigned i = 0; i < sizeof t / sizeof *t; i++) if (!wcscmp(s, t[i].n)) return t[i].id;
    if (!wcsncmp(s, L"theme", 5) && s[5] >= L'0' && s[5] < L'0' + NTHEMES) return HOT_THEME + (s[5] - L'0');
    return HOT_NONE;
}
static int theme_arg(int argc, wchar_t **argv) {
    const wchar_t *v = arg_s(argc, argv, L"theme", L"0"); char id[32];
    if (v[0] >= L'0' && v[0] <= L'9') { int i = _wtoi(v); return i >= 0 && i < NTHEMES ? i : 0; }
    WideCharToMultiByte(CP_UTF8, 0, v, -1, id, sizeof id, NULL, NULL); return theme_by_id(id);
}
/* a made-up world in a named state: connecting checking install update downloading paused ready running waiting offline error */
static void fake_world(int argc, wchar_t **argv) {
    const wchar_t *sn = arg_s(argc, argv, L"state", L"ready"), *nn = arg_s(argc, argv, L"notes", L"short"); int st = ST_READY, inst = 1, paused = 0;
    if (!wcscmp(sn, L"connecting")) st = ST_CONNECTING; else if (!wcscmp(sn, L"checking")) st = ST_CHECKING; else if (!wcscmp(sn, L"install")) { st = ST_NEED; inst = 0; }
    else if (!wcscmp(sn, L"update")) st = ST_NEED; else if (!wcscmp(sn, L"downloading")) { st = ST_DOWNLOADING; inst = arg_i(argc, argv, L"inst", 0); } else if (!wcscmp(sn, L"paused")) { st = ST_NEED; inst = 0; paused = 1; }
    else if (!wcscmp(sn, L"running")) st = ST_RUNNING; else if (!wcscmp(sn, L"waiting")) st = ST_WAITING; else if (!wcscmp(sn, L"offline")) st = ST_OFFLINE; else if (!wcscmp(sn, L"error")) st = ST_ERROR;
    g_demo = 1; wcscpy(g_game, L"C:\\Users\\Player\\AppData\\Local\\UE4PSO\\Game");
    demo_steam(arg_i(argc, argv, L"steam", 1) && st != ST_CONNECTING); demo_notes(!wcscmp(nn, L"long") ? 1 : !wcscmp(nn, L"none") ? 2 : 0);
    demo_state(NULL, st, inst);
    if (st == ST_DOWNLOADING || paused) { g_done = (LONGLONG)((double)g_total * arg_f(argc, argv, L"prog", 0.4)); if (paused) { g_speed = 0; wcscpy(g_status, L"Download interrupted. Press Retry to continue where it stopped."); } }
    { const wchar_t *b = arg_s(argc, argv, L"banner", NULL), *a = arg_s(argc, argv, L"avatar", NULL); if (b) g_banner = load_image_file(b); if (a) g_avatar = load_image_file(a); }
    g_have_dir = arg_i(argc, argv, L"dir", inst); g_free_gb = 118.0;
}
static void anim_snap(void) { int m = g_motion; g_motion = 0; anim_step(NULL, 1.0 / 60); g_motion = m; }      /* every travelling value: where it should be */
static int shot_main(int argc, wchar_t **argv) {
    int dpi = arg_i(argc, argv, L"dpi", 96); double t = arg_f(argc, argv, L"t", 9), out = arg_f(argc, argv, L"out", -1); Layer pic = { 0 };
    if (dpi != g_dpi) { g_dpi = dpi; make_fonts(); }
    g_fake_now = arg_f(argc, argv, L"now", 100.0); g_theme = theme_arg(argc, argv); g_ph=!!arg_i(argc,argv,L"phoenix",0);
    fake_world(argc, argv);
    g_motion = arg_i(argc, argv, L"motion", 1); g_shot_t = t; g_intro_on = t < INTRO_END; g_amb_t = arg_f(argc, argv, L"amb", 2.0);
    g_settings = arg_i(argc, argv, L"set", 0); g_hot = item_by_name(arg_s(argc, argv, L"hot", NULL)); if (arg_i(argc, argv, L"down", 0)) g_pressed = g_hot;
    g_focus = item_by_name(arg_s(argc, argv, L"focus", NULL)); g_kbd = g_focus != HOT_NONE;
    if (out >= 0) { g_outro_on = 1; g_shot_out = out; g_intro_on = 0; }
    g_pulse_t0 = g_fake_now - arg_f(argc, argv, L"pulse", 100.0); g_state_t0 = g_fake_now - arg_f(argc, argv, L"since", 100.0);
    layout_wh(arg_i(argc, argv, L"w", S(1040)), arg_i(argc, argv, L"h", S(640)));
    g_mouse.x = arg_i(argc, argv, L"mx", -10000); g_mouse.y = arg_i(argc, argv, L"my", -10000); g_mouse_in = g_mouse.x > -10000;
    layer_fit(&pic, NULL, L.W, L.H);
    compose(pic.dc, pic.px);                                             /* (once, so the notes are measured before they are scrolled) */
    g_scroll = arg_i(argc, argv, L"scroll", 0); if (g_scroll > g_scroll_max) g_scroll = g_scroll_max;
    g_scroll_t0 = g_scroll ? g_fake_now : -100;
    anim_snap(); g_ui_dirty = g_dirty_all = 1; g_set_dirty = 1;
    compose(pic.dc, pic.px); GdiFlush();
    {   const wchar_t *inc = arg_s(argc, argv, L"inc", NULL);            /* inc=<item>: then the mouse goes onto that item, and only what that changes is drawn again (to compare with hot=<item>) */
        if (inc) { int it = item_by_name(inc), was = g_hot; g_hot = it; anim_snap(); touch_item(NULL, was); touch_item(NULL, it); compose(pic.dc, pic.px); GdiFlush(); } }
    png_save(argv[2], pic.px, L.W, L.H);
    return 0;
}
/* ---- the script */
enum { TO_WAIT, TO_MOVE, TO_DOWN, TO_UP, TO_KEY, TO_WHEEL, TO_STATE, TO_NOTES, TO_STEAM, TO_SIZE, TO_CLOSE, TO_END };
enum { AT_HERO = 900, AT_NOTES, AT_OUT, AT_HERO_A, AT_HERO_B, AT_HERO_C, AT_HERO_D };                                /* places for the mouse that are not things */
typedef struct { int op; float dur; int a, b; const char *label; } TourStep;
#define CLICK(d) { TO_DOWN, 0.10f, 0, 0, NULL }, { TO_UP, d, 0, 0, NULL }
static const TourStep TOUR[] = {
    { TO_WAIT, 0.50f, 0, 0, "opening-1" }, { TO_WAIT, 0.50f, 0, 0, "opening-2" }, { TO_WAIT, 0.35f, 0, 0, "opening-3" }, { TO_WAIT, 0.30f, 0, 0, "opening-4" }, { TO_WAIT, 1.00f, 0, 0, "ready" },
    { TO_MOVE, 0.45f, HOT_PLAY, 0, NULL }, { TO_WAIT, 0.35f, 0, 0, "play-hover" }, { TO_DOWN, 0.16f, 0, 0, "play-pressed" }, { TO_UP, 0.70f, 0, 0, "running" },
    { TO_MOVE, 0.45f, AT_HERO, 0, NULL }, { TO_WAIT, 2.20f, 0, 0, NULL },
    { TO_MOVE, 0.45f, HOT_GEAR, 0, NULL }, { TO_WAIT, 0.25f, 0, 0, "gear-hover" }, { TO_DOWN, 0.10f, 0, 0, NULL }, { TO_UP, 0.10f, 0, 0, "settings-arriving" }, { TO_WAIT, 0.60f, 0, 0, "settings" },
    { TO_MOVE, 0.35f, HOT_TOG1, 0, NULL }, { TO_WAIT, 0.20f, 0, 0, "switch-hover" }, CLICK(0.45f), { TO_WAIT, 0.05f, 0, 0, "switch-on" }, CLICK(0.40f),
    { TO_MOVE, 0.30f, HOT_THEME + 0, 0, NULL }, { TO_WAIT, 0.20f, 0, 0, NULL }, { TO_MOVE, 0.16f, HOT_THEME + 1, 0, NULL }, { TO_WAIT, 0.20f, 0, 0, "look-hover" }, { TO_MOVE, 0.16f, HOT_THEME + 2, 0, NULL }, { TO_WAIT, 0.15f, 0, 0, NULL },
    { TO_MOVE, 0.16f, HOT_THEME + 3, 0, NULL }, { TO_WAIT, 0.15f, 0, 0, NULL }, { TO_MOVE, 0.16f, HOT_THEME + 4, 0, NULL }, { TO_WAIT, 0.15f, 0, 0, NULL }, { TO_MOVE, 0.16f, HOT_THEME + 5, 0, NULL }, { TO_WAIT, 0.20f, 0, 0, NULL },
    { TO_MOVE, 0.30f, HOT_SFOLDER, 0, NULL }, { TO_WAIT, 0.25f, 0, 0, "open-hover" }, { TO_MOVE, 0.25f, HOT_SUNIN, 0, NULL }, { TO_WAIT, 0.30f, 0, 0, "uninstall-hover" },
    { TO_MOVE, 0.35f, HOT_SCLOSE, 0, NULL }, { TO_WAIT, 0.20f, 0, 0, "close-hover" }, { TO_DOWN, 0.10f, 0, 0, NULL }, { TO_UP, 0.08f, 0, 0, "settings-leaving" }, { TO_WAIT, 0.45f, 0, 0, NULL },
    { TO_MOVE, 0.40f, AT_HERO, 0, NULL },
    { TO_STATE, 1.00f, ST_CONNECTING, 1, "connecting" }, { TO_STATE, 0.90f, ST_CHECKING, 1, "checking" }, { TO_STATE, 0.90f, ST_NEED, 0, "install" },
    { TO_MOVE, 0.40f, HOT_CHANGE, 0, NULL }, { TO_WAIT, 0.30f, 0, 0, "change-hover" }, { TO_MOVE, 0.40f, HOT_PLAY, 0, NULL }, { TO_WAIT, 0.25f, 0, 0, "install-hover" }, CLICK(0.30f),
    { TO_MOVE, 0.40f, AT_HERO, 0, NULL }, { TO_WAIT, 1.60f, 0, 0, "downloading" }, { TO_WAIT, 3.60f, 0, 0, "download-end" }, { TO_WAIT, 1.50f, 0, 0, NULL },
    { TO_STATE, 0.90f, ST_NEED, 1, "update" }, { TO_STATE, 0.90f, ST_WAITING, 1, "waiting" }, { TO_STATE, 0.90f, ST_OFFLINE, 1, "offline" },
    { TO_MOVE, 0.40f, HOT_PLAY, 0, NULL }, { TO_WAIT, 0.30f, 0, 0, "retry-hover" }, { TO_MOVE, 0.35f, AT_HERO, 0, NULL }, { TO_STATE, 0.90f, ST_ERROR, 1, "error" }, { TO_STATE, 0.60f, ST_READY, 1, NULL },
    { TO_MOVE, 0.40f, AT_NOTES, 0, NULL }, { TO_NOTES, 0.70f, 1, 0, "notes-long" }, { TO_WHEEL, 0.22f, -120, 0, NULL }, { TO_WHEEL, 0.22f, -120, 0, NULL }, { TO_WHEEL, 0.50f, -120, 0, "notes-scrolled" },
    { TO_WHEEL, 0.20f, -120, 0, NULL }, { TO_WHEEL, 0.20f, -120, 0, NULL }, { TO_WHEEL, 0.20f, -120, 0, NULL }, { TO_WHEEL, 0.60f, -120, 0, "notes-end" }, { TO_WHEEL, 0.60f, 1200, 0, NULL },
    { TO_NOTES, 0.80f, 2, 0, "notes-none" }, { TO_NOTES, 0.30f, 0, 0, NULL }, { TO_STEAM, 0.80f, 0, 0, "steam-none" }, { TO_STEAM, 0.40f, 1, 0, NULL }, { TO_MOVE, 0.30f, AT_OUT, 0, NULL },
    { TO_KEY, 0.40f, VK_TAB, 0, "key-play" }, { TO_KEY, 0.25f, VK_TAB, 0, NULL }, { TO_KEY, 0.35f, VK_TAB, 0, "key-min" }, { TO_KEY, 0.35f, VK_TAB, 0, "key-close" }, { TO_KEY, 0.25f, VK_TAB, 1, NULL }, { TO_KEY, 0.35f, VK_TAB, 1, "key-gear" },
    { TO_KEY, 0.70f, VK_RETURN, 0, "key-settings" }, { TO_KEY, 0.30f, VK_TAB, 0, "key-switch" }, { TO_KEY, 0.20f, VK_SPACE, 0, NULL }, { TO_KEY, 0.40f, VK_SPACE, 0, NULL }, { TO_KEY, 0.40f, VK_TAB, 0, "key-look" },
    { TO_KEY, 0.17f, VK_RIGHT, 0, "look-fading" }, { TO_WAIT, 0.60f, 0, 0, "look-next" }, { TO_KEY, 0.80f, VK_LEFT, 0, NULL }, { TO_KEY, 0.30f, VK_TAB, 0, "key-open" }, { TO_KEY, 0.30f, VK_TAB, 0, "key-uninstall" },
    { TO_KEY, 0.55f, VK_ESCAPE, 0, NULL },
    { TO_SIZE, 1.30f, 1, 0, "resized" }, { TO_SIZE, 1.20f, 0, 0, "resized-back" },      /* (on the screen only: the window is dragged larger and back) */
    { TO_CLOSE, 0.12f, 0, 0, "closing-1" }, { TO_WAIT, 0.10f, 0, 0, "closing-2" }, { TO_WAIT, 1.00f, 0, 0, NULL }, { TO_END, 0, 0, 0, NULL } };
#define PICK(i, name) { TO_MOVE, 0.34f, HOT_THEME + (i), 0, NULL }, { TO_WAIT, 0.22f, 0, 0, NULL }, { TO_DOWN, 0.09f, 0, 0, NULL }, { TO_UP, 0.16f, 0, 0, "fading-to-" name }, { TO_WAIT, 0.95f, 0, 0, "look-" name }
static const TourStep TOUR_LOOKS[] = {                                   /* script=looks: Settings, then every look in turn and back to the first */
    { TO_WAIT, 2.30f, 0, 0, "start" }, { TO_MOVE, 0.45f, HOT_GEAR, 0, NULL }, { TO_WAIT, 0.20f, 0, 0, NULL }, CLICK(0.75f),
    PICK(1, "1"), PICK(2, "2"), PICK(3, "3"), PICK(4, "4"), PICK(5, "5"), PICK(0, "0"),
    { TO_MOVE, 0.40f, HOT_SCLOSE, 0, NULL }, { TO_WAIT, 0.20f, 0, 0, NULL }, CLICK(0.70f), { TO_MOVE, 0.40f, AT_HERO, 0, NULL }, { TO_WAIT, 0.80f, 0, 0, "end" },
    { TO_CLOSE, 0.12f, 0, 0, NULL }, { TO_WAIT, 1.00f, 0, 0, NULL }, { TO_END, 0, 0, 0, NULL } };
static const TourStep TOUR_IDLE[] = {                                    /* script=idle: the ready window left alone, the mouse wandering over the picture, one click on Play */
    { TO_WAIT, 5.50f, 0, 0, "idle-1" }, { TO_MOVE, 1.10f, AT_HERO_A, 0, NULL }, { TO_MOVE, 1.60f, AT_HERO_B, 0, "hero-mouse-1" }, { TO_MOVE, 1.40f, AT_HERO_C, 0, NULL }, { TO_MOVE, 1.50f, AT_HERO_D, 0, "hero-mouse-2" },
    { TO_WAIT, 1.20f, 0, 0, NULL }, { TO_MOVE, 0.90f, AT_NOTES, 0, "panel-mouse" }, { TO_MOVE, 0.70f, HOT_PLAY, 0, NULL }, { TO_WAIT, 1.60f, 0, 0, "play-hover" }, { TO_DOWN, 0.12f, 0, 0, NULL }, { TO_UP, 0.25f, 0, 0, "click-1" },
    { TO_WAIT, 0.25f, 0, 0, "click-2" }, { TO_WAIT, 1.20f, 0, 0, "running" }, { TO_STATE, 0.30f, ST_READY, 1, NULL }, { TO_MOVE, 0.80f, AT_HERO, 0, NULL }, { TO_WAIT, 2.00f, 0, 0, "idle-2" }, { TO_END, 0, 0, 0, NULL } };
static POINT tour_place(int a) {
    RECT r = { 0, 0, 0, 0 }; POINT p;
    switch (a) {
    case HOT_PLAY: r = L.play; break; case HOT_MIN: r = L.bmin; break; case HOT_CLOSE: r = L.bclose; break; case HOT_GEAR: r = L.gear; break; case HOT_CHANGE: r = L.change; break;
    case HOT_SCLOSE: r = L.sclose; break; case HOT_TOG1: r = L.tog[0]; break; case HOT_TOG2: r = L.tog[1]; break; case HOT_SFOLDER: r = L.sfolder; break; case HOT_SUNIN: r = L.sunin; break;
    case AT_HERO: r = L.hero; break; case AT_HERO_A: SetRect(&r, L.hero.left + (L.hero.right - L.hero.left) * 55 / 100, L.hero.top + S(30), L.hero.left + (L.hero.right - L.hero.left) * 55 / 100, L.hero.top + S(30)); break;
    case AT_HERO_B: SetRect(&r, L.hero.right - S(60), L.hero.bottom - S(40), L.hero.right - S(60), L.hero.bottom - S(40)); break; case AT_HERO_C: SetRect(&r, L.hero.right - S(330), L.hero.bottom - S(60), L.hero.right - S(330), L.hero.bottom - S(60)); break;
    case AT_HERO_D: SetRect(&r, L.hero.right - S(120), L.hero.top + S(36), L.hero.right - S(120), L.hero.top + S(36)); break; case AT_NOTES: r = L.notes; break; case AT_OUT: SetRect(&r, L.W - S(40), L.H - S(16), L.W - S(30), L.H - S(8)); break;
    default: if (a >= HOT_THEME && a <= HOT_THEME_LAST) r = L.sw[a - HOT_THEME]; }
    p.x = (r.left + r.right) / 2; p.y = (r.top + r.bottom) / 2; return p;
}
static void tour_pointer(HDC m, POINT p, float press) {                 /* the mouse pointer, drawn into the saved pictures only */
    void *G = graphics_on(m); float x = (float)p.x, y = (float)p.y, k = DP * 1.15f;
    GpPointF a[7] = { { x, y }, { x, y + 17 * k }, { x + 4.2f * k, y + 13.2f * k }, { x + 7.2f * k, y + 19.6f * k }, { x + 9.8f * k, y + 18.4f * k }, { x + 6.8f * k, y + 12.2f * k }, { x + 12.2f * k, y + 12.2f * k } };
    void *p1, *pen; GdipCreatePath(0, &p1); GdipAddPathPolygon(p1, a, 7);
    if (press > 0.01f) g_ring(G, x, y, (6.0f + 14.0f * (1 - press)) * k, AC(0.75f * press, 0xFFFFFF), 1.6f * k);
    g_fill(G, p1, 0xFFFFFFFF); GdipCreatePen1(0xFF101014, 1.3f * k, 2, &pen); GdipSetPenLineJoin(pen, 2); GdipDrawPath(G, pen, p1); GdipDeletePen(pen); GdipDeletePath(p1);
    gflush(G); GdipDeleteGraphics(G);
}
static int cmp_float(const void *a, const void *b) { float x = *(const float *)a, y = *(const float *)b; return x < y ? -1 : x > y; }
static float at_share(const float *sorted, int n, float share) { return n > 0 ? sorted[(int)(share * (float)(n - 1) + 0.5f)] : 0.0f; }
static void screen_grab(Layer *pic, HWND h) {                           /* what the screen itself shows where the window is */
    RECT r; HDC sd; GetWindowRect(h, &r); GdiFlush(); DwmFlush();
    sd = GetDC(NULL); BitBlt(pic->dc, 0, 0, pic->w, pic->h, sd, r.left, r.top, SRCCOPY | CAPTUREBLT); ReleaseDC(NULL, sd); GdiFlush();
    for (size_t i = 0, n = (size_t)pic->w * pic->h; i < n; i++) pic->px[i] |= 0xFF000000u;
}
/* --tour <folder>: a script plays the launcher (script=looks: the one that goes through every look).
 *   As it is: on a window nobody sees, by a clock of its own (sixty frames a second however long a frame takes), so the
 *     pictures are the same every time. The labelled moments are kept as PNGs; raw=1 writes every frame to stdout (a video).
 *   live=1: in the real window on the screen (it never takes the keyboard, and the real mouse and keys do nothing in it), by
 *     the real clock and at the launcher's own pace: one turn per screen refresh. Kept: what the screen itself shows at the
 *     labelled moments, and how evenly the frames came (index.txt). The first script also drags the window larger and back. */
typedef struct { wchar_t path[MAX_PATH * 2]; uint32_t *px; int w, h; } TourPic;
static int tour_main(HINSTANCE hi, int argc, wchar_t **argv) {
    enum { LV_MAX = 60000, PIC_MAX = 160 };
    static float lv_per[LV_MAX], lv_gap[LV_MAX], lv_cost[LV_MAX], lv_all[LV_MAX], lv_rs[LV_MAX]; static TourPic pics[PIC_MAX];
    int live = arg_i(argc, argv, L"live", 0), dpi = arg_i(argc, argv, L"dpi", live ? g_dpi : 96), raw = live ? 0 : arg_i(argc, argv, L"raw", 0), si = 0, nframe = 0, nkey = 0, began = 0, npic = 0;
    int lv_nper = 0, lv_ngap = 0, lv_ncost = 0, lv_nall = 0, lv_nrs = 0, lv_drawn = 0, lv_prev_drew = 0, lv_sizing = 0, w0, h0;
    double step0 = 0, press_t = -10, t_begin = 0, lv_flush = -1, lv_prev_end = -1, lv_in0 = -1, lv_in_max = 0, lv_brake = 0;
    POINT from = { 0, 0 }, to = { 0, 0 }; SIZE sz_from = { 0, 0 }, sz_to = { 0, 0 };
    const TourStep *script = !wcscmp(arg_s(argc, argv, L"script", L""), L"looks") ? TOUR_LOOKS : !wcscmp(arg_s(argc, argv, L"script", L""), L"idle") ? TOUR_IDLE : TOUR;
    wchar_t path[MAX_PATH * 2]; FILE *idx; Layer pic = { 0 }; WNDCLASSW wc = { 0 };
    if (live) { QUERY_USER_NOTIFICATION_STATE qs = 0;                    /* never over somebody's full-screen game or presentation */
        if (SUCCEEDED(SHQueryUserNotificationState(&qs)) && (qs == QUNS_BUSY || qs == QUNS_RUNNING_D3D_FULL_SCREEN || qs == QUNS_PRESENTATION_MODE)) return 3; }
    if (dpi != g_dpi) { g_dpi = dpi; make_fonts(); }
    CreateDirectoryW(argv[2], NULL); swprintf(path, MAX_PATH * 2, L"%ls\\index.txt", argv[2]); idx = _wfopen(path, L"w");
    if (raw) _setmode(_fileno(stdout), _O_BINARY);
    g_robot = 1; g_live = live; g_fake_now = live ? -1 : 0; g_theme = theme_arg(argc, argv); fake_world(argc, argv); g_motion = arg_i(argc, argv, L"motion", 1);
    wc.lpfnWndProc = wndproc; wc.hInstance = hi; wc.lpszClassName = L"UE4PSOLauncherTour"; wc.hCursor = LoadCursor(NULL, IDC_ARROW); RegisterClassW(&wc);
    w0 = arg_i(argc, argv, L"w", S(1040)); h0 = arg_i(argc, argv, L"h", S(640));
    if (live) { RECT wa; SystemParametersInfoW(SPI_GETWORKAREA, 0, &wa, 0);
        if (w0 > wa.right - wa.left) w0 = wa.right - wa.left; if (h0 > wa.bottom - wa.top) h0 = wa.bottom - wa.top;
        g_wnd = CreateWindowExW(WS_EX_TOOLWINDOW | WS_EX_TOPMOST | WS_EX_NOACTIVATE, wc.lpszClassName, L"PSO UE4 Launcher (preview, scripted review)",
                                WS_POPUP | WS_THICKFRAME | WS_CAPTION | WS_SYSMENU | WS_MINIMIZEBOX | WS_CLIPCHILDREN,      /* the launcher's own window styles: the same frame, shadow and corners */
                                arg_i(argc, argv, L"x", wa.left + (wa.right - wa.left - w0) / 2), arg_i(argc, argv, L"y", wa.top + (wa.bottom - wa.top - h0) / 2), w0, h0, NULL, NULL, hi, NULL); }
    else g_wnd = CreateWindowExW(WS_EX_TOOLWINDOW, wc.lpszClassName, L"tour", WS_POPUP, 0, 0, w0, h0, NULL, NULL, hi, NULL);
    if (!g_wnd) return 1;
    calc_layout(g_wnd); g_mouse.x = L.W * 3 / 5; g_mouse.y = L.H + S(30); g_mouse_in = 0;
    t_begin = now_s(); g_intro0 = t_begin; g_intro_on = g_motion; g_frame_last = 0;
    if (live) { ShowWindow(g_wnd, SW_SHOWNOACTIVATE); UpdateWindow(g_wnd); }
    for (;;) {
        MSG msg; double now;
        while (PeekMessageW(&msg, NULL, 0, 0, PM_REMOVE)) { if (msg.message == WM_QUIT) goto done; TranslateMessage(&msg); DispatchMessageW(&msg); }
        if (!IsWindow(g_wnd)) break;
        if (live) { double a = now_s(), b; DwmFlush(); b = now_s(); if (b - a < 0.0015) { Sleep(2); b = now_s(); }      /* the launcher's own pace */
            if (lv_flush >= 0 && lv_nper < LV_MAX) lv_per[lv_nper++] = (float)(b - lv_flush); lv_flush = b; }
        for (;;) {                                                       /* the steps that are due */
            const TourStep *s = &script[si]; int skip = s->op == TO_SIZE && !live; float dur = skip ? 0.0f : s->dur;
            if (s->op == TO_END) { DestroyWindow(g_wnd); goto done; }
            now = now_s();
            if (!began) { began = 1; step0 = now;
                if (live && (s->op == TO_DOWN || s->op == TO_UP || s->op == TO_KEY || s->op == TO_WHEEL)) lv_in0 = now;
                switch (s->op) {
                case TO_MOVE: from = g_mouse; if (!g_mouse_in) { from.x = L.W * 3 / 5; from.y = L.H - 2; } to = tour_place(s->a); break;
                case TO_DOWN: on_down(g_wnd, g_mouse.x, g_mouse.y); press_t = now; break;
                case TO_UP: on_up(g_wnd, g_mouse.x, g_mouse.y); break;
                case TO_KEY: on_key(g_wnd, s->a, s->b); break;
                case TO_WHEEL: on_wheel(g_wnd, g_mouse.x, g_mouse.y, s->a); break;
                case TO_STATE: demo_state(g_wnd, s->a, s->b); break;
                case TO_NOTES: demo_notes(s->a); demo_refresh(g_wnd, 0); break;
                case TO_STEAM: demo_steam(s->a); demo_refresh(g_wnd, 0); break;
                case TO_CLOSE: if (live) SendMessageW(g_wnd, WM_CLOSE, 0, 0); else { g_outro_on = 1; g_intro_on = 0; g_outro0 = now; } break;      /* (on the screen: the launcher's own way of closing) */
                case TO_SIZE: if (live) { RECT r, wa; GetWindowRect(g_wnd, &r); SystemParametersInfoW(SPI_GETWORKAREA, 0, &wa, 0);
                        sz_from.cx = r.right - r.left; sz_from.cy = r.bottom - r.top; sz_to.cx = w0; sz_to.cy = h0;
                        if (s->a) { int grow = r.left + w0 + S(240) <= wa.right && r.top + h0 + S(150) <= wa.bottom;      /* larger where the screen has the room, else smaller */
                            sz_to.cx = grow ? w0 + S(240) : imax(S(900), w0 - S(240)); sz_to.cy = grow ? h0 + S(150) : imax(S(560), h0 - S(150)); }
                        lv_sizing = 1; } break;
                } }
            if (!IsWindow(g_wnd)) goto done;
            if (s->op == TO_MOVE) { float p = dur > 0 ? (float)((now - step0) / dur) : 1.0f; p = ease_io(p);
                on_mouse_move(g_wnd, from.x + (int)((float)(to.x - from.x) * p), from.y + (int)((float)(to.y - from.y) * p)); }
            if (s->op == TO_SIZE && live) { float p = ease_io(clamp01((float)((now - step0) / (dur * 0.72f))));
                int cx = sz_from.cx + (int)((float)(sz_to.cx - sz_from.cx) * p), cy = sz_from.cy + (int)((float)(sz_to.cy - sz_from.cy) * p);
                if (cx != L.W || cy != L.H) SetWindowPos(g_wnd, NULL, 0, 0, cx, cy, SWP_NOMOVE | SWP_NOZORDER | SWP_NOACTIVATE); }
            if (now - step0 < (double)dur - 1e-6) break;
            if (s->op == TO_SIZE) lv_sizing = 0;
            if (s->label && !skip && npic < PIC_MAX && (live || (g_lbb.px && g_lbb.w == L.W))) {      /* the step is over: keep what the window shows now */
                TourPic *tp = &pics[npic]; layer_fit(&pic, NULL, L.W, L.H);
                if (live) { screen_grab(&pic, g_wnd); lv_flush = -1; lv_prev_drew = 0; } else memcpy(pic.px, g_lbb.px, (size_t)L.W * L.H * 4);
                tour_pointer(pic.dc, g_mouse, 0); GdiFlush();
                swprintf(tp->path, MAX_PATH * 2, L"%ls\\%02d-%hs.png", argv[2], nkey, s->label); tp->w = L.W; tp->h = L.H;
                if (live) { tp->px = malloc((size_t)L.W * L.H * 4); if (tp->px) { memcpy(tp->px, pic.px, (size_t)L.W * L.H * 4); npic++; } }      /* (written when the script is over: saving takes time) */
                else png_save(tp->path, pic.px, L.W, L.H);
                if (idx) fprintf(idx, "%02d %s frame %d t %.2f cost %.2f ms\n", nkey, s->label, nframe, now - t_begin, g_cost * 1000.0); nkey++; }
            si++; began = 0;
        }
        demo_tick(g_wnd);
        if (!IsWindow(g_wnd)) break;
        if (!live) frame(g_wnd);
        else { unsigned was = g_stat_drawn; double e;
            if (anim_active(g_wnd)) frame(g_wnd); else g_frame_last = 0;
            if (!IsWindow(g_wnd)) break;
            e = now_s(); if (g_cost > lv_brake) lv_brake = g_cost;
            if (g_stat_drawn != was) { lv_drawn++;
                if (lv_sizing) { if (lv_nrs < LV_MAX) lv_rs[lv_nrs++] = (float)g_stat_cost; }
                else if (g_stat_heavy) { if (lv_nall < LV_MAX) lv_all[lv_nall++] = (float)g_stat_cost; }
                else if (lv_ncost < LV_MAX) lv_cost[lv_ncost++] = (float)g_stat_cost;
                if (!lv_sizing && lv_prev_drew && lv_ngap < LV_MAX) lv_gap[lv_ngap++] = (float)(e - lv_prev_end);
                if (lv_in0 >= 0 && e - lv_in0 > lv_in_max) lv_in_max = e - lv_in0;
                lv_prev_end = e; lv_prev_drew = !lv_sizing; }
            else lv_prev_drew = 0;
            lv_in0 = -1; }
        if (!IsWindow(g_wnd)) break;
        if (raw && g_lbb.px && g_lbb.w == L.W) { float pr = (float)(1.0 - (now_s() - press_t) / 0.35);
            layer_fit(&pic, NULL, L.W, L.H); memcpy(pic.px, g_lbb.px, (size_t)L.W * L.H * 4); tour_pointer(pic.dc, g_mouse, pr > 0 ? pr : 0);
            fwrite(pic.px, 4, (size_t)L.W * L.H, stdout); }
        nframe++; if (!live) g_fake_now += 1.0 / 60;
    }
done:
    for (int i = 0; i < npic; i++) { png_save(pics[i].path, pics[i].px, pics[i].w, pics[i].h); free(pics[i].px); }
    if (idx && live) {
        float per, worst_turn; int next = 0, one = 0, more = 0;
        qsort(lv_per, (size_t)lv_nper, sizeof(float), cmp_float); per = at_share(lv_per, lv_nper, 0.5f); worst_turn = at_share(lv_per, lv_nper, 1.0f);
        for (int i = 0; i < lv_ngap; i++) { float k = per > 0 ? lv_gap[i] / per : 1; if (k < 1.5f) next++; else if (k < 2.5f) one++; else more++; }
        qsort(lv_gap, (size_t)lv_ngap, sizeof(float), cmp_float); qsort(lv_cost, (size_t)lv_ncost, sizeof(float), cmp_float); qsort(lv_all, (size_t)lv_nall, sizeof(float), cmp_float); qsort(lv_rs, (size_t)lv_nrs, sizeof(float), cmp_float);
        fprintf(idx, "live: look %s, window %dx%d at %d dpi, animations %s\n", THEMES[g_theme].id, w0, h0, g_dpi, g_motion ? "on" : "off");
        fprintf(idx, "live: the screen is refreshed every %.2f ms (%.0f times a second); %d refreshes, a frame drawn on %d of them\n", per * 1000.0f, per > 0 ? 1.0f / per : 0.0f, lv_nper, lv_drawn);
        fprintf(idx, "live: a frame takes %.2f ms (middle one), %.2f ms (95 in 100 are quicker), %.2f ms (the longest); %d frames\n", at_share(lv_cost, lv_ncost, 0.5f) * 1000.0f, at_share(lv_cost, lv_ncost, 0.95f) * 1000.0f, at_share(lv_cost, lv_ncost, 1.0f) * 1000.0f, lv_ncost);
        fprintf(idx, "live: drawing the whole window anew (new state, new look) takes %.2f ms (middle one), %.2f ms (the longest); %d times\n", at_share(lv_all, lv_nall, 0.5f) * 1000.0f, at_share(lv_all, lv_nall, 1.0f) * 1000.0f, lv_nall);
        fprintf(idx, "live: while something moves, %d frames followed the one before: %d on the very next refresh, %d one refresh late, %d later; longest gap %.2f ms\n", lv_ngap, next, one, more, at_share(lv_gap, lv_ngap, 1.0f) * 1000.0f);
        fprintf(idx, "live: from a click or a key to its frame on the screen: at most %.2f ms; longest turn of the main loop %.2f ms\n", lv_in_max * 1000.0, worst_turn * 1000.0f);
        fprintf(idx, "live: resizing: %d redraws at a new size, %.2f ms (middle one), %.2f ms (the longest)\n", lv_nrs, at_share(lv_rs, lv_nrs, 0.5f) * 1000.0f, at_share(lv_rs, lv_nrs, 1.0f) * 1000.0f);
        fprintf(idx, "live: the brake for slow PCs %s (a frame's time, averaged, was at most %.2f ms; it steps in above 12)\n", lv_brake > 0.012 ? "stepped in" : "never stepped in", lv_brake * 1000.0);
    }
    if (idx) { fprintf(idx, "frames %d size %dx%d\n", nframe, L.W, L.H); fclose(idx); }
    if (raw) fflush(stdout);
    return 0;
}
/* ---- how long things take, per look: the background, the whole window, one button's box, the Settings card, a frame */
static int bench_main(int argc, wchar_t **argv) {
    FILE *f = _wfopen(argv[2], L"w"); int w = arg_i(argc, argv, L"w", S(1040)), h = arg_i(argc, argv, L"h", S(640)), reps = arg_i(argc, argv, L"reps", 40); Layer pic = { 0 };
    if (!f) return 1;
    g_fake_now = 100.0; fake_world(argc, argv); g_motion = 1; g_shot_t = 9; layer_fit(&pic, NULL, w, h);
    fprintf(f, "window %dx%d at %d dpi, %d repeats, milliseconds\n%-12s %9s %9s %9s %9s %9s %9s\n", w, h, g_dpi, reps, "look", "backdrop", "window", "button", "settings", "frame", "frame+set");
    for (int t = 0; t < NTHEMES; t++) { double a, v[6];
        g_theme = t; g_settings = 0; layout_wh(w, h); anim_snap(); g_ui_dirty = g_dirty_all = 1; compose(pic.dc, pic.px);
        a = real_now(); for (int i = 0; i < 5; i++) { g_bg_theme = -1; bg_ensure(pic.dc); } v[0] = (real_now() - a) / 5;
        a = real_now(); for (int i = 0; i < 10; i++) render_static(NULL); v[1] = (real_now() - a) / 10;
        { RECT r = rc_grow(L.play, L.ipad, L.ipad); a = real_now(); for (int i = 0; i < reps; i++) render_static(&r); v[2] = (real_now() - a) / reps; }
        g_ui_dirty = g_dirty_all = 1; compose(pic.dc, pic.px);
        a = real_now(); for (int i = 0; i < reps; i++) { g_amb_t += 1.0 / 60; g_fake_now += 1.0 / 60; compose(pic.dc, pic.px); } v[4] = (real_now() - a) / reps;
        g_settings = 1; anim_snap(); g_set_dirty = 1; compose(pic.dc, pic.px);
        a = real_now(); for (int i = 0; i < 10; i++) render_set(); v[3] = (real_now() - a) / 10;
        a = real_now(); for (int i = 0; i < reps; i++) { g_amb_t += 1.0 / 60; g_fake_now += 1.0 / 60; compose(pic.dc, pic.px); } v[5] = (real_now() - a) / reps;
        fprintf(f, "%-12s %9.2f %9.2f %9.2f %9.2f %9.2f %9.2f\n", THEMES[t].id, v[0] * 1000, v[1] * 1000, v[2] * 1000, v[3] * 1000, v[4] * 1000, v[5] * 1000); }
    fclose(f); return 0;
}
#endif

/* ------------------------------------------------------------ main */
int WINAPI wWinMain(HINSTANCE hi, HINSTANCE prev, LPWSTR cmd, int show) {
    if (wcsstr(GetCommandLineW(), L" --setdns")) return set_dns_now();     /* build 40: the copy dns_offer starts with Windows' permission; it only sets the DNS */
    (void)prev; (void)cmd;
    /* crisp on scaled displays (125% / 150% ...) */
    HMODULE u32 = GetModuleHandleW(L"user32.dll");
    typedef BOOL (WINAPI *ctx_fn)(HANDLE);
    ctx_fn setctx = (ctx_fn)GetProcAddress(u32, "SetProcessDpiAwarenessContext");
    if (!setctx || !setctx((HANDLE)-4 /* PER_MONITOR_AWARE_V2 */)) SetProcessDPIAware();
    InitializeCriticalSection(&g_cs); InitializeCriticalSection(&g_imgcs); InitializeCriticalSection(&g_glcs); InitializeCriticalSection(&g_frcs); InitializeCriticalSection(&g_selfcs); InitializeCriticalSection(&g_gamecs); g_selfupd_evt = CreateEventW(NULL, FALSE, FALSE, NULL);
#ifdef PSO_SHOT
    int argc = 0; wchar_t **argv = CommandLineToArgvW(GetCommandLineW(), &argc);
    /* The test build is the made-up launcher unless it is told otherwise: nothing of the real one is read, written, asked or
       downloaded. Started without a switch it opens the made-up window (--demo). Only "--real" makes it the real launcher,
       and a switch it doesn't know ends it at once - so a mistyped line can never start the real thing by accident. */
    const wchar_t *a1 = argv && argc >= 2 ? argv[1] : L"--demo";
    int legacy = !wcscmp(a1, L"--uninstalltest") || !wcscmp(a1, L"--settingstest") || !wcscmp(a1, L"--pick") || !wcscmp(a1, L"--real");
    int tool = !legacy;
    if (argc >= 7 && !wcscmp(a1, L"--pctest")) {    /* build 40: a piece update against 127.0.0.1:8765 (stand-in for Cloudflare): --pctest <game folder> <path> <size> <sha1> <sha256> */
        static FileEnt fe; wcsncpy(g_game, argv[2], MAX_PATH - 1); wcsncpy(g_base, argv[2], MAX_PATH - 1); wcscpy(g_cdn, L"127.0.0.1");
        WideCharToMultiByte(CP_UTF8, 0, argv[3], -1, fe.p, sizeof fe.p, NULL, NULL); fe.s = _wtoi64(argv[4]);
        WideCharToMultiByte(CP_UTF8, 0, argv[5], -1, fe.h, sizeof fe.h, NULL, NULL); WideCharToMultiByte(CP_UTF8, 0, argv[6], -1, fe.h2, sizeof fe.h2, NULL, NULL);
        fe.pc = fe.cdn = fe.need = 1; g_files = &fe; g_nfiles = 1; g_signed = 1;
        g_ses = WinHttpOpen(L"UE4PSOLauncher/2.0", WINHTTP_ACCESS_TYPE_NO_PROXY, NULL, NULL, 0); WinHttpSetTimeouts(g_ses, 10000, 10000, 15000, 30000);
        ULONGLONG t0 = GetTickCount64(); LONGLONG need = pc_plan(&fe);
        wprintf(L"plan: %lld bytes to download (%llu ms)\n", need, GetTickCount64() - t0);
        g_total = need; g_done = 0; t0 = GetTickCount64(); int ok = download_file(&fe);
        wprintf(L"download: %ls, %lld bytes fetched (%llu ms)\n", ok ? L"OK - whole-file SHA-256 matches the list" : L"FAILED", (LONGLONG)g_done, GetTickCount64() - t0);
        if (ok) drop_old_paks();
        return ok ? 0 : 1;
    }
    if (tool && wcscmp(a1, L"--shot") && wcscmp(a1, L"--tour") && wcscmp(a1, L"--bench") && wcscmp(a1, L"--demo")) return 2;
#else
    const int tool = 0;
#endif
    if (!tool) { wchar_t me[MAX_PATH], old[MAX_PATH + 8]; if (GetModuleFileNameW(NULL, me, MAX_PATH)) { swprintf(old, MAX_PATH + 8, L"%ls.old", me); DeleteFileW(old); } }   /* left by an update */
    (void)g_build_tag;
    { ULONG_PTR tok; GpStartupInput gi = { 1, NULL, FALSE, FALSE }; GdiplusStartup(&tok, &gi, NULL); }
    /* folders */
    wchar_t la[MAX_PATH];
    if (!GetEnvironmentVariableW(L"LOCALAPPDATA", la, MAX_PATH)) wcscpy(la, L"C:\\");
    swprintf(g_base, MAX_PATH, L"%ls\\UE4PSO", la);
#ifdef PSO_SHOT
    if (tool) { wchar_t tp[MAX_PATH]; if (!GetTempPathW(MAX_PATH, tp)) wcscpy(tp, L"C:\\"); swprintf(g_base, MAX_PATH, L"%lsUE4PSO-Phoenix-preview", tp); }
#endif
    CreateDirectoryW(g_base, NULL);
    swprintf(g_game, MAX_PATH, L"%ls\\Game164", g_base);                /* build 36: 1.6.4's own folder ... */
    swprintf(g_old_game, MAX_PATH, L"%ls\\Game", g_base);               /* ... and where the 2023 game was (unless the settings say another place) */
    if (!tool) {
        { wchar_t p[MAX_PATH * 2]; swprintf(p, MAX_PATH * 2, L"%ls\\" STATE_NAME, g_base);
          g_installed_once = GetFileAttributesW(p) != INVALID_FILE_ATTRIBUTES; }
        { wchar_t ini[MAX_PATH]; GetModuleFileNameW(NULL, ini, MAX_PATH);
          wchar_t *s = wcsrchr(ini, L'\\'); if (s) wcscpy(s + 1, L"PSOLauncher.ini");
          FILE *f = _wfopen(ini, L"r"); char line[200];
          if (f) { while (fgets(line, sizeof line, f)) if (!strncmp(line, "server=", 7)) {
                       line[strcspn(line, "\r\n ")] = 0; MultiByteToWideChar(CP_UTF8, 0, line + 7, -1, g_server, 128); g_from_ini = 1; }
                   fclose(f); } }
        {   wchar_t def[MAX_PATH]; wcscpy(def, g_game);
            first_look();                                                    /* reads the settings (may move g_game to the folder the player chose); build 39: and settles the look */
            
            wchar_t droot[4] = { g_game[0], L':', L'\\', 0 };
            if (_wcsicmp(def, g_game) && GetFileAttributesW(droot) == INVALID_FILE_ATTRIBUTES) {      /* that drive is not there (unplugged?) */
                wchar_t msg[900]; swprintf(msg, 900, TR(L"The game folder is on a drive that isn't connected right now:\n%ls\n\nPlug the drive in and start the launcher again.\n\nOr press Yes to forget that folder and install the game again in the standard place."), g_game);
                if (MessageBoxW(NULL, msg, L"PSO UE4 Launcher", MB_YESNO | MB_DEFBUTTON2 | MB_ICONWARNING) != IDYES) return 0;
                wcscpy(g_game, def); g_installed_once = 0; save_settings();
            }
            if (!_wcsicmp(def, g_game)) CreateDirectoryW(g_game, NULL); }
    }
    CoInitializeEx(NULL, COINIT_APARTMENTTHREADED);
    if (!tool) { load_cache();
        if (!_wcsicmp(g_server,DEFAULT_SERVER)) eu_site=DEFAULT_SERVER;
        else if (!_wcsicmp(g_server,L"ru.pso-ue4.com")) eu_site=L"ru.pso-ue4.com";
        { wchar_t bp[MAX_PATH * 2]; swprintf(bp, MAX_PATH * 2, L"%ls\\banner.img", g_base);
          g_banner = load_image_file(bp); }                                  /* the server's picture for the picture panel, if it ever sent one (else every look shows its own) */
        g_ses = WinHttpOpen(L"UE4PSOLauncher/2.0", WINHTTP_ACCESS_TYPE_AUTOMATIC_PROXY, NULL, NULL, 0);
        if (!g_ses) g_ses = WinHttpOpen(L"UE4PSOLauncher/2.0", WINHTTP_ACCESS_TYPE_DEFAULT_PROXY, NULL, NULL, 0);
        if (g_ses) { DWORD mc = 16; WinHttpSetOption(g_ses, WINHTTP_OPTION_MAX_CONNS_PER_SERVER, &mc, sizeof mc); }   /* big files come in 6 pieces at once */
        WinHttpSetTimeouts(g_ses, 10000, 10000, 15000, 30000); }
    g_logo = load_image_mem(LOGO_PNG, sizeof LOGO_PNG);
    { HRSRC r=FindResourceW(NULL,MAKEINTRESOURCEW(222),RT_RCDATA);
      HGLOBAL res=r ? LoadResource(NULL,r) : NULL;
      if (res) ph_icon=load_image_mem(LockResource(res),SizeofResource(NULL,r)); }
    g_bl = load_image_mem(BL_PNG, sizeof BL_PNG);      /* build 46c: the Ballers League badge */
    g_pso_bg = load_image_mem(PSO_BG_JPG, sizeof PSO_BG_JPG); g_pso_emblem = load_image_mem(PSO_EMBLEM_PNG, sizeof PSO_EMBLEM_PNG);
    look_pics_load();
    g_pso_ic[0] = load_image_mem(PSO_IC_GEAR_PNG, sizeof PSO_IC_GEAR_PNG); g_pso_ic[1] = load_image_mem(PSO_IC_BACK_PNG, sizeof PSO_IC_BACK_PNG); g_pso_ic[2] = load_image_mem(PSO_IC_PLAY_PNG, sizeof PSO_IC_PLAY_PNG);

    HDC sdc = GetDC(NULL); g_dpi = GetDeviceCaps(sdc, LOGPIXELSY); ReleaseDC(NULL, sdc);
    {   /* the heading font travels inside the exe; if Windows won't take it, everything falls back to Segoe UI */
        DWORD n1 = 0, n2 = 0;
        HANDLE fa = AddFontMemResourceEx((void *)FONT_SG_BOLD, sizeof FONT_SG_BOLD, NULL, &n1), fb = AddFontMemResourceEx((void *)FONT_SG_MEDIUM, sizeof FONT_SG_MEDIUM, NULL, &n2);
        g_fonts_ok = fa && fb && n1 && n2;
        {   const void *mt[4] = { FONT_MT_MEDIUM, FONT_MT_SEMI, FONT_MT_BOLD, FONT_MT_XBOLD }; DWORD ml[4] = { sizeof FONT_MT_MEDIUM, sizeof FONT_MT_SEMI, sizeof FONT_MT_BOLD, sizeof FONT_MT_XBOLD }; g_mont_ok = 1;
            for (int i = 0; i < 4; i++) { DWORD n = 0; if (!AddFontMemResourceEx((void *)mt[i], ml[i], NULL, &n) || !n) g_mont_ok = 0; } }      /* build 39: the game's menu font, for the PSO UE4 look (Segoe UI if Windows won't take it) */
        BOOL an = TRUE; if (SystemParametersInfoW(0x1042 /* SPI_GETCLIENTAREAANIMATION */, 0, &an, 0)) g_sys_motion = an != 0;
        g_motion = g_sys_motion && g_anim_pref;      /* "show animations in Windows" off: no opening, nothing drifts */
    }
    make_fonts();
#ifdef PSO_SHOT
    {   if (argv && argc >= 2 && !wcscmp(argv[1], L"--uninstalltest")) return uninstall_selftest();      /* build 34: the uninstall rules, on throw-away folders under %TEMP% */
        if (argv && argc >= 3 && !wcscmp(argv[1], L"--settingstest")) {  /* reads a settings file the way load_settings does (old "askupdates=" lines, the looks of build 34, unknown looks): --settingstest <folder with launcher-settings.txt> */
            wcsncpy(g_base, argv[2], MAX_PATH - 1); g_base[MAX_PATH - 1] = 0; wcscpy(g_game, L"(not set)"); wcscpy(g_old_game, L"(not set)"); g_old_asked = 0; g_stay_open = 0; g_anim_pref = 1;
            first_look();                                                    /* build 39: the same rule as the real start */
            wprintf(L"read: game164=[%ls] old2023=[%ls] oldasked=%d stayopen=%d animations=%d theme=%hs (%d)\n", g_game, g_old_game, g_old_asked, g_stay_open, g_anim_pref, THEMES[g_theme].id, g_theme);
            if (argc > 3) { g_theme = theme_by_id(!wcscmp(argv[3], L"flood") ? "floodlight" : "sayo"); wprintf(L"saved with theme=%hs", THEMES[g_theme].id); save_settings(); first_look(); wprintf(L" and read again: theme=%hs\n", THEMES[g_theme].id); }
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
        if (argv && argc >= 3 && !wcscmp(argv[1], L"--shot")) return shot_main(argc, argv);
        if (argv && argc >= 3 && !wcscmp(argv[1], L"--tour")) return tour_main(hi, argc, argv);
        if (argv && argc >= 3 && !wcscmp(argv[1], L"--bench")) return bench_main(argc, argv);
        if (tool) { first_look(); wcscpy(g_game, L"C:\\Users\\Player\\AppData\\Local\\UE4PSO\\Game"); g_motion = g_sys_motion && g_anim_pref; fake_world(argc, argv); }      /* --demo (its look and switches are remembered in its own folder) */
    }
#endif
    WNDCLASSW wc = {0};
    wc.lpfnWndProc = wndproc; wc.hInstance = hi; wc.lpszClassName = tool ? L"UE4PSOLauncherPreview" : L"UE4PSOLauncher";
    {   /* build 32: after a launcher update Windows keeps showing the old launcher's icon for this file (it remembers icons by path) - tell it to look again */
        wchar_t me[MAX_PATH];
        if (wcsstr(GetCommandLineW(), L"--updated") && GetModuleFileNameW(NULL, me, MAX_PATH)) {
            SHChangeNotify(SHCNE_UPDATEITEM, SHCNF_PATHW | SHCNF_FLUSHNOWAIT, me, NULL); SHChangeNotify(SHCNE_ASSOCCHANGED, SHCNF_IDLIST, NULL, NULL); } }
    wc.hCursor = LoadCursor(NULL, IDC_ARROW); wc.hIcon = LoadIcon(hi, MAKEINTRESOURCEW(1));
    if (!wc.hIcon) wc.hIcon = LoadIcon(NULL, IDI_APPLICATION);
    RegisterClassW(&wc);
    if (IS_LOADER) gg_init();                                              /* build 46g: the loader look on the graphics card when it can (else as 46f) */
    for (;;) {
    int ww = S(960), wh = S(600);
    RECT wa; SystemParametersInfoW(SPI_GETWORKAREA, 0, &wa, 0);
    if (wh > wa.bottom - wa.top) wh = wa.bottom - wa.top; if (ww > wa.right - wa.left) ww = wa.right - wa.left;
    if (g_gpu) gg_size(&ww, &wh, &wa);
    g_wnd = CreateWindowExW(g_gpu ? WS_EX_APPWINDOW | WS_EX_NOREDIRECTIONBITMAP : WS_EX_APPWINDOW, wc.lpszClassName, tool ? L"PSO UE4 Launcher (preview, made-up states)" : L"PSO UE4 Launcher",
                            g_gpu ? WS_POPUP | WS_CAPTION | WS_SYSMENU | WS_MINIMIZEBOX | WS_CLIPCHILDREN : WS_POPUP | WS_THICKFRAME | WS_CAPTION | WS_SYSMENU | WS_MINIMIZEBOX | WS_CLIPCHILDREN,
                            wa.left + (wa.right - wa.left - ww) / 2, wa.top + (wa.bottom - wa.top - wh) / 2, ww, wh, NULL, NULL, hi, NULL);
    /* per-monitor DPI of the monitor the window opened on */
    typedef UINT (WINAPI *dpi_fn)(HWND);
    dpi_fn getdpi = (dpi_fn)GetProcAddress(u32, "GetDpiForWindow");
    if (getdpi) { UINT d = getdpi(g_wnd); if (d && (int)d != g_dpi) { g_dpi = d; make_fonts(); calc_layout(g_wnd); } }
    if (!g_gpu || gg_attach(g_wnd)) break;
    g_gg_recreate = 1; DestroyWindow(g_wnd); g_gg_recreate = 0; gg_off();      /* the card can't show this window's picture: the window again, as 46f draws it */
    }
    (void)glass_grab; (void)glass_take_pos;                              /* build 46e: no screen capture - the glass looks through the window's own picture */
    g_intro0 = now_s(); g_intro_on = g_motion;
    if (g_gpu) gg_intro();
#if defined(PSO_SHOT) && defined(OBSIDIAN_TEST)
    if (tool) return test_theme();
#endif
    ShowWindow(g_wnd, show); UpdateWindow(g_wnd);
    if (!tool) {
        CloseHandle(CreateThread(NULL, 0, worker, NULL, 0, NULL));
        CloseHandle(CreateThread(NULL, 0, side_worker, NULL, 0, NULL));
        CloseHandle(CreateThread(NULL, 0, selfupd_thread, NULL, 0, NULL));
        (void)glass_thread;
        g_fr_th = CreateThread(NULL, 0, fr_thread, NULL, 0, NULL);
    }
#ifdef PSO_SHOT
    else SetTimer(g_wnd, 6, 50, NULL);
#endif
    MSG msg;
    for (;;) {
        while (PeekMessageW(&msg, NULL, 0, 0, PM_REMOVE)) { if (msg.message == WM_QUIT) return 0; TranslateMessage(&msg); DispatchMessageW(&msg); }
        if (g_gpu) { gg_loop(); continue; }                                  /* build 46g: frames at the screen's refresh while something moves, else sleep */
        if (anim_active(g_wnd)) {
            double t0 = now_s(); DwmFlush();                               /* wait for the screen's next refresh: one frame per refresh, evenly spaced */
            if (now_s() - t0 < 0.0015) Sleep(2);                           /* (if Windows didn't wait, don't spin) */
            frame(g_wnd);
        } else { g_frame_last = 0; MsgWaitForMultipleObjects(0, NULL, FALSE, 250, QS_ALLINPUT); }      /* nothing moving: sleep until something happens */
    }
}
