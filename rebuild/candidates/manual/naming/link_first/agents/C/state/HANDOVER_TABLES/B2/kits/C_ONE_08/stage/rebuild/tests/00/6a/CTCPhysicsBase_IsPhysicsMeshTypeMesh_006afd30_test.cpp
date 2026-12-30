// Behaviour test for 0x006AFD30, linked with the row's object: CTCPhysicsBase::IsPhysicsMeshTypeMesh is true when the virtual GetPhysicsMeshInfo (slot 93) gives anything but null
#include <stdio.h>
#include <string.h>
static int g_fails, g_calls; static void* g_self; static unsigned int g_info;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
struct Physics { void** Table; struct Thing* Parent; };                              // CTCPhysicsBase: its class table, then ParentThing at +4
struct Thing { unsigned char Before[0x6c]; unsigned int TypeFlags; unsigned char After[16]; };   // CThing: TypeFlags at +0x6C
static void Wrong() { ++g_fails; printf("another slot than 93 was called\n"); }
static unsigned int __fastcall GetPhysicsMeshInfo(void* self) { ++g_calls; g_self = self; return g_info; }
static void* g_table[128]; static int g_sink; static void Poison() { unsigned char b[600]; memset(b, 0x5B, sizeof b); g_sink += b[g_fails & 511]; }
extern "C" unsigned int __fastcall Function(const Physics* self);                    // a bool: only al counts
#pragma comment(linker, "/alternatename:@Function@4=?IsPhysicsMeshTypeMesh@CTCPhysicsBase@@QBE_NXZ")
int main()
{
    int i; for (i = 0; i < 128; ++i) g_table[i] = (void*)Wrong; g_table[93] = (void*)GetPhysicsMeshInfo;
    Thing thing; Physics physics; physics.Table = g_table; physics.Parent = &thing;
    static const unsigned int infos[5] = { 0, 1, 0x100, 0x80000000, 0x00123400 };
    physics.Parent = 0;                                                                // the parent is not looked at
    for (i = 0; i < 5; ++i) { g_info = infos[i]; g_calls = 0; g_self = 0; Poison(); CHECK((Function(&physics) & 0xFF) == (infos[i] != 0 ? 1u : 0u)); CHECK(g_calls == 1 && g_self == &physics); }
    printf(g_fails ? "BAD\n" : "006afd30_TEST PASS\n");
    return g_fails ? 1 : 0;
}
