// Leaf: ?WordWrap_FindNextLineA@@YIPBDPBDIPAPBD@Z
// Original GetWidthW and wordwrap.obj static storage are identified in the FableWin and Ego_r PDBs.
extern "C" __declspec(dllimport) int __stdcall MultiByteToWideChar(unsigned, unsigned long, const char*, int, wchar_t*, int);
extern "C" __declspec(dllimport) unsigned long __stdcall GetLastError();
extern "C" __declspec(dllimport) char* __stdcall CharNextExA(unsigned short, const char*, unsigned long);
extern unsigned (__fastcall* GetWidthW)(wchar_t);
extern unsigned g_uCP;
extern unsigned g_uOption;
extern int g_bIsNT;
extern wchar_t g_szUniErrChar[];
extern char g_szMBErrChar[];
const wchar_t* __fastcall WordWrap_FindNextLineW(const wchar_t*, unsigned, const wchar_t**);
const char* __fastcall WordWrap_FindNextLineA(const char* text, unsigned int maxWidth, const char** lineEnd)
{
    static wchar_t szTemp[0x2000];
    if (GetWidthW == 0 || text == 0 || *text == 0) {
        *lineEnd = 0;
        return 0;
    }
    int truncated = 0;
    int ret = MultiByteToWideChar(g_uCP, 0, text, -1, szTemp, 0x2000);
    if (!ret) {
        if (GetLastError() != 122) {
            *lineEnd = 0;
            return ret ? text : 0;
        }
        truncated = 1;
    }
    szTemp[0x1FFF] = 0;
    if (!(g_uOption & 2) && g_bIsNT == 0 && g_szUniErrChar[0] != 0) {
        const char* source = text;
        for (int i = 0; szTemp[i] != 0; ++i) {
            if (szTemp[i] == g_szUniErrChar[0] &&
                (source[0] != g_szMBErrChar[0] ||
                 (g_szMBErrChar[1] != 0 &&
                  (source[1] != g_szMBErrChar[1] || g_szMBErrChar[2] != 0))))
                szTemp[i] = g_uCP == 1252 ? 0x003F : 0x4E9E;
            source = CharNextExA((unsigned short)g_uCP, source, 0);
        }
    }
    const wchar_t* lineEndWide = 0;
    const wchar_t* nextLineWide = WordWrap_FindNextLineW(szTemp, maxWidth, &lineEndWide);
    const char* nextLine = 0;
    if (nextLineWide != 0 || truncated) {
        if (nextLineWide == 0)
            nextLineWide = &szTemp[0x1FFF];
        int count = (int)(nextLineWide - szTemp);
        nextLine = text;
        for (; count != 0; --count)
            nextLine = CharNextExA((unsigned short)g_uCP, nextLine, 0);
    }
    if (lineEndWide != 0) {
        int count = (int)(lineEndWide - szTemp);
        *lineEnd = text;
        for (; count != 0; --count)
            *lineEnd = CharNextExA((unsigned short)g_uCP, *lineEnd, 0);
    }
    return nextLine;
}
