// CAIStateGroup_HoverMovementBase::AIAction_MoveToPosAndFacePos(EAIActionRepeat, const C3DVector&, const C3DVector&, bool&, EMovementType)
// Leaf: ?AIAction_MoveToPosAndFacePos@CAIStateGroup_HoverMovementBase@@MAE?AW4EAIActionReturn@@W4EAIActionRepeat@@ABVC3DVector@@1AA_NW4EMovementType@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0091D7F0, length 36 bytes.
// Callee: CAIStateGroup_HoverMovementBase::AIAction_MoveToPosProximityAndFacePos(EAIActionRepeat, C3DVector*, float,
// C3DVector*, bool*, EMovementType) @ 0x0091D510 (manifest prototype).
//
// Shape: a forwarder that inserts a 0.0f proximity (`push 0`) as the third argument and passes `this` and the
// five stack arguments through; the callee pops six arguments, so it cannot be tail-jumped (`call ; ret 14h`),
// and the result rides through in eax. The stack arguments are read into eax/edx alternately as they are pushed.
// Name fix (agentNF36 2026-11-16): the callee 0x0091D510 is spelled as both PDB name sets do,
// ?AIAction_MoveToPosProximityAndFacePos@CAIStateGroup_HoverMovementBase@@IAE?AW4EAIActionReturn@@W4EAIActionRepeat@@ABVC3DVector@@M1AA_NW4EMovementType@@@Z
// (protected; const C3DVector& positions, bool& arrived, real enums).
// NF565 (2026-12-01, NF554 slot-named row, slot 22 of vftable 0x0128A1DC): onto engine/CAIStateGroup_HoverMovementBase.h (MOVETOPOSANDFACEPOS), the PDB member ?AIAction_MoveToPosAndFacePos@CAIStateGroup_HoverMovementBase@@MAE?AW4EAIActionReturn@@W4EAIActionRepeat@@ABVC3DVector@@1AA_NW4EMovementType@@@Z
//   (Ego_r.pdb + FableWin.pdb vftable twins name it at slot 22); NF563-2: retail slots 21 (last slot) agree_pdb (evidence/identity/slots_pool.txt).
//   Was the row-local model's stand-in self ?AIAction_MoveToPosAndFacePos@CAIStateGroup_HoverMovementBase@@QAEJJPAVC3DVector@@0PA_NJ@Z.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CTHINGBASEDEF
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUP_ENEMYCREATUREBASE
#define FABLE_RETAIL_CAISTATEGROUP_HOVERMOVEMENTBASE_ATTACK_PASS23
#define FABLE_RETAIL_CAISTATEGROUP_HOVERMOVEMENTBASE_MOVETOPOSANDFACEPOS
#include "engine/fable_ai_action_enums.h"
#include "engine/C3DVector.h"
#include "engine/CThingAICreature.h"
#include "engine/CAIStateGroupBase.h"
#include "engine/CAIStateGroup_HoverMovementBase.h"

EAIActionReturn CAIStateGroup_HoverMovementBase::AIAction_MoveToPosAndFacePos(EAIActionRepeat repeat, const C3DVector& pos,
                                                                             const C3DVector& facePos, bool& reached,
                                                                             EMovementType movement)
{
    return AIAction_MoveToPosProximityAndFacePos(repeat, pos, 0.0f, facePos, reached, movement);
}
