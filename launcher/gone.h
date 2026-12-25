/* build 52: files that were in the signed list up to 57 and are no part of the game any more (browser, GameLift, APEX destruction, OpenImageDenoise,
 * GeForce NOW, Aftermath, OpenXR, the old add-on loader dsound.dll, steam_appid.txt). An older game program loads some of them at its start, and an old
 * dsound.dll would be loaded into the new one, so: only these exact names inside the game folder, only when the signed list doesn't name them and the
 * signed game program is in place, never while the game runs, never through a link. Folders that end up empty go too. Runs after every full check and
 * again before Play (a file that was in use the first time). */
static const char *const GONE[] = {
    "Engine/Binaries/ThirdParty/CEF3/Win64/chrome_elf.dll",
    "Engine/Binaries/ThirdParty/CEF3/Win64/d3dcompiler_43.dll",
    "Engine/Binaries/ThirdParty/CEF3/Win64/d3dcompiler_47.dll",
    "Engine/Binaries/ThirdParty/CEF3/Win64/icudtl.dat",
    "Engine/Binaries/ThirdParty/CEF3/Win64/libcef.dll",
    "Engine/Binaries/ThirdParty/CEF3/Win64/libEGL.dll",
    "Engine/Binaries/ThirdParty/CEF3/Win64/libGLESv2.dll",
    "Engine/Binaries/ThirdParty/CEF3/Win64/natives_blob.bin",
    "Engine/Binaries/ThirdParty/CEF3/Win64/Resources/cef.pak",
    "Engine/Binaries/ThirdParty/CEF3/Win64/Resources/cef_100_percent.pak",
    "Engine/Binaries/ThirdParty/CEF3/Win64/Resources/cef_200_percent.pak",
    "Engine/Binaries/ThirdParty/CEF3/Win64/Resources/cef_extensions.pak",
    "Engine/Binaries/ThirdParty/CEF3/Win64/Resources/devtools_resources.pak",
    "Engine/Binaries/ThirdParty/CEF3/Win64/Resources/locales/am.pak",
    "Engine/Binaries/ThirdParty/CEF3/Win64/Resources/locales/ar.pak",
    "Engine/Binaries/ThirdParty/CEF3/Win64/Resources/locales/bg.pak",
    "Engine/Binaries/ThirdParty/CEF3/Win64/Resources/locales/bn.pak",
    "Engine/Binaries/ThirdParty/CEF3/Win64/Resources/locales/ca.pak",
    "Engine/Binaries/ThirdParty/CEF3/Win64/Resources/locales/cs.pak",
    "Engine/Binaries/ThirdParty/CEF3/Win64/Resources/locales/da.pak",
    "Engine/Binaries/ThirdParty/CEF3/Win64/Resources/locales/de.pak",
    "Engine/Binaries/ThirdParty/CEF3/Win64/Resources/locales/el.pak",
    "Engine/Binaries/ThirdParty/CEF3/Win64/Resources/locales/en-GB.pak",
    "Engine/Binaries/ThirdParty/CEF3/Win64/Resources/locales/en-US.pak",
    "Engine/Binaries/ThirdParty/CEF3/Win64/Resources/locales/es-419.pak",
    "Engine/Binaries/ThirdParty/CEF3/Win64/Resources/locales/es.pak",
    "Engine/Binaries/ThirdParty/CEF3/Win64/Resources/locales/et.pak",
    "Engine/Binaries/ThirdParty/CEF3/Win64/Resources/locales/fa.pak",
    "Engine/Binaries/ThirdParty/CEF3/Win64/Resources/locales/fi.pak",
    "Engine/Binaries/ThirdParty/CEF3/Win64/Resources/locales/fil.pak",
    "Engine/Binaries/ThirdParty/CEF3/Win64/Resources/locales/fr.pak",
    "Engine/Binaries/ThirdParty/CEF3/Win64/Resources/locales/gu.pak",
    "Engine/Binaries/ThirdParty/CEF3/Win64/Resources/locales/he.pak",
    "Engine/Binaries/ThirdParty/CEF3/Win64/Resources/locales/hi.pak",
    "Engine/Binaries/ThirdParty/CEF3/Win64/Resources/locales/hr.pak",
    "Engine/Binaries/ThirdParty/CEF3/Win64/Resources/locales/hu.pak",
    "Engine/Binaries/ThirdParty/CEF3/Win64/Resources/locales/id.pak",
    "Engine/Binaries/ThirdParty/CEF3/Win64/Resources/locales/it.pak",
    "Engine/Binaries/ThirdParty/CEF3/Win64/Resources/locales/ja.pak",
    "Engine/Binaries/ThirdParty/CEF3/Win64/Resources/locales/kn.pak",
    "Engine/Binaries/ThirdParty/CEF3/Win64/Resources/locales/ko.pak",
    "Engine/Binaries/ThirdParty/CEF3/Win64/Resources/locales/lt.pak",
    "Engine/Binaries/ThirdParty/CEF3/Win64/Resources/locales/lv.pak",
    "Engine/Binaries/ThirdParty/CEF3/Win64/Resources/locales/ml.pak",
    "Engine/Binaries/ThirdParty/CEF3/Win64/Resources/locales/mr.pak",
    "Engine/Binaries/ThirdParty/CEF3/Win64/Resources/locales/ms.pak",
    "Engine/Binaries/ThirdParty/CEF3/Win64/Resources/locales/nb.pak",
    "Engine/Binaries/ThirdParty/CEF3/Win64/Resources/locales/nl.pak",
    "Engine/Binaries/ThirdParty/CEF3/Win64/Resources/locales/pl.pak",
    "Engine/Binaries/ThirdParty/CEF3/Win64/Resources/locales/pt-BR.pak",
    "Engine/Binaries/ThirdParty/CEF3/Win64/Resources/locales/pt-PT.pak",
    "Engine/Binaries/ThirdParty/CEF3/Win64/Resources/locales/ro.pak",
    "Engine/Binaries/ThirdParty/CEF3/Win64/Resources/locales/ru.pak",
    "Engine/Binaries/ThirdParty/CEF3/Win64/Resources/locales/sk.pak",
    "Engine/Binaries/ThirdParty/CEF3/Win64/Resources/locales/sl.pak",
    "Engine/Binaries/ThirdParty/CEF3/Win64/Resources/locales/sr.pak",
    "Engine/Binaries/ThirdParty/CEF3/Win64/Resources/locales/sv.pak",
    "Engine/Binaries/ThirdParty/CEF3/Win64/Resources/locales/sw.pak",
    "Engine/Binaries/ThirdParty/CEF3/Win64/Resources/locales/ta.pak",
    "Engine/Binaries/ThirdParty/CEF3/Win64/Resources/locales/te.pak",
    "Engine/Binaries/ThirdParty/CEF3/Win64/Resources/locales/th.pak",
    "Engine/Binaries/ThirdParty/CEF3/Win64/Resources/locales/tr.pak",
    "Engine/Binaries/ThirdParty/CEF3/Win64/Resources/locales/uk.pak",
    "Engine/Binaries/ThirdParty/CEF3/Win64/Resources/locales/vi.pak",
    "Engine/Binaries/ThirdParty/CEF3/Win64/Resources/locales/zh-CN.pak",
    "Engine/Binaries/ThirdParty/CEF3/Win64/Resources/locales/zh-TW.pak",
    "Engine/Binaries/ThirdParty/CEF3/Win64/snapshot_blob.bin",
    "Engine/Binaries/ThirdParty/NVIDIA/GeForceNOW/Win64/GfnRuntimeSdk.dll",
    "Engine/Binaries/ThirdParty/NVIDIA/NVaftermath/Win64/GFSDK_Aftermath_Lib.x64.dll",
    "Engine/Binaries/ThirdParty/OpenXR/win64/openxr_loader.dll",
    "Engine/Binaries/ThirdParty/PhysX3/Win64/VS2015/APEX_Destructible_x64.dll",
    "Engine/Binaries/Win64/UnrealCEFSubProcess.exe",
    "Engine/Plugins/Marketplace/AwsGameLiftClient/Source/ThirdParty/AwsGameLiftClientLibrary/Lib/Win64/aws-c-auth.dll",
    "Engine/Plugins/Marketplace/AwsGameLiftClient/Source/ThirdParty/AwsGameLiftClientLibrary/Lib/Win64/aws-c-cal.dll",
    "Engine/Plugins/Marketplace/AwsGameLiftClient/Source/ThirdParty/AwsGameLiftClientLibrary/Lib/Win64/aws-c-common.dll",
    "Engine/Plugins/Marketplace/AwsGameLiftClient/Source/ThirdParty/AwsGameLiftClientLibrary/Lib/Win64/aws-c-compression.dll",
    "Engine/Plugins/Marketplace/AwsGameLiftClient/Source/ThirdParty/AwsGameLiftClientLibrary/Lib/Win64/aws-c-event-stream.dll",
    "Engine/Plugins/Marketplace/AwsGameLiftClient/Source/ThirdParty/AwsGameLiftClientLibrary/Lib/Win64/aws-c-http.dll",
    "Engine/Plugins/Marketplace/AwsGameLiftClient/Source/ThirdParty/AwsGameLiftClientLibrary/Lib/Win64/aws-c-io.dll",
    "Engine/Plugins/Marketplace/AwsGameLiftClient/Source/ThirdParty/AwsGameLiftClientLibrary/Lib/Win64/aws-c-mqtt.dll",
    "Engine/Plugins/Marketplace/AwsGameLiftClient/Source/ThirdParty/AwsGameLiftClientLibrary/Lib/Win64/aws-c-s3.dll",
    "Engine/Plugins/Marketplace/AwsGameLiftClient/Source/ThirdParty/AwsGameLiftClientLibrary/Lib/Win64/aws-c-sdkutils.dll",
    "Engine/Plugins/Marketplace/AwsGameLiftClient/Source/ThirdParty/AwsGameLiftClientLibrary/Lib/Win64/aws-checksums.dll",
    "Engine/Plugins/Marketplace/AwsGameLiftClient/Source/ThirdParty/AwsGameLiftClientLibrary/Lib/Win64/aws-cpp-sdk-core.dll",
    "Engine/Plugins/Marketplace/AwsGameLiftClient/Source/ThirdParty/AwsGameLiftClientLibrary/Lib/Win64/aws-cpp-sdk-gamelift.dll",
    "Engine/Plugins/Marketplace/AwsGameLiftClient/Source/ThirdParty/AwsGameLiftClientLibrary/Lib/Win64/aws-crt-cpp.dll",
    "Engine/Plugins/Marketplace/AwsGameLiftServer/Source/ThirdParty/AwsGameLiftServerLibrary/Lib/Win64/aws-cpp-sdk-gamelift-server.dll",
    "Engine/Plugins/Marketplace/AwsGameLiftServer/Source/ThirdParty/AwsGameLiftServerLibrary/Lib/Win64/libcrypto-1_1-x64.dll",
    "Engine/Plugins/Marketplace/AwsGameLiftServer/Source/ThirdParty/AwsGameLiftServerLibrary/Lib/Win64/libssl-1_1-x64.dll",
    "ProSoccerOnline/Binaries/Win64/dsound.dll",
    "ProSoccerOnline/Binaries/Win64/OpenImageDenoise.dll",
    "ProSoccerOnline/Binaries/Win64/steam_appid.txt",
    "ProSoccerOnline/Binaries/Win64/tbb12.dll",
};
static int game_running(void);
/* a link on the way from the game folder to the file (1 = yes, or too long a path) */
static int gone_link(const wchar_t *fp) {
    wchar_t d[MAX_PATH * 2]; size_t at = wcslen(g_game) + 1; if (wcslen(fp) >= MAX_PATH * 2) return 1;
    wcscpy(d, fp);
    for (wchar_t *c = d + at; *c; c++) if (*c == L'\\') { *c = 0; DWORD a = GetFileAttributesW(d); *c = L'\\'; if (a == INVALID_FILE_ATTRIBUTES) return 0; if (a & FILE_ATTRIBUTE_REPARSE_POINT) return 1; }
    return 0;
}
static void drop_gone(void) {
    int whole = 0, out = 0, left = 0; LONGLONG sum = 0;
    if (!g_signed || !g_game[0] || game_running()) return;
    for (int i = 0; i < g_nfiles; i++) whole |= !_stricmp(g_files[i].p, "ProSoccerOnline/Binaries/Win64/ProSoccerOnline-Win64-Shipping.exe") && !g_files[i].need;
    for (int k = 0; k < (int)(sizeof GONE / sizeof *GONE) && whole; k++) {
        int listed = 0; wchar_t fp[MAX_PATH * 2]; LONGLONG s = 0, mt; size_t top = wcslen(g_game);
        for (int i = 0; i < g_nfiles && !listed; i++) listed = !_stricmp(g_files[i].p, GONE[k]);
        if (listed) continue;
        path_of(GONE[k], fp); if (gone_link(fp)) continue;
        DWORD a = GetFileAttributesW(fp);
        if (a != INVALID_FILE_ATTRIBUTES) {
            if (a & FILE_ATTRIBUTE_DIRECTORY) continue;
            file_info(fp, &s, &mt); if (a & FILE_ATTRIBUTE_READONLY) SetFileAttributesW(fp, FILE_ATTRIBUTE_NORMAL);
            if (!DeleteFileW(fp)) { left++; continue; }
            out++; sum += s; }
        for (wchar_t *c; (c = wcsrchr(fp, L'\\')) && (size_t)(c - fp) > top; ) { *c = 0; if (!RemoveDirectoryW(fp) && GetLastError() != ERROR_FILE_NOT_FOUND && GetLastError() != ERROR_PATH_NOT_FOUND) break; }   /* (only empty ones) */
    }
    if (out || left) llog("files that left the game: %d removed (%lld MB), %d couldn't be removed", out, sum >> 20, left);
}
