// Behaviour test for 0x00CB2440: the body verbatim from the row, ImmGetCompositionStringA / MultiByteToWideChar stubbed.
// Checks GCS_COMPSTR / GCS_RESULTSTR widening (byte count of the wide string without its terminator), the empty case,
// GCS_CURSORPOS halving, GCS_COMPATTR collapsing one attribute per character with a DBCS lead byte, the COMPSTR -> RESULTSTR
// fallback for the attribute reference, the zero return when both are empty, and an unknown index passing through.
#include <stdio.h>
#include <string.h>
typedef unsigned char BYTE;
typedef void* HIMC;
#define GCS_COMPATTR   0x0010
#define GCS_CURSORPOS  0x0080
#define GCS_COMPSTR    0x0008
#define GCS_RESULTSTR  0x0800
static int g_fail = 0;
#define CHECK(c) do { if (!(c)) { g_fail++; printf("FAIL line %d: %s\n", __LINE__, #c); } } while (0)
static BYTE LeadByteTable[256];
static unsigned int g_uCodePage = 932;
static const char* g_comp = ""; static const char* g_result = ""; static const char* g_attr = ""; static long g_cursor = 0;
static int g_calls = 0;
static long ImmGetCompositionStringA(HIMC, unsigned long idx, void* buf, unsigned long len)
{
    ++g_calls;
    const char* s = 0;
    if (idx == GCS_COMPSTR) s = g_comp; else if (idx == GCS_RESULTSTR) s = g_result; else if (idx == GCS_COMPATTR) s = g_attr;
    else if (idx == GCS_CURSORPOS) return g_cursor; else return 7;
    unsigned long n = (unsigned long)strlen(s); if (n > len) n = len; memcpy(buf, s, n); return (long)n;
}
static int MultiByteToWideChar(unsigned int cp, unsigned long, const char* src, int cb, unsigned short* dst, int cch)
{
    if (cp != 932 || cb != -1) return 0;
    int n = 0;  // one wide char per character (a lead byte takes its trail byte), plus the terminator
    for (const char* p = src; *p; ++p) { if (LeadByteTable[(BYTE)*p]) ++p; if (n < cch) dst[n] = 'w'; ++n; }
    if (n < cch) dst[n] = 0;
    return n + 1;
}
#define _IsLeadByte(x) (LeadByteTable[(BYTE)(x)])
long WA_ImmGetCompositionString(HIMC himc, unsigned long dwIndex, void* lpBuf, unsigned long dwBufLen)
{
    char pszMb[256 * 2];
    unsigned long dwRet = ImmGetCompositionStringA(himc, dwIndex, pszMb, sizeof(pszMb));
    switch (dwIndex) {
    case GCS_RESULTSTR:
    case GCS_COMPSTR:
        if (dwRet) {
            pszMb[dwRet] = 0;
            dwRet = (unsigned long)MultiByteToWideChar(g_uCodePage, 0, pszMb, -1, (unsigned short*)lpBuf, dwBufLen);
            if (dwRet) {
                dwRet = (dwRet - 1) * sizeof(unsigned short);
            }
        }
        break;
    case GCS_CURSORPOS:
        dwRet /= 2;
        break;
    case GCS_COMPATTR: {
        char pszMb2[256 * 2];
        unsigned long dwRet2 = ImmGetCompositionStringA(himc, GCS_COMPSTR, pszMb2, sizeof(pszMb2));
        if (!dwRet2) {
            dwRet2 = ImmGetCompositionStringA(himc, GCS_RESULTSTR, pszMb2, sizeof(pszMb2));
            if (!dwRet2) {
                return 0;
            }
        }
        char* pOut = (char*)lpBuf;
        for (unsigned long i = 0; i < dwRet; i++) {
            *pOut++ = pszMb[i];   // copy attribute
            if (_IsLeadByte(pszMb2[i]))
                i++;
        }
        dwRet = pOut - (char*)lpBuf;
        }
        break;
    }
    return dwRet;
}
int main()
{
    LeadByteTable[0x81] = 1;
    unsigned short w[64]; char a[64];
    g_comp = "ab\x81" "cd";  // 4 characters (a, b, the DBCS pair, d)
    CHECK(WA_ImmGetCompositionString(0, GCS_COMPSTR, w, 64) == 8 && w[0] == 'w');
    g_result = "xyz"; CHECK(WA_ImmGetCompositionString(0, GCS_RESULTSTR, w, 64) == 6);
    g_result = "";    CHECK(WA_ImmGetCompositionString(0, GCS_RESULTSTR, w, 64) == 0);
    g_cursor = 6;     CHECK(WA_ImmGetCompositionString(0, GCS_CURSORPOS, w, 64) == 3);
    g_attr = "\x01\x02\x03\x03\x04";
    memset(a, 0, sizeof(a));
    CHECK(WA_ImmGetCompositionString(0, GCS_COMPATTR, a, 64) == 4 && a[0] == 1 && a[1] == 2 && a[2] == 3 && a[3] == 4);
    g_comp = ""; g_result = "\x81" "a"; g_attr = "\x05\x05";
    g_calls = 0; CHECK(WA_ImmGetCompositionString(0, GCS_COMPATTR, a, 64) == 1 && a[0] == 5 && g_calls == 3);
    g_result = ""; CHECK(WA_ImmGetCompositionString(0, GCS_COMPATTR, a, 64) == 0);
    CHECK(WA_ImmGetCompositionString(0, 0x4, a, 64) == 7);
    puts(g_fail ? "00cb2440_TEST FAIL" : "00cb2440_TEST PASS");
    return g_fail ? 1 : 0;
}
