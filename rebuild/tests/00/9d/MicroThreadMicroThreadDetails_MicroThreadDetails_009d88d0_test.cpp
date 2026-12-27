// Behaviour test for 0x009D88D0: MicroThread::MicroThreadDetails::~MicroThreadDetails() -- frees the saved stack, then the MicroThreadInfo base
// It links the row's own object. The functions that the row calls are stand-ins that note who was called and for which offset of the object;
// the expected values were read from the code of Fable.exe.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <new>
namespace MicroThread {                                                          // as engine/MicroThread_MicroThreadInfo.h, with every function declared only
class MicroThreadInfo { public: virtual void MarkAsDead(); virtual unsigned int MicroThreadStackSize() const; protected: virtual ~MicroThreadInfo(); private: bool Dead; };
class MicroThreadDetails : public MicroThreadInfo { public: virtual unsigned int MicroThreadStackSize() const; virtual ~MicroThreadDetails(); void* Stack[3]; };
}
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
#include <malloc.h>
// The C library's free, replaced for this program: it notes the block and leaves the memory alone, so the test never asks anything of a block that is gone.
static void* g_freed[0x1000]; static int g_frees;
extern "C" void __cdecl free(void* block) { if (block && g_frees < 0x1000) g_freed[g_frees++] = block; }
static int Freed(void* block) { CHECK(g_frees < 0x1000); int times = 0; for (int i = 0; i < g_frees; ++i) times += g_freed[i] == block; return times; }      // how often was this block freed?
// Stand-ins.
void MicroThread::MicroThreadInfo::MarkAsDead() { Log("MarkAsDead", this); }

static void Test()
{
    for (int run = 0; run < 2; ++run) {                                           // without and with a saved stack
        char* memory = Memory(0xAB); char* stack = run ? (char*)malloc(0x123) : 0; At<char*>(memory, 8) = stack; At<char*>(memory, 0xC) = At<char*>(memory, 0x10) = stack ? stack + 0x123 : 0; CHECK(!run || _msize(stack) == 0x123 && Freed(stack) == 0);
        ((MicroThread::MicroThreadDetails*)memory)->MicroThread::MicroThreadDetails::~MicroThreadDetails(); EXPECT("");
        CHECK(!run || Freed(stack) == 1); CHECK(At<unsigned char>(memory, 4) == 0xAB); void** table = *(void***)memory;
        CallSlot(memory, 0, 0); CHECK(strcmp(g_last, "MarkAsDead") == 0); CHECK(table[1] != table[0]); g_log[0] = 0;     // slot 0 of the base class's table 0x0129B928
    }
}

int main()
{
    Test();
    printf(g_fails ? "009d88d0_TEST FAIL\n" : "009d88d0_TEST PASS\n");
    return g_fails ? 1 : 0;
}
