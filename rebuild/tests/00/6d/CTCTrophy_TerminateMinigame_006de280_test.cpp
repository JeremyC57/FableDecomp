// Behaviour test for 0x006DE280: CTCTrophy::TerminateMinigame() -- the trophy is put away, the witnesses go back to their lives, the score is shown and a new best one is rewarded
// 6000 cases drawn by a fixed rule, up to 3 creatures in each list: every call with its values and every member written against the rule written out in the test.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static char g_log[2048]; static void Log(const char* what) { strcat(g_log, what); strcat(g_log, " "); }
#define EXPECT(s) do { if (strcmp(g_log, s)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, s); } g_log[0] = 0; } while (0)
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
extern "C" void __cdecl Unused() { printf("unexpected call\n"); exit(1); }                                  // what only other functions of the file use
#pragma comment(linker, "/alternatename:??_G?$CIntelligentPointer@VCThingAICreature@@@@UAEPAXI@Z=_Unused")
#pragma comment(linker, "/alternatename:?ConstantFPS@CMainGameComponent@@1JA=_Unused")
#pragma comment(linker, "/alternatename:?IsAwareOfThingIndirectly@NCreatureAI@@YI_NPBVCThingAICreature@@PBVCThing@@_N@Z=_Unused")
#pragma comment(linker, "/alternatename:?IsMarriedToThePlayer@CTCWife@@QBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?IsPlayerIgnoreFOVLineOfSight@CTCPerceiveThing@@QBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?SetPersonalityOverride@CTCCreatureOpinionOfHero@@QAEXABVCCharString@@_N@Z=_Unused")
#pragma comment(linker, "/alternatename:?push_back@?$list@V?$CIntelligentPointer@VCThingAICreature@@@@V?$allocator@V?$CIntelligentPointer@VCThingAICreature@@@@@std@@@std@@QAEXABV?$CIntelligentPointer@VCThingAICreature@@@@@Z=_Unused")
static void* g_baseTable[32]; static void* g_defTable[8]; static void* g_manager[2]; static long g_info[2][2] = { { 0x1234, -1 }, { 0x1235, -1 } };
static char g_base[2][0x40], g_def[2][0x120]; static bool g_has[2]; static int g_strings, g_looked;
struct Text { const char* Chars; unsigned long Length; };
extern "C" void* __fastcall MakeString(Text** self, void*, const char* text, long length) { CHECK(length == -1); Text* t = new Text; t->Chars = text; t->Length = strlen(text); *self = t; ++g_strings; return self; }
extern "C" void __fastcall FreeString(Text** self) { CHECK(*self != 0); delete *self; *self = 0; --g_strings; }
static void* __fastcall GetInfo(void* base, void*, Text** name) { int k = base == g_base[1]; CHECK(base == g_base[k] && !strcmp((*name)->Chars, "CCreatureDef")); ++g_looked; return g_has[k] ? g_info[k] : 0; }
extern "C" void** __fastcall GetDefinition(void* manager, void*, void** result, long index) { int k = index - 0x1234; CHECK(manager == g_manager && (k == 0 || k == 1)); *result = g_def[k]; ++At<long>(g_def[k], 4); return result; }
static void __fastcall DeleteDefinition(void* d) { Log(d == g_def[0] ? "def-gone" : d == g_def[1] ? "def2-gone" : "base-gone"); }
static void __fastcall Wrong(void*) { ++g_fails; printf("unexpected virtual call\n"); exit(1); }
static void SetLookup(bool has, long count)            // count: what others hold of the creature's definition; 0 = the row's own handle is the last
{
    int i; for (i = 0; i < 32; ++i) g_baseTable[i] = (void*)Wrong; for (i = 0; i < 8; ++i) g_defTable[i] = (void*)Wrong;
    g_baseTable[1] = g_defTable[1] = (void*)DeleteDefinition; g_baseTable[14] = (void*)GetInfo; memset(g_base, 0, sizeof g_base); memset(g_def, 0, sizeof g_def); g_looked = 0;
    for (i = 0; i < 2; ++i) { At<void*>(g_base[i], 0) = g_baseTable; At<long>(g_base[i], 4) = 3; At<void*>(g_base[i], 0x1C) = g_manager; At<void*>(g_def[i], 0) = g_defTable; At<long>(g_def[i], 4) = count; g_has[i] = has; }
}
#define LOOKED(times, count) CHECK(g_looked == (times) && g_strings == 0 && At<long>(g_def[0], 4) == (count) && At<long>(g_base[0], 4) == 3 && At<long>(g_base[1], 4) == 3)
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@PBDJ@Z=@MakeString@16")
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=@FreeString@4")
#pragma comment(linker, "/alternatename:?GetPDefFromGlobalIndex@CDefinitionManager@@IAE?AV?$CDefPointer@VCDefClassBase@@@@J@Z=@GetDefinition@16")

struct Part { long Type; void* Object; };
static void SetParts(char* thing, Part* parts, int n)
{
    static Part copies[64][24]; static int calls; static unsigned long turn; int i, k = 0, left; turn = turn * 1103515245u + 12345u; left = !n || (turn >> 24) % 2 ? -1 : (int)((turn >> 16 & 0xFF) % n); ++calls; memset(thing + 0x20, 0, 36);
    if (left >= 0) {                                    // one component has its bit, but no entry in the map: Fable.exe reads the entry behind the last one then
        Part* copy = copies[calls % 64]; for (i = 0; i < n; ++i) if (i != left) copy[k++] = parts[i]; copy[k].Type = 0x7FFFFFFF; copy[k].Object = parts[left].Object; for (i = 0; i < n; ++i) At<unsigned long>(thing, 0x20 + (parts[i].Type >> 5) * 4) |= 1UL << (parts[i].Type & 31); parts = copy; n = k;
    }
    for (i = 0; i < n; ++i) At<unsigned long>(thing, 0x20 + (parts[i].Type >> 5) * 4) |= 1UL << (parts[i].Type & 31); At<Part*>(thing, 0x44) = parts; At<Part*>(thing, 0x48) = parts + n; At<Part*>(thing, 0x4C) = parts + n;
}

#pragma pack(push, 1)
struct Pointer { void* Table; void* Item; };
#pragma pack(pop)
static int g_pointers;
extern "C" void* __fastcall MakePointer(Pointer* p) { p->Item = 0; ++g_pointers; return p; }
extern "C" void __fastcall FreePointer(Pointer* p) { p->Item = 0; --g_pointers; }
extern "C" void __fastcall SetItem(Pointer* p, void*, void* item) { p->Item = item; }
extern "C" void* __fastcall GetItem(const Pointer* p) { return p->Item; }
#pragma comment(linker, "/alternatename:??0CBaseIntelligentPointer@@QAE@XZ=@MakePointer@4")
#pragma comment(linker, "/alternatename:??1CBaseIntelligentPointer@@UAE@XZ=@FreePointer@4")
#pragma comment(linker, "/alternatename:?SetPItem@CBaseIntelligentPointer@@QAEXPAVCBaseObject@@@Z=@SetItem@12")
#pragma comment(linker, "/alternatename:?GetPItem@CBaseIntelligentPointer@@QBEPAVCBaseObject@@XZ=@GetItem@4")

extern "C" void __fastcall Function(void* self);
#pragma comment(linker, "/alternatename:@Function@4=?TerminateMinigame@CTCTrophy@@AAEXXZ")
struct Node { Node* Next; Node* Prev; Pointer Value; }; static Node g_lists[2]; static char g_self[0x60], g_trophy[0x80], g_parent[0x80], g_holders[2][0x110], g_action[0x30], g_carry[4], g_item[4], g_stats[0x100], g_deeds[4], g_sound[4], g_game[0x20], g_bank[4], g_gui[0x200], g_quests[4], g_players[4], g_player[4], g_world[0x140], g_pos[4], g_creatures[6][0xC0], g_opinion[6][4], g_emote[6][4], g_other[4]; static Part g_parts[6][8];
static void* g_carrier; static void* g_hero; static bool g_accepts; static int g_actions, g_wide; static const wchar_t* const g_texts[3] = { L"scored", L"beaten", L"failed" }; static const wchar_t* const g_done[3] = { L"scored!", L"beaten!", L"failed!" };
extern "C" { void* g_gamePointer; void* g_guiPointer; unsigned long g_noSound; }
static bool Bit(int percent) { static unsigned long s = 1; s = s * 1103515245u + 12345u; return (long)((s >> 16) % 100) < percent; }
static int Who(const void* p, const void* first, int size) { int i = (int)(((const char*)p - (const char*)first) / size); CHECK(i >= 0 && i < 6 && (const char*)first + i * size == p); return i; }
static void Say(const char* what, long a) { char b[40]; sprintf(b, "%s%ld", what, a); Log(b); }
extern "C" void* __fastcall GetCarrier(void* c) { CHECK(c == g_carry); return g_carrier; }
extern "C" void __fastcall Finish(void* c) { CHECK(c == g_holders[0]); Log("finish"); }
extern "C" void* __fastcall MakeAction(void* a, void*, void* creature, void* base, long priority) { CHECK(creature == g_holders[0] && base == 0 && priority == 100); ++g_actions; return a; }
extern "C" void __fastcall FreeAction(void*) { --g_actions; }
extern "C" bool __fastcall SetAction(void* c, void*, const void*) { CHECK(c == g_holders[0] && g_actions == 1); Log("sheathe"); return g_accepts; }
extern "C" void* __fastcall GetPlayers(void* self) { CHECK(self == g_self); return g_players; }
extern "C" void* __fastcall GetPlayer(void* players) { CHECK(players == g_players); return g_player; }
extern "C" void* __fastcall GetHero(const void* player) { CHECK(player == g_player); return g_hero; }
extern "C" void __fastcall Return(void* item) { CHECK(item == g_item); Log("return"); }
extern "C" void __fastcall Clear(void* o) { Say("clear", Who(o, g_opinion, 4)); }
extern "C" void __fastcall Enable(void* c, void*, Text** name, bool on) { CHECK(on && !strcmp((*name)->Chars, "SG_OPINION_REACTION_ROOT")); Say("root", Who(c, g_creatures, 0xC0)); }
extern "C" void __fastcall SetIcon(void* e, void*, long priority, long icon, float a, float b, long c) { CHECK(priority == 2 && icon == 0 && a == 1.0f && b == 1.0f && c == 255); Say("icon", Who(e, g_emote, 4)); }
extern "C" void __fastcall AddRenown(void* stats, void*, long n) { CHECK(stats == g_stats); Say("renown", n); }
extern "C" void* __fastcall GetPos(const void* thing) { CHECK(thing == g_holders[0] || thing == g_holders[1]); return g_pos; }
extern "C" long __fastcall PostDeed(void* log, void*, long type, const void* pos, const void* c1, const void* c2, long post, bool a, bool b, long c, bool d, long e) { CHECK(log == g_deeds && pos == g_pos && !c1 && !c2 && post == 2 && !a && !b && !c && !d && !e); Say("deed", type); return 0; }
extern "C" unsigned long __fastcall PlayCriteria(void* p, void*, const void* name, bool a, bool b, bool c, long d) { CHECK(p == g_sound && a && !b && !c && d == -1); Say("sound", (const char*)name - g_trophy); return 1; }
extern "C" void* __fastcall GetText(const void* bank, void*, const wchar_t** result, Text** name) { static const char* const names[3] = { "SCORED", "BEATEN", "FAILED" }; int i; for (i = 0; i < 2 && strcmp((*name)->Chars + 21, names[i]); ++i); CHECK(bank == g_bank && !strncmp((*name)->Chars, "TEXT_GUI_TROPHY_GAME_", 21) && !strcmp((*name)->Chars + 21, names[i])); *result = g_texts[i]; ++g_wide; return result; }
extern "C" bool __fastcall Construct1(const wchar_t** text, long a) { CHECK(*text == g_texts[2]); *text = g_done[2]; Say("number", a); return true; }
extern "C" bool __fastcall Construct2(const wchar_t** text, long a, long b) { CHECK(*text == g_texts[1]); *text = g_done[1]; Say("number", a); Say("and", b); return true; }
extern "C" bool __fastcall Construct3(const wchar_t** text, long a, long b, long c) { CHECK(*text == g_texts[0]); *text = g_done[0]; Say("number", a); Say("and", b); Say("and", c); return true; }
extern "C" void* __fastcall WideText(const wchar_t** self, void*, const wchar_t* text) { *self = text; ++g_wide; return self; }
extern "C" void* __fastcall WideCopy(const wchar_t** self, void*, const wchar_t** other) { *self = *other; ++g_wide; return self; }
extern "C" void __fastcall WideFree(const wchar_t** self) { --g_wide; }
extern "C" void __fastcall Dialog(void* self, void*, const wchar_t* text, long number, const wchar_t* a, const wchar_t* b, const wchar_t* c) { int i; for (i = 0; i < 2 && text != g_done[i]; ++i); CHECK(self == g_self && text == g_done[i] && number == 10 && !*a && !*b && !*c); g_wide -= 4; Say("dialog", i); }
extern "C" void __fastcall ShowInfo(void* quests, void*, bool on, long game, long number) { CHECK(quests == g_quests && !on && game == 6 && number == 0); Log("info"); }
extern "C" void* __fastcall GetWorld(const void* self) { CHECK(self == g_self); return g_world; }
#pragma comment(linker, "/alternatename:?GetPCarriedByThing@CTCCarryable@@QAEPAVCThing@@XZ=@GetCarrier@4")
#pragma comment(linker, "/alternatename:?FinishCurrentAction@CThingCreatureBase@@QAEXXZ=@Finish@4")
#pragma comment(linker, "/alternatename:??0CCreatureAction_SheatheItemToInventory@@QAE@AAVCThingCreatureBase@@PAVCCreatureActionBase@@J@Z=@MakeAction@20")
#pragma comment(linker, "/alternatename:??1CCreatureAction_SheatheItemToInventory@@UAE@XZ=@FreeAction@4")
#pragma comment(linker, "/alternatename:?SetCurrentAction@CThingCreatureBase@@QAE_NABVCCreatureActionBase@@@Z=@SetAction@12")
#pragma comment(linker, "/alternatename:?GetPlayerManager@CTCBase@@IAEAAVCPlayerManager@@XZ=@GetPlayers@4")
#pragma comment(linker, "/alternatename:?GetMainPlayer@CPlayerManager@@QAEAAVCPlayer@@XZ=@GetPlayer@4")
#pragma comment(linker, "/alternatename:?GetPControlledCreature@CPlayer@@QBEPAVCThingPlayerCreature@@XZ=@GetHero@4")
#pragma comment(linker, "/alternatename:?ReturnToInventory@CTCInventoryItem@@QAEXXZ=@Return@4")
#pragma comment(linker, "/alternatename:?ClearPersonalityOverride@CTCCreatureOpinionOfHero@@QAEXXZ=@Clear@4")
#pragma comment(linker, "/alternatename:?SetStateGroupEnabled@CThingAICreature@@QAEXABVCCharString@@_N@Z=@Enable@16")
#pragma comment(linker, "/alternatename:?SetEmoteIcon@CTCEmoteIcon@@QAEXW4EEmotePriority@1@JMME@Z=@SetIcon@28")
#pragma comment(linker, "/alternatename:?AddRenown@CTCHeroStats@@QAEXJ@Z=@AddRenown@12")
#pragma comment(linker, "/alternatename:?GetPos@CThing@@QBEABVC3DVector@@XZ=@GetPos@4")
#pragma comment(linker, "/alternatename:?PostDeed@CTCHeroOpinionDeedLog@@QAEJW4EOpinionDeedType@@ABVC3DVector@@PBVCThing@@PAVCThingAICreature@@W4EOpinionPostDeedType@@_N5PBVCFaction@@5J@Z=@PostDeed@48")
#pragma comment(linker, "/alternatename:?PlayAttachedCriteria@CTCSoundPlayer@@QAEKABVCCharString@@_N11J@Z=@PlayCriteria@28")
#pragma comment(linker, "/alternatename:?GetTextBySymbol@CDataBank@NGameText@@QBE?BVCWideString@@ABVCCharString@@@Z=@GetText@16")
#pragma comment(linker, "/alternatename:?ConstructString@NGameText@@YI_NAAVCWideString@@J@Z=@Construct1@8")
#pragma comment(linker, "/alternatename:?ConstructString@NGameText@@YI_NAAVCWideString@@JJ@Z=@Construct2@12")
#pragma comment(linker, "/alternatename:?ConstructString@NGameText@@YI_NAAVCWideString@@JJJ@Z=@Construct3@16")
#pragma comment(linker, "/alternatename:??0CWideString@@QAE@PBG@Z=@WideText@12")
#pragma comment(linker, "/alternatename:??0CWideString@@QAE@ABV0@@Z=@WideCopy@12")
#pragma comment(linker, "/alternatename:??1CWideString@@QAE@XZ=@WideFree@4")
#pragma comment(linker, "/alternatename:?StartDialogBox@CTCTrophy@@AAEXVCWideString@@K000@Z=@Dialog@28")
#pragma comment(linker, "/alternatename:?DisplayMiniGameInfo@CDrawQuestInfo@NPlayerGui@@QAEX_NW4EMiniGameType@@J@Z=@ShowInfo@20")
#pragma comment(linker, "/alternatename:?GetWorld@CTCBase@@IBEAAVCWorld@@XZ=@GetWorld@4")
#pragma comment(linker, "/alternatename:?PMainGameComponent@CMainGameComponent@@1PAV1@A=_g_gamePointer")
#pragma comment(linker, "/alternatename:?PClass@?$CTBaseSingletonNoDefaultAlloc@VCPlayerGui@@@@0V?$CCountedPointer@VCPlayerGui@@@@A=_g_guiPointer")
#pragma comment(linker, "/alternatename:?g_InvalidSoundHandle@@3KA=_g_noSound")
static void Add(Part* p, int& n, long type, void* object, bool there) { if (there) { p[n].Type = type; p[n++].Object = object; } }
int main()
{
    g_gamePointer = g_game; At<void*>(g_game, 0x14) = g_bank; g_guiPointer = g_gui; At<void*>(g_gui, 0x1C8) = g_quests;
    for (int k = 0; k < 6000; ++k) {
        int i, l, n, count[2]; bool carried = Bit(70), creature = Bit(80), busy = Bit(60), item = Bit(60), evil = Bit(50), icon = Bit(60), sound = Bit(70), deeds = Bit(70), near_ = Bit(50), dead[2], gone[6], empty[6], opinion[6]; long group = k % 5 - 2, own = k / 5 % 4, best = k / 20 % 4;
        g_accepts = Bit(60); g_hero = Bit(90) ? g_holders[1] : 0; g_carrier = carried ? g_holders[0] : 0; SetLookup(true, 1); memset(g_self, 0x5A, sizeof g_self); memset(g_world, 0x5A, sizeof g_world); memset(g_stats, 0x5A, sizeof g_stats); memset(g_action, 0x7F, sizeof g_action); memset(g_holders, 0, sizeof g_holders);
        At<void*>(g_self, 4) = g_parent; At<void*>(g_self, 0xC) = g_trophy; At<long>(g_self, 0x18) = best; At<long>(g_stats, 0xDC) = own; At<long>(g_action, 0x20) = group; At<long>(g_trophy, 0x30) = 7; g_trophy[0x34] = evil; At<long>(g_trophy, 0x38) = icon;
        Part a[6], b[2][5]; n = 0; Add(a, n, 0xF, g_other, near_); Add(a, n, 0x10, g_sound, sound); Add(a, n, 0x11, g_other, near_); Add(a, n, 0x1A, g_item, item); Add(a, n, 0x47, g_carry, true); Add(a, n, 0x48, g_other, near_); SetParts(g_parent, a, n);
        for (i = 0; i < 2; ++i) { dead[i] = Bit(15); g_holders[i][0x91] = (char)(dead[i] ? 1 : 0x7E); g_holders[i][0x10] = (char)(i || creature ? 2 : 3); At<void*>(g_holders[i], 0x100) = busy ? g_action : 0; n = 0; Add(b[i], n, 3, g_other, near_); Add(b[i], n, 4, g_stats, true); Add(b[i], n, 5, g_other, near_); Add(b[i], n, 0x51, g_deeds, deeds); Add(b[i], n, 0x52, g_other, near_); SetParts(g_holders[i], b[i], n); }
        count[0] = k % 4; count[1] = k / 4 % 4; for (l = 0; l < 2; ++l) { Node* h = &g_lists[l]; h->Next = h->Prev = h; At<void*>(g_self, l ? 0x38 : 0x34) = h; for (i = l * 3; i < l * 3 + count[l]; ++i) { Node* x = (Node*)malloc(sizeof(Node)); empty[i] = Bit(15); x->Value.Table = 0; x->Value.Item = empty[i] ? 0 : g_creatures[i]; x->Next = h; x->Prev = h->Prev; h->Prev->Next = x; h->Prev = x; } }
        for (i = 0; i < 6; ++i) { gone[i] = Bit(20); opinion[i] = Bit(60); g_creatures[i][0x91] = (char)(gone[i] ? 1 : 0x7E); n = 0; Add(g_parts[i], n, 0x44, g_other, near_); Add(g_parts[i], n, 0x45, g_emote[i], true); Add(g_parts[i], n, 0x4F, g_opinion[i], opinion[i]); Add(g_parts[i], n, 0x50, g_other, near_); SetParts(g_creatures[i], g_parts[i], n); }
        char want[2048]; want[0] = 0; char* holder = 0; bool sheathed = false;
        #define ADD1(what, a) sprintf(want + strlen(want), what " ", a)
        if (carried && creature) { holder = g_holders[0]; if (busy && group <= 0) strcat(want, "finish "); strcat(want, "sheathe "); sheathed = g_accepts; }
        if (!sheathed) { holder = (char*)g_hero; if (item) strcat(want, "return "); }
        for (i = 3; i < 3 + count[1]; ++i) if (!empty[i] && !gone[i]) { ADD1("root%d", i); if (opinion[i]) ADD1("clear%d", i); }
        for (i = 0; i < count[0]; ++i) if (!empty[i] && !gone[i]) { ADD1("root%d", i); if (icon) ADD1("icon%d", i); }
        bool scored = holder && !(holder[0x91] & 1); long now = count[1] > count[0] ? count[1] - count[0] : 0, best2 = best, own2 = own;
        if (scored) {
            if (now > own) own2 = now; sprintf(want + strlen(want), "number%d and%d and%ld dialog0 ", count[1], count[0], now);
            if (now > best) { ADD1("renown%ld", (now - best) * 7); if (deeds) ADD1("deed%d", evil ? 43 : 45); if (sound) ADD1("sound%d", 0x5C); sprintf(want + strlen(want), "number%ld and%ld dialog1 ", best, (now - best) * 7); best2 = now; }
            else { if (sound) ADD1("sound%d", 0x60); ADD1("number%ld dialog2", best); }
        }
        strcat(want, "info "); char after[sizeof g_self]; memcpy(after, g_self, sizeof after); after[0x14] = 0; At<long>(after, 0x18) = best2; if (scored) after[0x3D] = 1;
        Function(g_self); EXPECT(want); CHECK(!memcmp(after, g_self, sizeof after) && At<long>(g_stats, 0xDC) == own2 && g_actions == 0 && g_wide == 0 && g_strings == 0 && g_pointers == 0); CHECK(g_world[0x130] == 0 && g_world[0x12F] == 0x5A && g_world[0x131] == 0x5A);
        for (l = 0; l < 2; ++l) while (g_lists[l].Next != &g_lists[l]) { Node* x = g_lists[l].Next; g_lists[l].Next = x->Next; free(x); } if (g_fails > 10) break;
    }
    printf(g_fails ? "006de280_TEST FAIL\n" : "006de280_TEST PASS\n");
    return g_fails ? 1 : 0;
}
