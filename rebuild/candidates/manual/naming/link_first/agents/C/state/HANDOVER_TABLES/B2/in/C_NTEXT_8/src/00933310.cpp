// CAIStateGroup_MinionGuardReactToBribe::IsRunnable() -- with the guard's bribe component: react at once to a pending bribe (latch the live hero, no bribe received), else react while a bribe offered within the last 4 seconds is newer than 7 seconds after the last reaction (bribe received)
// Leaf: ?IsRunnable@CAIStateGroup_MinionGuardReactToBribe@@UAE_NXZ
// Identity (P4A_E3C): self ?IsRunnable@CAIStateGroup_MinionGuardReactToBribe@@UAE_NXZ, slot 11 of CAIStateGroup_MinionGuardReactToBribe's
//   vftable 0x0128B26C, in the Ego_r.pdb and FableWin.pdb name sets; declared by engine/CAIStateGroup_MinionGuardReactToBribe.h
//   FABLE_RETAIL_GUARD_REACT_TO_BRIBE_PASS27 (as the CTCGuard rows use it). Was the row-local
//   ?IsRunnable@CAIStateGroupMinionGuardReactToBribeMethods@@QAE_NXZ. Callee 0x008FCF90 is the base's protected
//   ?GetPlayerManager@CAIStateGroupBase@@IBEAAVCPlayerManager@@XZ (Ego_r.pdb; engine/CAIStateGroupBase.h, _AIACTIONS + _SPEECH; the table
//   already binds it at 0x008FCF90 from 0x009162F0), was the Methods stand-in ?GetPPlayerManager@CAIStateGroupMinionGuardReactToBribeMethods@@.
// Naming wave 18: the global stand-in FramesPerSecond (0x01375550) is the protected static long CMainGameComponent::ConstantFPS, read through the
//   inline static accessor GetConstantFPS() as retail code outside the class does (name-only: the bytes are unchanged).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00933310, length 352 bytes (+ int3 padding).
// Callees: CVectorMap::LowerBound @ 0x0040F020 (inlined GetInterface 0xb4, bit 20 of +0x34), CAIStateGroupBase::
//          GetPPlayerManager @ 0x008FCF90, CPlayerManager::GetMainPlayer @ 0x00449970, CPlayer::GetPControlledCreature @ 0x00487DC0,
//          CBaseIntelligentPointer ctor/SetPItem/GetPItem/dtor (temporary vtable 0x01231C4C), CWorld::GetFrame
//          @ 0x0049D870, IS_THING_ALIVE<CIntelligentPointer<...>> @ 0x0048C740 (__fastcall, out of line at the second test).
// Globals: CMainGameComponent::GetConstantFPS() @ 0x01375550.
// Shape: `HasTC` (dword test against memory) then the out-param pick; the visible LowerBound lets the PHero
//          temporaries overlay the dead key slot (8-byte frame); PHero is assigned through a frame temporary with
//          the named-item operator= (the member address is formed after the temporary's GetPItem); the first
//          IS_THING_ALIVE is inline, the second the out-of-line template.
// Layout: engine/CAIStateGroup_MinionGuardReactToBribe.h (PHero +0x14, FrameLastReactedToReceiveing +0x1c,
//          HasRecievedBribe +0x20); engine/CTCGuard.h: BribePool +0x10, FrameLastBribeAdded +0x40.
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COMPARE_NULL_INT
#define FABLE_RETAIL_PLAYER
#define FABLE_RETAIL_CPLAYERMANAGER
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#define FABLE_RETAIL_GUARD_REACT_TO_BRIBE_PASS27
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CTHINGPLAYERCREATURE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_DEREFERENCE
#define FABLE_RETAIL_CINTELLIGENTPOINTER_CONVERT_MUTABLE
#define FABLE_RETAIL_CINTELLIGENTPOINTER_GET_ORIGINAL_CHAIN
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUPBASE_GETCREATURE
#define FABLE_RETAIL_CAISTATEGROUPBASE_AIACTIONS
#define FABLE_RETAIL_CAISTATEGROUPBASE_SPEECH
#define FABLE_RETAIL_CAIBRAIN_GETCREATURE
#include "engine/CIntelligentPointer.h"
#include "engine/CThingAICreature.h"
#include "engine/CThingPlayerCreature.h"
#include "engine/CAIStateGroup_MinionGuardReactToBribe.h"
#include "engine/CAIBrain.h"
#include "engine/CTCGuard.h"
#include "engine/CTCVillageMember.h"
#include "engine/CMainGameComponent.h"
#include "engine/CWorld.h"
#include "engine/EAIAction.h"
#include "engine/ThingAlive.h"
#include "engine/CPlayer.h"
#include "engine/CPlayerManager.h"

bool CAIStateGroup_MinionGuardReactToBribe::IsRunnable()
{
    CTCGuard* guard;
    if (GetCreature().GetTC(TCI_GUARD, &guard)) {
        if (guard->GetBribePool() < 0) {
            PHero = CIntelligentPointer<CThingPlayerCreature>(GetPlayerManager().GetMainPlayer().GetPControlledCreature());
            if (IS_THING_ALIVE(PHero)) {
                HasRecievedBribe = false;
                return true;
            }
        }
        long deadline = guard->GetFrameLastBribeAdded() + CMainGameComponent::GetConstantFPS() * 4;
        long earliest = CMainGameComponent::GetConstantFPS() * 7 + FrameLastReactedToReceiveing;
        if (CWorld::GetFrame() < deadline && deadline > earliest) {
            PHero = CIntelligentPointer<CThingPlayerCreature>(GetPlayerManager().GetMainPlayer().GetPControlledCreature());
            if (IS_THING_ALIVE(PHero)) {
                HasRecievedBribe = true;
                return true;
            }
        }
    }
    return false;
}
