// Behaviour test for 0x009BDB00: CXMVPlayer::CXMVPlayer(bool, unsigned long) -- no file and no subtitles; neither argument is used
// It links the row's own object. The functions that the row calls are stand-ins that note who was called and for which offset of the object;
// the expected values were read from the code of Fable.exe.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <new>
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_LIST_CLEAR_OUTOFLINE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CSUBTITLE_STRUCT
#define FABLE_RETAIL_MOVIE_PARSE_PASS29
#define FABLE_RETAIL_CTHREADEDFILECALLBACK_COMPGEN_DTOR
#define FABLE_RETAIL_CXMVPLAYER_CLASS
#include "engine/CXMVPlayer.h"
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
    union { void* at; void (Any::*f0)(); void (Any::*f1)(void*); void (Any::*f2)(void*, int); void (Any::*f3)(void*, int, int); void (Any::*f4)(void*, int, int, int); void (Any::*f5)(void*, int, int, int, int); void (Any::*f6)(void*, int, int, int, int, int); void (Any::*f7)(void*, int, int, int, int, int, int); } u;
    u.at = (*(void***)object)[slot]; Any* any = (Any*)object; g_last = "";
    switch (words) {
    case 0: (any->*u.f0)(); break;
    case 1: (any->*u.f1)(g_blob); break;
    case 2: (any->*u.f2)(g_blob, 0); break;
    case 3: (any->*u.f3)(g_blob, 0, 0); break;
    case 4: (any->*u.f4)(g_blob, 0, 0, 0); break;
    case 5: (any->*u.f5)(g_blob, 0, 0, 0, 0); break;
    case 6: (any->*u.f6)(g_blob, 0, 0, 0, 0, 0); break;
    case 7: (any->*u.f7)(g_blob, 0, 0, 0, 0, 0, 0); break;
    }
}
struct Slot { int index; int words; const char* function; };
static void CheckTable(void* object, const Slot* slots)
{
    for (; slots->function; ++slots) { CallSlot(object, slots->index, slots->words); if (strcmp(g_last, slots->function)) { ++g_fails; printf("slot %d: %s, expected %s\n", slots->index, g_last, slots->function); } }
    g_log[0] = 0;
}
typedef void* (Any::*Deleting)(unsigned int);
static Deleting SlotOf(void** table, int slot) { union { void* at; Deleting call; } u; u.at = table[slot]; return u.call; }
// Stand-ins.
CBaseClass::CBaseClass() { }
CBaseClassNonCopyable::CBaseClassNonCopyable() { Log("CBaseClassNonCopyable::CBaseClassNonCopyable", this); }
CBaseClass::~CBaseClass() { }
CBaseClassNonCopyable::~CBaseClassNonCopyable() { if (g_quiet) { if (this == g_whole) g_quiet = false; } else Log("CBaseClassNonCopyable::~CBaseClassNonCopyable", this); }
bool CThreadedFileCallback::OnFileReadBegin(void **, EThreadedFilePriority) { Log("CThreadedFileCallback::OnFileReadBegin", this); return false; }
void CThreadedFileCallback::OnFileReadCompletion(bool) { Log("CThreadedFileCallback::OnFileReadCompletion", this); }
template<> void std::_List_base<CSubTitle, std::allocator<CSubTitle> >::clear() { Log("Clear", this); }

static const Slot g_slots[] = {                       // class table 0x0129B3BC of Fable.exe
    { 1, 2, "CThreadedFileCallback::OnFileReadBegin" },
    { 2, 1, "CThreadedFileCallback::OnFileReadCompletion" },
    { 0, 0, 0 } };
static void Test()
{
    char* memory = Memory(0xAB); new (memory) CXMVPlayer(true, 3); EXPECT("CBaseClassNonCopyable::CBaseClassNonCopyable0 "); void** table = *(void***)memory;      // 0x009BDB00
    void** node = At<void**>(memory, 0x58); CHECK(node && node[0] == node && node[1] == node); CHECK(At<int>(memory, 0x44) == 0 && At<int>(memory, 0x48) == 0);
    for (int i = 4; i < 0x80; i += 4) if (i != 0x44 && i != 0x48 && i != 0x58) CHECK(At<int>(memory, i) == (int)0xABABABAB);
    for (int run = 0; run < 4; ++run) {                                           // 0x009BDB40 and 0x009BE1B0: with the only reference to a file, with one of two, without a file
        *(void***)memory = table; void** head = (void**)malloc(0x24); head[0] = head[1] = head; At<void*>(memory, 0x58) = head; void* info = run < 2 ? Info(1) : run == 2 ? Info(2) : 0; At<void*>(memory, 0x44) = info ? g_blob : 0; At<void*>(memory, 0x48) = info;
        if (run == 0) ((CXMVPlayer*)memory)->CXMVPlayer::~CXMVPlayer(); else CHECK((((Any*)memory)->*SlotOf(table, 0))(run == 1) == memory);
        if (run == 0) EXPECT("Clear58 Release delete CBaseClassNonCopyable::~CBaseClassNonCopyable0 "); else if (run == 1) EXPECT("Clear58 Release delete CBaseClassNonCopyable::~CBaseClassNonCopyable0 delete ");
        else EXPECT("Clear58 CBaseClassNonCopyable::~CBaseClassNonCopyable0 "); if (run == 2) CHECK(*(long*)info == 1);
    }
    *(void***)memory = table; CheckTable(memory, g_slots);
}

int main()
{
    Test();
    printf(g_fails ? "009bdb00_TEST FAIL\n" : "009bdb00_TEST PASS\n");
    return g_fails ? 1 : 0;
}
