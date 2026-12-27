// Behaviour test for 0x00414F30: CConsoleCommandBase::CConsoleCommandBase(const CCharString&, const EGenericVarType&) -- a console command with a name and one parameter
// It links the row's own object. The functions that the row calls are stand-ins that note who was called and for which offset of the object;
// the expected values were read from the code of Fable.exe..
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <new>
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_CGENERICVAR_PASS27
#define FABLE_RETAIL_PROCESS_COMMAND_LINE_PASS29
#include "engine/CGenericVar.h"
#include "stlport/fable_containers.h"
class CConsole; class CConsoleCommandParameters { public: CConsoleCommandParameters(EGenericVarType type); };
class CConsoleInputBase { public: virtual ~CConsoleInputBase(); };                 // as engine/CConsoleCommandBase.h, without its pure functions
class CConsoleCommandBase : public CConsoleInputBase {
public: CConsoleCommandBase(const CCharString&, const EGenericVarType&);
protected: virtual bool ProcessCommandLine(const CCharString&, CConsole&); virtual CCharString GetFormattedName() const; virtual CCharString GetTypeAsString() const; virtual CCharString GetHelp();
    char Body[0x10];
};
template<class T> class CConsoleCommand : public CConsoleCommandBase { public: virtual void CallCommandFunction(const std::vector<CGenericVar>&) const; };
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
// Calls one function of a class table with zeros for its arguments (the first one a place for a result).
static void CallSlot(void* object, int slot, int words)
{
    union { void* at; void (Any::*f0)(); void (Any::*f1)(void*); void (Any::*f2)(void*, int); void (Any::*f3)(void*, int, int); void (Any::*f4)(void*, int, int, int); void (Any::*f5)(void*, int, int, int, int); void (Any::*f7)(void*, int, int, int, int, int, int); } u;
    u.at = (*(void***)object)[slot]; Any* any = (Any*)object; g_last = "";
    switch (words) {
    case 0: (any->*u.f0)(); break;
    case 1: (any->*u.f1)(g_blob); break;
    case 2: (any->*u.f2)(g_blob, 0); break;
    case 3: (any->*u.f3)(g_blob, 0, 0); break;
    case 4: (any->*u.f4)(g_blob, 0, 0, 0); break;
    case 5: (any->*u.f5)(g_blob, 0, 0, 0, 0); break;
    case 7: (any->*u.f7)(g_blob, 0, 0, 0, 0, 0, 0); break;
    }
}
struct Slot { int index; int words; const char* function; };
static void CheckTable(void* object, const Slot* slots)
{
    for (; slots->function; ++slots) { CallSlot(object, slots->index, slots->words); if (strcmp(g_last, slots->function)) { ++g_fails; printf("slot %d: %s, expected %s\n", slots->index, g_last, slots->function); } }
    g_log[0] = 0;
}
extern "C" int __cdecl _purecall();
typedef void* (Any::*Deleting)(unsigned int);
static Deleting SlotOf(void** table, int slot) { union { void* at; Deleting call; } u; u.at = table[slot]; return u.call; }
static int g_strings;                                                          // living strings; a string is a pointer to its own text here
struct Types { int* first; int* last; int* end; };
static const char* TextOf(const void* string) { return *(const char* const*)string; }
static void Keep(void* string, const char* text) { if (!text) text = ""; char* own = (char*)malloc(strlen(text) + 1); strcpy(own, text); *(char**)string = own; ++g_strings; }
static void Fill(void* list, int count, const int* types) { Types& own = *(Types*)list; own.first = (int*)malloc(count * 4 + 4); memcpy(own.first, types, count * 4); own.last = own.end = own.first + count; }
static int g_type;
// Stand-ins.
CCharString::CCharString(const CCharString& other) { Keep(this, TextOf(&other)); }
CCharString::CCharString(const char* text, long length) { CHECK(length == -1); Keep(this, text); }
CConsoleCommandParameters::CConsoleCommandParameters(EGenericVarType type) { g_type = type; Log("List", this); }
CCharString::~CCharString() { free(*(void**)this); --g_strings; }
CCharString CConsoleCommandBase::GetFormattedName() const { Log("CConsoleCommandBase::GetFormattedName", this); return *(const CCharString*)g_blob; }
CCharString CConsoleCommandBase::GetHelp() { Log("CConsoleCommandBase::GetHelp", this); return *(const CCharString*)g_blob; }
CCharString CConsoleCommandBase::GetTypeAsString() const { Log("CConsoleCommandBase::GetTypeAsString", this); return *(const CCharString*)g_blob; }
bool CConsoleCommandBase::ProcessCommandLine(CCharString const &, CConsole &) { Log("CConsoleCommandBase::ProcessCommandLine", this); return false; }
template <class T> void CConsoleCommand<T>::CallCommandFunction(const std::vector<CGenericVar>&) const { }
template void CConsoleCommand<CConsole>::CallCommandFunction(const std::vector<CGenericVar>&) const;

static const Slot g_slots[] = {                      // class table 0x0122E638 of Fable.exe
    { 1, 2, "CConsoleCommandBase::ProcessCommandLine" }, { 2, 1, "CConsoleCommandBase::GetFormattedName" }, { 3, 1, "CConsoleCommandBase::GetTypeAsString" }, { 4, 1, "CConsoleCommandBase::GetHelp" }, { 0, 0, 0 } };
static void Test()
{
    for (int type = 1; type < 6; ++type) {
        char* memory = Memory(0xAB); char* name; Keep(&name, "Name"); new (memory) CConsoleCommandBase((const CCharString&)name, (const EGenericVarType&)type);
        EXPECT("List8 "); CHECK(g_type == type && At<char*>(memory, 4) != name && strcmp(At<char*>(memory, 4), "Name") == 0 && g_strings == 2 && At<int>(memory, 0x14) == (int)0xABABABAB);
        void** table = *(void***)memory; CHECK(table[5] == (void*)_purecall);
        for (unsigned int flag = 0; flag < 2; ++flag) {                           // the deleting destructor that comes with the table
            *(void***)memory = table; At<char*>(memory, 4) = name; Fill(memory + 8, 1, &type); g_strings = 1; CHECK((((Any*)memory)->*SlotOf(table, 0))(flag) == memory); CHECK(g_strings == 0);
            if (flag) EXPECT("delete "); else EXPECT(""); Keep(&name, "Name");
        }
        *(void***)memory = table; CheckTable(memory, g_slots); g_strings = 0;
    }
}

int main()
{
    Test();
    printf(g_fails ? "00414f30_TEST FAIL\n" : "00414f30_TEST PASS\n");
    return g_fails ? 1 : 0;
}
