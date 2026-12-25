/* build 52: everything lives in %LOCALAPPDATA%\PSO Phoenix: "Phoenix" (the game, before: UE4PSO\Game164) and "Launcher" (settings, records, log). Runs at every start.
 * The game folder is renamed on the same drive, never copied or downloaded again. If that fails (game running, UE4PSO is a link to another drive) the old layout is
 * used as it is for this run and the next start tries again. Loose files of older versions go to "Launcher\old"; nothing of the player's is deleted. A file that is
 * already in "Launcher" wins: an old launcher that is started once more writes default settings to UE4PSO, and those must never replace the real ones.
 * A game folder the player chose himself is never touched. */
static int tidy_there(const wchar_t *p) { return GetFileAttributesW(p) != INVALID_FILE_ATTRIBUTES; }
static int tidy_link(const wchar_t *p) { DWORD a = GetFileAttributesW(p); return a != INVALID_FILE_ATTRIBUTES && (a & FILE_ATTRIBUTE_REPARSE_POINT); }
static void tidy_rmdir(const wchar_t *p) { if (!tidy_link(p)) RemoveDirectoryW(p); }   /* (only an empty folder; a link would go even when its target is full) */
static const wchar_t *TIDY_OWN[] = { L"launcher-settings.txt", L"installed164.txt", L"files164.cache", L"files164.pieces", L"files164.check", L"launcher.log", L"banner.img" };
static int tidy_own(const wchar_t *src, const wchar_t *data) {   /* 0 = the settings or the installed version could not be moved */
    wchar_t a[MAX_PATH * 2], b[MAX_PATH * 2]; int ok = 1;
    for (int i = 0; i < 7; i++) {
        swprintf(a, MAX_PATH * 2, L"%ls\\%ls", src, TIDY_OWN[i]); if (!tidy_there(a)) continue;
        swprintf(b, MAX_PATH * 2, L"%ls\\%ls", data, TIDY_OWN[i]);
        if (tidy_there(b)) { swprintf(b, MAX_PATH * 2, L"%ls\\old\\%ls", data, TIDY_OWN[i]); MoveFileExW(a, b, MOVEFILE_REPLACE_EXISTING); }
        else if (!MoveFileExW(a, b, 0) && i < 2 && !CopyFileW(a, b, TRUE)) ok = 0; }
    swprintf(a, MAX_PATH * 2, L"%ls\\steam_api64.dll", src); DeleteFileW(a);   /* the launcher's own copy, made again */
    return ok;
}
static void tidy_reg(const wchar_t *key, const wchar_t *from, const wchar_t *to) {   /* Windows keeps "use the fast graphics card" and the like by path: the same choice for the new path */
    HKEY k; size_t n = wcslen(from); if (RegOpenKeyExW(HKEY_CURRENT_USER, key, 0, KEY_READ | KEY_WRITE, &k)) return;
    static wchar_t name[64][MAX_PATH * 2]; int c = 0;
    for (DWORD i = 0; c < 64; i++) { DWORD l = MAX_PATH * 2; LSTATUS s = RegEnumValueW(k, i, name[c], &l, NULL, NULL, NULL, NULL);
        if (s == ERROR_MORE_DATA) continue; if (s) break; if (!_wcsnicmp(name[c], from, n) && name[c][n] == L'\\') c++; }
    for (int i = 0; i < c; i++) { wchar_t to2[MAX_PATH * 3]; BYTE d[2048]; DWORD l = sizeof d, t; swprintf(to2, MAX_PATH * 3, L"%ls%ls", to, name[i] + n);
        if (RegQueryValueExW(k, to2, NULL, NULL, NULL, NULL) == ERROR_FILE_NOT_FOUND && !RegQueryValueExW(k, name[i], NULL, &t, d, &l)) RegSetValueExW(k, to2, 0, t, d, l); }
    RegCloseKey(k);
}
/* la: %LOCALAPPDATA%. Out: base, data (the launcher's own files), game (the standard game folder) */
static void tidy_base(const wchar_t *la, wchar_t *base, wchar_t *data, wchar_t *game) {
    static const wchar_t *OLD[] = { L".txt", L".log", L".dat", L".png", L".jpg", L".cache", L".csv", L".tsv", L".img" };
    wchar_t o[MAX_PATH], og[MAX_PATH * 2], ol[MAX_PATH * 2], p[MAX_PATH * 2], q[MAX_PATH * 2]; WIN32_FIND_DATAW f; HANDLE h; int moved = 0;
    swprintf(o, MAX_PATH, L"%ls\\UE4PSO", la); swprintf(og, MAX_PATH * 2, L"%ls\\Game164", o); swprintf(ol, MAX_PATH * 2, L"%ls\\Launcher", o);
    swprintf(base, MAX_PATH, L"%ls\\PSO Phoenix", la); swprintf(game, MAX_PATH, L"%ls\\Phoenix", base); swprintf(data, MAX_PATH, L"%ls\\Launcher", base);
    swprintf(p, MAX_PATH * 2, L"%ls\\old", data);
    CreateDirectoryW(base, NULL); tidy_rmdir(og); tidy_rmdir(game);          /* (an empty game folder is no game folder) */
    if (tidy_there(og) && !tidy_there(game)) for (int i = 0; i < 3 && !moved; i++) { if (i) Sleep(300); moved = MoveFileExW(og, game, 0) != 0; }
    CreateDirectoryW(data, NULL); CreateDirectoryW(p, NULL);
    if ((tidy_there(og) && !tidy_there(game)) || !tidy_there(p)) {
        if (moved) MoveFileExW(game, og, 0);
        tidy_rmdir(p); tidy_rmdir(data); tidy_rmdir(base);
        wcscpy(base, o); CreateDirectoryW(base, NULL); swprintf(game, MAX_PATH, L"%ls\\Game164", o);
        swprintf(p, MAX_PATH * 2, L"%ls\\launcher-settings.txt", ol); swprintf(data, MAX_PATH, L"%ls%ls", o, tidy_there(p) ? L"\\Launcher" : L""); return; }
    if (moved) { tidy_reg(L"Software\\Microsoft\\DirectX\\UserGpuPreferences", og, game); tidy_reg(L"Software\\Microsoft\\Windows NT\\CurrentVersion\\AppCompatFlags\\Layers", og, game); }
    if (tidy_there(o)) {
        if (tidy_there(ol)) { if (!tidy_own(ol, data)) { wcscpy(data, ol); return; }
            swprintf(p, MAX_PATH * 2, L"%ls\\old", ol); swprintf(q, MAX_PATH * 2, L"%ls\\old\\before", data); if (tidy_there(p)) MoveFileExW(p, q, 0); }
        if (!tidy_own(o, data)) { wcscpy(data, o); return; }
        swprintf(p, MAX_PATH * 2, L"%ls\\*", o);
        if ((h = FindFirstFileW(p, &f)) != INVALID_HANDLE_VALUE) {
            do { const wchar_t *e = wcsrchr(f.cFileName, L'.'); if ((f.dwFileAttributes & (FILE_ATTRIBUTE_DIRECTORY | FILE_ATTRIBUTE_REPARSE_POINT)) || !e) continue;
                for (int i = 0; i < 9; i++) if (!_wcsicmp(e, OLD[i])) {
                    swprintf(p, MAX_PATH * 2, L"%ls\\%ls", o, f.cFileName); swprintf(q, MAX_PATH * 2, L"%ls\\old\\%ls", data, f.cFileName); MoveFileExW(p, q, MOVEFILE_REPLACE_EXISTING); break; }
            } while (FindNextFileW(h, &f)); FindClose(h); }
        /* the 2023 version's "Game" folder, only when nothing but its download record is left in it */
        swprintf(p, MAX_PATH * 2, L"%ls\\Game", o); swprintf(q, MAX_PATH * 2, L"%ls\\*", p); tidy_rmdir(p); int other = 0, rec = 0;
        if (tidy_there(p) && !tidy_link(p) && (h = FindFirstFileW(q, &f)) != INVALID_HANDLE_VALUE) {
            do { if (!wcscmp(f.cFileName, L".") || !wcscmp(f.cFileName, L"..")) continue; if (!_wcsicmp(f.cFileName, L".DepotDownloader")) rec = 1; else other = 1; } while (FindNextFileW(h, &f)); FindClose(h);
            if (!other && rec) { swprintf(q, MAX_PATH * 2, L"%ls\\old\\Game", data); MoveFileExW(p, q, 0); } }
        tidy_rmdir(ol); tidy_rmdir(o); }
    swprintf(p, MAX_PATH * 2, L"%ls\\old", data); tidy_rmdir(p);
}
