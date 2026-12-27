// Behaviour test for 0x00AACDA0: std::vector::_M_insert_overflow(CActiveSoundInfo* pos, const CActiveSoundInfo& x, const __false_type&, size_type fill_len, bool atend) -- STLport growth of the active-sound vector: move into a size + max(size, n) block with x inserted fill_len times at pos
// It links the row's own object. The functions that the row calls are stand-ins that note who was called and for which offset of the object;
// the expected values were read from the code of Fable.exe.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <new>
#include "engine/CBaseClass.h"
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
struct Info4 { void* Table; int Words[3]; };                                 // a CActiveSoundInfo as four words: the class table, then the members
static int g_destroyed;
static void* __fastcall Gone(void* object, int, unsigned flags) { CHECK(flags == 0); ++g_destroyed; return object; }
static void* g_table[1] = { (void*)Gone };                                     // the class table of the elements that are there before
static void Fill(Info4* p, int n, int from) { for (int i = 0; i < n; ++i) { p[i].Table = g_table; for (int k = 0; k < 3; ++k) p[i].Words[k] = from + 10 * i + k; } }
static bool Is(const Info4& p, int from) { return p.Table != (void*)g_table && p.Table != (void*)0xABABABAB && p.Words[0] == from && p.Words[1] == from + 1 && p.Words[2] == from + 2; }
extern "C" void __cdecl RowFunction();                                         // the row's function: the linker takes this name for its real one
#pragma comment(linker, "/alternatename:_RowFunction=?_M_insert_overflow@?$vector@VCActiveSoundInfo@@V?$allocator@VCActiveSoundInfo@@@std@@@std@@IAEXPAVCActiveSoundInfo@@ABV3@ABU__false_type@2@I_N@Z")
// Stand-ins.
CBaseClass::~CBaseClass() { ++g_destroyed; }

static void Test()
{
    union { void* at; void (Any::*call)(Info4*, const Info4&, const void*, unsigned, bool); } u; u.at = (void*)RowFunction;
    for (int place = 0; place <= 2; ++place) for (unsigned count = 1; count <= 3; count += 2) for (int end = 0; end < (place == 2 ? 2 : 1); ++end) {      // two elements are there; one or three more in front, between or behind
        Info4* old = (Info4*)malloc(2 * sizeof(Info4)); Fill(old, 2, 100); Info4 more; Fill(&more, 1, 500); Info4* list[3] = { old, old + 2, old + 2 }; g_destroyed = 0;
        (((Any*)list)->*u.call)(old + place, more, 0, count, end != 0);
        CHECK(list[1] == list[0] + 2 + count && list[2] == list[0] + 2 + (count > 2 ? count : 2) && g_destroyed == 2);              // room for as many again, at least for the new ones; the old elements are destroyed
        for (int i = 0; i < 2 + (int)count; ++i) CHECK(Is(list[0][i], i < place ? 100 + 10 * i : i < place + (int)count ? 500 : 100 + 10 * (i - (int)count)));
        free(list[0]);
    }
    Info4 more; Fill(&more, 1, 500); Info4* none[3] = { 0, 0, 0 }; g_destroyed = 0; (((Any*)none)->*u.call)(0, more, 0, 1, true); CHECK(none[1] == none[0] + 1 && none[2] == none[1] && Is(none[0][0], 500) && g_destroyed == 0);      // from an empty list
}

int main()
{
    Test();
    printf(g_fails ? "00aacda0_TEST FAIL\n" : "00aacda0_TEST PASS\n");
    return g_fails ? 1 : 0;
}
