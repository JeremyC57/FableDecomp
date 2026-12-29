// Behaviour test for 0x004B1D30 CQuestManager::SetQuestAsCompleted, linked with the row's object.
// The three functions stand in one file (0x004B1D30's, as in quest_manager.cpp), so the test links that object. Every function it calls is a stub that writes
// a short entry into a log: who is called, with what. Things and components are bytes at the offsets that Fable.exe reads.
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
static char g_log[4096]; static int g_fail = 0;
static void Log(const char* f, long a, long b, long c, long d) { char t[160]; sprintf(t, f, a, b, c, d); if (strlen(g_log) + strlen(t) < sizeof(g_log)) strcat(g_log, t); }
static void Check(int line, const char* want) { if (strcmp(g_log, want)) { printf("FAIL line %d\n got  %s\n want %s\n", line, g_log, want); g_fail = 1; } g_log[0] = 0; }
#define CHECK(c) do { if (!(c)) { printf("FAIL line %d: %s\n", __LINE__, #c); g_fail = 1; } } while (0)

struct Pair { long Key; void* Tc; };
struct Thing {                                     // the head of a CThing: the component bits at +0x20, the sorted component map at +0x44
    unsigned char Data[0x100]; Pair Map[12]; int Count;
    void Clear() { memset(Data, 0, sizeof(Data)); Count = 0; Bind(); }
    void Bind() { Pair** v = (Pair**)(Data + 0x44); v[0] = Map; v[1] = v[2] = Map + Count; }
    void Give(long key, void* tc) { Data[0x20 + key / 8] |= 1 << (key % 8); int i = Count++; while (i > 0 && Map[i - 1].Key > key) { Map[i] = Map[i - 1]; --i; } Map[i].Key = key; Map[i].Tc = tc; Bind(); }
};
static unsigned char g_qm[0x100], g_world[0x200], g_messages[4], g_players[4], g_player[4], g_ui[4], g_stats[0x100], g_card[0x40], g_quest[0x40], g_bag[3][4], g_item[2][4], g_pos[12], g_table[4];
static Thing g_hero, g_cardThing, g_object[2];
static void* g_main[8];
static Thing* g_heroNow; static Thing* g_cardNow; static void* g_questNow; static long g_index, g_core, g_space, g_bagType;
struct Def { void** Vtable; long RefCount; unsigned char Pad[0x4c - 8]; long* First; long* Last; long* End; };   // CQuestCardDef: the reward objects at +0x4c
static Def g_def; static long g_defs[2]; static int g_released;
static long Id(const void* p)
{
    static const void* const known[] = { g_qm, g_world, g_messages, g_players, g_player, &g_hero, g_ui, g_stats, g_card, &g_cardThing, g_bag[0], g_bag[1], g_bag[2], g_item[0], g_item[1], &g_object[0], &g_object[1], g_pos, g_table, g_quest, g_qm + 0x58, g_qm + 0x60 };
    for (int i = 0; i < sizeof(known) / sizeof(known[0]); ++i) if (known[i] == p) return "qwmpPhusctABCijxyvTaLK"[i];
    return (long)p == 0x1111 ? 'N' : (long)p == 0x2222 ? 'R' : p == 0 ? '0' : '?';
}
extern "C" {
void* fix_main = g_main; long fix_table;
long __fastcall fix_index(void* self, int, void* name) { Log("I%c%c ", Id(self), Id(name), 0, 0); return g_index; }
void* __fastcall fix_message(void* self, int, long type, long radius, const float* at, void* a, void* b, long c, long d, long index)
{ Log("M%c%ld,%ld", Id(self), type, radius, 0); Log(",%ld,%ld ", index, a == 0 && b == 0 && c == 0 && d == 0 && at[0] == 0 && at[1] == 0 && at[2] == 0, 0, 0); return 0; }
void* __fastcall fix_mainplayer(void* self) { CHECK(self == g_players); return g_player; }
void* __fastcall fix_creature(void* self) { CHECK(self == g_player); return g_heroNow; }
void __fastcall fix_activate(void* self, int, long type, void* name, long flag, void** reason, long offer) { Log("U%c%ld%c%ld", Id(self), type, Id(name), flag & 0xff); Log(",%c%ld ", Id(reason) == '?' ? Id(*reason) : Id(reason), offer & 0xff, 0, 0); }
long __fastcall fix_finish(void* self, int, void* name) { Log("F%c%c ", Id(self), Id(name), 0, 0); return 1; }
void* __fastcall fix_questcard(void* self, int, void* name) { Log("G%c%c ", Id(self), Id(name), 0, 0); return g_cardNow; }
void* __fastcall fix_defname(void* self, int, long* result) { Log("D%c ", Id(self), 0, 0, 0); *result = 77; return result; }
void* __fastcall fix_getstring(void* self, int, long* result, long at) { CHECK(self == &fix_table); Log("S%ld ", at, 0, 0, 0); *result = 0x4444; return result; }
void __fastcall fix_removeif(void* self, int, long* name) { Log("X%c%lx ", Id(self), name == (long*)0x1111 ? 0x1111 : *name, 0, 0); }
void __fastcall fix_strdtor(long* self) { Log("~%lx ", *self, 0, 0, 0); }
void __fastcall fix_available(void* self, int, void* name, long flag) { Log("V%c%c%ld ", Id(self), Id(name), flag & 0xff, 0); }
void* __fastcall fix_widector(void** self, int, const unsigned short* text) { CHECK(text[0] == 0); *self = (void*)0x2222; return self; }
void __fastcall fix_widedtor(void** self) { CHECK(*self == (void*)0x2222); Log("W ", 0, 0, 0, 0); }
void* __fastcall fix_ipctor(void** self, int, void* thing) { self[2] = thing; return self; }
void __fastcall fix_ipdtor(void** self) { Log("p%c ", Id(self[2]), 0, 0, 0); }
void __fastcall fix_pushcard(void* self, int, void** pointer) { Log("K%c%c ", Id(self), Id(pointer[2]), 0, 0); }
long __fastcall fix_iscore(void* self) { CHECK(self == g_card); return g_core; }
void __fastcall fix_money(void* self, int, long n, long flag) { Log("$%c%ld,%ld ", Id(self), n, flag & 0xff, 0); }
void __fastcall fix_reward(void* self, int, long n) { Log("r%c%ld ", Id(self), n, 0, 0); }
void __fastcall fix_renown(void* self, int, long n) { Log("n%c%ld ", Id(self), n, 0, 0); }
void* __fastcall fix_strctor(long* self, int, const char* text, long length) { CHECK(text[0] == 0 && length == -1); *self = 0x5555; return self; }
void* __fastcall fix_getpos(void* self) { CHECK(self == &g_hero); return g_pos; }
void* __fastcall fix_create(long def, void* at, long player, void* set, unsigned long flags, long* name)
{ Log("O%ld%c%ld", def, Id(at), player, 0); Log(",%ld%ld,%lx ", set == 0, flags, *name, 0); return def == 0 ? 0 : &g_object[def - 1]; }
long __fastcall fix_bagtype(void* self) { Log("T%c ", Id(self), 0, 0, 0); return g_bagType; }
long __fastcall fix_space(void* self, int, long def) { Log("s%c%lx ", Id(self), def, 0, 0); return g_space; }
long __fastcall fix_add(void* self, int, void* bag, long a, long b, long c, long d, long e) { Log("A%c%c%lx", Id(self), Id(bag), (a & 0xff) << 12 | (b & 0xff) << 8 | c << 4 | (d & 0xff), 0); Log("%ld ", e & 0xff, 0, 0, 0); return 1; }
void __fastcall fix_removecard(void* self, int, void* name) { Log("C%c%c ", Id(self), Id(name), 0, 0); }
void __fastcall fix_persist(void* self, int, long flag) { Log("P%c%ld ", Id(self), flag & 0xff, 0, 0); }
void* __fastcall fix_quest(void* self, int, void* name) { Log("Q%c%c ", Id(self), Id(name), 0, 0); return g_questNow; }
long __fastcall fix_autosave(void* self, int, long force) { Log("Z%c%ld ", Id(self), force & 0xff, 0, 0); return 1; }
void __fastcall fix_checkpoint() { Log("E ", 0, 0, 0, 0); }
}
void __fastcall ReleaseDef(void* self) { CHECK(self == &g_def); ++g_released; }
static void* g_defVtable[2] = { 0, (void*)ReleaseDef };
#pragma comment(linker, "/alternatename:?PMainGameComponent@CMainGameComponent@@1PAV1@A=_fix_main")
#pragma comment(linker, "/alternatename:?GDefStringTable@@3VCDefStringTable@@A=_fix_table")
#pragma comment(linker, "/alternatename:?GetIndexFromRegisteredQuest@CQuestManager@@QBEJABVCCharString@@@Z=@fix_index@12")
#pragma comment(linker, "/alternatename:?AddMessage@CMessageEventManager@@QAEPAVCMessageEvent@@W4EMessageEventType@@KABVC3DVector@@PAVCThing@@2MMJ@Z=@fix_message@40")
#pragma comment(linker, "/alternatename:?GetMainPlayer@CPlayerManager@@QAEAAVCPlayer@@XZ=@fix_mainplayer@4")
#pragma comment(linker, "/alternatename:?GetPControlledCreature@CPlayer@@QBEPAVCThingPlayerCreature@@XZ=@fix_creature@4")
#pragma comment(linker, "/alternatename:?Activate@CTCQuestCompletionUI@@QAEXW4CompletionType@1@ABVCCharString@@_NABVCWideString@@2@Z=@fix_activate@28")
#pragma comment(linker, "/alternatename:?OnQuestFinishScreenDisplayed@CQuestManager@@QAE_NABVCCharString@@@Z=@fix_finish@12")
#pragma comment(linker, "/alternatename:?GetActiveQuestCardFromScriptName@CQuestManager@@QBEPAVCThing@@ABVCCharString@@@Z=@fix_questcard@12")
#pragma comment(linker, "/alternatename:?GetDefName@CThing@@QBE?AVCDefString@@XZ=@fix_defname@12")
#pragma comment(linker, "/alternatename:?GetString@CDefStringTable@@QBE?AVCCharString@@J@Z=@fix_getstring@16")
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=@fix_strdtor@4")
#pragma comment(linker, "/alternatename:?RemoveActiveQuestCardAndMakeAvailableAgain@CQuestManager@@QAEXABVCCharString@@_N@Z=@fix_available@16")
#pragma comment(linker, "/alternatename:??0CWideString@@QAE@PBG@Z=@fix_widector@12")
#pragma comment(linker, "/alternatename:??1CWideString@@QAE@XZ=@fix_widedtor@4")
#pragma comment(linker, "/alternatename:??0?$CIntelligentPointer@VCThing@@@@QAE@PAVCThing@@@Z=@fix_ipctor@12")
#pragma comment(linker, "/alternatename:??1CBaseIntelligentPointer@@UAE@XZ=@fix_ipdtor@4")
#pragma comment(linker, "/alternatename:?push_back@?$list@V?$CIntelligentPointer@VCThing@@@@V?$allocator@V?$CIntelligentPointer@VCThing@@@@@std@@@std@@QAEXABV?$CIntelligentPointer@VCThing@@@@@Z=@fix_pushcard@12")
#pragma comment(linker, "/alternatename:?IsCore@CTCQuestCard@@QBE_NXZ=@fix_iscore@4")
#pragma comment(linker, "/alternatename:?AddMoney@CTCHeroStats@@QAEXJ_N@Z=@fix_money@16")
#pragma comment(linker, "/alternatename:?AddRewardMoney@CTCHeroStats@@QAEXJ@Z=@fix_reward@12")
#pragma comment(linker, "/alternatename:?AddRenown@CTCHeroStats@@QAEXJ@Z=@fix_renown@12")
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@PBDJ@Z=@fix_strctor@16")
#pragma comment(linker, "/alternatename:?GetPos@CThing@@QBEABVC3DVector@@XZ=@fix_getpos@4")
#pragma comment(linker, "/alternatename:?Create@CThingObject@@SIPAV1@JABVC3DVector@@JPBVCRightHandedSet@@KABVCCharString@@@Z=@fix_create@24")
#pragma comment(linker, "/alternatename:?GetInventoryType@CTCInventoryItem@@QBE?AW4ETCInterfaceType@@XZ=@fix_bagtype@4")
#pragma comment(linker, "/alternatename:?IsSpaceInInventoryForItem@CTCInventoryBase@NInventory@@QBE_NJ@Z=@fix_space@12")
#pragma comment(linker, "/alternatename:?AddToInventory@CTCInventoryItem@@QAE_NAAVCTCInventoryBase@NInventory@@_N1J11@Z=@fix_add@32")
#pragma comment(linker, "/alternatename:?RemoveActiveQuestCard@CQuestManager@@QAEXABVCCharString@@@Z=@fix_removecard@12")
#pragma comment(linker, "/alternatename:?SetQuestPersistFlagForAllItems@CTCInventoryBase@NInventory@@QAEX_N@Z=@fix_persist@12")
#pragma comment(linker, "/alternatename:?GetActiveQuestFromScriptName@CQuestManager@@QBEPAVCActiveQuest@1@ABVCCharString@@@Z=@fix_quest@12")
#pragma comment(linker, "/alternatename:?AutoSave@CWorld@@QAE_N_N@Z=@fix_autosave@12")
#pragma comment(linker, "/alternatename:?DeleteCheckPointSave@CWorld@@SIXXZ=@fix_checkpoint@0")
static void Reset()
{
    memset(g_qm, 0x5A, sizeof(g_qm)); memset(g_world, 0x5A, sizeof(g_world)); memset(g_card, 0, sizeof(g_card)); memset(g_quest, 0x5A, sizeof(g_quest)); memset(g_stats, 0, sizeof(g_stats));
    g_main[7] = g_players; *(void**)(g_qm + 0x7c) = g_world; *(void**)(g_world + 0x60) = g_messages;
    g_hero.Clear(); g_cardThing.Clear(); g_object[0].Clear(); g_object[1].Clear();
    g_hero.Give(4, g_stats); g_hero.Give(0xfc, g_ui); g_cardThing.Give(0x6c, g_card);
    g_def.Vtable = g_defVtable; g_def.RefCount = 1; g_def.First = g_defs; g_def.Last = g_def.End = g_defs + 2; g_defs[0] = 1; g_defs[1] = 2; g_released = 0;
    *(void**)(g_card + 0xc) = &g_def; *(long*)(g_card + 0x14) = -1; *(long*)(g_card + 0x2c) = 500; *(long*)(g_card + 0x30) = 60;
    g_index = 3; g_heroNow = &g_hero; g_cardNow = &g_cardThing; g_questNow = g_quest; g_core = 0; g_space = 1; g_bagType = 0x11; g_log[0] = 0;
}
class CCharString; class CWideString;
class CIsQuestCardWithDefName { public: long* DefName; };
namespace std { template <class T> class allocator { }; template <class T, class A> class list { public: template <class P> void remove_if(P pred) { fix_removeif(this, 0, pred.DefName); } }; }   // 0x004B9250
class CQuestManager { public:
    class CQuestCard;
    void RemoveAvailableQuestCardType(const CCharString& def_name);
    bool SetQuestAsCompleted(const CCharString& script_name, bool display_screen, bool auto_save, bool force_regular_auto_save);
    bool SetQuestAsFailed(const CCharString& script_name, bool display_screen, const CWideString& reason, bool offer_teleport_to_guild);
};
template void std::list<CQuestManager::CQuestCard, std::allocator<CQuestManager::CQuestCard> >::remove_if(CIsQuestCardWithDefName);
static const CCharString& Name() { return *(const CCharString*)0x1111; }
static const CWideString& Reason() { return *(const CWideString*)0x2222; }
static CQuestManager& Qm() { return *(CQuestManager*)g_qm; }
static bool QmIs(bool changed) { unsigned char want[0x100]; memset(want, 0x5A, sizeof(want)); *(void**)(want + 0x7c) = g_world; if (changed) want[0x8f] = 1; return memcmp(want, g_qm, sizeof(want)) == 0; }
static bool Stats(long at, long value, long at2, long value2) { long* s = (long*)g_stats; bool ok = true; for (int i = 0; i < 64; ++i) ok = ok && s[i] == (i * 4 == at ? value : i * 4 == at2 ? value2 : 0); return ok; }
int main()
{
    // no such quest: nothing happens
    Reset(); g_index = -1; CHECK(!Qm().SetQuestAsCompleted(Name(), true, true, true)); Check(__LINE__, "IqN "); CHECK(QmIs(false) && g_world[0x140] == 0x5A);
    // no hero, or a dead one: messages (53 before the screen; 51 only without the screen), the quest is no longer kept, the check point goes
    Reset(); g_index = 0; g_heroNow = 0; CHECK(Qm().SetQuestAsCompleted(Name(), true, true, true)); Check(__LINE__, "IqN Mm53,50,0,1 QqN E "); CHECK(QmIs(false) && g_world[0x140] == 0 && g_quest[0x24] == 0 && g_quest[0x25] == 0x5A);
    Reset(); g_hero.Data[0x91] = 1; g_questNow = 0; CHECK(Qm().SetQuestAsCompleted(Name(), false, true, true)); Check(__LINE__, "IqN Mm53,50,3,1 Mm51,50,3,1 QqN E "); CHECK(g_quest[0x24] == 0x5A);
    // no quest card; the three bags of the hero
    Reset(); g_cardNow = 0; g_hero.Give(0x11, g_bag[0]); g_hero.Give(0x13, g_bag[1]); g_hero.Give(0x12, g_bag[2]); CHECK(Qm().SetQuestAsCompleted(Name(), true, true, false));
    Check(__LINE__, "IqN Mm53,50,3,1 Uu1N0,R1 W GqN PA1 PB1 PC1 QqN E "); CHECK(QmIs(false) && Stats(-1, 0, -1, 0));
    // an optional quest with two rewards: the first goes into the bag, the second is no inventory item
    Reset(); g_hero.Give(0x11, g_bag[0]); g_object[0].Give(0x1a, g_item[0]); g_object[0].Data[0x8c] = 0x34; g_object[0].Data[0x8d] = 0x12; g_object[0].Data[0x8e] = 9;
    CHECK(Qm().SetQuestAsCompleted(Name(), false, true, true));
    Check(__LINE__, "IqN Mm53,50,3,1 Mm51,50,3,1 FqN GqN KKt pt $s500,1 rs500 ns60 O1v4,10,5555 ~5555 Ti sA1234 AiA1010 O2v4,10,5555 ~5555 Dt S77 XL4444 ~4444 CqN PA1 QqN E ");
    CHECK(QmIs(true) && g_card[0x10] == 1 && Stats(0xbc, 1, 0xc8, 1) && g_def.RefCount == 1 && g_released == 0);
    // a core quest: saved; no room in the bag; a reward that could not be made
    Reset(); g_core = 1; g_space = 0; g_defs[0] = 0; g_bagType = 0x25; g_hero.Give(0x25, g_bag[1]); g_object[1].Give(0x1a, g_item[1]); *(long*)(g_card + 0x14) = 7;
    CHECK(Qm().SetQuestAsCompleted(Name(), false, true, true));
    Check(__LINE__, "IqN Mm53,50,3,1 Mm51,50,3,1 FqN GqN KKt pt $s500,1 rs500 ns60 O0v4,10,5555 ~5555 O2v4,10,5555 ~5555 Tj sB0 Dt S77 XL4444 ~4444 CqN QqN Zw1 E ");
    CHECK(Stats(0xbc, 1, 0xc0, 1));
    Reset(); g_core = 1; g_def.Last = g_defs; CHECK(Qm().SetQuestAsCompleted(Name(), true, false, true)); Check(__LINE__, "IqN Mm53,50,3,1 Uu1N0,R1 W GqN KKt pt $s500,1 rs500 ns60 Dt S77 XL4444 ~4444 CqN QqN E ");
    Reset(); g_core = 1; g_def.Last = g_defs; CHECK(Qm().SetQuestAsCompleted(Name(), true, true, false)); Check(__LINE__, "IqN Mm53,50,3,1 Uu1N0,R1 W GqN KKt pt $s500,1 rs500 ns60 Dt S77 XL4444 ~4444 CqN QqN Zw0 E ");
    // a feat (a feat number of 0 counts) without a definition: no rewards
    Reset(); *(void**)(g_card + 0xc) = 0; *(long*)(g_card + 0x14) = 0; *(long*)(g_stats + 0xbc) = 8; CHECK(Qm().SetQuestAsCompleted(Name(), true, true, true));
    Check(__LINE__, "IqN Mm53,50,3,1 Uu1N0,R1 W GqN KKt pt Dt S77 XL4444 ~4444 CqN QqN E "); CHECK(Stats(0xbc, 9, 0xc4, 1));
    // the last reference of a definition is released by its own virtual function
    Reset(); g_def.RefCount = 0; g_def.Last = g_defs; CHECK(Qm().SetQuestAsCompleted(Name(), true, true, true)); CHECK(g_released == 2);
    // a card without the card component: only the names go
    g_log[0] = 0; Reset(); g_cardThing.Clear(); CHECK(Qm().SetQuestAsCompleted(Name(), true, true, true)); Check(__LINE__, "IqN Mm53,50,3,1 Uu1N0,R1 W GqN Dt S77 XL4444 ~4444 CqN QqN E "); CHECK(QmIs(true) && Stats(-1, 0, -1, 0));
    puts(g_fail ? "004b1d30_TEST FAIL" : "004b1d30_TEST PASS");
    return g_fail;
}
