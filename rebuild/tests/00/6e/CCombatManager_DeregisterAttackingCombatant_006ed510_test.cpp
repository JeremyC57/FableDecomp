// Links the row's object: CCombatManager::DeregisterAttackingCombatant(attacker). Expected, for 6000 fights: the attacked creature forgets the attacker (also as the last one, then its attack pattern moves on after a melee sequence), leaves the fight or gets its list anew; the attacker loses its sequences and its target; when nobody attacks it either, it leaves the combatants, a bow is reset (not when the item is going away) and the weapon put away; a sneaking victim is out of danger.
#include <cstdio>
#include <cstdlib>
#include <cstring>
static int g_bad = 0;
#define CHECK(c) do { if (!(c)) { if (++g_bad < 20) std::printf("line %d: %s\n", __LINE__, #c); } } while (0)
template <class T> static T& At(const void* base, int offset) { return *(T*)((char*)base + offset); }
extern "C" void __cdecl Unexpected() { std::printf("unexpected call\n"); std::exit(1); }
extern "C" { long Blank[256]; }
struct Pair { long Id; void* Tc; };
struct Thing { char Data[0x240]; Pair Map[12]; };                    // the parts of CThing the row reads: the component bits (+0x20) and the sorted component map (+0x44)
static void Init(Thing& t) { std::memset(&t, 0, sizeof t); At<Pair*>(&t, 0x44) = At<Pair*>(&t, 0x48) = t.Map; At<Pair*>(&t, 0x4C) = t.Map + 12; }
static void Give(Thing& t, long id, void* tc)
{
    Pair* p = At<Pair*>(&t, 0x48); for (; p > t.Map && p[-1].Id > id; --p) *p = p[-1];
    p->Id = id; p->Tc = tc; ++At<Pair*>(&t, 0x48); At<long>(&t, 0x20 + id / 32 * 4) |= 1L << id % 32;
}
static void Hole(Thing& t, long id, void* next, void* behind)        // the bit of id is set, the map has only id + 1: the search ends behind the last pair
{ Give(t, id + 1, next); At<long>(&t, 0x20 + id / 32 * 4) |= 1L << id % 32; At<Pair*>(&t, 0x48)->Tc = behind; }
struct Node { long Color; Node *Parent, *Left, *Right; unsigned __int64 Id; char Info[0x68]; }; struct Tree { Node* Header; long Count; };
static Node g_nodes[6], g_header; static char g_manager[0x40]; static Thing g_attacker, g_attacked, g_item, g_third; static char *g_mine, *g_theirs; static int g_skew, g_at; static char g_log[40], g_want[40]; static void Step(char c) { if (g_at < 38) g_log[g_at++] = c; }
static int Skew(int n) { return g_skew == 0 ? n / 2 : g_skew == 1 ? 0 : g_skew == 2 ? n - 1 : (n * 7 + 3) % n; }
static Node* Build(int first, int last, Node* up) { if (first >= last) return 0; int m = first + Skew(last - first); Node* n = &g_nodes[m]; n->Color = 1; n->Parent = up; n->Left = Build(first, m, n); n->Right = Build(m + 1, last, n); return n; }
// Strings: real texts in a ring, so that the texts of the empty trace can be read.
struct Str { char* Text; }; static char g_texts[64][200]; static int g_text, g_strings; static char* g_newest;
static Str* Put(Str* s, const char* a, const char* b) { char* t = g_texts[g_text++ % 64]; std::strcpy(t, a); std::strcat(t, b); s->Text = g_newest = t; ++g_strings; return s; }
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=@EndString@4")
extern "C" void __fastcall EndString(Str* self) { CHECK(self->Text != 0); self->Text = 0; --g_strings; }
#pragma comment(linker, "/alternatename:?GFIntToCharString@@YI?AVCCharString@@J@Z=@Number@8")
extern "C" Str* __fastcall Number(Str* result, long value) { char t[20]; std::sprintf(t, "%d", (int)value); return Put(result, t, ""); }
#pragma comment(linker, "/alternatename:??H@YI?AVCCharString@@PBDABV0@@Z=@Join1@12")
extern "C" Str* __fastcall Join1(Str* result, const char* a, const Str* b) { return Put(result, a, b->Text); }
#pragma comment(linker, "/alternatename:??H@YI?AVCCharString@@ABV0@PBD@Z=@Join2@12")
extern "C" Str* __fastcall Join2(Str* result, const Str* a, const char* b) { return Put(result, a->Text, b); }
#pragma comment(linker, "/alternatename:??H@YI?AVCCharString@@ABV0@0@Z=@Join3@12")
extern "C" Str* __fastcall Join3(Str* result, const Str* a, const Str* b) { return Put(result, a->Text, b->Text); }
extern "C" { char Names[16]; }
#pragma comment(linker, "/alternatename:?GDefStringTable@@3VCDefStringTable@@A=_Names")
#pragma comment(linker, "/alternatename:?GetDefName@CThing@@QBE?AVCDefString@@XZ=@DefName@12")
extern "C" long* __fastcall DefName(void* self, int, long* result) { *result = self == &g_attacker ? 5 : self == &g_attacked ? 6 : 7; return result; }
#pragma comment(linker, "/alternatename:?GetString@CDefStringTable@@QBE?AVCCharString@@J@Z=@NameOf@16")
extern "C" Str* __fastcall NameOf(void* self, int, Str* result, long id) { CHECK(self == Names); return Put(result, id == 5 ? "Bandit" : id == 6 ? "Hero" : "?", ""); }
// The pointer that forgets a thing that goes: only its target counts here.
#pragma comment(linker, "/alternatename:??0CBaseIntelligentPointer@@QAE@XZ=@MakePointer@4")
extern "C" void* __fastcall MakePointer(void** self) { self[1] = 0; return self; }
#pragma comment(linker, "/alternatename:??1CBaseIntelligentPointer@@UAE@XZ=@EndPointer@4")
extern "C" void __fastcall EndPointer(void** self) { }
#pragma comment(linker, "/alternatename:?GetPItem@CBaseIntelligentPointer@@QBEPAVCBaseObject@@XZ=@Target@4")
extern "C" void* __fastcall Target(void** self) { return self[1]; }
#pragma comment(linker, "/alternatename:?SetPItem@CBaseIntelligentPointer@@QAEXPAVCBaseObject@@@Z=@SetTarget@12")
extern "C" void __fastcall SetTarget(void** self, int, void* item) { self[1] = item; }
#pragma comment(linker, "/alternatename:?IncrementDefenderAttackPattern@CCombatManager@@AAEXAAUCCombatantInfo@@@Z=@Pattern@12")
extern "C" void __fastcall Pattern(void* self, int, void* info) { CHECK(self == g_manager && info == g_theirs && At<void*>(g_theirs, 0x60) == 0); Step('I'); }
static int g_attackers;
#pragma comment(linker, "/alternatename:?erase@?$_Rb_tree@_KU?$pair@$$CB_KPAVCThingCreatureBase@@@std@@U?$_Select1st@U?$pair@$$CB_KPAVCThingCreatureBase@@@std@@@2@U?$less@_K@2@V?$allocator@U?$pair@$$CB_KPAVCThingCreatureBase@@@std@@@2@@std@@QAEIAB_K@Z=@EraseAttacker@12")
extern "C" unsigned int __fastcall EraseAttacker(void* self, int, const unsigned __int64& id)
{
    char want[200]; CHECK(self == g_theirs + 0x34 && id == At<unsigned __int64>(&g_attacker, 0x18)); std::sprintf(want, "Deregistering combatant Bandit was attacking Hero (who has %d things still attacking)", g_attackers - 1); CHECK(std::strcmp(g_newest, want) == 0); Step('E'); --At<long>(self, 4); return 1;
}
#pragma comment(linker, "/alternatename:?DeregisterAttackedCombatant@CCombatManager@@AAEXAAVCThingCreatureBase@@@Z=@LeaveFight@12")
extern "C" void __fastcall LeaveFight(void* self, int, void* thing) { CHECK(self == g_manager && thing == &g_attacked); Step('D'); }
#pragma comment(linker, "/alternatename:?UpdateAttackingCombatantsList@CCombatManager@@AAEXAAUCCombatantInfo@@_N@Z=@Update@16")
extern "C" void __fastcall Update(void* self, int, void* info, int all) { CHECK((char)all == 1); char want[200]; std::sprintf(want, "deregistered guy but defender is still has %d attackers", g_attackers - 1); CHECK(std::strcmp(g_newest, want) == 0); CHECK(self == g_manager && info == g_theirs); Step('U'); }
#pragma comment(linker, "/alternatename:?IsInMeleeAsAttacked@CThingCreatureBase@@QBE_NXZ=@InMelee@4")
extern "C" bool __fastcall InMelee(void* self) { CHECK(self == &g_attacker && (At<unsigned char>(self, 0x15C) & 4) == 0); Step('M'); return g_nodes[5].Info[0] != 0; }
#pragma comment(linker, "/alternatename:?erase@?$_Rb_tree@_KU?$pair@$$CB_KUCCombatantInfo@@@std@@U?$_Select1st@U?$pair@$$CB_KUCCombatantInfo@@@std@@@2@U?$less@_K@2@V?$allocator@U?$pair@$$CB_KUCCombatantInfo@@@std@@@2@@std@@QAEIAB_K@Z=@EraseCombatant@12")
extern "C" unsigned int __fastcall EraseCombatant(void* self, int, const unsigned __int64& id) { CHECK(self == g_manager + 0x10 && id == At<unsigned __int64>(&g_attacker, 0x18)); Step('C'); return 1; }
static char g_carrying, g_weapon, g_stealth; static Thing* g_held; static bool g_bow;
#pragma comment(linker, "/alternatename:?GetThingInPrimarySlot@CTCCarrying@@QBEPAVCThing@@XZ=@Held@4")
extern "C" void* __fastcall Held(void* self) { CHECK(self == &g_carrying); Step('P'); return g_held; }
#pragma comment(linker, "/alternatename:?IsProjectileWeapon@CTCWeapon@@QBE_NXZ=@IsBow@4")
extern "C" bool __fastcall IsBow(void* self) { CHECK(self == &g_weapon); Step('J'); return g_bow; }
#pragma comment(linker, "/alternatename:?ResetAiming@CTCWeapon@@QAEXXZ=@ResetAiming@4")
extern "C" void __fastcall ResetAiming(void* self) { CHECK(self == &g_weapon); Step('R'); }
#pragma comment(linker, "/alternatename:?CreatureUnsheathWeapon@CCombatManager@@QAEXAAVCThingCreatureBase@@W4EUnsheatheWeaponType@@@Z=@Unsheath@16")
extern "C" void __fastcall Unsheath(void* self, int, void* thing, int type) { CHECK(self == g_manager && thing == &g_attacker && type == 3); Step('W'); }
#pragma comment(linker, "/alternatename:?SetAsInDanger@CTCStealth@@QAEXABVCThing@@W4EDangerStatus@NStealth@@@Z=@InDanger@16")
extern "C" void __fastcall InDanger(void* self, int, const void* thing, int status) { CHECK(self == &g_stealth && thing == &g_attacker && status == 0); Step('S'); }
struct Sequence { void** Table; bool Melee, Breaks; }; struct Counted { Sequence* What; void* Refs; }; static Sequence g_sequences[3]; static Counted g_list[4];
extern "C" bool __fastcall IsMelee(Sequence* self) { return self->Melee; }
extern "C" bool __fastcall IsBreak(Sequence* self) { return self->Breaks; }
static void* g_table[9]; static void* g_defTable[2]; static int g_destroyed;
class CCombatSequenceBase; template <class T> class CCountedPointer { T* What; void* Refs; };
namespace std { struct __false_type { }; template <class I> void __fastcall __destroy_aux(I first, I last, const __false_type&) { CHECK((void*)last == At<void*>(g_mine, 0x2C)); g_destroyed = last - first; Step('X'); } template void __fastcall __destroy_aux(CCountedPointer<CCombatSequenceBase>*, CCountedPointer<CCombatSequenceBase>*, const __false_type&); }
static int g_next = 7; static int Next(int limit) { g_next = g_next * 1103 + 12345 & 0x7FFFFFF; return (g_next >> 7) % limit; }
static void Put(Thing& t, long id, void* tc, int how) { if (how == 1) Give(t, id, tc); else if (how == 2) Hole(t, id, &g_third, tc); }
// Every other component bit is set: only the right one may count.
static void Mask(Thing& t, long id, bool has) { std::memset(&t.Data[0x20], 0xFF, 0x14); if (!has) At<long>(&t, 0x20 + id / 32 * 4) &= ~(1L << id % 32); }
extern "C" void __fastcall Row(void* self, int, void* attacker);
#pragma comment(linker, "/alternatename:@Row@12=?DeregisterAttackingCombatant@CCombatManager@@AAEXAAVCThingCreatureBase@@@Z")
int main()
{
    static const unsigned __int64 ids[5] = { 1, 0x7FFFFFFF00000005ui64, 0x8000000000000000ui64, 0x8000000000000001ui64, 0xFFFFFFFF00000000ui64 }; int round, i; g_table[7] = (void*)IsMelee; g_table[8] = (void*)IsBreak;
    for (round = 0; round < 6000; ++round) {
        int n = 2 + Next(4), a = Next(n), b = (a + 1 + Next(n - 1)) % n; g_skew = Next(4); std::memset(g_nodes, 0x5A, sizeof g_nodes); for (i = 0; i < 5; ++i) g_nodes[i].Id = ids[i]; g_header.Parent = Build(0, n, &g_header); g_header.Left = g_nodes; g_header.Right = g_nodes + n - 1; At<void*>(g_manager, 0x10) = &g_header; At<long>(g_manager, 0x14) = n;
        Init(g_attacker); Init(g_attacked); Init(g_item); At<unsigned __int64>(&g_attacker, 0x18) = ids[a]; At<unsigned __int64>(&g_attacked, 0x18) = ids[b]; g_mine = g_nodes[a].Info; g_theirs = g_nodes[b].Info; g_attackers = 1 + Next(3);
        int last = Next(3), current = Next(4) - 1, melee = Next(2), carry = Next(3), stealth = Next(3), item = Next(5); bool dying = item == 1 || item > 2 && Next(4) == 0, attacked = Next(3) == 0, puts = Next(2) != 0; long tree[2]; g_bow = Next(2) != 0; g_nodes[5].Info[0] = attacked; (void)tree;
        for (i = 0; i < 3; ++i) { g_sequences[i].Table = g_table; g_sequences[i].Melee = i == current && melee; g_sequences[i].Breaks = i == current && Next(2); g_list[i].What = &g_sequences[i]; } bool moves = current >= 0 && (g_sequences[current].Melee || g_sequences[current].Breaks);
        At<void*>(g_mine, 4) = &g_attacked; At<int>(g_mine, 0x24) = current; At<void*>(g_mine, 0x28) = g_list; At<void*>(g_mine, 0x2C) = g_list + 3; At<long>(g_theirs, 0x38) = g_attackers; At<void*>(g_theirs, 0x60) = last == 0 ? &g_attacker : last == 1 ? &g_third : 0;
        At<unsigned char>(&g_attacker, 0x15C) = 0xFF; Put(g_attacker, 0x46, &g_carrying, carry); Put(g_attacked, 0x36, &g_stealth, stealth); g_held = item ? &g_item : 0; At<unsigned char>(&g_item, 0x91) = dying ? 1 : 0xFE; if (item > 2) Put(g_item, 0x48, &g_weapon, item - 2);
        if (Next(2)) { Mask(g_attacker, 0x46, carry != 0); Mask(g_attacked, 0x36, stealth != 0); Mask(g_item, 0x48, item > 2); }
        static long def[0x60]; def[0] = (long)g_defTable; def[1] = 9; At<unsigned char>(def, 0x148) = puts ? 0x20 : 0xDF; At<void*>(&g_attacker, 0x70) = def;
        char* w = g_want; std::memset(g_want, 0, sizeof g_want); std::memset(g_log, 0, sizeof g_log); g_at = g_strings = 0; g_destroyed = -1; if (last == 0 && moves) *w++ = 'I'; *w++ = 'E'; *w++ = g_attackers == 1 ? 'D' : 'U'; *w++ = 'X'; *w++ = 'M';
        if (!attacked) { *w++ = 'C'; if (carry) { *w++ = 'P'; if (item > 2 && !dying) { *w++ = 'J'; if (g_bow) *w++ = 'R'; } } if (puts) *w++ = 'W'; } if (stealth) *w++ = 'S';
        Row(g_manager, 0, &g_attacker); CHECK(std::strcmp(g_log, g_want) == 0); CHECK(g_strings == 0); CHECK(g_destroyed == 3 && At<void*>(g_mine, 0x28) == g_list && At<void*>(g_mine, 0x2C) == g_list); CHECK(At<void*>(g_mine, 4) == 0 && At<int>(g_mine, 0x24) == current);
        CHECK(At<void*>(g_theirs, 0x60) == (last == 1 ? &g_third : 0)); CHECK(def[1] == 9); CHECK(At<unsigned char>(&g_attacker, 0x15C) == 0xFB); CHECK(At<long>(g_theirs, 0x38) == g_attackers - 1); CHECK(At<unsigned __int64>(&g_attacker, 0x18) == ids[a]);
    }
    if (g_bad) { std::printf("FAIL\n"); return 1; }
    std::printf("006ed510_TEST PASS\n");
    return 0;
}
// Everything else that the object names: never reached.
