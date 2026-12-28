// Behaviour test for 0x006DE8C0: CTCTrophy::OnShowTrophyPerformAction(thing) -- the witnesses who have seen the trophy are bored; those who see it now are counted, move to the other list and think well or ill of it; with the last one the game ends
// 6000 cases drawn by a fixed rule, up to 3 creatures in each list: every call with its values, the lists, the counters and the end of the game against the rule written out in the test.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static char g_log[2048]; static void Log(const char* what) { strcat(g_log, what); strcat(g_log, " "); }
#define EXPECT(s) do { if (strcmp(g_log, s)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, s); } g_log[0] = 0; } while (0)
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
extern "C" void __cdecl Unused() { printf("unexpected call\n"); exit(1); }                                  // what only other functions of the file use
#pragma comment(linker, "/alternatename:??0CCreatureAction_SheatheItemToInventory@@QAE@AAVCThingCreatureBase@@PAVCCreatureActionBase@@J@Z=_Unused")
#pragma comment(linker, "/alternatename:??1CCreatureAction_SheatheItemToInventory@@UAE@XZ=_Unused")
#pragma comment(linker, "/alternatename:??_G?$CIntelligentPointer@VCThingAICreature@@@@UAEPAXI@Z=_Unused")
#pragma comment(linker, "/alternatename:?AddRenown@CTCHeroStats@@QAEXJ@Z=_Unused")
#pragma comment(linker, "/alternatename:?ClearPersonalityOverride@CTCCreatureOpinionOfHero@@QAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?ConstructString@NGameText@@YI_NAAVCWideString@@JJ@Z=_Unused")
#pragma comment(linker, "/alternatename:?ConstructString@NGameText@@YI_NAAVCWideString@@JJJ@Z=_Unused")
#pragma comment(linker, "/alternatename:?DisplayMiniGameInfo@CDrawQuestInfo@NPlayerGui@@QAEX_NW4EMiniGameType@@J@Z=_Unused")
#pragma comment(linker, "/alternatename:?FinishCurrentAction@CThingCreatureBase@@QAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?GetMainPlayer@CPlayerManager@@QAEAAVCPlayer@@XZ=_Unused")
#pragma comment(linker, "/alternatename:?GetPControlledCreature@CPlayer@@QBEPAVCThingPlayerCreature@@XZ=_Unused")
#pragma comment(linker, "/alternatename:?GetPlayerManager@CTCBase@@IAEAAVCPlayerManager@@XZ=_Unused")
#pragma comment(linker, "/alternatename:?GetWorld@CTCBase@@IBEAAVCWorld@@XZ=_Unused")
#pragma comment(linker, "/alternatename:?PClass@?$CTBaseSingletonNoDefaultAlloc@VCPlayerGui@@@@0V?$CCountedPointer@VCPlayerGui@@@@A=_Unused")
#pragma comment(linker, "/alternatename:?ReturnToInventory@CTCInventoryItem@@QAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?SetCurrentAction@CThingCreatureBase@@QAE_NABVCCreatureActionBase@@@Z=_Unused")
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

extern "C" void __fastcall Function(void* self, void* edx, void* thing);
#pragma comment(linker, "/alternatename:@Function@12=?OnShowTrophyPerformAction@CTCTrophy@@QAEXAAVCThing@@@Z")
struct Node { Node* Next; Node* Prev; Pointer Value; }; static Node g_lists[2]; static char g_self[0x60], g_trophy[0x80], g_parent[0x80], g_holder[0x80], g_carry[4], g_deeds[4], g_sound[4], g_game[0x20], g_bank[4], g_pos[4], g_creatures[6][0xC0], g_perceive[6][4], g_opinion[6][4], g_emote[6][4], g_wife[6][0x30], g_other[4]; static Part g_parts[6][8];
static bool g_ignores[6], g_aware[6], g_married[6]; static int g_wide; extern "C" { void* g_gamePointer; long g_fps = 25; unsigned long g_noSound; }
static bool Bit(int percent) { static unsigned long s = 1; s = s * 1103515245u + 12345u; return (long)((s >> 16) % 100) < percent; }
static int Who(const void* p, const void* first, int size) { int i = (int)(((const char*)p - (const char*)first) / size); CHECK(i >= 0 && i < 6 && (const char*)first + i * size == p); return i; }
static void Say(const char* what, int who) { char b[40]; sprintf(b, "%s%d", what, who); Log(b); }
static void* __fastcall DeletePointer(Pointer* p, void*, unsigned int flags) { CHECK(flags == 0); p->Item = 0; Log("gone"); return p; }
extern "C" void* __fastcall GetCarrier(void* c) { CHECK(c == g_carry); return g_holder; }
extern "C" bool __fastcall Ignores(const void* p) { return g_ignores[Who(p, g_perceive, 4)]; }
extern "C" bool __fastcall IsAware(const void* c, const void* thing, bool sight) { CHECK(thing == g_holder && sight); return g_aware[Who(c, g_creatures, 0xC0)]; }
extern "C" void* __fastcall GetPos(const void* thing) { CHECK(thing == g_holder); return g_pos; }
extern "C" long __fastcall PostDeed(void* log, void*, long type, const void* pos, const void* c1, const void* c2, long post, bool a, bool b, long c, bool d, long e) { CHECK(log == g_deeds && pos == g_pos && c1 == c2 && post == 1 && !a && !b && !c && !d && !e); char s[20]; sprintf(s, "deed%lx-", type); Say(s, Who(c1, g_creatures, 0xC0)); return 0; }
extern "C" void __fastcall Override(void* o, void*, Text** name, bool on) { CHECK(on && !strncmp((*name)->Chars, "OPINION_PERSONALITY_TROPHY_WITNESS_", 35)); Say((*name)->Chars + 35, Who(o, g_opinion, 4)); }
extern "C" void __fastcall Enable(void* c, void*, Text** name, bool on) { CHECK(on && !strcmp((*name)->Chars, "SG_OPINION_REACTION_ROOT")); Say("root", Who(c, g_creatures, 0xC0)); }
extern "C" void __fastcall PushBack(void* list, void*, const Pointer* p) { CHECK(list == g_self + 0x38); Say("seen", Who(p->Item, g_creatures, 0xC0)); }
extern "C" void __fastcall SetIcon(void* e, void*, long priority, long icon, float a, float b, long c) { CHECK(priority == 2 && icon == 0 && a == 0.0f && b == 1.0f && c == 255); Say("icon", Who(e, g_emote, 4)); }
extern "C" bool __fastcall IsMarried(const void* w) { return g_married[Who(w, g_wife, 0x30)]; }
extern "C" unsigned long __fastcall PlayCriteria(void* p, void*, const void* name, bool a, bool b, bool c, long d) { CHECK(p == g_sound && name == g_trophy + 0x58 && a && !b && !c && d == -1); Log("fanfare"); return 1; }
extern "C" void* __fastcall GetText(const void* bank, void*, const wchar_t** result, Text** name) { CHECK(bank == g_bank && !strcmp((*name)->Chars, "TEXT_GUI_TROPHY_ALL_WITNESSES")); *result = L"all"; ++g_wide; return result; }
extern "C" bool __fastcall Construct(const wchar_t** text, long number) { CHECK(!wcscmp(*text, L"all") && number == 77); *text = L"all 77"; return true; }
extern "C" void* __fastcall WideText(const wchar_t** self, void*, const wchar_t* text) { *self = text; ++g_wide; return self; }
extern "C" void* __fastcall WideCopy(const wchar_t** self, void*, const wchar_t** other) { *self = *other; ++g_wide; return self; }
extern "C" void __fastcall WideFree(const wchar_t** self) { --g_wide; }
extern "C" void __fastcall Dialog(void* self, void*, const wchar_t* text, long number, const wchar_t* a, const wchar_t* b, const wchar_t* c) { CHECK(self == g_self && !wcscmp(text, L"all 77") && number == 10 && !*a && !*b && !*c); g_wide -= 4; Log("dialog"); }
#pragma comment(linker, "/alternatename:?GetPCarriedByThing@CTCCarryable@@QAEPAVCThing@@XZ=@GetCarrier@4")
#pragma comment(linker, "/alternatename:?IsPlayerIgnoreFOVLineOfSight@CTCPerceiveThing@@QBE_NXZ=@Ignores@4")
#pragma comment(linker, "/alternatename:?IsAwareOfThingIndirectly@NCreatureAI@@YI_NPBVCThingAICreature@@PBVCThing@@_N@Z=@IsAware@12")
#pragma comment(linker, "/alternatename:?GetPos@CThing@@QBEABVC3DVector@@XZ=@GetPos@4")
#pragma comment(linker, "/alternatename:?PostDeed@CTCHeroOpinionDeedLog@@QAEJW4EOpinionDeedType@@ABVC3DVector@@PBVCThing@@PAVCThingAICreature@@W4EOpinionPostDeedType@@_N5PBVCFaction@@5J@Z=@PostDeed@48")
#pragma comment(linker, "/alternatename:?SetPersonalityOverride@CTCCreatureOpinionOfHero@@QAEXABVCCharString@@_N@Z=@Override@16")
#pragma comment(linker, "/alternatename:?SetStateGroupEnabled@CThingAICreature@@QAEXABVCCharString@@_N@Z=@Enable@16")
#pragma comment(linker, "/alternatename:?push_back@?$list@V?$CIntelligentPointer@VCThingAICreature@@@@V?$allocator@V?$CIntelligentPointer@VCThingAICreature@@@@@std@@@std@@QAEXABV?$CIntelligentPointer@VCThingAICreature@@@@@Z=@PushBack@12")
#pragma comment(linker, "/alternatename:?SetEmoteIcon@CTCEmoteIcon@@QAEXW4EEmotePriority@1@JMME@Z=@SetIcon@28")
#pragma comment(linker, "/alternatename:?IsMarriedToThePlayer@CTCWife@@QBE_NXZ=@IsMarried@4")
#pragma comment(linker, "/alternatename:?PlayAttachedCriteria@CTCSoundPlayer@@QAEKABVCCharString@@_N11J@Z=@PlayCriteria@28")
#pragma comment(linker, "/alternatename:?GetTextBySymbol@CDataBank@NGameText@@QBE?BVCWideString@@ABVCCharString@@@Z=@GetText@16")
#pragma comment(linker, "/alternatename:?ConstructString@NGameText@@YI_NAAVCWideString@@J@Z=@Construct@8")
#pragma comment(linker, "/alternatename:??0CWideString@@QAE@PBG@Z=@WideText@12")
#pragma comment(linker, "/alternatename:??0CWideString@@QAE@ABV0@@Z=@WideCopy@12")
#pragma comment(linker, "/alternatename:??1CWideString@@QAE@XZ=@WideFree@4")
#pragma comment(linker, "/alternatename:?StartDialogBox@CTCTrophy@@AAEXVCWideString@@K000@Z=@Dialog@28")
#pragma comment(linker, "/alternatename:?PMainGameComponent@CMainGameComponent@@1PAV1@A=_g_gamePointer")
#pragma comment(linker, "/alternatename:?ConstantFPS@CMainGameComponent@@1JA=_g_fps")
#pragma comment(linker, "/alternatename:?g_InvalidSoundHandle@@3KA=_g_noSound")
static void Add(Part* p, int& n, long type, void* object, bool there) { if (there) { p[n].Type = type; p[n++].Object = object; } }
int main()
{
    static void* table[1]; table[0] = (void*)DeletePointer; g_gamePointer = g_game; At<void*>(g_game, 0x14) = g_bank;
    for (int k = 0; k < 6000; ++k) {
        int i, count[2], n; bool has = Bit(80), evil = Bit(50), four = Bit(50), runs = Bit(95), icon = Bit(50), sound = Bit(70), dead[6], sees[6], opinion[6], wife[6], divorced[6], empty[6]; int held = Bit(50); long left = (k % 5) + 1;
        SetLookup(has, held); At<unsigned long>(g_def[0], 0xAC) = four ? 4 : 5; memset(g_self, 0, sizeof g_self); At<void*>(g_self, 4) = g_parent; At<void*>(g_self, 0xC) = g_trophy; g_self[0x14] = runs; At<long>(g_self, 0x20) = 1000; At<long>(g_self, 0x24) = 77; At<long>(g_self, 0x28) = left; At<long>(g_self, 0x2C) = 6;
        At<float>(g_trophy, 0x2C) = 2.5f; g_trophy[0x34] = evil; At<long>(g_trophy, 0x38) = icon; Part a[4], b[3]; n = 0; Add(a, n, 0x10, g_sound, sound); Add(a, n, 0x47, g_carry, true); Add(a, n, 0x48, g_other, true); SetParts(g_parent, a, n); n = 0; Add(b, n, 0x50, g_other, Bit(50)); Add(b, n, 0x51, g_deeds, true); Add(b, n, 0x52, g_other, true); SetParts(g_holder, b, n);
        count[0] = k % 4; count[1] = k / 4 % 4; for (int l = 0; l < 2; ++l) { Node* h = &g_lists[l]; h->Next = h->Prev = h; At<void*>(g_self, l ? 0x38 : 0x34) = h; for (i = l * 3; i < l * 3 + count[l]; ++i) { Node* x = (Node*)malloc(sizeof(Node)); x->Value.Table = table; empty[i] = Bit(10); x->Value.Item = empty[i] ? 0 : g_creatures[i]; x->Next = h; x->Prev = h->Prev; h->Prev->Next = x; h->Prev = x; } }
        for (i = 0; i < 6; ++i) {
            dead[i] = Bit(15); sees[i] = Bit(90); g_ignores[i] = Bit(85); g_aware[i] = Bit(85); opinion[i] = Bit(70); wife[i] = Bit(40); g_married[i] = Bit(50); divorced[i] = Bit(50); g_wife[i][0x24] = divorced[i]; g_creatures[i][0x91] = (char)(dead[i] ? 1 : 0x7E); At<void*>(g_creatures[i], 0x70) = g_base[0];
            n = 0; Add(g_parts[i], n, 0x33, g_other, Bit(50)); Add(g_parts[i], n, 0x34, g_perceive[i], sees[i]); Add(g_parts[i], n, 0x45, g_emote[i], true); Add(g_parts[i], n, 0x4F, g_opinion[i], opinion[i]); Add(g_parts[i], n, 0xD7, g_wife[i], wife[i]); Add(g_parts[i], n, 0xD8, g_other, true); SetParts(g_creatures[i], g_parts[i], n);
        }
        char want[2048]; want[0] = 0; int looked = 0; long frames = 1000; bool stays[6] = { false, false, false, false, false, false }; bool ends = false;
        #define SAY(what) sprintf(want + strlen(want), "%s%d ", what, i)
        if (runs) {
            for (i = 3; i < 3 + count[1]; ++i) if (!empty[i] && !dead[i] && sees[i] && g_ignores[i] && g_aware[i]) { SAY("deed39-"); if (opinion[i]) SAY("BORED"); SAY("root"); }
            for (i = 0; i < count[0]; ++i) {
                if (empty[i] || dead[i] || !sees[i] || !g_ignores[i] || !g_aware[i]) { stays[i] = true; continue; }
                strcat(want, "gone "); SAY("seen"); if (icon) SAY("icon"); frames = (long)(25 * 2.5f + frames); ++looked; bool bandit = has && four; SAY(evil == bandit ? "deed38-" : "deed37-"); if (opinion[i] && (!wife[i] || (!g_married[i] && !divorced[i]))) SAY(evil ? "EVIL" : "GOOD"); SAY("root"); --left; if (has && !held) strcat(want, "def-gone ");
            }
            ends = left <= 0; if (ends) { if (sound) strcat(want, "fanfare "); strcat(want, "dialog "); }
        }
        Function(g_self, 0, g_other); EXPECT(want); LOOKED(looked, held); CHECK(g_wide == 0 && g_pointers == 0 && At<long>(g_self, 0x20) == frames && At<long>(g_self, 0x28) == left && At<long>(g_self, 0x2C) == 6 + looked && g_self[0x3E] == ends && g_self[0x3D] == 0 && g_self[0x3F] == 0);
        Node* x = g_lists[0].Next; for (i = 0; i < count[0]; ++i) if (stays[i] || !runs) { CHECK(x != &g_lists[0] && x->Value.Item == (empty[i] ? 0 : g_creatures[i]) && x->Prev->Next == x); x = x->Next; } CHECK(x == &g_lists[0]);
        for (int l = 0; l < 2; ++l) while (g_lists[l].Next != &g_lists[l]) { x = g_lists[l].Next; g_lists[l].Next = x->Next; free(x); } if (g_fails > 10) break;
    }
    printf(g_fails ? "006de8c0_TEST FAIL\n" : "006de8c0_TEST PASS\n");
    return g_fails ? 1 : 0;
}
