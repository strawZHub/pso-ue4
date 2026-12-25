/* Windows refused to start the game although every file passed the check: say what Windows said and what helps.
   Never tells a player to turn protection off. */
static const wchar_t *se_advice(DWORD e) {
#define SE(en, tr) return g_lang ? tr : en
    switch (e) {
    case ERROR_ELEVATION_REQUIRED:
        SE(L"\"Run as administrator\" is turned on for this file. Right-click it in the game folder, choose Properties > Compatibility and untick \"Run this program as an administrator\". Then press Play again.",
           L"Bu dosya için \"Yönetici olarak çalıştır\" açık. Oyun klasöründe dosyaya sağ tıkla, Özellikler > Uyumluluk bölümünde \"Bu programı yönetici olarak çalıştır\" işaretini kaldır. Sonra tekrar Oyna'ya bas.");
    case ERROR_VIRUS_INFECTED: case ERROR_VIRUS_DELETED:
        SE(L"Your antivirus blocked it. Open its protection history, take a picture of the entry and send it to us on Discord.",
           L"Antivirüsün dosyayı engelledi. Koruma geçmişini aç, kaydın ekran görüntüsünü al ve Discord'da bize gönder.");
    case 4551: case ERROR_ACCESS_DISABLED_BY_POLICY:      /* 4551 = ERROR_SYSTEM_INTEGRITY_POLICY_VIOLATION: Smart App Control */
        SE(L"Smart App Control or another rule on this PC blocked it. Repair can't fix this. Send a picture of this message to us on Discord.",
           L"Akıllı Uygulama Denetimi veya bu bilgisayardaki başka bir kural dosyayı engelledi. Onarım bunu düzeltemez. Bu mesajın ekran görüntüsünü Discord'da bize gönder.");
    case ERROR_ACCESS_DENIED:
        SE(L"Usually an antivirus is blocking it, or your Windows account may not open the game folder. Check your antivirus' protection history first.",
           L"Genellikle bir antivirüs engelliyordur ya da Windows hesabının oyun klasörünü açma izni yoktur. Önce antivirüsünün koruma geçmişine bak.");
    case ERROR_SHARING_VIOLATION: case ERROR_LOCK_VIOLATION:
        SE(L"Another program is using this file, often an antivirus scan. Wait a minute and press Play again.",
           L"Başka bir program bu dosyayı kullanıyor, çoğu zaman bir antivirüs taraması. Bir dakika bekle ve tekrar Oyna'ya bas.");
    case ERROR_FILE_NOT_FOUND: case ERROR_PATH_NOT_FOUND:
        SE(L"The file disappeared after it was checked. Look in your antivirus' protection history, then use Repair in Settings.",
           L"Dosya kontrol edildikten sonra kayboldu. Antivirüsünün koruma geçmişine bak, sonra Ayarlar'da Onar'ı kullan.");
    case ERROR_BAD_EXE_FORMAT: case ERROR_EXE_MACHINE_TYPE_MISMATCH:
        SE(L"Phoenix needs 64-bit Windows. If you have that, use Repair in Settings.",
           L"Phoenix için 64 bit Windows gerekir. Windows'un 64 bit ise Ayarlar'da Onar'ı kullan.");
    case ERROR_DIRECTORY: case ERROR_FILENAME_EXCED_RANGE:
        SE(L"Windows can't use the game folder's path. Move the game to a short one, for example C:\\Games\\Phoenix, and choose it in the launcher.",
           L"Windows oyun klasörünün yolunu kullanamıyor. Oyunu kısa bir yola taşı, örneğin C:\\Games\\Phoenix, ve başlatıcıda onu seç.");
    case ERROR_NOT_ENOUGH_MEMORY: case ERROR_OUTOFMEMORY: case ERROR_COMMITMENT_LIMIT: case ERROR_NO_SYSTEM_RESOURCES:
        SE(L"Windows is out of memory. Close other programs or restart the PC, then press Play again.",
           L"Windows'un belleği doldu. Diğer programları kapat ya da bilgisayarı yeniden başlat, sonra tekrar Oyna'ya bas.");
    }
    SE(L"Send a picture of this message to us on Discord.", L"Bu mesajın ekran görüntüsünü Discord'da bize gönder.");
#undef SE
}
static void se_text(wchar_t *out, int cap, DWORD e, const wchar_t *exe) {
    const wchar_t *file = wcsrchr(exe, L'\\'); file = file ? file + 1 : exe;
    wchar_t win[400] = L"";
    DWORD n = FormatMessageW(FORMAT_MESSAGE_FROM_SYSTEM | FORMAT_MESSAGE_IGNORE_INSERTS, NULL, e, 0, win, 400, NULL);
    while (n && (win[n - 1] == L'\r' || win[n - 1] == L'\n' || win[n - 1] == L' ')) win[--n] = 0;
    if (!n || wcsstr(win, L"%1")) win[0] = 0;               /* a sentence with a hole in it helps nobody */
    _snwprintf(out, cap - 1, g_lang ? L"Windows %ls dosyasını başlatmadı (hata %lu).%ls%ls\n\n%ls" : L"Windows did not start %ls (error %lu).%ls%ls\n\n%ls",
               file, e, win[0] ? L"\n" : L"", win, se_advice(e));
    out[cap - 1] = 0;
}
static void start_failed(DWORD e, const wchar_t *exe, int dx11) {
    wchar_t msg[1200];
    llog("launcher build %d: Windows did not start the game (DX%d, error %lu)", PSO_BUILD, dx11 ? 11 : 12, e);
    se_text(msg, 1200, e, exe);
    MessageBoxW(g_wnd, msg, L"PSO Phoenix", MB_ICONERROR);
}
