/* One automatic replacement per repair cycle. The launcher never loads the DLL. */
static volatile LONG ac_installed, ac_error;
static char ac_installed_hash[65]; /* Set by the downloader, read after its thread joins. */

static int ac_file(const FileEnt *e) {
    return !_stricmp(e->p, "ProSoccerOnline/Binaries/Win64/psoac.dll");
}

/* The worker owns the manifest under g_gamecs. */
static FileEnt *ac_entry(void) {
    FileEnt *entry = NULL;
    for (int i = 0; i < g_nfiles; ++i) if (ac_file(&g_files[i])) {
        if (entry || g_files[i].s <= 0) return NULL;
        entry = &g_files[i];
    }
    return entry;
}

static DWORD ac_probe(const FileEnt *e) {
    if (!g_signed || !e) return ERROR_CRC;
    wchar_t path[MAX_PATH * 2];
    path_of(e->p, path);
    /* Check execute permission as well as readability. Hold the file stable while hashing. */
    HANDLE f = CreateFileW(path, GENERIC_READ | FILE_EXECUTE, FILE_SHARE_READ, NULL,
                           OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);
    if (f == INVALID_HANDLE_VALUE) return GetLastError();
    LARGE_INTEGER size;
    char hash[65];
    DWORD err = ERROR_SUCCESS;
    if (!GetFileSizeEx(f, &size)) err = GetLastError();
    else if (size.QuadPart != e->s) err = ERROR_CRC;
    else if (!sha256_file(path, hash, 0)) err = ERROR_READ_FAULT;
    else if (strcmp(hash, e->h2)) err = ERROR_CRC;
    CloseHandle(f);
    return err;
}

static void ac_failed(const char *stage, DWORD err) {
    if (!err) err = ERROR_GEN_FAILURE;
    InterlockedExchange(&ac_error, (LONG)err);
    llog("psoac.dll: %s failed (error %lu)", stage, err);
}

static int ac_needs_download(const FileEnt *e) {
    /* A later signed release is a new repair cycle even if Play wasn't pressed. */
    if (g_signed && ac_installed && strcmp(e->h2, ac_installed_hash))
        InterlockedExchange(&ac_installed, 0);
    DWORD err = ac_probe(e);
    if (!err) return 0;
    if (g_signed) {
        if (ac_installed || (err != ERROR_FILE_NOT_FOUND && err != ERROR_PATH_NOT_FOUND && err != ERROR_CRC))
            ac_failed("check installed file", err);
        else llog("psoac.dll: missing or damaged (error %lu), requesting signed file", err);
    }
    return 1;
}

static void ac_show_error(void) {
    DWORD err = (DWORD)ac_error;
    InterlockedExchange(&g_play_after, 0);
    if (err == ERROR_CRC)
        set_status(ST_ERROR, L"psoac.dll failed verification. Press Retry.");
    else if (err == ERROR_FILE_NOT_FOUND || err == ERROR_PATH_NOT_FOUND)
        set_status(ST_ERROR, L"psoac.dll missing after repair. Check protection history.");
    else if (err == ERROR_BAD_NET_RESP)
        set_status(ST_ERROR, L"psoac.dll download failed. Press Retry.");
    else if (err == ERROR_SHARING_VIOLATION || err == ERROR_LOCK_VIOLATION)
        set_status(ST_ERROR, L"psoac.dll is in use (%lu). Close the game and retry.", err);
    else if (err == ERROR_DISK_FULL || err == ERROR_HANDLE_DISK_FULL)
        set_status(ST_ERROR, L"psoac.dll needs disk space. Free space and retry.");
    else
        set_status(ST_ERROR, L"psoac.dll access error (%lu). Check protection history.", err);
}
