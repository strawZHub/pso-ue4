/* EU connection check. Public builds only contact the two official HTTPS
   services. The check is optional, never blocks the UI and cannot start a game. */
static volatile LONG eu_busy;
static const wchar_t *eu_site;

static int eu_target(const char *text, struct sockaddr_in *dest, char ticket[49]) {
    char host[16], extra; unsigned a,b,c,d;
    if (sscanf(text, "E50 %15[0-9.] %48[0-9a-f]%c", host, ticket, &extra)!=2 ||
        strlen(ticket)!=48 || sscanf(host,"%u.%u.%u.%u%c",&a,&b,&c,&d,&extra)!=4 ||
        a==0 || a>=224 || a==127 || a==10 || b>255 || c>255 || d>255 ||
        (a==169 && b==254) || (a==172 && b>=16 && b<32) || (a==192 && b==168) ||
        (a==100 && b>=64 && b<128)) return 0;
    memset(dest,0,sizeof(*dest)); dest->sin_family=AF_INET; dest->sin_port=htons(7818);
    dest->sin_addr.s_addr=htonl((a<<24)|(b<<16)|(c<<8)|d);
    return 1;
}
static int eu_fetch(const wchar_t *site, char text[96]) {
    HINTERNET c=WinHttpConnect(g_ses,site,443,0);
    if (!c) return 0;
    HINTERNET r=WinHttpOpenRequest(c,L"GET",L"/launcher/eu-check",NULL,NULL,NULL,WINHTTP_FLAG_SECURE|WINHTTP_FLAG_REFRESH);
    int ok=0;
    if (r) {
        DWORD off=WINHTTP_DISABLE_REDIRECTS;
        if (WinHttpSetOption(r,WINHTTP_OPTION_DISABLE_FEATURE,&off,sizeof off) &&
            WinHttpSetTimeouts(r,3500,3500,3500,3500) &&
            WinHttpSendRequest(r,L"X-PSO-Check: 50",(DWORD)-1L,NULL,0,0,0) &&
            WinHttpReceiveResponse(r,NULL) && status_code(r)==200) {
            DWORD n=0,got=0;
            while (n<95 && WinHttpReadData(r,text+n,95-n,&got)) {
                if (!got) { text[n]=0; ok=n>0 && !memchr(text,0,n); break; }
                n+=got;
            }
        }
        WinHttpCloseHandle(r);
    }
    WinHttpCloseHandle(c);
    return ok;
}
static int eu_exchange(const struct sockaddr_in *dest,const char *ticket) {
    WSADATA w; if(WSAStartup(MAKEWORD(2,2),&w)) return 0;
    SOCKET s=socket(AF_INET,SOCK_DGRAM,IPPROTO_UDP);
    int ok=0;
    if(s!=INVALID_SOCKET) {
        DWORD to=1250;
        if(setsockopt(s,SOL_SOCKET,SO_RCVTIMEO,(const char*)&to,sizeof to)==0 &&
           connect(s,(const struct sockaddr*)dest,sizeof(*dest))==0) {
            for(int i=0;i<4 && !ok && g_monitoring;i++) {
                char tx[104],rx[96];
                int n=snprintf(tx,sizeof(tx),"K50 %s",ticket);
                if(send(s,tx,n,0)!=n) break;
                int got=recv(s,rx,sizeof(rx),0);
                if(got!=36 || memcmp(rx,"C50 ",4) || !is_hex(rx+4,32)) continue;
                n=snprintf(tx,sizeof(tx),"V50 %s %.32s",ticket,rx+4);
                if(send(s,tx,n,0)!=n) break;
                got=recv(s,rx,sizeof(rx),0);
                ok=got==3 && !memcmp(rx,"A50",3);
            }
        }
        closesocket(s);
    }
    WSACleanup(); return ok;
}
static volatile LONG eu_delay;
static DWORD WINAPI eu_worker(LPVOID unused) {
    (void)unused;
    struct sockaddr_in dest; char text[96],ticket[49]; LONG wait=20;
    if (g_monitoring && eu_fetch(eu_site,text) && eu_target(text,&dest,ticket)) {
        int ok=eu_exchange(&dest,ticket);
        llog("EU connection check: %s",ok?"address verified":"no answer");
        wait=ok?200:40;
    } else if(g_monitoring) {
        static int reported;
        if(!reported) llog("EU connection check: waiting for game login or service");
        reported=1;
    }
    InterlockedExchange(&eu_delay,wait);
    InterlockedExchange(&eu_busy,0);
    return 0;
}
static void eu_tick(void) {
    if(!eu_site || eu_busy || InterlockedDecrement(&eu_delay)>0) return;
    if(InterlockedCompareExchange(&eu_busy,1,0)) return;
    HANDLE h=CreateThread(NULL,0,eu_worker,NULL,0,NULL);
    if(h) CloseHandle(h); else InterlockedExchange(&eu_busy,0);
}
