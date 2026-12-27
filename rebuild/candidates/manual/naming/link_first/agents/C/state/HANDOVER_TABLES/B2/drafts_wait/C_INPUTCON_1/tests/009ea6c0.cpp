// Behaviour test for 0x009EA6C0: CConsoleCommandParameters::GetCorrectlyTypedParameter(long) -- an empty generic variable that has the type of parameter <index>
// It links the row's own object. The functions that the row calls are stand-ins that note who was called and for which offset of the object;
// the expected values were read from the code of Fable.exe..
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <new>
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CGENERICVAR_PASS27
#define FABLE_RETAIL_PROCESS_COMMAND_LINE_PASS29
#define FABLE_RETAIL_CGENERICVAR_DEFAULT_CTOR
#include "engine/CConsoleCommandBase.h"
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
struct EnumList { int* first; int* last; int* end; };
typedef CGenericVar (CConsoleCommandParameters::*Function)(long) const; typedef void* (Any::*Hidden)(void*, long);
// Stand-ins.
CCharString::CCharString(const CCharString& other) { *(void**)this = *(void* const*)&other; strcat(g_log, "Copy "); }
CCharString::CCharString() { *(void**)this = 0; strcat(g_log, "String "); }
CCharString::~CCharString() { strcat(g_log, "~String "); }
void CGenericVar::Init(const long&) { strcat(g_log, "l"); }
void CGenericVar::Init(const unsigned long&) { strcat(g_log, "u"); }
void CGenericVar::Init(const float&) { strcat(g_log, "f"); }
void CGenericVar::Init(const CCharString&) { strcat(g_log, "s"); }
void CGenericVar::Init(const bool&) { strcat(g_log, "b"); }

static void Test()
{
    CHECK(sizeof(CGenericVar) == 0x1C); char* memory = Memory(0xAB); new (memory) CGenericVar; Raw& raw = *(Raw*)memory; EXPECT("String ");      // 0x009EA150
    CHECK(raw.type == 0 && raw.text == 0 && raw.slong == (long)0xABABABAB && raw.ulong == 0xABABABAB && *(unsigned char*)&raw.truth == 0xAB && *(int*)&raw.number == (int)0xABABABAB);
    static const char* const init[5] = { "s", "b", "u", "l", "f" }; void** table = raw.table;
    for (int i = 0; i < 5; ++i) { union { void* at; void (Any::*call)(void*); } u; u.at = table[i + 1]; g_log[0] = 0; (((Any*)memory)->*u.call)(g_blob); CHECK(strcmp(g_log, init[i]) == 0); }
    EnumList list = { 0 }; int types[3] = { 5, 1, 4 }; list.first = types; list.last = list.end = types + 3;
    for (long i = 0; i < 3; ++i) {                                                // 0x009EA6C0
        memory = Memory(0xCD); union { Function call; Hidden hidden; } u; u.call = &CConsoleCommandParameters::GetCorrectlyTypedParameter;
        CHECK((((Any*)&list)->*u.hidden)(memory, i) == memory); EXPECT("String Copy ~String "); CHECK(((Raw*)memory)->type == types[i] && ((Raw*)memory)->table == table && ((Raw*)memory)->text == 0);
    }
}

int main()
{
    Test();
    printf(g_fails ? "009ea6c0_TEST FAIL\n" : "009ea6c0_TEST PASS\n");
    return g_fails ? 1 : 0;
}
