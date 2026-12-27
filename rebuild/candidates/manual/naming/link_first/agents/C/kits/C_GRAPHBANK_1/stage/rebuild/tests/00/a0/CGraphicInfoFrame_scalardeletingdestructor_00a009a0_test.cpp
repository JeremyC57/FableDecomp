// Behaviour test for 0x00A009A0: CGraphicInfoFrame's deleting destructor -- the frame data released, then CBaseClass, then the memory when bit 0 of the flags is set
// It links the row's own object. The functions that the row calls are stand-ins that note who was called and for which offset of the object;
// the expected values were read from the code of Fable.exe.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <new>
#include "engine/CBaseClass.h"
class CGraphicInfoFrame : public CBaseClass { public: CGraphicInfoFrame(); virtual ~CGraphicInfoFrame(); private: long Rest[3]; };      // as engine/CGraphicInfoFrame.h, with the special members declared only
namespace std { template<class T> class allocator; template<class T, class A = allocator<T> > class vector { public: void resize(unsigned int count); private: void* Raw[3]; }; }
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
typedef void* (Any::*Deleting)(unsigned int);
static Deleting SlotOf(void** table, int slot) { union { void* at; Deleting call; } u; u.at = table[slot]; return u.call; }
class Item { public: Item(long count) : Count(count) { } virtual void Unused() { CHECK(false); } virtual void Delete() const { CHECK(Count == 0); strcat(g_log, "Delete "); } long Count; };   // a counted object: count at +4, Delete in slot 1
static int g_live;                                                                // constructed minus destroyed; copies are made without a call and are not counted
// Stand-ins.
CBaseClass::CBaseClass() { ++g_live; }
CBaseClass::~CBaseClass() { --g_live; }

static void Test()
{
    char* memory = Memory(0xAB); new (memory) CGraphicInfoFrame; CHECK(g_live == 1 && At<int>(memory, 4) == (int)0xABABABAB && At<int>(memory, 8) == 0 && At<int>(memory, 0xC) == (int)0xABABABAB); void** table = *(void***)memory;      // 0x009FDB80
    for (unsigned int flag = 0; flag < 2; ++flag) {                               // 0x00A009A0
        memory = Memory(0); *(void***)memory = table; Item one(1); At<Item*>(memory, 8) = &one; g_live = 1; CHECK((((Any*)memory)->*SlotOf(table, 0))(flag) == memory && one.Count == 0 && g_live == 0); if (flag) EXPECT("Delete delete "); else EXPECT("Delete ");
    }
    void* list[3] = { 0, 0, 0 }; std::vector<CGraphicInfoFrame>& frames = *(std::vector<CGraphicInfoFrame>*)list; char*& first = (char*&)list[0]; char*& last = (char*&)list[1]; g_obj = (char*)g_blob; g_live = 0;                  // 0x00A016F0
    frames.resize(3); CHECK(last - first == 0x30 && g_live == 0); for (int i = 0; i < 3; ++i) CHECK(At<void**>(first, 0x10 * i) == table && At<int>(first, 0x10 * i + 8) == 0); EXPECT("");
    Item one(1), two(1), three(2); At<Item*>(first, 8) = &one; At<short>(first, 4) = 11; At<char>(first, 6) = 12; At<int>(first, 0xC) = 13; At<Item*>(first, 0x18) = &two; At<Item*>(first, 0x28) = &three;
    frames.resize(1); CHECK(last - first == 0x10 && g_live == -2 && one.Count == 1 && two.Count == 0 && three.Count == 1); EXPECT("Delete ");
    frames.resize(2); CHECK(last - first == 0x20 && g_live == -3 && At<int>(first, 0x18) == 0); frames.resize(20); CHECK(last - first == 0x140 && g_live == -5 && one.Count == 1); EXPECT("");      // within the space, then into a new one
    CHECK(At<Item*>(first, 8) == &one && At<short>(first, 4) == 11 && At<char>(first, 6) == 12 && At<int>(first, 0xC) == 13); for (int i = 1; i < 20; ++i) CHECK(At<void**>(first, 0x10 * i) == table && At<int>(first, 0x10 * i + 8) == 0);
    frames.resize(20); CHECK(g_live == -5); frames.resize(0); CHECK(last == first && g_live == -25 && one.Count == 0); EXPECT("Delete ");
}

int main()
{
    Test();
    printf(g_fails ? "00a009a0_TEST FAIL\n" : "00a009a0_TEST PASS\n");
    return g_fails ? 1 : 0;
}
