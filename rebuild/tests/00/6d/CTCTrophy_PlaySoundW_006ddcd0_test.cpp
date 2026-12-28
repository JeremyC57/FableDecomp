// Behaviour test for 0x006DDCD0: CTCTrophy::PlaySoundW(name) -- plays a sound at the owner's sound component and returns its handle, or the invalid handle without one
// With and without the component, with and without neighbours in the component map.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static char g_log[2048]; static void Log(const char* what) { strcat(g_log, what); strcat(g_log, " "); }
#define EXPECT(s) do { if (strcmp(g_log, s)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, s); } g_log[0] = 0; } while (0)
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
extern "C" void __cdecl Unused() { printf("unexpected call\n"); exit(1); }                                  // what only other functions of the file use
#pragma comment(linker, "/alternatename:??0CBaseIntelligentPointer@@QAE@XZ=_Unused")
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@PBDJ@Z=_Unused")
#pragma comment(linker, "/alternatename:??0CCreatureAction_SheatheItemToInventory@@QAE@AAVCThingCreatureBase@@PAVCCreatureActionBase@@J@Z=_Unused")
#pragma comment(linker, "/alternatename:??0CWideString@@QAE@ABV0@@Z=_Unused")
#pragma comment(linker, "/alternatename:??0CWideString@@QAE@PBG@Z=_Unused")
#pragma comment(linker, "/alternatename:??1CBaseIntelligentPointer@@UAE@XZ=_Unused")
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=_Unused")
#pragma comment(linker, "/alternatename:??1CCreatureAction_SheatheItemToInventory@@UAE@XZ=_Unused")
#pragma comment(linker, "/alternatename:??1CWideString@@QAE@XZ=_Unused")
#pragma comment(linker, "/alternatename:??_G?$CIntelligentPointer@VCThingAICreature@@@@UAEPAXI@Z=_Unused")
#pragma comment(linker, "/alternatename:?AddRenown@CTCHeroStats@@QAEXJ@Z=_Unused")
#pragma comment(linker, "/alternatename:?ClearPersonalityOverride@CTCCreatureOpinionOfHero@@QAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?ConstantFPS@CMainGameComponent@@1JA=_Unused")
#pragma comment(linker, "/alternatename:?ConstructString@NGameText@@YI_NAAVCWideString@@J@Z=_Unused")
#pragma comment(linker, "/alternatename:?ConstructString@NGameText@@YI_NAAVCWideString@@JJ@Z=_Unused")
#pragma comment(linker, "/alternatename:?ConstructString@NGameText@@YI_NAAVCWideString@@JJJ@Z=_Unused")
#pragma comment(linker, "/alternatename:?DisplayMiniGameInfo@CDrawQuestInfo@NPlayerGui@@QAEX_NW4EMiniGameType@@J@Z=_Unused")
#pragma comment(linker, "/alternatename:?FinishCurrentAction@CThingCreatureBase@@QAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?GetMainPlayer@CPlayerManager@@QAEAAVCPlayer@@XZ=_Unused")
#pragma comment(linker, "/alternatename:?GetPCarriedByThing@CTCCarryable@@QAEPAVCThing@@XZ=_Unused")
#pragma comment(linker, "/alternatename:?GetPControlledCreature@CPlayer@@QBEPAVCThingPlayerCreature@@XZ=_Unused")
#pragma comment(linker, "/alternatename:?GetPDefFromGlobalIndex@CDefinitionManager@@IAE?AV?$CDefPointer@VCDefClassBase@@@@J@Z=_Unused")
#pragma comment(linker, "/alternatename:?GetPItem@CBaseIntelligentPointer@@QBEPAVCBaseObject@@XZ=_Unused")
#pragma comment(linker, "/alternatename:?GetPlayerManager@CTCBase@@IAEAAVCPlayerManager@@XZ=_Unused")
#pragma comment(linker, "/alternatename:?GetPos@CThing@@QBEABVC3DVector@@XZ=_Unused")
#pragma comment(linker, "/alternatename:?GetTextBySymbol@CDataBank@NGameText@@QBE?BVCWideString@@ABVCCharString@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?GetWorld@CTCBase@@IBEAAVCWorld@@XZ=_Unused")
#pragma comment(linker, "/alternatename:?IsAwareOfThingIndirectly@NCreatureAI@@YI_NPBVCThingAICreature@@PBVCThing@@_N@Z=_Unused")
#pragma comment(linker, "/alternatename:?IsMarriedToThePlayer@CTCWife@@QBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?IsPlayerIgnoreFOVLineOfSight@CTCPerceiveThing@@QBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?PClass@?$CTBaseSingletonNoDefaultAlloc@VCPlayerGui@@@@0V?$CCountedPointer@VCPlayerGui@@@@A=_Unused")
#pragma comment(linker, "/alternatename:?PMainGameComponent@CMainGameComponent@@1PAV1@A=_Unused")
#pragma comment(linker, "/alternatename:?PostDeed@CTCHeroOpinionDeedLog@@QAEJW4EOpinionDeedType@@ABVC3DVector@@PBVCThing@@PAVCThingAICreature@@W4EOpinionPostDeedType@@_N5PBVCFaction@@5J@Z=_Unused")
#pragma comment(linker, "/alternatename:?ReturnToInventory@CTCInventoryItem@@QAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?SetCurrentAction@CThingCreatureBase@@QAE_NABVCCreatureActionBase@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?SetEmoteIcon@CTCEmoteIcon@@QAEXW4EEmotePriority@1@JMME@Z=_Unused")
#pragma comment(linker, "/alternatename:?SetPItem@CBaseIntelligentPointer@@QAEXPAVCBaseObject@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?SetPersonalityOverride@CTCCreatureOpinionOfHero@@QAEXABVCCharString@@_N@Z=_Unused")
#pragma comment(linker, "/alternatename:?SetStateGroupEnabled@CThingAICreature@@QAEXABVCCharString@@_N@Z=_Unused")
#pragma comment(linker, "/alternatename:?StartDialogBox@CTCTrophy@@AAEXVCWideString@@K000@Z=_Unused")
#pragma comment(linker, "/alternatename:?push_back@?$list@V?$CIntelligentPointer@VCThingAICreature@@@@V?$allocator@V?$CIntelligentPointer@VCThingAICreature@@@@@std@@@std@@QAEXABV?$CIntelligentPointer@VCThingAICreature@@@@@Z=_Unused")
struct Part { long Type; void* Object; };
static void SetParts(char* thing, Part* parts, int n) { memset(thing + 0x20, 0, 36); for (int i = 0; i < n; ++i) At<unsigned long>(thing, 0x20 + (parts[i].Type >> 5) * 4) |= 1UL << (parts[i].Type & 31); At<Part*>(thing, 0x44) = parts; At<Part*>(thing, 0x48) = parts + n; At<Part*>(thing, 0x4C) = parts + n; }

extern "C" unsigned long __fastcall Function(void* self, void* edx, const void* name);
#pragma comment(linker, "/alternatename:@Function@12=?PlaySoundW@CTCTrophy@@AAEKABVCCharString@@@Z")
static char g_self[0x60], g_parent[0x80], g_sound[4], g_other[4], g_name[4]; extern "C" { unsigned long g_noSound; }
extern "C" unsigned long __fastcall PlayCriteria(void* p, void*, const void* name, bool a, bool b, bool c, long d) { CHECK(p == g_sound && name == g_name && a && !b && !c && d == -1); Log("play"); return 0x12345678; }
#pragma comment(linker, "/alternatename:?PlayAttachedCriteria@CTCSoundPlayer@@QAEKABVCCharString@@_N11J@Z=@PlayCriteria@28")
#pragma comment(linker, "/alternatename:?g_InvalidSoundHandle@@3KA=_g_noSound")
int main()
{
    for (int k = 0; k < 8; ++k) {
        bool there = (k & 1) != 0, before = (k & 2) != 0, behind = (k & 4) != 0; g_noSound = 0xFFFF0000 + k; At<void*>(g_self, 4) = g_parent;
        Part p[5]; int n = 0; if (before) { p[n].Type = 2; p[n++].Object = g_other; p[n].Type = 0xF; p[n++].Object = g_other; } if (there) { p[n].Type = 0x10; p[n++].Object = g_sound; } if (behind) { p[n].Type = 0x11; p[n++].Object = g_other; } p[n].Type = 0; p[n].Object = g_other; SetParts(g_parent, p, n);
        unsigned long got = Function(g_self, 0, g_name); EXPECT(there ? "play " : ""); CHECK(got == (there ? 0x12345678 : g_noSound));
        if (!there) { p[n].Object = g_sound; At<unsigned long>(g_parent, 0x20) |= 0x10000; got = Function(g_self, 0, g_name); EXPECT("play "); CHECK(got == 0x12345678); }                // the bit is set, the map lacks the component: the entry behind the last one is read
    }
    printf(g_fails ? "006ddcd0_TEST FAIL\n" : "006ddcd0_TEST PASS\n");
    return g_fails ? 1 : 0;
}
