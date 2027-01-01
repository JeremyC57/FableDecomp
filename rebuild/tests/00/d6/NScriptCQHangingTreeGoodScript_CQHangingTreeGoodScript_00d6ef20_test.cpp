// Behaviour test for 0x00D6EF20: the constructor of NScript::CQ_HangingTreeGoodScript, on the row's own object -- script base, game and data pair, then every member in the order of the class; plain members stay as they were; slot 0 of the class table destroys the object.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdarg.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static char g_log[4096]; static void LogF(const char* format, ...) { va_list v; va_start(v, format); vsprintf(g_log + strlen(g_log), format, v); va_end(v); strcat(g_log, " "); }
static void Expect(const char* want, int line) { if (strcmp(g_log, want)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", line, g_log, want); } g_log[0] = 0; }
static void FillStack(int fill) { char area[0x400]; memset(area, fill, sizeof area); }                     // what lies below the stack pointer is known at each call
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
extern "C" void __cdecl Unused() { printf("unexpected call\n"); exit(1); }                                // what only other functions of the unit use
#pragma comment(linker, "/alternatename:?OnPersist@CScriptBase@@UAEXAAVCPersistContext@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?Init@CScriptBase@@MAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?Main@CScriptBase@@MAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?RegisterMain@CScriptBase@@MAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:??_G?$CLevelScriptBase@VCQ_SunnyvaleMasterData@NScript@@@@UAEPAXI@Z=_Unused")
#pragma comment(linker, "/alternatename:?IsEqualTo@CScriptThing@@MBE_NABV1@@Z=_Unused")
#pragma comment(linker, "/alternatename:?IsNull@CScriptThing@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?IsDead@CScriptThing@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?IsAlive@CScriptThing@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?GetScriptCounter@CScriptThing@@UAEJXZ=_Unused")
#pragma comment(linker, "/alternatename:?DecrementScriptCounter@CScriptThing@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?IncrementScriptCounter@CScriptThing@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?UpdateThingAttachment@CScriptThing@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?SetToKillOnLevelUnload@CScriptThing@@UAEX_N@Z=_Unused")
#pragma comment(linker, "/alternatename:?SetActivationTriggerStatus@CScriptThing@@UAEX_N@Z=_Unused")
#pragma comment(linker, "/alternatename:?GetActivationTriggerStatus@CScriptThing@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?SetFriendsWithEverythingFlag@CScriptThing@@UAEX_N@Z=_Unused")
#pragma comment(linker, "/alternatename:?SetAsUsable@CScriptThing@@UAEX_N@Z=_Unused")
#pragma comment(linker, "/alternatename:?IsSummonedCreature@CScriptThing@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?IsOpenDoor@CScriptThing@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?IsBeingCarriedBy@CScriptThing@@UBE_NABVCCharString@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?IsUsable@CScriptThing@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?IsUnconscious@CScriptThing@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?MsgIsKicked@CScriptThing@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?MsgOnCutSceneAnimEvent@CScriptThing@@UBE_NAAVCCharString@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?MsgOnMoralityChanged@CScriptThing@@UBE_NAAJ@Z=_Unused")
#pragma comment(linker, "/alternatename:?MsgPerformedSuccessfulFlourish@CScriptThing@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?MsgPerformedFlourish@CScriptThing@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?MsgGetThingsKilled@CScriptThing@@UBE_NAAV?$vector@KV?$allocator@K@std@@@std@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?MsgTalkedToAnyone@CScriptThing@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?MsgAttackedWithBareHandsWithoutHittingAnything@CScriptThing@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?MsgAttackedWithMeleeWeaponWithoutHittingAnything@CScriptThing@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?MsgHitFriendWithBareHands@CScriptThing@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?MsgHitEnemyWithBareHands@CScriptThing@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?MsgHitFriendWithRangedWeapon@CScriptThing@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?MsgHitEnemyWithRangedWeapon@CScriptThing@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?MsgHitFriendWithMeleeWeapon@CScriptThing@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?MsgHitEnemyWithMeleeWeapon@CScriptThing@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?MsgOpenedChest@CScriptThing@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?MsgIsHitByAnyNonAggressiveSpecialAbilityFrom@CScriptThing@@UBE_NABVCCharString@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?MsgIsHitByAnyAggressiveSpecialAbilityFrom@CScriptThing@@UBE_NABVCCharString@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?MsgIsHitByAnySpecialAbilityFrom@CScriptThing@@UBE_NABVCCharString@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?MsgIsHitBySpecialAbilityFrom@CScriptThing@@UBE_NW4EHeroAbility@@ABVCCharString@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?MsgPerformedAnyNonAggressiveSpecialAbility@CScriptThing@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?MsgPerformedAnyAggressiveSpecialAbility@CScriptThing@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?MsgPerformedAnySpecialAbility@CScriptThing@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?MsgPerformedSpecialAbility@CScriptThing@@UBE_NW4EHeroAbility@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?MsgReceivedInventoryItem@CScriptThing@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?MsgIsPresentedWithItem@CScriptThing@@UBE_NAAVCCharString@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?MsgReceivedMoney@CScriptThing@@UBE_NAAJ@Z=_Unused")
#pragma comment(linker, "/alternatename:?MsgWhoKnockedMeOut@CScriptThing@@UBE?AV1@XZ=_Unused")
#pragma comment(linker, "/alternatename:?MsgIsKnockedOutBy@CScriptThing@@UBE_NABVCCharString@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?MsgHowLongWasExpressionPerformed@CScriptThing@@UBEJXZ=_Unused")
#pragma comment(linker, "/alternatename:?MsgWhoExpressedToMe@CScriptThing@@UBE?AV1@XZ=_Unused")
#pragma comment(linker, "/alternatename:?MsgExpressionPerformedTo@CScriptThing@@UBE_NAAVCCharString@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?MsgWhoTalkedToMe@CScriptThing@@UBE?AV1@XZ=_Unused")
#pragma comment(linker, "/alternatename:?MsgIsTalkedToBy@CScriptThing@@UBE_NABVCCharString@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?MsgWhoHitMe@CScriptThing@@UBE?AV1@XZ=_Unused")
#pragma comment(linker, "/alternatename:?MsgIsHitByWithProjectileWeapon@CScriptThing@@UBE_NABVCCharString@@AAM@Z=_Unused")
#pragma comment(linker, "/alternatename:?MsgIsHitByWithWeapon@CScriptThing@@UBE_NABVCCharString@@0@Z=_Unused")
#pragma comment(linker, "/alternatename:?MsgIsHitByWithDecapitate@CScriptThing@@UBE_NABVCCharString@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?MsgIsHitByWithFlourish@CScriptThing@@UBE_NABVCCharString@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?MsgIsHitBy@CScriptThing@@UBE_NABVCCharString@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?MsgIsUsedBy@CScriptThing@@UBE_NABVCCharString@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?MsgWhoKilledMe@CScriptThing@@UBE?AV1@XZ=_Unused")
#pragma comment(linker, "/alternatename:?MsgIsKilledBy@CScriptThing@@UBE_NABVCCharString@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?MsgIsTriggeredBy@CScriptThing@@UBE_NABVCCharString@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?IsAwareOfHero@CScriptThing@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?IsSneaking@CScriptThing@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?GetCurrentScriptPriority@CScriptThing@@UBE?AW4EScriptAIPriority@@XZ=_Unused")
#pragma comment(linker, "/alternatename:?GetCurrentStateGroupType@CScriptThing@@UBE?AW4EAIStateGroupType@@XZ=_Unused")
#pragma comment(linker, "/alternatename:?GetPThingUniqueID@CScriptThing@@UBE_KXZ=_Unused")
#pragma comment(linker, "/alternatename:?GetPThing@CScriptThing@@UBEPAVCThing@@XZ=_Unused")
#pragma comment(linker, "/alternatename:?GetAngleXY@CScriptThing@@UBEMXZ=_Unused")
#pragma comment(linker, "/alternatename:?GetHomeMapName@CScriptThing@@UBE?AVCCharString@@XZ=_Unused")
#pragma comment(linker, "/alternatename:?GetCurrentMapName@CScriptThing@@UBE?AVCCharString@@XZ=_Unused")
#pragma comment(linker, "/alternatename:?GetHomePos@CScriptThing@@UBE?AVC3DVector@@XZ=_Unused")
#pragma comment(linker, "/alternatename:?GetPos@CScriptThing@@UBEABVC3DVector@@XZ=_Unused")
#pragma comment(linker, "/alternatename:?GetFocalPos@CScriptThing@@UBE?AVC3DVector@@XZ=_Unused")
#pragma comment(linker, "/alternatename:?SetDataString@CScriptThing@@UAEXABVCCharString@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?GetDataString@CScriptThing@@UBE?AVCCharString@@XZ=_Unused")
#pragma comment(linker, "/alternatename:?GetDefName@CScriptThing@@UBE?AVCCharString@@XZ=_Unused")
#pragma comment(linker, "/alternatename:?GetName@CScriptThing@@UBEABVCCharString@@XZ=_Unused")
#pragma comment(linker, "/alternatename:??_GCScriptThing@@UAEPAXI@Z=_Unused")
#pragma comment(linker, "/alternatename:?OnPersist@CQ_HangingTreeGoodScript@NScript@@UAEXAAVCPersistContext@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?Init@CQ_HangingTreeGoodScript@NScript@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?Main@CQ_HangingTreeGoodScript@NScript@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?RegisterMain@CQ_HangingTreeGoodScript@NScript@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:??_GCQ_HangingTreeGoodScript@NScript@@UAEPAXI@Z=_Unused")
// the class: what stands where
enum EKind { STRING, THING, TIMER, ROUNDS, THINGS, STRINGS, FLOATS }; struct SMember { EKind Kind; int Offset, Count; };
static const SMember kMembers[] = { { THING, 0x68, 1 }, { THING, 0x74, 1 }, { THING, 0x80, 1 }, { THING, 0x8c, 1 }, { STRING, 0x98, 1 }, { STRING, 0x9c, 1 }, { THINGS, 0xa0, 1 }, { THINGS, 0xac, 1 }, { STRINGS, 0xb8, 1 }, { STRINGS, 0xc4, 1 }, { FLOATS, 0xd0, 1 } }; static const int kCount = sizeof kMembers / sizeof kMembers[0], kSize = 0xdc;
static char g_self[0x140], g_old[0x140]; static int Where(const void* p) { return (int)((const char*)p - g_self); }
extern "C" { void* g_game; } static void* g_slots[918]; static void* g_object; static long g_timers;
static long __fastcall Wrong(void*) { CHECK(!"slot"); exit(1); return 0; }
static long __fastcall Register(void* game) { CHECK(game == &g_object); LogF("register%d", ++g_timers); return 100 + g_timers; }
static void __fastcall Deregister(void* game, void*, long timer) { CHECK(game == &g_object); LogF("timer%d", timer); }
static void Start(int fill) { for (int i = 0; i < 918; ++i) g_slots[i] = (void*)Wrong; g_slots[87] = (void*)Register; g_slots[88] = (void*)Deregister; g_object = g_slots; g_game = &g_object; g_timers = 0; memset(g_self, fill, sizeof g_self); g_log[0] = 0; }
extern "C" void* __fastcall MakeString(long* self) { LogF("string+%x", Where(self)); *self = 0x5500 + Where(self); return self; }
extern "C" void __fastcall EndString(const long* self) { LogF("string%d", *self); }
extern "C" void* __fastcall MakeBase(void* self) { LogF("base+%x", Where(self)); return self; }
extern "C" void __fastcall EndBase(const void* self) { LogF("base%x", Where(self)); }
extern "C" void* __fastcall MakeScript(void* self) { CHECK(self == g_self); LogF("script+"); return self; }
extern "C" void __fastcall EndScript(void* self) { CHECK(self == g_self); LogF("script"); }
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@XZ=@MakeString@4")
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=@EndString@4")
#pragma comment(linker, "/alternatename:??0CBaseClass@@QAE@XZ=@MakeBase@4")
#pragma comment(linker, "/alternatename:??1CBaseClass@@UAE@XZ=@EndBase@4")
#pragma comment(linker, "/alternatename:??0CScriptBase@@QAE@XZ=@MakeScript@4")
#pragma comment(linker, "/alternatename:??1CScriptBase@@UAE@XZ=@EndScript@4")
#pragma comment(linker, "/alternatename:?pDSTGame@@3PAVCGameScriptInterfaceBase@@A=_g_game")
extern "C" void* __fastcall Function(void* self, void*, void* data, void* game);
#pragma comment(linker, "/alternatename:@Function@16=??0CQ_HangingTreeGoodScript@NScript@@QAE@PAVCScriptDataBase@@AAVCGameScriptInterfaceBase@@@Z")
int main()
{
    static const int fills[3] = { 0x5A, 0xFF, 0x00 }; int data, game;
    for (int k = 0; k < 6; ++k) {
        void *d = k < 3 ? &data : 0, *g = &game; int fill = fills[k % 3]; Start(fill); g_timers = k; memcpy(g_old, g_self, sizeof g_old); char want[2048] = "script+ "; long timer = k;
        CHECK((FillStack(fill ^ 0x33), Function)(g_self, 0, d, g) == g_self); void** table = At<void**>(g_self, 0); At<void*>(g_old, 0) = table; At<void*>(g_old, 0x40) = g; At<void*>(g_old, 0x44) = d;
        for (int m = 0; m < kCount; ++m) { const SMember& M = kMembers[m]; char* w = want + strlen(want);
            switch (M.Kind) {
            case STRING: for (int i = 0; i < M.Count; ++i) { sprintf(want + strlen(want), "string+%x ", M.Offset + 4 * i); At<long>(g_old, M.Offset + 4 * i) = 0x5500 + M.Offset + 4 * i; } break;
            case THING: sprintf(w, "base+%x ", M.Offset); CHECK(At<void*>(g_self, M.Offset) != table); At<long>(g_old, M.Offset) = At<long>(g_self, M.Offset); At<long>(g_old, M.Offset + 4) = At<long>(g_old, M.Offset + 8) = 0; break;
            case TIMER: sprintf(w, "register%d ", ++timer); At<long>(g_old, M.Offset) = 100 + timer; break;
            default: memset(g_old + M.Offset, 0, 12); } }
        Expect(want, __LINE__); for (int b = 0; b < (int)sizeof g_self; ++b) if (g_self[b] != g_old[b]) { ++g_fails; printf("line %d: byte +%x\n", __LINE__, b); break; }   // everything else stays as it was
        // the class table is this class's own: slot 0 destroys the object and gives it back, flag 1 clear
        g_log[0] = 0; CHECK(((void* (__fastcall*)(void*, void*, unsigned int))table[0])(g_self, 0, 0) == g_self); const char* end = strstr(g_log, "script "); CHECK(end && !end[7]); g_log[0] = 0;
    }
    printf(g_fails ? "00d6ef20_TEST FAIL\n" : "00d6ef20_TEST PASS\n");
    return g_fails ? 1 : 0;
}
