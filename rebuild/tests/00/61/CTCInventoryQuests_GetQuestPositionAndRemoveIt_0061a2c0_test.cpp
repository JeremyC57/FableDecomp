// Behaviour test for 0x0061A2C0: CTCInventoryQuests::GetQuestPositionAndRemoveIt(long) -- the place of the quest with this definition (+0x8C), which leaves the list; -1 without one
// Four entries; dead, empty and foreign ones are passed over, the later entries move up and the last one is destroyed.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
static void Dirty() { static unsigned int seed; unsigned char waste[4096]; seed = seed * 69069 + 1; memset(waste, seed >> 16 & 1 ? 0 : 0xA5, sizeof waste); }      // what lies on the stack before the call: 0xA5 or 0
static char* Here() { char here; return &here; }                                                                                     // the height of the stack
extern "C" long __fastcall Function(void* self, void*, long definition);
#pragma comment(linker, "/alternatename:@Function@12=?GetQuestPositionAndRemoveIt@CTCInventoryQuests@@QAEJJ@Z")
struct Pointer { void** table; void* item; }; static unsigned char g_object[0x400], g_thing[5][0xA0]; static long g_room[11]; static int g_shift; static void* g_table[2];
#define g_entry ((Pointer*)(g_room + g_shift))                         // two addresses, with and without the bit 4
 static Pointer* g_destroyed; static int g_deleted;
static void* __fastcall Delete(Pointer* self, void*, unsigned int flags) { CHECK(flags == 0); g_destroyed = self; ++g_deleted; return self; }
static void __stdcall Wrong() { CHECK(!"wrong slot"); }
extern "C" void* __fastcall GetItem(const Pointer* self) { return self->item; }
extern "C" void __fastcall SetItem(Pointer* self, void*, void* item) { self->item = item; }
#pragma comment(linker, "/alternatename:?GetPItem@CBaseIntelligentPointer@@QBEPAVCBaseObject@@XZ=@GetItem@4")
#pragma comment(linker, "/alternatename:?SetPItem@CBaseIntelligentPointer@@QAEXPAVCBaseObject@@@Z=@SetItem@12")
int main()
{
    char* const level = Here();
    g_table[0] = (void*)Delete; g_table[1] = (void*)Wrong;
    for (int count = 0; count <= 4; ++count) for (int empty = 0; empty < 16; ++empty) for (int dead = 0; dead < 16; ++dead) for (int looked = 0; looked < 5; ++looked) {
        int i, found = -1; g_shift = (empty + dead + looked) & 1; memset(g_object, 0x5A, sizeof g_object); g_deleted = 0; g_destroyed = 0; At<Pointer*>(g_object, 0x178) = g_entry; At<Pointer*>(g_object, 0x178 + 4) = g_entry + count;
        for (i = 0; i < 5; ++i) { memset(g_thing[i], 0xFE, 0xA0); At<unsigned short>(g_thing[i], 0x8C) = (unsigned short)(40000 + i); g_thing[i][0x91] = (unsigned char)(0xFE | (dead >> i & 1)); g_entry[i].table = g_table; g_entry[i].item = empty >> i & 1 ? 0 : g_thing[i]; }
        if (looked < count && !(empty >> looked & 1) && !(dead >> looked & 1)) found = looked;
        CHECK((Dirty(), Function(g_object, 0, 40000 + looked)) == found);
        CHECK(At<Pointer*>(g_object, 0x178) == g_entry && At<Pointer*>(g_object, 0x178 + 4) == g_entry + count - (found >= 0) && g_deleted == (found >= 0)); if (found >= 0) CHECK(g_destroyed == g_entry + count - 1);
        for (i = 0; i < count - (found >= 0); ++i) { int from = found >= 0 && i >= found ? i + 1 : i; CHECK(g_entry[i].item == (empty >> from & 1 ? 0 : g_thing[from])); }
    }
    CHECK(Here() == level);
    printf(g_fails ? "0061a2c0_TEST FAIL\n" : "0061a2c0_TEST PASS\n");
    return g_fails ? 1 : 0;
}
