// NAnimationEntryBodge::CAnimEntryLite::GetTimeToBlendIn(const CThing& thing) -- the cached transition time, scaled by bullet time when the thing is affected by it
// Leaf: ?GetTimeToBlendIn@CAnimEntryLite@NAnimationEntryBodge@@QBEJABVCThing@@@Z
// NF192 (q6370): Ego_r.pdb 0x00751040 / FableWin.pdb 0x024B4440 ?GetTimeToBlendIn@CAnimEntryLite@NAnimationEntryBodge@@QBEJABVCThing@@@Z
//   (namespace NAnimationEntryBodge, const CThing&): ported onto engine/NAnimationEntryBodge_CAnimEntryLite.h (was a row-local
//   CAnimEntryLite defining ?GetTimeToBlendIn@CAnimEntryLite@@QBEJPAVCThing@@@Z).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0073A690, length 71 bytes (+ int3 padding).
// Callees: CThing::IsAffectedByBulletTime() @ 0x004C9920, CBulletTime::GetTimeScale() @ 0x004C5FA0 (float),
// __ftol2 @ 0x00BFEA70.
// Globals: the application object @ 0x013B86A0 (+0x24 game, +0x68 bullet time).
// Layout: PDB CAnimEntryLite (0x10): BankIndex, DelayTime +0x04, TransitionTime +0x08, AnimFlags +0x0c.
// Shape: the same body as CAnimationEntry::GetTimeToBlendIn @ 0x005DC230 with the member TransitionTime in
// place of the component lookup: it is read into esi and spilled to the one frame slot (`push ecx`) because
// `fimul dword ptr [esp+4]` wants the integer in memory; `(long)(scale * time)` goes through __ftol2.
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_STATEACCESS
#include "engine/CThing.h"

// The bullet-time controller hanging off the game object (+0x68): a pointer at +0x04 and an "active" byte
// at +0x0c decide whether the time scale applies; GetTimeScale() @ 0x004C5FA0 returns the x87 multiplier.
#define FABLE_RETAIL_STLP_SET_EMPTY
#define FABLE_RETAIL_STLP_MAP_EMPTY
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CWORLD_BULLETTIME_CONST
#define FABLE_RETAIL_CBULLETTIMEMANAGER
#define FABLE_RETAIL_CBULLETTIMEMANAGER_INTERPOLATE
#define FABLE_RETAIL_CBULLETTIMEMANAGER_SLOWDOWNMULTIPLIER
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_CMAINGAMECOMPONENT_GETWORLD
#include "fable_string.h"
#include "engine/CWorld.h"
#include "engine/CBulletTimeManager.h"
#include "engine/CMainGameComponent.h"

#include "engine/NAnimationEntryBodge_CAnimEntryLite.h"

// Naming (NF438 gen, 2026-11-25): callee-only rebind of this row's calls to their PDB spellings (T1 tracker; the target
//   self rows' Leaf / PDB name sets), through a bodiless declaration (no layout; rulings r2/r3):
//   0x004C5FA0 ?GetBulletTimeSlowdownMultiplier@CBulletTimeManager@@QBEMXZ (was ?GetTimeScale@CBulletTime@@QAEMXZ)
long NAnimationEntryBodge::CAnimEntryLite::GetTimeToBlendIn(const CThing& thing) const
{
    long time = TransitionTime;
    if (thing.IsAffectedByBulletTime()) {
        CBulletTimeManager& bulletTime = CMainGameComponent::Get()->GetWorld().GetBulletTimeManager();
        if (bulletTime.IsBulletTimeActive())
            return (long)(bulletTime.GetBulletTimeSlowdownMultiplier() * time);
    }
    return time;
}
