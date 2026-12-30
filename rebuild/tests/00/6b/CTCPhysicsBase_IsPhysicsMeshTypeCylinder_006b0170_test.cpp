// Behaviour test for 0x006B0170, linked with the row's object: CTCPhysicsBase::IsPhysicsMeshTypeCylinder is true when the virtual GetPhysicsMeshInfo (slot 93) gives null and the parent thing has the type flag 8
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
#pragma comment(linker, "/alternatename:@Function@4=?IsPhysicsMeshTypeCylinder@CTCPhysicsBase@@QBE_NXZ")
int main()
{
    int i; for (i = 0; i < 128; ++i) g_table[i] = (void*)Wrong; g_table[93] = (void*)GetPhysicsMeshInfo;
    Thing thing; Physics physics; physics.Table = g_table; physics.Parent = &thing;
    static const unsigned int infos[5] = { 0, 1, 0x100, 0x80000000, 0x00123400 };
    static const unsigned int flags[7] = { 0, 8, 0xFFFFFFF7, 0xFFFFFFFF, 0x07, 0x800, 0x18 };
    for (i = 0; i < 5; ++i) for (int k = 0; k < 7; ++k) {
        memset(&thing, 0xFF, sizeof thing); if (!(flags[k] & 8)) memset(&thing, 0xF7, sizeof thing); thing.TypeFlags = flags[k];
        g_info = infos[i]; g_calls = 0; g_self = 0; Poison(); CHECK((Function(&physics) & 0xFF) == (infos[i] == 0 && (flags[k] & 8) ? 1u : 0u)); CHECK(g_calls == 1 && g_self == &physics);
    }
    printf(g_fails ? "BAD\n" : "PARITY_OK_006b0170\n");
    return g_fails ? 1 : 0;
}
