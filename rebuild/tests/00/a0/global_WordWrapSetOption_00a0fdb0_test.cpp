#ifdef _MSC_VER
typedef __wchar_t WordWrapWideChar;
#else
typedef unsigned short WordWrapWideChar;
#endif
// Behaviour test for 0x00A0FDB0 WordWrap_SetOption: stores code page/options, records whether the OS is NT, and caches the code page's default character (wide and narrow).
#include <cstdio>
#include <cstring>
#if !defined(_MSC_VER)
#define __fastcall
#endif

struct _OSVERSIONINFOA {
    unsigned long dwOSVersionInfoSize;
    unsigned long dwMajorVersion;
    unsigned long dwMinorVersion;
    unsigned long dwBuildNumber;
    unsigned long dwPlatformId;
    char          szCSDVersion[128];
};
struct _cpinfoexA {
    unsigned int   MaxCharSize;
    unsigned char  DefaultChar[2];
    unsigned char  LeadByte[12];
    unsigned short UnicodeDefaultChar;
    unsigned int   CodePage;
    char           CodePageName[260];
};
static unsigned long g_platform = 2;
static int g_cpOk = 1;
static int g_sizeSeen = 0;
static int Stub_GetVersionExA(_OSVERSIONINFOA* info) { g_sizeSeen = (int)info->dwOSVersionInfoSize; info->dwPlatformId = g_platform; return 1; }
static int Stub_GetCPInfoExA(unsigned int codePage, unsigned long flags, _cpinfoexA* info)
{
    if (!g_cpOk || flags != 0) return 0;
    info->UnicodeDefaultChar = (unsigned short)(codePage == 1252 ? '?' : 0x30FB);
    return 1;
}
static int Stub_WideCharToMultiByte(unsigned int codePage, unsigned long flags, const WordWrapWideChar* wide, int wideCount,
                                    char* multi, int multiSize, const char* defaultChar, int* usedDefault)
{
    if (flags != 0 || wideCount != -1 || multiSize != 3 || defaultChar != 0) return 0;
    *usedDefault = 0;
    multi[0] = (char)(wide[0] < 0x80 ? wide[0] : (codePage == 932 ? 'K' : '?'));
    multi[1] = 0;
    return 2;
}

unsigned int   g_uCP = 0;
unsigned int  g_uOption = 0;
int            g_bIsNT = 0;
WordWrapWideChar g_szUniErrChar[2];
char           g_szMBErrChar[3];

void __fastcall WordWrap_SetOption(unsigned int codePage, unsigned int options)
{
    int usedDefault;
    _OSVERSIONINFOA version;
    _cpinfoexA codePageInfo;

    g_uCP = codePage;
    g_uOption = options;
    version.dwOSVersionInfoSize = sizeof(version);
    Stub_GetVersionExA(&version);
    g_bIsNT = version.dwPlatformId == 2;
    if (!Stub_GetCPInfoExA(g_uCP, 0, &codePageInfo))
        codePageInfo.UnicodeDefaultChar = 0;
    g_szUniErrChar[0] = codePageInfo.UnicodeDefaultChar;
    g_szUniErrChar[1] = 0;
    g_szMBErrChar[0] = g_szMBErrChar[1] = g_szMBErrChar[2] = 0;
    Stub_WideCharToMultiByte(g_uCP, 0, g_szUniErrChar, -1, g_szMBErrChar, 3, 0, &usedDefault);
}

int main()
{
    WordWrap_SetOption(1252, 1);
    if (g_uCP != 1252 || g_uOption != 1 || g_bIsNT != 1 || g_sizeSeen != (int)sizeof(_OSVERSIONINFOA)
        || g_szUniErrChar[0] != '?' || g_szUniErrChar[1] != 0 || std::strcmp(g_szMBErrChar, "?") != 0)
        { std::printf("00a0fdb0_TEST FAIL\n"); return 1; }
    g_platform = 1;
    WordWrap_SetOption(932, 0);
    if (g_uCP != 932 || g_uOption != 0 || g_bIsNT != 0
        || g_szUniErrChar[0] != 0x30FB || std::strcmp(g_szMBErrChar, "K") != 0)
        { std::printf("00a0fdb0_TEST FAIL\n"); return 1; }
    g_cpOk = 0;
    WordWrap_SetOption(65001, 3);
    if (g_szUniErrChar[0] != 0 || g_szMBErrChar[0] != 0 || g_uOption != 3)
        { std::printf("00a0fdb0_TEST FAIL\n"); return 1; }
    std::printf("00a0fdb0_TEST PASS\n");
    return 0;
}