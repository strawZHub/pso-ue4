/* The signed 1.6.4 list now delivers Phoenix directly into the player-selected folder. */
#define PH_PAK "ProSoccerOnline/Content/Paks/ProSoccerOnline-WindowsNoEditor.pak"
#define PH_SHIP "ProSoccerOnline/Binaries/Win64/ProSoccerOnline-Win64-Shipping.exe"
#define PH_ADDON "ProSoccerOnline/Binaries/Win64/dsound.dll"
/* Both packaged entry points target PH_SHIP. Phoenix.exe bakes in -dx12.
   For DX11 use the signed list's neutral UE4 bootstrap and pass the same
   Phoenix options explicitly. Never pass both RHI switches to Unreal. */
#define PH_CMD_CAP (MAX_PATH*2+128)
static wchar_t *ph_command(int phoenix,int dx11,const wchar_t *exe,wchar_t cmd[PH_CMD_CAP]) {
    if(!phoenix || !dx11)return NULL;
    swprintf(cmd,PH_CMD_CAP,L"\"%ls\" -PhoenixMatchUI -dx11 -PhoenixRoster",exe);
    return cmd;
}
static const wchar_t *client_path(int phoenix,int dx11,wchar_t exe[MAX_PATH*2]) {
    if (ph_blocked(phoenix)) {exe[0]=0;return NULL;}
    swprintf(exe,MAX_PATH*2,L"%ls\\%ls",g_game,phoenix && !dx11?L"Phoenix.exe":L"ProSoccerOnline.exe");
    return g_game;
}
static const FileEnt *ph_entry(const char *name) {
    const FileEnt *e=NULL;
    if(!g_signed)return NULL;
    for(int i=0;i<g_nfiles;i++)if(!_stricmp(g_files[i].p,name)){
        if(e || g_files[i].s<=0 || strlen(g_files[i].h2)!=64)return NULL;
        e=&g_files[i];
    }
    return e;
}
static const wchar_t *ph_prepare(int dx11) {
    const char *required[]={"Phoenix.exe",PH_SHIP,PH_ADDON,PH_PAK,"ProSoccerOnline.exe"};
    for(int i=0;i<(dx11 ? 5 : 4);i++){
        const FileEnt *e=ph_entry(required[i]);
        if(!e)return L"Phoenix needs the current signed game update. Check for updates and try again.";
        wchar_t path[MAX_PATH*2];LONGLONG size,mt;char h[65];
        path_of(e->p,path);
        // The updater checks the large PAK using its normal verified download and repair path.
        if(!file_info(path,&size,&mt) || size!=e->s || (i!=3 && (!sha256_file(path,h,0)||strcmp(h,e->h2))))
            return L"Phoenix files are missing or have changed. Repair the game and try again.";
    }
    if(ac_probe(ac_entry()))return L"Repair the game to restore the current verified psoac.dll.";
    return NULL;
}

/* Runs on the existing updater thread with g_gamecs held. No disk work in the render loop. */
static const wchar_t *ph_problem;
static void queue_client(volatile LONG *request) {
    if (!*request || InterlockedCompareExchange(&ph_busy,1,0)) return;
    if (!InterlockedExchange(request,0)) { InterlockedExchange(&ph_busy,0); return; }
    int edition=g_ph;
    // Carry the verified renderer choice with this launch even if Settings changes.
    int dx11=edition && InterlockedCompareExchange(&g_dx11,0,0);
    if (ph_blocked(edition)) { InterlockedExchange(&ph_busy,0); return; }
    const wchar_t *err=NULL;
    if (edition) {
        set_status(ST_CHECKING,L"Checking Phoenix...");
        err=ph_prepare(dx11);
        set_status(ST_READY,L"Up to date \x2022 version %d",g_version);
    }
    ph_problem=err;
    InterlockedExchange(&ph_busy,2);
    if (!PostMessageW(g_wnd,WM_PLAY_NOW,edition,dx11)) InterlockedExchange(&ph_busy,0);
}

#define TEAM_KIT_PATH 1024
static const wchar_t *const team_kit_files[]={
    L"PSO_CustomTeam.sav",L"PSO_UserTeam.sav",L"PSO_TeamLibrary_Selected.sav",
    L"PSO_TeamLibrary_01.sav",L"PSO_TeamLibrary_02.sav",L"PSO_TeamLibrary_03.sav",
    L"PSO_TeamLibrary_04.sav",L"PSO_TeamLibrary_05.sav",
    L"PSO_TeamLibrary_01_Undo.sav",L"PSO_TeamLibrary_02_Undo.sav",L"PSO_TeamLibrary_03_Undo.sav",
    L"PSO_TeamLibrary_04_Undo.sav",L"PSO_TeamLibrary_05_Undo.sav"
};
#define TEAM_FILE_COUNT (sizeof(team_kit_files)/sizeof(team_kit_files[0]))
static int team_dir(const wchar_t *path){
    DWORD a=GetFileAttributesW(path);
    if(a==INVALID_FILE_ATTRIBUTES){
        if(GetLastError()!=ERROR_FILE_NOT_FOUND || !CreateDirectoryW(path,NULL))return 0;
        a=GetFileAttributesW(path);
    }
    return a!=INVALID_FILE_ATTRIBUTES && (a&FILE_ATTRIBUTE_DIRECTORY) && !(a&FILE_ATTRIBUTE_REPARSE_POINT);
}
static int team_kit_reset(const wchar_t *saved){
    wchar_t folder[TEAM_KIT_PATH],path[TEAM_KIT_PATH],marker[TEAM_KIT_PATH],lock[TEAM_KIT_PATH];
    if(!saved||!*saved||wcslen(saved)>TEAM_KIT_PATH-90)return 0;
    swprintf(folder,TEAM_KIT_PATH,L"%ls\\SaveGames",saved);
    swprintf(marker,TEAM_KIT_PATH,L"%ls\\TeamKitReset-v1.done",saved);
    swprintf(lock,TEAM_KIT_PATH,L"%ls\\TeamKitReset-v1.lock",saved);
    if(!team_dir(saved)||!team_dir(folder))return 0;
    DWORD attr=GetFileAttributesW(marker);
    if(attr!=INVALID_FILE_ATTRIBUTES)return !(attr&(FILE_ATTRIBUTE_DIRECTORY|FILE_ATTRIBUTE_REPARSE_POINT));
    if(GetLastError()!=ERROR_FILE_NOT_FOUND)return 0;
    HANDLE barrier=CreateFileW(lock,GENERIC_WRITE|DELETE,0,NULL,CREATE_NEW,
        FILE_ATTRIBUTE_TEMPORARY|FILE_FLAG_DELETE_ON_CLOSE|FILE_FLAG_OPEN_REPARSE_POINT,NULL);
    if(barrier==INVALID_HANDLE_VALUE)return 0;
    HANDLE files[TEAM_FILE_COUNT]={0};
    int ok=1;
    if(GetFileAttributesW(marker)!=INVALID_FILE_ATTRIBUTES){CloseHandle(barrier);return 1;}
    /* No wildcards. Acquire all existing files before changing any of them. */
    for(unsigned i=0;i<TEAM_FILE_COUNT;i++){
        swprintf(path,TEAM_KIT_PATH,L"%ls\\%ls",folder,team_kit_files[i]);
        HANDLE f=CreateFileW(path,DELETE|FILE_READ_ATTRIBUTES,0,NULL,OPEN_EXISTING,FILE_FLAG_OPEN_REPARSE_POINT,NULL);
        if(f==INVALID_HANDLE_VALUE){if(GetLastError()==ERROR_FILE_NOT_FOUND)continue;ok=0;break;}
        files[i]=f;
        BY_HANDLE_FILE_INFORMATION info;
        if(!GetFileInformationByHandle(f,&info)||info.nNumberOfLinks!=1 ||
           (info.dwFileAttributes&(FILE_ATTRIBUTE_REPARSE_POINT|FILE_ATTRIBUTE_DIRECTORY|FILE_ATTRIBUTE_READONLY))){ok=0;break;}
    }
    if(ok){
        FILE_DISPOSITION_INFO disp={TRUE};
        for(unsigned i=0;i<TEAM_FILE_COUNT;i++)if(files[i]&&!SetFileInformationByHandle(files[i],FileDispositionInfo,&disp,sizeof(disp))){ok=0;break;}
        if(!ok){
            disp.DeleteFile=FALSE;
            for(unsigned i=0;i<TEAM_FILE_COUNT;i++)if(files[i])SetFileInformationByHandle(files[i],FileDispositionInfo,&disp,sizeof(disp));
        }
    }
    for(unsigned i=0;i<TEAM_FILE_COUNT;i++)if(files[i])CloseHandle(files[i]);
    if(ok){
        HANDLE m=CreateFileW(marker,GENERIC_WRITE,0,NULL,CREATE_NEW,FILE_ATTRIBUTE_NORMAL|FILE_FLAG_WRITE_THROUGH,NULL);
        if(m==INVALID_HANDLE_VALUE)ok=0;else CloseHandle(m);
    }
    CloseHandle(barrier);
    return ok;
}
static int team_kit_before_play(const wchar_t *dir){
    wchar_t base[TEAM_KIT_PATH],profile[TEAM_KIT_PATH],saved[TEAM_KIT_PATH];
    if(!dir||!*dir||wcslen(dir)>TEAM_KIT_PATH-110)return 0;
    DWORD n=GetEnvironmentVariableW(L"LOCALAPPDATA",base,TEAM_KIT_PATH);
    if(!n||n>=TEAM_KIT_PATH-140||base[1]!=L':'||base[2]!=L'\\')return 0;
    swprintf(profile,TEAM_KIT_PATH,L"%ls\\ProSoccerOnline",base);
    swprintf(saved,TEAM_KIT_PATH,L"%ls\\Saved",profile);
    swprintf(base,TEAM_KIT_PATH,L"%ls\\TeamKitReset-v1.done",saved);
    DWORD a=GetFileAttributesW(base);
    if(a!=INVALID_FILE_ATTRIBUTES)return !(a&(FILE_ATTRIBUTE_DIRECTORY|FILE_ATTRIBUTE_REPARSE_POINT));
    if(GetLastError()!=ERROR_FILE_NOT_FOUND)return 0;
    return team_dir(profile)&&team_kit_reset(saved);
}

