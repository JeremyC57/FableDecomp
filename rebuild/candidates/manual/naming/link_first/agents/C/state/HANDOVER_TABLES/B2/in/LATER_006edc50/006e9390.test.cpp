// Behaviour test for 0x006E9390: CCombatManager::GetCombatantInfo(const CThingCreatureBase&) -- the record of the creature, found by its unique ID
// Three records whose keys differ in the low or the high half only; every key and its neighbours, a missing key gives the place behind the last record.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
static void Dirty() { static unsigned int seed; unsigned char waste[4096]; seed = seed * 69069 + 1; memset(waste, seed >> 16 & 1 ? 0 : 0xA5, sizeof waste); }      // what lies on the stack before the call: 0xA5 or 0
static char* Here() { char here; return &here; }                                                                                     // the height of the stack
extern "C" void __cdecl Unused() { printf("unexpected call\n"); exit(1); }                                  // what only other functions of the file use
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@ABV0@@Z=_Unused")
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=_Unused")
#pragma comment(linker, "/alternatename:??H@YI?AVCCharString@@ABV0@0@Z=_Unused")
#pragma comment(linker, "/alternatename:??H@YI?AVCCharString@@ABV0@PBD@Z=_Unused")
#pragma comment(linker, "/alternatename:?GDefStringTable@@3VCDefStringTable@@A=_Unused")
#pragma comment(linker, "/alternatename:?GetDefName@CThing@@QBE?AVCDefString@@XZ=_Unused")
#pragma comment(linker, "/alternatename:?GetFrameAsString@CWorld@@SI?AVCCharString@@XZ=_Unused")
#pragma comment(linker, "/alternatename:?GetString@CDefStringTable@@QBE?AVCCharString@@J@Z=_Unused")
#pragma comment(linker, "/alternatename:?RegisterAttackedCombatant@CCombatManager@@AAEXAAVCThingCreatureBase@@0@Z=_Unused")
#pragma comment(linker, "/alternatename:?RegisterAttackingCombatant@CCombatManager@@AAEXAAVCThingCreatureBase@@0_N@Z=_Unused")
#pragma comment(linker, "/alternatename:?UpdateAttackingCombatantsList@CCombatManager@@AAEXAAUCCombatantInfo@@_N@Z=_Unused")
extern "C" void* __fastcall Function(void* self, void*, const void* creature);
#pragma comment(linker, "/alternatename:@Function@12=?GetCombatantInfo@CCombatManager@@AAEAAUCCombatantInfo@@ABVCThingCreatureBase@@@Z")
static unsigned char g_manager[0x40], g_creature[0x40], g_node[4][0x40];
int main()
{
    char* const level = Here();
    static const unsigned __int64 keys[3] = { 0x5566778811223343, 0x5566778811223344, 0x5566778911223344 };                                                               // the tree: head, root, the smaller and the greater one
    At<void*>(g_manager, 0x10) = g_node[0]; At<void*>(g_node[0], 4) = g_node[2]; At<void*>(g_node[2], 8) = g_node[1]; At<void*>(g_node[2], 12) = g_node[3]; for (int n = 0; n < 3; ++n) At<unsigned __int64>(g_node[n + 1], 0x10) = keys[n];
    for (int k = 0; k < 3; ++k) for (int shift = 0; shift < 64; shift += 32) for (int step = -1; step < 2; ++step) {
        const unsigned __int64 key = keys[k] + ((__int64)step << shift); int found = 0; for (int n = 0; n < 3; ++n) if (keys[n] == key) found = n + 1; memset(g_creature, 0x5A, sizeof g_creature); At<unsigned __int64>(g_creature, 0x18) = key;
        CHECK((Dirty(), Function(g_manager, 0, g_creature)) == g_node[found] + 0x18 && At<unsigned __int64>(g_creature, 0x18) == key);
    }
    CHECK(Here() == level);
    printf(g_fails ? "006e9390_TEST FAIL\n" : "006e9390_TEST PASS\n");
    return g_fails ? 1 : 0;
}
