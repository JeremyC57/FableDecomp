// CTCUnholyPower::FinishMove() -- finish the spell: start the level's fade-out wait, fade the environment back to its default theme, reset the caster's interface-0xA7 component, fade or kill the build-up and hand effects, kill the dark-faces effect and stop the looping sound
// Leaf: ?FinishMove@CTCUnholyPower@@QAEXXZ
// Plan phase 5 (2026-11-05), CIntelligentPointer wave: the local CBaseIntelligentPointer / CIntelligentPointer stand-ins replaced by the shared engine/CIntelligentPointer.h, retail (byte-packed) branch FABLE_RETAIL_CINTELLIGENTPOINTER (Ego_r.pdb: vptr +0x0, PData +0x4; ctor 0x00A01B10, dtor 0x00A01C10, GetPItem 0x00A01B50, SetPItem 0x00A01B90). Spellings unified: 0072abd0: ?FadeOrKillEffect@@YIXAAUCBaseIntelligentPointer@@@Z -> ?FadeOrKillEffect@@YIXAAVCBaseIntelligentPointer@@@Z
// Plan phase 2 (2026-11-04), CVectorMap wave: the local CVectorMap / CKeyPairCompareLess / CArray / STLport stand-ins replaced by the shared engine/CVectorMap.h (Ego_r: CVectorMap<K,V,CompareType> derives CArray<pair<K,V> >, Compare +0x0C, Dirty +0x0D); map ends read through the inherited end(). By-value members re-padded to the header layout (re-padded by-value maps +8).
// Naming wave 18: the global stand-in g_framesPerSecond (0x01375550) is the protected static long CMainGameComponent::ConstantFPS, read through the
//   inline static accessor GetConstantFPS() as retail code outside the class does (name-only: the bytes are unchanged).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00794C10, length 369 bytes (plain `ret`, no frame pointer; Ego_r.pdb
//   `?FinishMove@CTCUnholyPower@@QAEXXZ`).
// Callees: as the landed sibling CTCDivineWrath::FinishMove 0x0078F6E0: __ftol2 0x00BFEA70, CTCBase::GetWorld 0x00686A70,
//   CEnvironment::TransitionToDefaultThemeAllChannels(long, float) 0x006B3950, CVectorMap LowerBound 0x0040F020
//   (interfaces 0xA7 and 0x10), CBaseIntelligentPointer::GetPItem 0x00A01B50, CTCSpecialAbilities::FadeOrKillEffect
//   (CIntelligentPointer<CThing>&) 0x0072ABD0 (__fastcall), the emitter's StopSample(unsigned long) 0x0066ADD0; plus
//   CThing::Kill(bool) 0x004C9B80 (as landed) on the dark-faces effect.
// Globals: CMainGameComponent::GetConstantFPS() 0x01375550.
// Layout: Ego_r.pdb CTCUnholyPower with the retail containers (as the sibling: after Timer 4 lower, after the map/vector
//   0xc lower): PDef +0x0c, SpellLevel +0x50, Finished +0x64, NumFramesToWaitForFadeOut +0x68, BuildUpEffect +0x9c,
//   DarkFacesEffect +0xa4, HandEffect1 +0xb4, HandEffect2 +0xbc, LoopingSound +0xc4; the def's per-level fade-out seconds
//   (vector<float> first pointer) +0xc4 as the sibling's def (descriptive); CWorld environment +0x18.
// Shape: the sibling's body (bl = 1 from `Finished = true` reused as the dead-bit mask and the Kill argument; the named
//   `times` pointer and world locals; HasTC + GetTC for 0xA7); the dark-faces effect is killed through its item
//   (`DarkFacesEffect.GetPItem()->Kill(true)`, the argument pushed before the third GetPItem); the sound stops through
//   an inline StopSound(sound) member (Ego_r.pdb `?StopSound@CTCUnholyPower@@AAEXK@Z`) whose argument loads into edi
//   before the lookup.
// wfn2 WN2A (2026-12-01): moved off the row-local CTCBase / CTCUnholyPower / CBaseIntelligentPointer models onto the shared
//   engine/CTCUnholyPower.h with the opt-ins of the landed TU-mate CancelForCutscene 0x00794E60 (Leaf full spelling, Ego_r.pdb / FableWin.pdb
//   ?FinishMove@CTCUnholyPower@@QAEXXZ): the effects are CIntelligentPointer<CThing> (the header's members), so the callee 0x0072ABD0
//   is the PDB static ?FadeOrKillEffect@CTCSpecialAbilities@@SIXAAV?$CIntelligentPointer@VCThing@@@@@Z (was the free stand-in
//   ?FadeOrKillEffect@@YIXAAVCBaseIntelligentPointer@@@Z); the def's per-level fade-out seconds are CSpecialAbilitiesUnholyPowerDef::EnvReturnSecs
//   (+0xC4, engine/CSpecialAbilitiesUnholyPowerDef.h; was the descriptive FadeOutTimes).
#define FABLE_RETAIL_CTCUNHOLYPOWER_CANCELFORCUTSCENE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_MOREACCESS
#define FABLE_RETAIL_CTHING_STATEACCESS
#define FABLE_RETAIL_CTHING_ADDANDCOPYTC
#define FABLE_RETAIL_CTHING_GETTC_ORIGINAL_CHAIN
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGCREATUREBASE_FINISHACTION
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY_ORIGINAL_CHAIN
#define FABLE_RETAIL_CINTELLIGENTPOINTER_GET_ORIGINAL_CHAIN
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COMPARE_NULL_INT
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCSPECIALABILITIES_FULL
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CWORLD_ENVIRONMENT
#define FABLE_RETAIL_CENVIRONMENT
#define FABLE_RETAIL_CENVIRONMENT_DEFAULTTHEME
#define FABLE_RETAIL_CTCSOUNDPLAYER
#include "engine/CThingCreatureBase.h"
#include "engine/CTCUnholyPower.h"
#include "engine/CTCSpecialAbilities.h"
#include "engine/CWorld.h"
#include "engine/CEnvironment.h"
#include "engine/ThingAlive.h"
#include "engine/CMainGameComponent.h"
#include "engine/CSpecialAbilitiesUnholyPowerDef.h"

void CTCUnholyPower::FinishMove()
{
    Finished = true;
    NumFramesToWaitForFadeOut = (long)(CMainGameComponent::GetConstantFPS() * PDef->EnvReturnSecs[SpellLevel]);
    GetWorld().GetEnvironment().TransitionToDefaultThemeAllChannels(2, PDef->EnvReturnSecs[SpellLevel]);
    CTCSpecialAbilities* ptc_spec_abils;
    if (GetParentThing().GetTC(&ptc_spec_abils))
        ptc_spec_abils->UnLockAbilitiyMutex();
    if (IS_THING_ALIVE(BuildUpEffect))
        CTCSpecialAbilities::FadeOrKillEffect(BuildUpEffect);
    if (IS_THING_ALIVE(HandEffect1))
        CTCSpecialAbilities::FadeOrKillEffect(HandEffect1);
    if (IS_THING_ALIVE(HandEffect2))
        CTCSpecialAbilities::FadeOrKillEffect(HandEffect2);
    if (IS_THING_ALIVE(DarkFacesEffect))
        DarkFacesEffect->Kill(true);
    StopSound(LoopingSound);
}
