// Behaviour test for CString::Right (0x00C0E0F0); runs the row's own code: the last characters, the whole string for a larger count, none for a
// negative one; a string without data reports "m_pchData != NULL" and stops.
#include "../src/compiled/00/c0/CString_Right_00c0e0f0.cpp"
#include <cstdio>
#include <cstdlib>
#include <cstring>
static char g_nil[16]; char* _afxPchNil = g_nil + 12; static const char* g_reported; static int g_breaks; static char g_block[4][64]; static int g_blocks;
static void __fastcall Report(const char* message) { g_reported = message; }
PFNASSERTHOOK g_pfnAssertHook = Report;
static char* Make(const char* text, int length) { char* b = g_block[g_blocks++ & 3]; reinterpret_cast<CStringData*>(b)->nDataLength = length; std::memcpy(b + 12, text, length); b[12 + length] = 0; return b + 12; }
CString::CString(const CString& other) { m_pchData = other.m_pchData; }
CString::~CString() { }
static CString* g_repair;
CDebugBreak::CDebugBreak() { ++g_breaks; if (g_repair) g_repair->m_pchData = Make("abc", 3); }     // the test goes on with data
void CString::AllocCopy(CString& dest, int length, int index, int extra) const { dest.m_pchData = extra == 0 ? Make(m_pchData + index, length) : 0; }
#define CHECK(x) if (!(x)) { std::printf("00c0e0f0 FAIL: %s\n", #x); return 1; }
int main()
{
    CString text; text.m_pchData = Make("abcdef", 6);
    CHECK(std::strcmp(text.Right(2).m_pchData, "ef") == 0);
    CHECK(text.Right(6).m_pchData == text.m_pchData && text.Right(9).m_pchData == text.m_pchData);
    CHECK(text.Right(-3).m_pchData[0] == 0 && g_breaks == 0 && g_reported == 0);
    CString none; none.m_pchData = 0; g_repair = &none; CString last = none.Right(1);
    CHECK(g_breaks == 1 && g_reported != 0 && std::strcmp(g_reported, "m_pchData != NULL\n") == 0 && std::strcmp(last.m_pchData, "c") == 0);
    none.m_pchData = 0; g_pfnAssertHook = 0; g_reported = 0; none.Right(1); CHECK(g_breaks == 2 && g_reported == 0);
    std::printf("00c0e0f0_TEST PASS\n");
    return 0;
}
