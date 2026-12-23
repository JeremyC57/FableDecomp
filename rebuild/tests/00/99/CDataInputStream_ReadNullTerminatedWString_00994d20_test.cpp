// Behaviour test for CDataInputStream::ReadNullTerminatedWString (0x00994D20); runs the row's own code: 16-bit characters are appended up to a zero one,
// which is read too; characters behind the current chunk come from the overflow reader; the text is returned as a copy and the local one destroyed.
#include "../src/compiled/00/99/CDataInputStream_ReadNullTerminatedWString_00994d20.cpp"      // the row's own code
#include <cstdio>
#include <cstring>
#include <cstdlib>
static long g_overflows; static const unsigned char* g_next;       // the source behind the current chunk
void CDataInputStream::ReadWithSrcChunkOverflow(unsigned char* to, long size) { ++g_overflows; std::memcpy(to, g_next, size); g_next += size; StreamPos += size; }
struct SStream {                                            // the six dwords of the object: table, position, size, source, chunk position, bytes left
    long m[6];
    SStream(const void* source, long size) { std::memset(m, 0, sizeof m); m[2] = m[5] = size; m[3] = reinterpret_cast<long>(source); }
    CDataInputStream& Get() { return reinterpret_cast<CDataInputStream&>(*this); }
};
#define CHECK(x) if (!(x)) { std::printf("00994d20 FAIL: %s\n", #x); return 1; }
static wchar_t g_text[2][16]; static int g_length[2], g_used, g_built, g_copied, g_destroyed; static CWideString* g_object[2];
static int Find(const void* p) { return p == g_object[0] ? 0 : 1; }
CWideString::CWideString() { ++g_built; g_length[g_used] = 0; g_object[g_used++] = this; }
CWideString::CWideString(const CWideString& other) { int f = Find(&other); ++g_copied; std::memcpy(g_text[g_used], g_text[f], sizeof g_text[0]); g_length[g_used] = g_length[f]; g_object[g_used++] = this; }
CWideString::~CWideString() { ++g_destroyed; }
const CWideString& CWideString::operator+=(wchar_t character) { int f = Find(this); g_text[f][g_length[f]++] = character; return *this; }
int main()
{
    static const wchar_t a[] = { L'A', 0x0142, L'C', 0, L'x' }; SStream s(a, sizeof a);
    {
        CWideString r = s.Get().CDataInputStream::ReadNullTerminatedWString();
        CHECK(g_built == 1 && g_copied == 1 && g_destroyed == 1 && g_object[1] == &r);
        CHECK(g_length[1] == 3 && g_text[1][0] == L'A' && g_text[1][1] == 0x0142 && g_text[1][2] == L'C' && s.m[1] == 8 && s.m[5] == 2 && g_overflows == 0);
    }
    static const wchar_t b[] = { L'Q', L'R', 0 }; SStream t(b, 3); g_next = reinterpret_cast<const unsigned char*>(b + 1); g_used = 0;   // one character and a half in the chunk
    {
        CWideString r = t.Get().CDataInputStream::ReadNullTerminatedWString();
        CHECK(g_length[1] == 2 && g_text[1][0] == L'Q' && g_text[1][1] == L'R' && g_overflows == 2 && t.m[1] == 6 && t.m[5] == 1);
    }
    std::printf("00994d20_TEST PASS\n");
    return 0;
}
