// Behaviour test for 0x00A2D770: CMeshBankStateBlock::`scalar deleting destructor'(unsigned int flags) -- the compiler-generated deleting destructor: ~CMeshBankStateBlock, then operator
// It links the row's own object. The functions that the row calls are stand-ins that note who was called and for which offset of the object;
// the expected values were read from the code of Fable.exe.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <new>
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CBANKSTATEBLOCK_INLINE_DTOR
#include "fable_string.h"
#include "engine/CBankStateBlock.h"
class CMeshBankStateBlock : public CBankStateBlock {                              // as engine/CMeshBankStateBlock.h, with every function declared only
public:
    class CLODStateBlock { public: CLODStateBlock(); ~CLODStateBlock(); private: void* Raw[5]; };
    CMeshBankStateBlock(); virtual ~CMeshBankStateBlock(); virtual void GetDefault(CBankStateBlock&); virtual unsigned long CreateCRC();
protected:
    virtual void Set(const CBankStateBlock*);
};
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
CCharString::~CCharString() { Log("CCharString::~CCharString", this); }
CMeshBankStateBlock::~CMeshBankStateBlock() { Log("CMeshBankStateBlock::~CMeshBankStateBlock", this); }
unsigned long CMeshBankStateBlock::CreateCRC() { Log("CMeshBankStateBlock::CreateCRC", this); return 0; }
void CMeshBankStateBlock::GetDefault(CBankStateBlock &) { Log("CMeshBankStateBlock::GetDefault", this); }
void CMeshBankStateBlock::Set(CBankStateBlock const *) { Log("CMeshBankStateBlock::Set", this); }

static const Slot g_slots[] = {                       // class table 0x0129CE7C of Fable.exe
    { 1, 1, "CMeshBankStateBlock::GetDefault" },
    { 2, 0, "CMeshBankStateBlock::CreateCRC" },
    { 3, 1, "CMeshBankStateBlock::Set" },
    { 0, 0, 0 } };
static void CheckTree(void** tree) { char* head = (char*)tree[0]; CHECK(head && tree[1] == 0 && At<unsigned char>(head, 0) == 0 && At<void*>(head, 4) == 0 && At<void*>(head, 8) == head && At<void*>(head, 0xC) == head); }      // an empty tree
static void Test()
{
    const int fill = (int)0xABABABAB; char* memory = Memory(0xAB); new (memory) CMeshBankStateBlock; EXPECT("");                                            // 0x00A2D650
    for (int k = 4; k < 0x14; k += 4) CHECK(At<int>(memory, k) == fill); CheckTree((void**)(memory + 0x14)); CHECK(At<int>(memory, 0x20) == 0 && At<int>(memory, 0x24) == 0); CheckTree((void**)(memory + 0x28)); CHECK(At<int>(memory, 0x34) == fill);
    void** table = *(void***)memory; CheckTable(memory, g_slots);
    for (unsigned int flag = 0; flag < 2; ++flag) {                               // 0x00A2D770
        memory = Memory(0); *(void***)memory = table; CHECK((((Any*)memory)->*SlotOf(table, 0))(flag) == memory); if (flag) EXPECT("CMeshBankStateBlock::~CMeshBankStateBlock0 delete "); else EXPECT("CMeshBankStateBlock::~CMeshBankStateBlock0 ");
    }
    for (int run = 0; run < 3; ++run) {                                           // 0x00A2CFA0 and 0x00A2CFE0: empty; a box that somebody else holds too; a box of its own and three bones
        memory = Memory(0xAB); new (memory) CMeshBankStateBlock::CLODStateBlock; void** tree = (void**)memory; CheckTree(tree); CHECK(At<int>(memory, 0xC) == 0 && At<int>(memory, 0x10) == 0 && At<int>(memory, 0x14) == fill); EXPECT("");
        long* held = 0; if (run) { At<void*>(memory, 0xC) = g_blob; held = (long*)Info(run == 1 ? 2 : 1); At<void*>(memory, 0x10) = held; }
        if (run == 2) { char* bones[3]; for (int i = 0; i < 3; ++i) { bones[i] = (char*)calloc(1, 0x18); At<long>(bones[i], 0x14) = i; } char* head = (char*)tree[0]; At<char*>(bones[0], 8) = bones[1]; At<char*>(bones[0], 0xC) = bones[2]; At<char*>(bones[0], 4) = head; At<char*>(bones[1], 4) = At<char*>(bones[2], 4) = bones[0]; At<char*>(head, 4) = bones[0]; tree[1] = (void*)3; }
        ((CMeshBankStateBlock::CLODStateBlock*)memory)->CMeshBankStateBlock::CLODStateBlock::~CLODStateBlock(); if (run == 1) CHECK(held[0] == 1); CHECK(At<int>(memory, 0xC) == 0 && At<int>(memory, 0x10) == 0);
        if (run == 2) EXPECT("Release delete CCharString::~CCharString- CCharString::~CCharString- CCharString::~CCharString- "); else EXPECT("");
    }
}

int main()
{
    Test();
    printf(g_fails ? "00a2d770_TEST FAIL\n" : "PASS_00a2d770\n");
    return g_fails ? 1 : 0;
}
