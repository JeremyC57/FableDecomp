// Links the row's object: NScript::CPredicate_And<CIsThingConscious, CIsThingAlive>, the scalar deleting destructor. Expected: both predicates end, the last one first; bit 0 of the flag gives the block back; the object is returned.
#include <cstdio>
#include <cstdlib>
#include <cstring>
static int g_bad = 0;
#define CHECK(c) do { if (!(c)) { if (++g_bad < 20) std::printf("line %d: %s\n", __LINE__, #c); } } while (0)
template <class T> static T& At(const void* base, int offset) { return *(T*)((char*)base + offset); }
extern "C" void __cdecl Unexpected() { std::printf("unexpected call\n"); std::exit(1); }
extern "C" { long Blank[256]; }
// The test's own heap: slots of 256 bytes, taken in turn, so that a block given back is not used again soon; it is filled, and it must not come back twice.
static char g_arena[4096 * 256], g_last[256]; static int g_slots[4096], g_sizes[4096]; static int g_turn, g_mallocs, g_frees; static bool g_full;       // g_last: what the block held that was given back last
extern "C" void* __cdecl malloc(size_t size)
{
    if (g_full) return 0; int need = (int)((size + 255) / 256) + (size == 0), tried, k; ++g_mallocs;
    for (tried = 0; tried < 4096; ++tried, g_turn = (g_turn + 1) % 4096) {
        if (g_turn + need > 4096) continue; for (k = 0; k < need && !g_slots[g_turn + k]; ++k) ; if (k < need) continue;
        for (k = 0; k < need; ++k) g_slots[g_turn + k] = -1; char* p = g_arena + 256 * g_turn; g_slots[g_turn] = need; g_sizes[g_turn] = (int)size; g_turn = (g_turn + need) % 4096; std::memset(p, 0xCD, 256 * need); return p;
    }
    std::exit(3); return 0;
}
static int Find(const void* p) { int at = (int)((const char*)p - g_arena); return at >= 0 && at < 4096 * 256 && at % 256 == 0 && g_slots[at / 256] > 0 ? at / 256 : -1; }
static bool Live(const void* p) { return Find(p) >= 0; }
static size_t Size(const void* p) { int i = Find(p); return i < 0 ? 0 : g_sizes[i]; }
extern "C" void __cdecl free(void* p)
{
    if (!p) return; int i = Find(p), k; CHECK(i >= 0); if (i < 0) return; std::memcpy(g_last, p, 256); int slots = g_slots[i]; for (k = 0; k < slots; ++k) g_slots[i + k] = 0; ++g_frees; std::memset(p, 0xDD, 256 * slots);
}
void* __cdecl operator new(size_t size) { return malloc(size); }
void __cdecl operator delete(void* p) { free(p); }
void* __cdecl operator new[](size_t size) { return malloc(size); }
void __cdecl operator delete[](void* p) { free(p); }
static int LiveBlocks() { int n = 0; for (int i = 0; i < 4096; ++i) n += g_slots[i] > 0; return n; }
static void Reset() { g_mallocs = g_frees = 0; }
struct Count { long Refs; void (__fastcall* Destroy)(void*); void* What; };
struct ScriptThing { void** Table; void* Thing; Count* Refs; };
struct Predicate { void** Table; ScriptThing Subject; };
struct And { void** Table; Predicate First, Second; };
static int g_destroyed, g_copies, g_ended; static void* g_ends[64]; static void* g_what; static char g_me, g_guide;
extern "C" void __fastcall Destroy(void* what) { ++g_destroyed; CHECK(what == g_what); }
static Count* Refs(int refs, void* what) { if (!refs) return 0; Count* c = (Count*)malloc(sizeof(Count)); c->Refs = refs; c->Destroy = Destroy; c->What = what; return c; }
extern "C" { extern void* ThingTable[]; }
#pragma comment(linker, "/alternatename:_ThingTable=??_7CScriptThing@@6B@")
extern "C" { extern void* BaseTable[]; }
#pragma comment(linker, "/alternatename:_BaseTable=??_7CPredicateBase@NScript@@6B@")
extern "C" { extern void* ConsciousTable[]; }
#pragma comment(linker, "/alternatename:_ConsciousTable=??_7CIsThingConscious@NScript@@6B@")
#pragma comment(linker, "/alternatename:??1CBaseClass@@UAE@XZ=@EndBase@4")
extern "C" void __fastcall EndBase(ScriptThing* self) { CHECK(self->Table == ThingTable && self->Thing == 0 && self->Refs == 0); if (g_ended < 64) g_ends[g_ended] = self; ++g_ended; }
extern "C" { extern void* AndTable[]; }
#pragma comment(linker, "/alternatename:_AndTable=??_7?$CPredicate_And@VCIsThingConscious@NScript@@VCIsThingAlive@2@@NScript@@6B@")
extern "C" void* __fastcall Row(And* self, int, unsigned int flags);
#pragma comment(linker, "/alternatename:@Row@12=??_G?$CPredicate_And@VCIsThingConscious@NScript@@VCIsThingAlive@2@@NScript@@UAEPAXI@Z")
int main()
{
    int refs, flags, both, start = LiveBlocks();
    for (flags = 0; flags < 8; ++flags) for (refs = 0; refs < 4; ++refs) for (both = 0; both < 2; ++both) {
        And* p = (And*)malloc(sizeof(And)); std::memset(p, 0x33, sizeof(And)); Count *a = Refs(refs, g_what = &g_guide), *b = Refs(both, &g_guide); p->First.Subject.Refs = a; p->Second.Subject.Refs = b; g_destroyed = g_ended = 0;
        CHECK(Row(p, 0, flags) == p); And was = flags & 1 ? *(And*)g_last : *p; CHECK(g_destroyed == (refs == 1) + both); CHECK(!Live(b) && Live(a) == (refs > 1)); if (refs > 1) { CHECK(a->Refs == refs - 1); free(a); }
        CHECK(g_ended == 2 && g_ends[0] == &p->Second.Subject && g_ends[1] == &p->First.Subject);                      // the last member first
        CHECK(Live(p) == !(flags & 1)); CHECK(was.Table == BaseTable && was.First.Table == BaseTable && was.Second.Table == BaseTable); if (!(flags & 1)) free(p); CHECK(LiveBlocks() == start);
    }
    if (g_bad) { std::printf("FAIL\n"); return 1; }
    std::printf("00ef7b10_TEST PASS\n");
    return 0;
}
// Everything else that the object names: never reached.
#pragma comment(linker, "/alternatename:??0CBaseClass@@QAE@XZ=_Unexpected")
#pragma comment(linker, "/alternatename:??0CBaseObject@@IAE@XZ=_Unexpected")
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@PBDJ@Z=_Unexpected")
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@XZ=_Unexpected")
#pragma comment(linker, "/alternatename:??0CScriptBase@@QAE@XZ=_Unexpected")
#pragma comment(linker, "/alternatename:??0CScriptThing@@QAE@ABV0@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:??1CBaseObject@@MAE@XZ=_Unexpected")
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=_Unexpected")
#pragma comment(linker, "/alternatename:??1CEntityScriptBase@@UAE@XZ=_Unexpected")
#pragma comment(linker, "/alternatename:??1CScriptBase@@UAE@XZ=_Unexpected")
#pragma comment(linker, "/alternatename:??4CCharString@@QAEABV0@ABV0@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:??4CScriptThing@@QAEAAV0@ABV0@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:??RCIsThingAlive@NScript@@UBE_NXZ=_Unexpected")
#pragma comment(linker, "/alternatename:??RCIsThingConscious@NScript@@UBE_NXZ=_Unexpected")
#pragma comment(linker, "/alternatename:??YCCharString@@QAEABV0@ABV0@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?AskHeroQuestion@CScriptGameResourceObjectScriptedThingBase@@UAEXABVCScriptThing@@PBDABVCCharString@@22_N3@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?ClearAllActions@CScriptGameResourceObjectScriptedThingBase@@UAEXXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?ClearAllActionsIncludingLoopingAnimations@CScriptGameResourceObjectScriptedThingBase@@UAEXXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?ClearCommands@CScriptGameResourceObjectScriptedThingBase@@UAEXXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?Clone@CIsThingAlive@NScript@@UBEPAVCPredicateBase@2@XZ=_Unexpected")
#pragma comment(linker, "/alternatename:?Clone@CIsThingConscious@NScript@@UBEPAVCPredicateBase@2@XZ=_Unexpected")
#pragma comment(linker, "/alternatename:?Converse@CScriptGameResourceObjectScriptedThingBase@@UAEXABV1@PBD@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?DecrementScriptCounter@CScriptThing@@UAEXXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?DropGenericBox@CScriptGameResourceObjectScriptedThingBase@@UAEXXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?ExpressionEnableFollow@CQR_EscortTraderScript@NScript@@QAEXABVCScriptThing@@AAVCScriptGameResourceObjectScriptedThingBase@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?ExpressionEnableWait@CQR_EscortTraderScript@NScript@@QAEXABVCScriptThing@@AAVCScriptGameResourceObjectScriptedThingBase@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?FadeOutAndKillEntity@@YIXABVCScriptThing@@M_N1@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?FireProjectileWeaponAtTarget@CScriptGameResourceObjectScriptedThingBase@@UAEXABVCScriptThing@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?FollowPreCalculatedRoute@CScriptGameResourceObjectScriptedThingBase@@UAEXABVCScriptThing@@W4EScriptEntityMoveType@@_N2@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?FollowThing@CScriptGameResourceObjectScriptedThingBase@@UAEXABVCScriptThing@@M_N@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?ForceDisableFollow@CQR_EscortTraderScript@NScript@@QAEXABVCScriptThing@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?ForceEnableWait@CQR_EscortTraderScript@NScript@@QAEXABVCScriptThing@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?GFIntToCharString@@YI?AVCCharString@@J@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?GetActivationTriggerStatus@CScriptThing@@UBE_NXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?GetAngleXY@CScriptThing@@UBEMXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?GetCurrentMapName@CScriptThing@@UBE?AVCCharString@@XZ=_Unexpected")
#pragma comment(linker, "/alternatename:?GetCurrentScriptPriority@CScriptThing@@UBE?AW4EScriptAIPriority@@XZ=_Unexpected")
#pragma comment(linker, "/alternatename:?GetCurrentStateGroupType@CScriptThing@@UBE?AW4EAIStateGroupType@@XZ=_Unexpected")
#pragma comment(linker, "/alternatename:?GetDataString@CScriptThing@@UBE?AVCCharString@@XZ=_Unexpected")
#pragma comment(linker, "/alternatename:?GetDefName@CScriptThing@@UBE?AVCCharString@@XZ=_Unexpected")
#pragma comment(linker, "/alternatename:?GetDistanceBetweenThings@@YIMABVCScriptThing@@0@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?GetFocalPos@CScriptThing@@UBE?AVC3DVector@@XZ=_Unexpected")
#pragma comment(linker, "/alternatename:?GetHomeMapName@CScriptThing@@UBE?AVCCharString@@XZ=_Unexpected")
#pragma comment(linker, "/alternatename:?GetHomePos@CScriptThing@@UBE?AVC3DVector@@XZ=_Unexpected")
#pragma comment(linker, "/alternatename:?GetName@CScriptThing@@UBEABVCCharString@@XZ=_Unexpected")
#pragma comment(linker, "/alternatename:?GetPThing@CScriptThing@@UBEPAVCThing@@XZ=_Unexpected")
#pragma comment(linker, "/alternatename:?GetPThingUniqueID@CScriptThing@@UBE_KXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?GetParentScript@CFollower@CPersonalScript_EmptyScript@NScript@@UBEPAVCScriptBase@@XZ=_Unexpected")
#pragma comment(linker, "/alternatename:?GetParentScript@COpinionMan@CPersonalScript_EmptyScript@NScript@@UBEPAVCScriptBase@@XZ=_Unexpected")
#pragma comment(linker, "/alternatename:?GetRandomSpeech@CTraderToEscort@CQR_EscortTraderScript@NScript@@AAE?AVCCharString@@XZ=_Unexpected")
#pragma comment(linker, "/alternatename:?GetScriptCounter@CScriptThing@@UAEJXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?GetScriptThing@CScriptGameResourceObjectScriptedThingBase@@UBE?AVCScriptThing@@XZ=_Unexpected")
#pragma comment(linker, "/alternatename:?GetString@CDefString@@QBE?AVCCharString@@XZ=_Unexpected")
#pragma comment(linker, "/alternatename:?GetSuccessType@CQR_EscortTraderScript@NScript@@QAE?AW4EscortTraderSuccessType@12@ABVCScriptThing@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?GetTraderRandomSpeechEnabled@CQR_EscortTraderScript@NScript@@QAE_NXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?InFinalRegion@CQR_EscortTraderScript@NScript@@QAE_NXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?IncrementScriptCounter@CScriptThing@@UAEXXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?Init@CAttackingBandit@CQR_EscortTraderScript@NScript@@EAEXXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?Init@CEntityScriptBase@@UAEXXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?Init@CFollower@CPersonalScript_EmptyScript@NScript@@EAEXXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?Init@COpinionMan@CPersonalScript_EmptyScript@NScript@@EAEXXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?Init@CQR_EscortTraderScript@NScript@@UAEXXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?Init@CScriptBase@@MAEXXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?Init@CTraderToEscort@CQR_EscortTraderScript@NScript@@EAEXXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?IsActiveThreadTerminating@CEntityScriptBase@@QBE_NXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?IsAwareOfHero@CScriptThing@@UBE_NXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?IsBeingCarriedBy@CScriptThing@@UBE_NABVCCharString@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?IsDead@CScriptThing@@UBE_NXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?IsDistanceBetweenThingsOver@@YI_NABVCScriptThing@@0M@Z=_Blank")
#pragma comment(linker, "/alternatename:?IsDistanceBetweenThingsUnder@@YI_NABVCScriptThing@@0M@Z=_Blank")
#pragma comment(linker, "/alternatename:?IsEqualTo@CScriptThing@@MBE_NABV1@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?IsFollowActionRunning@CScriptGameResourceObjectScriptedThingBase@@UBE_NABVCScriptThing@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?IsFollowingThing@CScriptGameResourceObjectScriptedThingBase@@UBE_NXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?IsNull@CScriptThing@@UBE_NXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?IsPerformingScriptTask@CScriptGameResourceObjectScriptedThingBase@@UBE_NXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?IsSneaking@CScriptThing@@UBE_NXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?IsSummonedCreature@CScriptThing@@UBE_NXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?IsUnconscious@CScriptThing@@UBE_NXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?IsUsable@CScriptThing@@UBE_NXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?IsValid@CScriptGameResourceObjectScriptedThingBase@@QBE_NXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?Main@CQR_EscortTraderScript@NScript@@UAEXXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?Main@CScriptBase@@MAEXXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?MoveToAndPickUpGenericBox@CScriptGameResourceObjectScriptedThingBase@@UAEXAAVCScriptThing@@W4EScriptEntityMoveType@@_N@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?MoveToPosition@CScriptGameResourceObjectScriptedThingBase@@UAEXABVC3DVector@@MW4EScriptEntityMoveType@@_N2@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?MoveToThing@CScriptGameResourceObjectScriptedThingBase@@UAEXABVCScriptThing@@MW4EScriptEntityMoveType@@_N222@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?MsgAttackedWithBareHandsWithoutHittingAnything@CScriptThing@@UBE_NXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?MsgAttackedWithMeleeWeaponWithoutHittingAnything@CScriptThing@@UBE_NXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?MsgExpressionPerformedTo@CScriptThing@@UBE_NAAVCCharString@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?MsgGetThingsKilled@CScriptThing@@UBE_NAAV?$vector@KV?$allocator@K@std@@@std@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?MsgHitEnemyWithBareHands@CScriptThing@@UBE_NXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?MsgHitEnemyWithMeleeWeapon@CScriptThing@@UBE_NXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?MsgHitEnemyWithRangedWeapon@CScriptThing@@UBE_NXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?MsgHitFriendWithBareHands@CScriptThing@@UBE_NXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?MsgHitFriendWithMeleeWeapon@CScriptThing@@UBE_NXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?MsgHitFriendWithRangedWeapon@CScriptThing@@UBE_NXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?MsgHowLongWasExpressionPerformed@CScriptThing@@UBEJXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?MsgIsHitBy@CScriptThing@@UBE_NABVCCharString@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?MsgIsHitByAnyAggressiveSpecialAbilityFrom@CScriptThing@@UBE_NABVCCharString@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?MsgIsHitByAnyNonAggressiveSpecialAbilityFrom@CScriptThing@@UBE_NABVCCharString@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?MsgIsHitByAnySpecialAbilityFrom@CScriptThing@@UBE_NABVCCharString@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?MsgIsHitBySpecialAbilityFrom@CScriptThing@@UBE_NW4EHeroAbility@@ABVCCharString@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?MsgIsHitByWithDecapitate@CScriptThing@@UBE_NABVCCharString@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?MsgIsHitByWithFlourish@CScriptThing@@UBE_NABVCCharString@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?MsgIsHitByWithProjectileWeapon@CScriptThing@@UBE_NABVCCharString@@AAM@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?MsgIsHitByWithWeapon@CScriptThing@@UBE_NABVCCharString@@0@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?MsgIsKicked@CScriptThing@@UBE_NXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?MsgIsKilledBy@CScriptThing@@UBE_NABVCCharString@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?MsgIsKnockedOutBy@CScriptThing@@UBE_NABVCCharString@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?MsgIsPresentedWithItem@CScriptThing@@UBE_NAAVCCharString@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?MsgIsTalkedToBy@CScriptThing@@UBE_NABVCCharString@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?MsgIsTriggeredBy@CScriptThing@@UBE_NABVCCharString@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?MsgIsUsedBy@CScriptThing@@UBE_NABVCCharString@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?MsgOnCutSceneAnimEvent@CScriptThing@@UBE_NAAVCCharString@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?MsgOnMoralityChanged@CScriptThing@@UBE_NAAJ@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?MsgOpenedChest@CScriptThing@@UBE_NXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?MsgPerformedAnyAggressiveSpecialAbility@CScriptThing@@UBE_NXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?MsgPerformedAnyNonAggressiveSpecialAbility@CScriptThing@@UBE_NXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?MsgPerformedAnySpecialAbility@CScriptThing@@UBE_NXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?MsgPerformedFlourish@CScriptThing@@UBE_NXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?MsgPerformedSpecialAbility@CScriptThing@@UBE_NW4EHeroAbility@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?MsgPerformedSuccessfulFlourish@CScriptThing@@UBE_NXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?MsgReceivedInventoryItem@CScriptThing@@UBE_NXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?MsgReceivedMoney@CScriptThing@@UBE_NAAJ@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?MsgTalkedToAnyone@CScriptThing@@UBE_NXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?MsgWhoExpressedToMe@CScriptThing@@UBE?AV1@XZ=_Unexpected")
#pragma comment(linker, "/alternatename:?MsgWhoHitMe@CScriptThing@@UBE?AV1@XZ=_Unexpected")
#pragma comment(linker, "/alternatename:?MsgWhoKilledMe@CScriptThing@@UBE?AV1@XZ=_Unexpected")
#pragma comment(linker, "/alternatename:?MsgWhoKnockedMeOut@CScriptThing@@UBE?AV1@XZ=_Unexpected")
#pragma comment(linker, "/alternatename:?MsgWhoTalkedToMe@CScriptThing@@UBE?AV1@XZ=_Unexpected")
#pragma comment(linker, "/alternatename:?NullCoord@CScriptThing@@1VC3DVector@@A=_Blank")
#pragma comment(linker, "/alternatename:?OnInterrupted@CEntityScriptBase@@UAEXXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?OnPersist@CEntityScriptBase@@UAEXAAVCPersistContext@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?OnPersist@CQR_EscortTraderScript@NScript@@UAEXAAVCPersistContext@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?OnPersist@CScriptBase@@UAEXAAVCPersistContext@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?OnPredicateFail@CEntityScriptBase@@UAEXXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?PerformExpression@CScriptGameResourceObjectScriptedThingBase@@UAEXABVCScriptThing@@ABVCCharString@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?PlayAnimation@CScriptGameResourceObjectScriptedThingBase@@UAEXABVCCharString@@_N111111@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?PlayCombatAnimation@CScriptGameResourceObjectScriptedThingBase@@UAEXABVCCharString@@_N11111@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?PlayLoopingAnimation@CScriptGameResourceObjectScriptedThingBase@@UAEXABVCCharString@@J_N111111@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?RegisterMain@CQR_EscortTraderScript@NScript@@UAEXXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?RegisterMain@CScriptBase@@MAEXXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?Release@CScriptGameResourceObjectScriptedThingBase@@QAEXXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?ResetTraderRandomSpeechTime@CQR_EscortTraderScript@NScript@@QAEXXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?SetActivationTriggerStatus@CScriptThing@@UAEX_N@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?SetAsUsable@CScriptThing@@UAEX_N@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?SetDataString@CScriptThing@@UAEXABVCCharString@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?SetFriendsWithEverythingFlag@CScriptThing@@UAEX_N@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?SetPredicate@CEntityScriptBase@@QAEXABVCPredicateBase@NScript@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?SetToKillOnLevelUnload@CScriptThing@@UAEX_N@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?Speak@CScriptGameResourceObjectScriptedThingBase@@UAEXABVCScriptThing@@KW4ETextGroupSelectionMethod@@_N22@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?Speak@CScriptGameResourceObjectScriptedThingBase@@UAEXABVCScriptThing@@PBDW4ETextGroupSelectionMethod@@_N33@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?StopFollowingThing@CScriptGameResourceObjectScriptedThingBase@@UAEXABVCScriptThing@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?SummonerLightningOrbAttackTarget@CScriptGameResourceObjectScriptedThingBase@@UAEXABVCScriptThing@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?TravellingWrongPath@CQR_EscortTraderScript@NScript@@QAE_NXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?UnsheatheWeapons@CScriptGameResourceObjectScriptedThingBase@@UAEXXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?UpdateThingAttachment@CScriptThing@@UAEXXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?Validate@CBaseObject@@UBEXXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?Validate@CScriptGameResourceObjectScriptedThingBase@@MBEXXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?Wait@CScriptGameResourceObjectScriptedThingBase@@UAEXM@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?WaitForEntityToFinishPerformingTasks@CScriptGameResourceObjectScriptedThingBase@@UAEXABV1@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?WaitWhilePerformingTasks@CScriptGameResourceObjectScriptedThingBase@@UAEXXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?pDSTGame@@3PAVCGameScriptInterfaceBase@@A=_Blank")
#pragma comment(linker, "/alternatename:?pGlobalScriptDef@@3V?$CDefPointer@$$CBVCScriptDef@@@@A=_Blank")
