// Behaviour test for 0x00A44EB0: C3DSkeletalMorph::~C3DSkeletalMorph() -- takes itself out of every parameter, then the combined morph, the parameter list and the base class end
// It links the row's own object. The functions that the row calls are stand-ins that note who was called and for which offset of the object;
// the expected values were read from the code of Fable.exe.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <new>
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL_DECL           // std::__destroy_aux 0x00A464E0 takes its first two arguments in ecx and edx
#define FABLE_RETAIL_TC_SKELETAL_MORPH_LIFETIME_PASS33
#include "fable_string.h"
#include "engine/C3DSkeletalMorph.h"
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
static void Note(const char* s) { if (!g_quiet) strcat(g_log, s); }
typedef void* (Any::*Deleting)(unsigned int);
static Deleting SlotOf(void** table, int slot) { union { void* at; Deleting call; } u; u.at = table[slot]; return u.call; }
struct Param { void* table; float value; C3DSkeletalMorph* morph; }; static void** g_table; static void** g_seen; static void* g_first; static void* g_end;
// Stand-ins.
namespace std { template<> void __fastcall __destroy_aux<CCountedPointer<C3DSkeletalMorphParameter>*>(CCountedPointer<C3DSkeletalMorphParameter>* first, CCountedPointer<C3DSkeletalMorphParameter>* last, const __false_type&) { CHECK((void*)first == g_first && (void*)last == g_end); g_seen = *(void***)g_obj; Note("List "); } }
CBaseClass::~CBaseClass() { }
CBaseClassNonCopyable::~CBaseClassNonCopyable() { Note("EndBase "); }

static void Test()
{
    static Param params[3]; int i;
    for (int run = 0; run < 3; ++run) {                                           // 0x00A44EB0: nothing in it; three parameters and the last owner of the combined morph; one parameter and another owner
        char* memory = Memory(0); C3DSkeletalMorph* morph = (C3DSkeletalMorph*)memory; int count = run == 0 ? 0 : run == 1 ? 3 : 1; void** pairs = (void**)malloc(32); void* info = 0;
        for (i = 0; i < 3; ++i) { params[i].morph = morph; pairs[2 * i] = &params[i]; pairs[2 * i + 1] = 0; }
        if (count) { At<void*>(memory, 4) = pairs; At<void*>(memory, 8) = At<void*>(memory, 0xc) = pairs + 2 * count; info = Info(run); At<void*>(memory, 0x10) = g_blob; At<void*>(memory, 0x14) = info; }
        g_first = At<void*>(memory, 4); g_end = At<void*>(memory, 8);
        morph->C3DSkeletalMorph::~C3DSkeletalMorph();
        if (run == 1) EXPECT("Release delete List EndBase "); else EXPECT("List EndBase ");
        for (i = 0; i < 3; ++i) CHECK(params[i].morph == (i < count ? 0 : morph));  // only the listed parameters forget the morph
        CHECK(At<void*>(memory, 0x10) == 0 && At<void*>(memory, 0x14) == 0); if (run == 2) CHECK(*(long*)info == 1);
        g_table = g_seen;
    }
    CHECK(g_table != 0); g_first = g_end = 0;
    for (unsigned int flag = 0; flag < 2; ++flag) {                               // 0x00A47020
        char* memory = Memory(0); *(void***)memory = g_table; CHECK((((Any*)memory)->*SlotOf(g_table, 0))(flag) == memory);
        if (flag) EXPECT("List EndBase delete "); else EXPECT("List EndBase ");
    }
}

int main()
{
    Test();
    printf(g_fails ? "00a44eb0_TEST FAIL\n" : "00a44eb0_TEST PASS\n");
    return g_fails ? 1 : 0;
}
