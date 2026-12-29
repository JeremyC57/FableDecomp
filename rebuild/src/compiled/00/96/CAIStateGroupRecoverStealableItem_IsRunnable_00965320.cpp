// CAIStateGroup_RecoverStealableItem::IsRunnable() -- when the creature may recover items, reset the state, find a target point and a stealable item outside its range; runnable when both are alive.
// Leaf: ?IsRunnable@CAIStateGroup_RecoverStealableItem@@UAE_NXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00965320, length 498 bytes (+ int3 padding). Vtable slot 11.
// Callees: CVectorMap::LowerBound const @ 0x004365B0 (inlined PeekTC: 0xaa = bit 10 of +0x34 on the creature, 0xb2
// = bit 18 of +0x34 on the target point; both miss paths read the never-written key slot), CBaseIntelligentPointer
// ctor/SetPItem/GetPItem/dtor @ 0x00A01B10/0x00A01B90/0x00A01B50/0x00A01C10 (CIntelligentPointer<CThing> vtable 0x01238C6C,
// CIntelligentPointer<const CThing> vtable 0x01237F1C), FindPTargetPoint @ 0x009652C0,
// FindPStealableItemOutsideTargetPointRange(const C3DVector&, float) @ 0x00965210, CThing::GetPos @ 0x004C73D0.
// Shape: one nested `if` chain with a single `return false` (retail pushes edi before the first test; the early exits share the `xor al,al` epilogue);
// the final `&&` returns through the full register (`mov eax,1` / `xor eax,eax`).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COMPARE_NULL_INT
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUPBASE_GETCREATURE
#define FABLE_RETAIL_CAIBRAIN_GETCREATURE
#define FABLE_RETAIL_CAISTATEGROUP_RECOVERSTEALABLEITEM
#define FABLE_RETAIL_CAISTATEGROUP_RECOVERSTEALABLEITEM_VIRTUALS
#define FABLE_RETAIL_CAISTATEGROUP_RECOVERSTEALABLEITEM_FINDPSTEALABLEITEM
#define FABLE_RETAIL_CAISTATEGROUP_RECOVERSTEALABLEITEM_FINDPTARGETPOINT
#include "fable_string.h"
#include "engine/fable_ai_action_enums.h"
#include "engine/C3DVector.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CThingAICreature.h"
#include "engine/CTCAIScratchpad.h"
#include "engine/CTCStealableItemLocation.h"
#include "engine/CAIStateGroupBase.h"
#include "engine/CAIBrain.h"
#include "engine/CAIStateGroup_RecoverStealableItem.h"
#include "engine/ThingAlive.h"

bool CAIStateGroup_RecoverStealableItem::IsRunnable()
{
    if (!NeedsCleanup) {
        const CTCAIScratchpad* scratchpad;
        GetCreature().PeekTC(TCI_AI_SCRATCHPAD, &scratchpad);
        if (scratchpad->RecoverStealableItems) {
            ActionPointIndex = -1;
            GotActionPoint = false;
            ReachedDestination = false;
            PickUpActionID = -1;
            PStealableItem = 0;
            PTargetPoint = FindPTargetPoint();
            if (IS_THING_ALIVE(PTargetPoint)) {
                const CTCStealableItemLocation* location;
                PTargetPoint->PeekTC(TCI_STEALABLE_ITEM_LOCATION, &location);
                PStealableItem = FindPStealableItemOutsideTargetPointRange(PTargetPoint->GetPos(), location->RadiusToBeWithin);
            }
            return IS_THING_ALIVE(PStealableItem) && IS_THING_ALIVE(PTargetPoint);
        }
    }
    return false;
}
