// Behaviour test for 0x009EFDF0: std::vector<CGenericVar>::push_back(const CGenericVar&) -- appends a copy of a generic variable
// It links the row's own object. The functions that the row calls are stand-ins that note who was called and for which offset of the object;
// the expected values were read from the code of Fable.exe..
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <new>
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CGENERICVAR_PASS27
#define FABLE_RETAIL_PROCESS_COMMAND_LINE_PASS29
#include "engine/CGenericVar.h"
namespace std { template<class T> class allocator; template<class T, class A = allocator<T> > class vector { public: void push_back(const T&); }; }   // the function of the row, declared only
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
struct Raw { void** table; int type; void* text; long slong; unsigned long ulong; bool truth; float number; };
struct List { Raw* first; Raw* last; Raw* end; };
// Stand-ins.
CCharString::CCharString(const CCharString& other) { *(void**)this = *(void* const*)&other; strcat(g_log, "Copy "); }
CCharString::CCharString() { *(void**)this = 0; strcat(g_log, "String "); }
CCharString::~CCharString() { strcat(g_log, "~String "); }
void CGenericVar::Init(const long&) { }
void CGenericVar::Init(const unsigned long&) { }
void CGenericVar::Init(const float&) { }
void CGenericVar::Init(const CCharString&) { }
void CGenericVar::Init(const bool&) { }

static void Test()
{
    CHECK(sizeof(CGenericVar) == 0x1C); char* memory = Memory(0); Raw* own = (Raw*)calloc(3, 0x1C); Raw value = { 0, 3, g_blob, -7, 0xFFFFFFF1u, true, 2.5f }; List& list = *(List*)memory;
    list.first = list.last = own; list.end = own + 2;
    for (int i = 1; i <= 2; ++i) {                                                // room for two
        ((std::vector<CGenericVar>*)memory)->push_back((const CGenericVar&)value); CHECK(list.first == own && list.last == own + i && list.end == own + 2); EXPECT("Copy ");
        Raw& made = own[i - 1]; CHECK(made.table && made.type == 3 && made.text == g_blob && made.slong == -7 && made.ulong == 0xFFFFFFF1u && made.truth && made.number == 2.5f);
    }
    value.type = 4; ((std::vector<CGenericVar>*)memory)->push_back((const CGenericVar&)value);      // full: the vector doubles and frees the old memory
    CHECK(list.first != own && list.last - list.first == 3 && list.end - list.first == 4); CHECK(list.first[0].type == 3 && list.first[1].type == 3 && list.first[2].type == 4);
    list.first[0].type = 9; CHECK(own[2].type == 0);
}

int main()
{
    Test();
    printf(g_fails ? "009efdf0_TEST FAIL\n" : "009efdf0_TEST PASS\n");
    return g_fails ? 1 : 0;
}
