// Behaviour test for 0x006ED8C0, CCombatManager::DeregisterAttackedCombatant. It links the row's object, its copy of the lookup in Combatants (0x006F0250) included.
// The record of the creature is found by both halves of its number. With attackers, each one is deregistered, the first one of the list each time, and nothing else happens. Without
// attackers the last attacker, the attack pattern and its index are cleared, the bit MeleeAttacked is dropped, and the record goes unless the creature attacks somebody itself.
#include <cstdio>
#include <cstdlib>
#include <cstring>

#pragma comment(linker, "/alternatename:@Deregister@12=?DeregisterAttackedCombatant@CCombatManager@@AAEXAAVCThingCreatureBase@@@Z")
#pragma comment(linker, "/alternatename:?DeregisterAttackingCombatant@CCombatManager@@AAEXAAVCThingCreatureBase@@@Z=@DeregisterAttacker@12")
#pragma comment(linker, "/alternatename:??0CBaseIntelligentPointer@@QAE@XZ=@PointerConstructor@4")
#pragma comment(linker, "/alternatename:??1CBaseIntelligentPointer@@UAE@XZ=@PointerDestructor@4")
#pragma comment(linker, "/alternatename:?SetPItem@CBaseIntelligentPointer@@QAEXPAVCBaseObject@@@Z=@SetPItem@12")
#pragma comment(linker, "/alternatename:?GetPItem@CBaseIntelligentPointer@@QBEPAVCBaseObject@@XZ=@GetPItem@4")
#pragma comment(linker, "/alternatename:?IsInMeleeAsAttacker@CThingCreatureBase@@QBE_NXZ=@IsAttacker@4")
#pragma comment(linker, "/alternatename:?erase@?$_Rb_tree@_KU?$pair@$$CB_KUCCombatantInfo@@@std@@U?$_Select1st@U?$pair@$$CB_KUCCombatantInfo@@@std@@@2@U?$less@_K@2@V?$allocator@U?$pair@$$CB_KUCCombatantInfo@@@std@@@2@@std@@QAEIAB_K@Z=@Erase@12")
#pragma comment(linker, "/alternatename:??_G?$CIntelligentPointer@VCThing@@@@UAEPAXI@Z=_Unexpected")

extern "C" void Unexpected() { std::printf("FAIL unexpected call\n"); std::exit(2); }
extern "C" void __fastcall Deregister(void* manager, int, void* attacked);

// The manager (Combatants +0x10), three records in a tree, the creature (number +0x18, bits +0x15C), two attackers
struct Node { long Color; Node* Parent; Node* Left; Node* Right; unsigned long Key[2]; unsigned char* Bytes() { return (unsigned char*)this; } };
static unsigned long g_manager[0x60 / 4]; static unsigned long g_records[4][0xa0 / 4]; static unsigned long g_attacked[0x200 / 4], g_attackers[2][0x200 / 4]; static Node g_list, g_attackerNodes[2][2];
static Node* Record(int at) { return (Node*)g_records[at]; }                                 // 0 is the head of the tree
static unsigned long& Word(int at, int offset) { return g_records[at][offset / 4]; }        // of a record: Attackers +0x4C (head, count +0x50), PLastAttacker +0x74, PAttackPattern +0x7C, index +0x80
static bool g_bad, g_attacks; static char g_log[40]; static int g_n; static void Check(bool good) { if (!good) g_bad = true; } static void Log(char c) { if (g_n < 39) g_log[g_n++] = c; g_log[g_n] = 0; }

extern "C" void __fastcall DeregisterAttacker(void* manager, int, void* attacker) { Check(manager == g_manager); Log(attacker == g_attackers[0] ? '1' : attacker == g_attackers[1] ? '2' : '?'); g_list.Left = g_attackerNodes[1]; }   // now the second one is the first
static void* g_temporary;
extern "C" void* __fastcall PointerConstructor(void** pointer) { pointer[1] = (void*)0x77; g_temporary = pointer; Log('c'); return pointer; }
extern "C" void __fastcall PointerDestructor(void** pointer) { Check(pointer == g_temporary); Log('x'); }
extern "C" void* __fastcall GetPItem(void* const* pointer) { return pointer[1]; }
extern "C" void __fastcall SetPItem(void** pointer, int, void* item) { pointer[1] = item; Log(pointer == g_temporary ? 't' : (void*)pointer == (void*)&Word(1, 0x74) ? 'l' : '?'); }
extern "C" bool __fastcall IsAttacker(const void* creature) { Check(creature == g_attacked); Log('i'); Check(!(g_attacked[0x15c / 4] & 8)); return g_attacks; }   // the bit is gone by now
extern "C" unsigned int __fastcall Erase(void* map, int, const unsigned long* key) { Check(map == g_manager + 4 && key[0] == g_attacked[6] && key[1] == g_attacked[7]); Log('e'); return 1; }
static void* g_table[2]; static struct { void** Table; long Count; } g_pattern = { g_table, 0 };
static void __fastcall DestroyPattern(void* pattern) { Check(pattern == &g_pattern && g_pattern.Count == 0); Log('p'); }

static void Run(const char* name, unsigned long low, unsigned long high, int attackers, long patterns, bool attacks, const char* expected)
{
    int i; std::memset(g_records, 0, sizeof g_records); g_n = 0; g_log[0] = 0; g_attacks = attacks; g_table[0] = (void*)&Unexpected; g_table[1] = (void*)&DestroyPattern;
    // the tree: record 2 at the root (number 5:9), left of it record 1 (the creature), right of it record 3 (number 0:10)
    Record(0)->Parent = Record(2); Record(2)->Key[0] = 5; Record(2)->Key[1] = 9; Record(2)->Left = Record(1); Record(2)->Right = Record(3); Record(1)->Parent = Record(3)->Parent = Record(2); Record(2)->Parent = Record(0);
    Record(1)->Key[0] = low; Record(1)->Key[1] = high; Record(3)->Key[1] = 10; g_manager[4] = (unsigned long)Record(0); g_manager[5] = 3;
    g_attacked[6] = low; g_attacked[7] = high; g_attacked[0x15c / 4] = 0xffffffff;
    for (i = 1; i < 4; ++i) { Word(i, 0x78) = 0x55; Word(i, 0x80) = 7; Word(i, 0x50) = 0; }
    g_list.Left = g_attackerNodes[0]; for (i = 0; i < 2; ++i) *(void**)(g_attackerNodes[i]->Bytes() + 0x18) = g_attackers[i];
    Word(1, 0x4c) = (unsigned long)&g_list; Word(1, 0x50) = attackers; g_pattern.Count = patterns; Word(1, 0x7c) = patterns ? (unsigned long)&g_pattern : 0;
    Deregister(g_manager, 0, g_attacked);
    if (std::strcmp(g_log, expected)) { std::printf("%s: %s, expected %s\n", name, g_log, expected); g_bad = true; }
    if (attackers > 0) Check(Word(1, 0x78) == 0x55 && Word(1, 0x80) == 7 && g_attacked[0x15c / 4] == 0xffffffff && g_pattern.Count == patterns);
    else Check(Word(1, 0x78) == 0 && Word(1, 0x7c) == 0 && Word(1, 0x80) == 0xffffffff && g_attacked[0x15c / 4] == 0xfffffff7 && g_pattern.Count == (patterns ? patterns - 1 : 0));
    for (i = 2; i < 4; ++i) Check(Word(i, 0x78) == 0x55 && Word(i, 0x80) == 7);      // the other records stay
}

int main()
{
    Run("two attackers", 7, 8, 2, 1, false, "12");
    Run("one attacker", 7, 8, 1, 0, true, "1");
    Run("no attacker, attacks itself", 7, 8, 0, 1, true, "ctlxpi");
    Run("no attacker, pattern used elsewhere", 4, 9, 0, 2, false, "ctlxie");
    Run("no pattern", 0xffffffff, 8, 0, 0, false, "ctlxie");
    if (g_bad) { std::printf("006ed8c0_TEST FAIL\n"); return 1; }
    std::printf("006ed8c0_TEST PASS\n"); return 0;
}
