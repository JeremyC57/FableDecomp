// Behaviour test for 0x009E99C0 CMemoryFile, the copy constructor: runs the row's own function from the row's object. Files of no byte, one byte and 300 bytes: every field, the bytes in a buffer of its own, the source unchanged; then the deleting destructor.
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <new>
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CAFILE
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_CMEMORYFILE
#define FABLE_RETAIL_MEMFILE_CONSTRUCTORS_PASS33
#include "engine/CMemoryFile.h"
static int g_failed = 0;
#define CHECK(c) do { if (!(c)) { ++g_failed; std::printf("check failed at line %d\n", __LINE__); } } while (0)
extern "C" void __cdecl Trap() { std::printf("unexpected call\n"); std::exit(1); }                       // every function of a class table that this test must not reach
// the C library has _purecall too, and its own definition wins over an alternate name, so the test defines it
extern "C" int __cdecl _purecall() { Trap(); return 0; }
#pragma comment(linker, "/alternatename:??0CWideString@@QAE@ABV0@@Z=_Trap")
#pragma comment(linker, "/alternatename:?Clone@CMemoryFile@@UBEPAVCAFile@@XZ=_Trap")
#pragma comment(linker, "/alternatename:?GetAlignment@CAFile@@UBEJXZ=_Trap")
#pragma comment(linker, "/alternatename:?GetFileInformation@CAFile@@UAE?AVCFileInformation@@XZ=_Trap")
#pragma comment(linker, "/alternatename:?GetLength@CMemoryFile@@UBEJXZ=_Trap")
#pragma comment(linker, "/alternatename:?GetPosition@CMemoryFile@@UBEJXZ=_Trap")
#pragma comment(linker, "/alternatename:?IsIOFinished@CAFile@@UBE_NXZ=_Trap")
#pragma comment(linker, "/alternatename:?IsOpen@CMemoryFile@@UBE_NXZ=_Trap")
#pragma comment(linker, "/alternatename:?MovePosition@CMemoryFile@@UAEXJ@Z=_Trap")
#pragma comment(linker, "/alternatename:?Open@CMemoryFile@@UAEXABVCWideString@@W4FileAccessType@@K@Z=_Trap")
#pragma comment(linker, "/alternatename:?Read@CMemoryFile@@UAEXPAXJPAVCASuspendableProcess@@@Z=_Trap")
#pragma comment(linker, "/alternatename:?SetLength@CMemoryFile@@UAEXJ@Z=_Trap")
#pragma comment(linker, "/alternatename:?SetPosition@CMemoryFile@@UAEXJ@Z=_Trap")
#pragma comment(linker, "/alternatename:?Write@CMemoryFile@@UAEXPBXJPAVCASuspendableProcess@@@Z=_Trap")
static int g_blocks;
void* __cdecl operator new(unsigned int size) { ++g_blocks; return std::malloc(size); }
void __cdecl operator delete(void* block) { if (block) { --g_blocks; std::free(block); } }
typedef void* (__fastcall* TDelete)(void* self, int, unsigned int flags);                             // slot 0 of a class table
static const void* g_at; static char g_log[80][100]; static int g_lines;
static void Log(const char* what, long a = 0, long b = 0) { if (g_lines == 80) Trap(); _snprintf(g_log[g_lines++], 99, what, a, b); }
static bool Logged(int at, const char* what) { return at < g_lines && !std::strcmp(g_log[at], what); }
static int g_paths, g_closed;
CBaseClass::CBaseClass() { }
CBaseClass::~CBaseClass() { }
CBaseClassNonCopyable::CBaseClassNonCopyable() { CHECK((void*)this == g_at); Log("base"); }
CBaseClassNonCopyable::~CBaseClassNonCopyable() { CHECK((void*)this == g_at); Log("~base"); }
CWideString::CWideString() { CHECK((char*)this == (char*)g_at + 0x20); ++g_paths; *(long*)this = 1; }
CWideString::~CWideString() { CHECK((char*)this == (char*)g_at + 0x20); --g_paths; }
const CWideString& CWideString::operator=(const CWideString& other) { CHECK((char*)this == (char*)g_at + 0x20 && *(long*)this == 1); *(long*)this = *(const long*)&other; return *this; }
void CMemoryFile::Close() { CHECK((void*)this == g_at); ++g_closed; }
void Grow() { std::vector<unsigned char> bytes; bytes.push_back(1); }                                       // so that this object has the growth of the byte vector (home 0x00485B6C)
int main()
{
    static unsigned char bytes[300]; for (int b = 0; b < 300; ++b) bytes[b] = (unsigned char)(b * 7 + 1); static const int sizes[3] = { 0, 1, 300 };
    for (int s = 0; s < 3; ++s) for (unsigned int flags = 0; flags < 2; ++flags) {
        unsigned long from[9]; from[0] = 0; from[1] = 2; from[2] = 17 + s; from[3] = sizes[s]; from[4] = (unsigned long)bytes; from[5] = (unsigned long)(bytes + sizes[s]); from[6] = (unsigned long)(bytes + 300); from[7] = 0xeeeeee00 | (s != 1); from[8] = 0x1234 + s;
        unsigned long was[9]; std::memcpy(was, from, sizeof(from)); unsigned long* raw = (unsigned long*)::operator new(0x28); std::memset(raw, 0xdd, 0x28); g_at = raw; g_lines = g_closed = 0;
        void* back = new ((void*)raw) CMemoryFile(*(const CMemoryFile*)from);
        CHECK(back == raw && g_paths == 1 && g_lines == 1 && !std::memcmp(was, from, sizeof(from)) && raw[0] && raw[0] != 0xdddddddd);
        CHECK(raw[1] == 2 && raw[2] == (unsigned long)(17 + s) && raw[3] == (unsigned long)sizes[s] && raw[7] == (0xdddddd00 | (s != 1)) && raw[8] == (unsigned long)(0x1234 + s) && raw[9] == 0xdddddddd);
        const unsigned char* copy = (const unsigned char*)raw[4]; CHECK((int)(raw[5] - raw[4]) == sizes[s] && raw[6] >= raw[5]);
        if (sizes[s]) CHECK(copy && copy != bytes && !std::memcmp(copy, bytes, sizes[s])); else CHECK(!raw[4] && !raw[5] && !raw[6]);
        back = ((TDelete)(*(void***)raw)[0])(raw, 0, flags);
        CHECK(back == raw && g_closed == 1 && g_paths == 0 && g_lines == 2 && Logged(1, "~base") && g_blocks == ((flags & 1) ? 0 : 1)); if (!(flags & 1)) ::operator delete(raw);
    }
    std::printf(g_failed ? "009e99c0_TEST FAIL\n" : "009e99c0_TEST PASS\n");
    return g_failed != 0;
}
