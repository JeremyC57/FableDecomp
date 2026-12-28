// CAIStateGroup_GoToBed::Update() -- find a free bed (own, then bandit); yawn first if the creature has the anim, walk (run when a human is more than 15 units away) to the bed position, look along the bed's forward axis and mark the creature ready to sleep (CTCSleep 0xd4); always terminates
// Plan phase 4 (2026-11-05), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12). Also: local Magnitude respelled GetMagnitude (the header / FableWin.pdb method, same computation).
// Plan phase 3 (2026-11-04), CVectorMap wave: the local CVectorMap / CKeyPairCompareLess / CArray / STLport stand-ins replaced by the shared engine/CVectorMap.h (Ego_r: CVectorMap<K,V,CompareType> derives CArray<pair<K,V> >, Compare +0x0C, Dirty +0x0D); map ends read through the inherited end(). Also: re-padded by-value maps +8.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0092D7C0, length 604 bytes (+ int3 padding), plain `ret`.
// Callees: FindFreeBed(bool) @ 0x0092D1F0, FindFreeBanditBed @ 0x0092C8A0, CCharString(const char*, long) @ 0x0099EBF0 /
// ~CCharString @ 0x0099EAE0 ("STANDARD_YAWN"), CThingCreatureBase::HasAnim @ 0x00662C70 (CAnimFilterAnyGroup 0x0127261C /
// CAnimFilterBase 0x0122FFCC), CCreatureAction_PlayAnimation @ 0x008424F0 / ~CCreatureActionBase @ 0x00693EF0,
// AIAction_PerformAction @ 0x0097D8B0, CThingCreatureBase::GetCreatureType @ 0x00662000, CThing::PeekPos @ 0x004C73D0,
// AIAction_MoveToPos @ 0x0097EC00, CBaseIntelligentPointer::GetPItem @ 0x00A01B50, CThingCreatureBase::PeekPos
// @ 0x006A4D00, AIAction_LookAtPos @ 0x0097D580, CVectorMap::LowerBound @ 0x0040F020, Terminate @ 0x008FCF40.
// Shape: the yawn is `failed = HasAnim(...) && PerformAction(&PlayAnimation(...)) != 2` with conditional temporaries
// (ebx flag mask 3 / 0xF); the name goes through an inline (name, filter) wrapper (landed 0x00970610).
// Layout: Ego_r.pdb CAIStateGroup_GoToBed PBed +0x14, BedPos +0x3c, Rhset +0x48 (Up, Forward +0x54); CTCSleep
// IsReadyToSleep +0x0c.
// Name fix (agentNF5 2026-11-10): CAIStateGroupBase::AIAction_LookAtPos 0x0097D580 is protected, EAIActionReturn(EAIActionRepeat, C3DVector, long, float) (?AIAction_LookAtPos@CAIStateGroupBase@@IAE?AW4EAIActionReturn@@W4EAIActionRepeat@@VC3DVector@@JM@Z, Ego_r.pdb / FableWin.pdb).
// Name fix (agentNF5 2026-11-10): CAIStateGroupBase::AIAction_MoveToPos 0x0097EC00 is protected, EAIActionReturn(EAIActionRepeat, C3DVector, bool&, EMovementType, bool, bool, const CThing*, bool, float) (Ego_r.pdb / FableWin.pdb).
// Second check (NF542-2): the Ego_r twin 0x00950B40 calls FindFreeBed, FindFreeBanditBed, the yawn CCharString / HasAnim / PlayAnimation / AIAction_PerformAction / destructors, GetCreatureType, GetPos, AIAction_MoveToPos, GetPItem x2, PeekPos, AIAction_LookAtPos, LowerBound, Terminate (`ret`), as retail; slot 13 (ret 8) of vftable 0x0128B104 is agree_pdb.
// Leaf: ?Update@CAIStateGroup_GoToBed@@UAEXXZ
// Name fix (NF98, round 8, q11293): 0x00662000 is CThingCreatureBase::GetCreatureType() const returning ECreatureType (Ego_r.pdb 0x0053CE50 /
//   FableWin.pdb 0x01D9A450 ?GetCreatureType@CThingCreatureBase@@QBE?AW4ECreatureType@@XZ; engine/CThingCreatureBase.h CREATURETYPE), was a long-returning GetCreatureType:
//   the in-place declaration respell of the landed sibling 0x00914AA0 (NF93), with engine/ECreatureType.h.
// NF561 (2026-11-30, NF554-1 slot-named row, slot 12 of vftable 0x0128B104): onto engine/CAIStateGroup_GoToBed.h (FABLE_RETAIL_CAISTATEGROUP_GOTOBED
//   declares the public virtual Update, the protected FindFreeBed / FindFreeBanditBed and the Ego_r members PBed +0x14, BedPos +0x3C, Rhset +0x48)
//   with the macro set of the landed MinionSleep rows (0x0092DA20); Ego_r.pdb / FableWin.pdb ?Update@CAIStateGroup_GoToBed@@UAEXXZ. The
//   PlayAnimation constructor binds its tabled PDB spelling (AAVCThingCreatureBase, from 0x00842DB0). Was the row-local public non-virtual
//   ?Update@CAIStateGroup_GoToBed@@QAEXXZ.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COMPARE_NULL_INT
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGCREATUREBASE_ANIMATION
#define FABLE_RETAIL_CTHINGCREATUREBASE_ANIMFILTER
#define FABLE_RETAIL_CTHINGCREATUREBASE_CREATURETYPE
#define FABLE_RETAIL_CTHINGCREATUREBASE_BEDSLEEP
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUPBASE_GETCREATURE
#define FABLE_RETAIL_CAISTATEGROUPBASE_PERFORMACTIONONCE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEALACTIONS
#define FABLE_RETAIL_CAIBRAIN_GETCREATURE
#define FABLE_RETAIL_CAISTATEGROUP_GOTOBED
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CCREATUREACTION_PLAYANIMATION
#define FABLE_RETAIL_CCREATUREACTION_PLAYANIMATION_IMPLICIT_DTOR
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CRIGHTHANDEDSET
#define FABLE_RETAIL_CTCSLEEP
#define FABLE_RETAIL_CTCSLEEP_SETREADY   // header-lane opt-in (FOLLOWUPS): engine/CTCSleep.h SetIsReadyToSleep
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_CANIMFILTERBASE_SIZE_PASS27   // 0x0041CCE4 as in Fable.exe
#include "engine/ECreatureType.h"
#include "engine/EAIAction.h"
#include "engine/EMovementType.h"
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/CRightHandedSet.h"
#include "engine/CThing.h"
#include "engine/CTCBase.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CAIStateGroupBase.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CThingAICreature.h"
#include "engine/CAIBrain.h"
#include "engine/CCreatureActionBase.h"
#include "engine/CSoundPair.h"
#include "engine/CCreatureAction_PlayAnimation.h"
#include "engine/CAnimFilterAnyGroup.h"
#include "engine/CTCSleep.h"
#include "engine/ThingAlive.h"
#include "engine/CAIStateGroup_GoToBed.h"

void CAIStateGroup_GoToBed::Update()
{
    if (FindFreeBed(false) || FindFreeBanditBed()) {
        bool arrived;
        bool failed = GetCreature().HasAnim("STANDARD_YAWN", CAnimFilterAnyGroup())
            && AIAction_PerformAction(CCreatureAction_PlayAnimation(GetCreature(), "STANDARD_YAWN", CSoundPair(),
                   false, true, false, 0, 0)) != 2;
        if (!failed) {
            long movement = 3;
            if (GetCreature().GetCreatureType() == 1 && (BedPos - GetCreature().GetPos()).GetMagnitude() > 15.0f)
                movement = 5;
            arrived = false;
            long result;
            do {
                result = AIAction_MoveToPos((EAIActionRepeat)(2), BedPos, arrived, (EMovementType)(movement), true, true, 0, true, 0.0f);
            } while (result == 4);
            CTCSleep* sleep;
            if (result == 2 && IS_THING_ALIVE(PBed)
                && AIAction_LookAtPos((EAIActionRepeat)(1), GetCreature().PeekPos() + Rhset.GetForward(), 0x11, 0.01f) == 2
                && GetCreature().GetTC(&sleep))
                sleep->SetIsReadyToSleep();
        }
    }
    Terminate();
}
