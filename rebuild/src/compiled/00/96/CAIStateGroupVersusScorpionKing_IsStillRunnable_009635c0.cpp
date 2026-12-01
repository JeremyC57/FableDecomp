// CAIStateGroup_VersusScorpionKing::IsStillRunnable() -- base check, then "target not in creature mode 0x38"
// Leaf: ?IsStillRunnable@CAIStateGroup_VersusScorpionKing@@MAE_NXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009635C0, length 113 bytes (+ int3 padding).
// Callees: CAIStateGroup_VersusEnemyBase::IsStillRunnable @ 0x00962AF0 (PDB-mangled manifest name),
// CBaseIntelligentPointer::GetPItem @ 0x00A01B50, CVectorMap::LowerBound @ 0x0040F020 (inlined GetInterface,
// type 0x31 = bit 17 of the presence word at +0x24), CTCCreatureModeManager::IsModeActive(long) @ 0x0073A8A0.
//
// Shape: the base-class check returns its own al when false (`if (!Base::IsStillRunnable()) return false;`
// needs no `xor al,al`: VC reuses the tested byte). Then the target's mode manager comes from the out-parameter
// GetInterface whose result is not tested, so retail tail-duplicates `HasMode(0x38)` + the `neg ; sbb ; inc`
// negation (`return HasMode(0x38) ? false : true;` -- `!IsModeActive()` widens to `sbb eax,eax ; inc eax`) into
// the hit arm and the miss arm (which reads the unwritten frame slot).
// Plan phase 3 (2026-11-04), CVectorMap wave: the local CVectorMap / CKeyPairCompareLess / CArray / STLport stand-ins replaced by the shared engine/CVectorMap.h (Ego_r: CVectorMap<K,V,CompareType> derives CArray<pair<K,V> >, Compare +0x0C, Dirty +0x0D); map ends read through the inherited end(). Also: re-padded by-value maps +8.
// NF565 (2026-12-01, NF554 slot-named row, slot 14 of vftable 0x0128CBE4): onto engine/CAIStateGroup_VersusScorpionKing.h (FABLE_RETAIL_CAISTATEGROUP_VERSUSSCORPIONKING + FABLE_RETAIL_VERSUS_ENEMY_ACTIONS_PASS29), the PDB member ?IsStillRunnable@CAIStateGroup_VersusScorpionKing@@MAE_NXZ
//   (Ego_r.pdb + FableWin.pdb vftable twins name it at slot 14); NF563-2: retail slots 13 (last slot) agree_pdb (evidence/identity/slots_pool.txt).
//   Was the row-local model's stand-in self ?IsStillRunnable@CAIStateGroup_VersusScorpionKing@@QAE_NXZ.
//   Callee (R499-2, same unit): the base call now binds 0x00962AF0's self ?IsStillRunnable@CAIStateGroup_VersusEnemyBase@@MAE_NXZ (Ego_r +
//   FableWin, protected virtual; the header's PASS29 declaration), was the stand-in ?IsStillRunnable@CAIStateGroup_VersusEnemyBase_Methods@@QAE_NXZ.
//   The 0x00963A50 include recipe without FABLE_RETAIL_CTHING_HASTC_MATERIALISED (retail tests the presence bit in place, `test [eax+24h],20000h`).
#define FABLE_RETAIL_CTHING_ISDEAD_DIRECT
#define FABLE_RETAIL_C3DVECTOR_NORMALISE_SQUARE_HELPER
#define FABLE_RETAIL_MAZE_DEFENSIVE_MELEE_PASS27
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CVECTORMAP_INLINE_LOWERBOUND
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_DEREFERENCE
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COMPARE_NULL_INT
#define FABLE_RETAIL_CINTELLIGENTPOINTER_GET_ORIGINAL_CHAIN
#define FABLE_RETAIL_CINTELLIGENTPOINTER_CONVERT_MUTABLE
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUPBASE_GETCREATURE
#define FABLE_RETAIL_CAISTATEGROUPBASE_AIACTIONS
#define FABLE_RETAIL_CAISTATEGROUPBASE_PERFORMACTION
#define FABLE_RETAIL_CAISTATEGROUPBASE_MOVETOPOSPROXIMITY
#define FABLE_RETAIL_CAISTATEGROUPBASE_GOTOBED_WORLD
#define FABLE_RETAIL_CAIBRAIN_GETCREATURE
#define FABLE_RETAIL_CAIBRAIN_SETOUTPUT
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DVECTOR_MAGNITUDE2D
#define FABLE_RETAIL_C3DVECTOR_PACKED
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CTCCREATUREMODEMANAGER
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CCREATUREACTIONBASE_FULL_MEMBERS
#define FABLE_RETAIL_CCOMBATACTIONBASE_MELEE
#define FABLE_RETAIL_CCOMBATACTIONBASE_FRAMEUPDATE
#define FABLE_RETAIL_CCOMBATACTIONBASE_INITIALISE
#define FABLE_RETAIL_CCOMBATACTIONBASE_FINISHACTION
#define FABLE_RETAIL_CCOMBATACTIONBASE_ONANIMATIONLOADED
#define FABLE_RETAIL_CCOMBATACTIONBASE_MELEE_OWN_VIRTUALS
#define FABLE_RETAIL_CCOMBATACTIONBASE_SOUNDCTOR
#define FABLE_RETAIL_CCOMBATACTIONBASE_TARGETCTOR
#define FABLE_RETAIL_CBRAINOUTPUT_ONLY
#define FABLE_RETAIL_VERSUS_ENEMY_ACTIONS_PASS29
#define FABLE_RETAIL_CAISTATEGROUP_VERSUSENEMYBASE
#define FABLE_RETAIL_CAISTATEGROUP_VERSUSSCORPIONKING
#define FABLE_RETAIL_CCREATUREACTION_INTERRUPTABLEMIDATTACK_PROTOTYPE
#define FABLE_RETAIL_CTHING_GETTC_DONOR_NAMES_PASS23
#define FABLE_RETAIL_CVECTORMAP_ORIGINAL_FIND
#define FABLE_RETAIL_CTCCREATURENAVIGATION_NAVIGABLE
#define FABLE_RETAIL_CTCCREATURENAVIGATION
#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_CTCPHYSICSBASE_RADIUS_ACCESS
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEALACTIONS
#define FABLE_RETAIL_CBRAINOUTPUT_INLINE
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY
#define FABLE_RETAIL_CCOUNTEDPOINTER_RESET
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#define FABLE_RETAIL_CCLASS
#include "fable_string.h"
#include "engine/CThingAICreature.h"
#include "engine/CThingBaseDef.h"
#include "engine/C3DVector.h"
#include "engine/CDefPointer.h"
#include "engine/CWorld.h"
#include "engine/EAIAction.h"
#include "engine/EMovementType.h"
#include "engine/NCreatureMode.h"
#include "engine/CTCCreatureModeManager.h"
#include "engine/CTCPhysicsBase.h"
#include "engine/CTCCreatureNavigation.h"
#include "engine/CSoundPair.h"
#include "engine/CCreatureActionBase.h"
#include "engine/CCombatActionBase.h"
#include "engine/CCreatureAction_InterruptableMidAttack.h"
#include "engine/campfire_types.h"
#include "engine/CAIStateGroupBase.h"
#include "engine/CAIBrain.h"
#include "engine/GFRandom.h"
#include "engine/CAIStateGroup_VersusEnemyBase.h"
#include "engine/ThingAlive.h"
#include "engine/CAIStateGroup_VersusScorpionKing.h"

bool CAIStateGroup_VersusScorpionKing::IsStillRunnable()
{
    if (!CAIStateGroup_VersusEnemyBase::IsStillRunnable())
        return false;
    CTCCreatureModeManager* modes;
    PTargetThing->GetTC(&modes);
    return modes->IsModeActive(0x38) ? false : true;
}
