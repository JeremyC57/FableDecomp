// Links the row's object: the unwind code of CEAXBuffer's constructor, which puts the base's table back when an exception leaves the constructor, and the constructor round it: the start values of the source and of its slots, the copies of
// them, the old changes given up, the buffer added to the listener, the listener's changes handed out. DeleteChangesList, AddBuffer and the ids are bound here.
#include <cstdio>
#include <cstring>
#include <cstdlib>
#include <cstdarg>
static int g_bad = 0;
#define CHECK(c) do { if (!(c)) { ++g_bad; std::printf("line %d: %s\n", __LINE__, #c); } } while (0)
struct Id { unsigned long W[4]; }; union Word { unsigned long L; float F; };
enum { WORDS = 0x3C0 / 4 + 8 }; static Word g_buffer[WORDS], g_want[WORDS]; static Word* const g_self = g_buffer + 4; static unsigned long g_listener[0x400 / 4]; static int g_dropped = 0, g_added = 0, g_throw = 0;
extern "C" void* const OwnTable[]; extern "C" void* const BaseTable[];
extern "C" { extern const Id NullId, PrimaryId, Slot0, Slot1, Slot2, Slot3; const Id NullId = { 1, 2, 3, 4 }, PrimaryId = { 11, 12, 13, 14 }, Slot0 = { 21, 22, 23, 24 }, Slot1 = { 31, 32, 33, 34 }, Slot2 = { 41, 42, 43, 44 }, Slot3 = { 51, 52, 53, 54 }; }
extern "C" void __fastcall Drop(void* self, int) { ++g_dropped; CHECK(self == g_listener && g_added == 0 && g_self->L == (unsigned long)OwnTable); if (g_throw == 1) throw 7; }
extern "C" int __fastcall Add(void* self, int, void* buffer) { ++g_added; CHECK(self == g_listener && buffer == g_self && g_dropped == 1 && g_self->L == (unsigned long)OwnTable); if (g_throw == 2) throw 8; g_listener[0x3C4 / 4] = 0x7777; return 1; }
extern "C" void* __fastcall Row(void* self, int, void* listener, long id, long volume, int version, unsigned long* changes);
#pragma comment(linker, "/alternatename:@Row@28=??0CEAXBuffer@@QAE@PAVCEAXListener@@JJW4EAXVERSION@@PAPAU_CHANGES@@@Z")
#pragma comment(linker, "/alternatename:_OwnTable=??_7CEAXBuffer@@6B@")
#pragma comment(linker, "/alternatename:_BaseTable=??_7CCodaObjectBase@@6B@")
#pragma comment(linker, "/alternatename:?DeleteChangesList@CEAXListener@@QAEXXZ=@Drop@8")
#pragma comment(linker, "/alternatename:?AddBuffer@CEAXListener@@QAEHPAVCEAXBuffer@@@Z=@Add@12")
#pragma comment(linker, "/alternatename:_EAX_NULL_GUID=_NullId")
#pragma comment(linker, "/alternatename:_EAX_PrimaryFXSlotID=_PrimaryId")
#pragma comment(linker, "/alternatename:_EAXPROPERTYID_EAX40_FXSlot0=_Slot0")
#pragma comment(linker, "/alternatename:_EAXPROPERTYID_EAX40_FXSlot1=_Slot1")
#pragma comment(linker, "/alternatename:_EAXPROPERTYID_EAX40_FXSlot2=_Slot2")
#pragma comment(linker, "/alternatename:_EAXPROPERTYID_EAX40_FXSlot3=_Slot3")
// what the object names beside, for other functions and copies in it; the row does not get there
extern "C" void __cdecl Never() { std::printf("a function that this row does not call\n"); std::exit(1); }
#pragma comment(linker, "/alternatename:??_GCCodaObjectBase@@UAEPAXI@Z=_Never")
#pragma comment(linker, "/alternatename:_CodaFree=_Never")
#pragma comment(linker, "/alternatename:??_GCEAXBuffer@@UAEPAXI@Z=_Never")
#pragma comment(linker, "/alternatename:??1CEAXBuffer@@UAE@XZ=_Never")
static void L(int offset, unsigned long value) { g_want[4 + offset / 4].L = value; } static void F(int offset, float value) { g_want[4 + offset / 4].F = value; } static void I(int offset, const Id& id) { std::memcpy(&g_want[4 + offset / 4], &id, 16); }
static void Source(int o, float doppler, float absorption) { int i; for (i = 0; i < 17; ++i) L(o + 4 * i, 0); F(o + 0x1C, 0.25f); F(o + 0x20, 1.5f); F(o + 0x24, 1); F(o + 0x2C, 1); F(o + 0x34, doppler); F(o + 0x40, absorption); L(o + 0x44, 7); }
static void Buffer(int o) { int i; for (i = 20; i < 35; ++i) L(o + 4 * i, 0); L(o + 0x68, 360); L(o + 0x6C, 360); F(o + 0x78, 1); F(o + 0x80, 1); F(o + 0x84, 1.0e9f); }
int main()
{
    int version, i; const Id* const slots[4] = { &Slot0, &Slot1, &Slot2, &Slot3 };
    for (version = 0; version < 4; ++version) {
        std::memset(g_buffer, 0x5A, sizeof(g_buffer)); std::memset(g_want, 0x5A, sizeof(g_want)); std::memset(g_listener, 0, sizeof(g_listener)); g_dropped = g_added = 0; unsigned long changes = 0;
        CHECK(Row(g_self, 0, g_listener, 100 + version, 200 + version, version, &changes) == g_self && changes == 0x7777 && g_dropped == 1 && g_added == 1);
        L(0, (unsigned long)OwnTable); L(4, 0); L(8, 0); L(12, 0x5A5A5A01); L(0x10, version); L(0x14, (unsigned long)g_listener); Source(0x18, 1, 0); Source(0x1C0, 0, 1); Source(0x208, 0, 1); Buffer(0x250); Buffer(0x2DC); I(0x1A0, NullId); I(0x1B0, PrimaryId);
        for (i = 0; i < 4; ++i) { I(0x60 + 0x18 * i, *slots[i]); L(0x70 + 0x18 * i, 0); L(0x74 + 0x18 * i, 0); I(0xC0 + 0x20 * i, *slots[i]); L(0xD0 + 0x20 * i, 0); F(0xD4 + 0x20 * i, 0.25f); F(0xD8 + 0x20 * i, 1.5f); F(0xDC + 0x20 * i, 1); I(0x140 + 0x18 * i, *slots[i]); L(0x150 + 0x18 * i, 0); F(0x154 + 0x18 * i, 1); }
        L(0x368, 0x754); L(0x36C, 0); L(0x370, 100 + version); L(0x378, 200 + version); L(0x37C, 0); L(0x380, 0);
        for (i = 0; i < WORDS; ++i) if (g_buffer[i].L != g_want[i].L) { ++g_bad; std::printf("version %d offset %x: %lx, wanted %lx\n", version, 4 * (i - 4), g_buffer[i].L, g_want[i].L); }
    }
    for (g_throw = 1; g_throw < 3; ++g_throw) {                                            // the row: the base's table stands again after an exception
        std::memset(g_buffer, 0x5A, sizeof(g_buffer)); g_dropped = g_added = 0; unsigned long changes = 5; int caught = 0; try { Row(g_self, 0, g_listener, 1, 2, 3, &changes); } catch (int x) { caught = x; }
        CHECK(caught == 6 + g_throw && g_dropped == 1 && g_added == g_throw - 1 && g_self->L == (unsigned long)BaseTable && changes == 5 && OwnTable != BaseTable);
    }
    if (g_bad) { std::printf("FAIL\n"); return 1; }
    std::printf("01216410_TEST PASS\n");
    return 0;
}
