/* SafeAdmin62 (December 22, 2026). Other programs on the PC can write into the folder the launcher lies in. So:
   1. no DLL is taken from there, only from Windows' System32 (before: a DLL put beside the launcher was loaded),
   2. the launcher never starts itself as administrator any more (before: the DNS fix did, and such a DLL got administrator rights that way). */

/* the DLLs Windows loads before any line of ours runs: only from System32. Windows reads this from the finished exe (Windows 10 1607 and newer) */
__attribute__((used)) const IMAGE_LOAD_CONFIG_DIRECTORY64 _load_config_used = { .Size = sizeof(IMAGE_LOAD_CONFIG_DIRECTORY64), .DependentLoadFlags = LOAD_LIBRARY_SEARCH_SYSTEM32 };
/* and everything Windows loads for us later. Files named with their full path (Steam's, the graphics card's) still work, and the game we start keeps its own rules */
static void safe_dlls(void) {
    BOOL (WINAPI *set)(DWORD) = (void *)GetProcAddress(GetModuleHandleW(L"kernel32.dll"), "SetDefaultDllDirectories");
    if (set) set(LOAD_LIBRARY_SEARCH_SYSTEM32);
}

/* build 40: this PC's DNS can't find the server. The launcher gets around it by itself (dns_fix) but the game can't, so the player is asked whether the
   launcher may set this PC's DNS to Cloudflare's 1.1.1.1. On Yes Windows' own cmd, netsh and ipconfig from System32 do it, after Windows' own permission question.
   The command is fixed text plus the number of the adapter. No file is read, and "/d" keeps the player's cmd settings (AutoRun) out. Not PowerShell: it would
   load modules and a .NET helper from places any program can set. */
#ifndef DNS_START                                                /* (the test prints the command here instead of running it) */
#define DNS_START ShellExecuteExW
#endif
static DWORD dns_adapter(int *has6) {                            /* the number of the adapter the way to 1.1.1.1 goes through, 0 = none */
    HMODULE ip = LoadLibraryExW(L"iphlpapi.dll", NULL, LOAD_LIBRARY_SEARCH_SYSTEM32); DWORD idx = 0, idx6 = 0;
    DWORD (WINAPI *best)(DWORD, DWORD *) = ip ? (void *)GetProcAddress(ip, "GetBestInterface") : NULL;
    DWORD (WINAPI *best6)(void *, DWORD *) = ip ? (void *)GetProcAddress(ip, "GetBestInterfaceEx") : NULL;
    struct { short fam; unsigned short port; ULONG flow; unsigned char a[16]; ULONG scope; } v6 = { 23, 0, 0, { 0x26, 0x06, 0x47, 0x00, 0x47, 0x00, 0, 0, 0, 0, 0, 0, 0, 0, 0x11, 0x11 }, 0 };   /* 2606:4700:4700::1111 */
    if (!best || best(0x01010101, &idx)) return 0;
    *has6 = best6 && !best6(&v6, &idx6) && idx6 == idx;          /* it has IPv6 too: Windows asks an IPv6 DNS first, so that one is set as well */
    return idx;
}
static int dns_command(DWORD idx, int has6, wchar_t dir[MAX_PATH], wchar_t exe[MAX_PATH], wchar_t args[2000]) {
    wchar_t v6[700] = L""; UINT n = GetSystemDirectoryW(dir, MAX_PATH);
    if (!idx || !n || n > 100 || dir[1] != L':' || wcspbrk(dir, L"\"%^&|<>!()")) return 0;
    swprintf(exe, MAX_PATH, L"%ls\\cmd.exe", dir);
    if (has6) swprintf(v6, 700, L" & \"%ls\\netsh.exe\" interface ipv6 set dnsservers name=%lu source=static address=2606:4700:4700::1111 validate=no"
                                L" & \"%ls\\netsh.exe\" interface ipv6 add dnsservers name=%lu address=2606:4700:4700::1001 index=2 validate=no", dir, idx, dir, idx);
    /* the first one decides (cmd answers with its code), the rest as far as it goes */
    return swprintf(args, 2000, L"/d /e:on /v:off /s /c \"\"%ls\\netsh.exe\" interface ipv4 set dnsservers name=%lu source=static address=1.1.1.1 validate=no"
                                L" && (\"%ls\\netsh.exe\" interface ipv4 add dnsservers name=%lu address=1.0.0.1 index=2 validate=no%ls & \"%ls\\ipconfig.exe\" /flushdns & exit 0)\"",
                    dir, idx, dir, idx, v6, dir) > 0;
}
static DWORD dns_set(void) {                                     /* 0 = done, 1223 = Windows' permission question was not accepted, else what went wrong */
    wchar_t dir[MAX_PATH], exe[MAX_PATH], args[2000]; SHELLEXECUTEINFOW se; DWORD ec = 4; int has6 = 0; DWORD idx = dns_adapter(&has6);
    if (!idx) return 3;
    if (!dns_command(idx, has6, dir, exe, args)) return 2;
    memset(&se, 0, sizeof se); se.cbSize = sizeof se; se.fMask = SEE_MASK_NOCLOSEPROCESS | SEE_MASK_NOASYNC; se.hwnd = g_wnd; se.lpVerb = L"runas";
    se.lpFile = exe; se.lpParameters = args; se.lpDirectory = dir; se.nShow = SW_HIDE;
    if (!DNS_START(&se) || !se.hProcess) return ERROR_CANCELLED;
    WaitForSingleObject(se.hProcess, 60000); GetExitCodeProcess(se.hProcess, &ec); CloseHandle(se.hProcess);
    return ec;
}
