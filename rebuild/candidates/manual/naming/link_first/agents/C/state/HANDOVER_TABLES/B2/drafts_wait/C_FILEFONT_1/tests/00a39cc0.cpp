// Behaviour test for 0x00A39CC0: CWADFile::InternalOpen(const CWideString&, FileAccessType, unsigned long) -- finds the named entry in the WAD bank (CRC of the narrowed name) and rewinds the file position
// It links the row's own object. The functions that the row calls are stand-ins that note who was called and for which offset of the object;
// the expected values were read from the code of Fable.exe.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <new>
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#include "fable_string.h"
enum FileAccessType { };
class CWADFile { friend struct Caller; void InternalOpen(const CWideString&, FileAccessType, unsigned long); };   // private, as in engine/CWADFile.h
class CCRC { public: static unsigned long __fastcall Calc(unsigned long, const void*, unsigned long); };
class CBankFile { public: unsigned long FindIndexBySymbolCRC(unsigned long) const; };
#include "engine/CDateAndTime.h"

static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static unsigned char g_blob[0x400];
static char* g_obj; static char g_log[4096]; static const char* g_last; static bool g_quiet; static const void* g_whole;
static void Log(const char* what, const void* where)            // who ran, and for which offset of the object
{
    g_last = what; if (g_quiet) return;
    unsigned offset = (unsigned)((const char*)where - g_obj);
    if (offset < 0x400) sprintf(g_log + strlen(g_log), "%s%x ", what, offset); else sprintf(g_log + strlen(g_log), "%s- ", what);
}
// The stand-in of a constructor whose base classes noted themselves for the same place: their notes are taken out again.
static void Instead(const char* what, const void* where)
{
    static const char* const base[] = { "CBankFile::CBankFile", "CBaseClassNonCopyable::CBaseClassNonCopyable" }; char s[128];
    for (int i = 0; i < 2; ++i) { sprintf(s, "%s%x ", base[i], (unsigned)((const char*)where - g_obj)); size_t n = strlen(s), m = strlen(g_log); if (m >= n && strcmp(g_log + m - n, s) == 0) g_log[m - n] = 0; }
    Log(what, where);
}
static void Whole(const char* what, const void* where) { Log(what, where); if (!g_quiet) { g_quiet = true; g_whole = where; } }   // a destructor with base classes: they stay quiet up to the last one
template<class T> static T& At(void* p, int offset) { return *(T*)((char*)p + offset); }
void __cdecl operator delete(void* p) { if (!g_quiet) strcat(g_log, "delete "); if (p != g_obj) free(p); }
#define EXPECT(s) do { if (strcmp(g_log, s)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, s); } g_log[0] = 0; } while (0)
static char* Memory(int fill) { static double block[0x400 / 8]; memset(block, fill, sizeof block); g_obj = (char*)block; g_log[0] = 0; g_quiet = false; return g_obj; }
class Any { };
static void __fastcall Release(void* data) { CHECK(data == g_blob); strcat(g_log, "Release "); }
static void* Info(long references) { void** p = (void**)malloc(12); p[0] = (void*)references; p[1] = (void*)Release; p[2] = g_blob; return p; }   // the count block of a counted pointer
struct Text { const char* data; unsigned long length; }; static Text g_text; static const void* g_string; static const char* g_expected;
struct Caller { static void Call(CWADFile* file, const CWideString& name) { file->InternalOpen(name, (FileAccessType)1, 2); } };
// Stand-ins.
CCharString::~CCharString() { Log("CCharString::~CCharString", this); }
unsigned long __fastcall CCRC::Calc(unsigned long seed, const void* text, unsigned long length) { CHECK(seed == 0 && length == strlen(g_expected) && memcmp(text, g_expected, length + 1) == 0); strcat(g_log, "Calc "); return 0xC0FFEE; }
unsigned long CBankFile::FindIndexBySymbolCRC(unsigned long crc) const { CHECK((void*)this == g_blob && crc == 0xC0FFEE); strcat(g_log, "Find "); return 4711; }
const char CCharString::NullChar = 0;
CCharString::CCharString(const CCharString& other) { *(void**)this = *(void* const*)&other; }
CCharString CWideString::ToCharString() const { CHECK((void*)this == g_blob + 8); strcat(g_log, "ToCharString "); return *(const CCharString*)&g_string; }

static void Test()
{
    for (int run = 0; run < 2; ++run) {
        char* memory = Memory(0xAB); At<void*>(memory, 4) = g_blob; g_text.data = "level.wad"; g_text.length = 9; g_string = run ? &g_text : 0; g_expected = run ? "level.wad" : "";
        Caller::Call((CWADFile*)memory, *(const CWideString*)(g_blob + 8)); EXPECT("ToCharString Calc Find CCharString::~CCharString- ");
        CHECK(At<int>(memory, 8) == 4711 && At<int>(memory, 0xC) == 0 && At<void*>(memory, 4) == g_blob && At<int>(memory, 0) == (int)0xABABABAB);
    }
}

int main()
{
    Test();
    printf(g_fails ? "00a39cc0_TEST FAIL\n" : "00a39cc0_TEST PASS\n");
    return g_fails ? 1 : 0;
}
