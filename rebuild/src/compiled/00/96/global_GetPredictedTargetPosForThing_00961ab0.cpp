// GetPredictedTargetPosForThing(const CThing& creature, const CThing& target) -- the snow troll's icicle-attack aim point: the target's position extrapolated along its last-frame movement by the creature's SecondsIcicleAttackTargetPositionPredictionTime (2.0 without a snow-troll def)
// Leaf: ?GetPredictedTargetPosForThing@?A0x
// Plan phase 4 (2026-11-05), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) @ 0x00961AB0, 221 bytes (+ int3 padding to 224), `ret 4`. Anonymous-namespace
//   __fastcall (Ego_r.pdb ?GetPredictedTargetPosForThing@?A0x9e6dcc01@@YI?AVC3DVector@@ABVCThing@@0@Z): the C3DVector
//   result by hidden pointer in ecx, creature in edx, target on the stack.
// Callees: CDefClassBase::GetSubDef<CSnowTrollDef> @ 0x008C7A70, the def class's and the def's virtual slot 1 (the
//   count release when a reference count reaches zero).
// Shape: the time is a float local preset to 2.0f and overwritten from the def when GetSubDef succeeds (`fld [ecx+2Ch]`
//   / `fld [esp+10h]`); the creature's counted def class (+0x70) is a by-value temporary released right after the call
//   and the def pointer is released at the end. The prediction is `position += velocity * time; return position;`
//   with velocity = position - OldPosition: the `+=` form reuses the position local for the result (its Z is stored
//   back to the position slot), where `return position + velocity * time` gives the sum its own slot. GetSubDef is
//   a same-TU auto_inline(off) stand-in (the accepted 0x00961FB0 idiom) so the def stays in a register. A `_Use`
//   caller sits before the definition so VC7.1 emits the internal function.
// Layout: Ego_r.pdb CSnowTrollDef::SecondsIcicleAttackTargetPositionPredictionTime +0x2c; CTCPhysicsBase Position +0x0c,
//   OldPosition +0x18; CThing physics component +0x60 and counted def class +0x70 (as the landed CThing models).
// Label: catalog name confirmed (Ego_r.pdb anonymous-namespace function of the ice-troll AI TU).
// Build: the lane defaults (/O2 /Oy /W3), no pragma.
// Name fix (PLAN3 S2_SUBDEF): the callee 0x008C7A70 is Ego_r.pdb / FableWin.pdb ??$GetSubDef@VCSnowTrollDef@@@CDefClassBase@@QBE_NPAV?$CDefPointer@$$CBVCSnowTrollDef@@@@@Z
//   (was the row-local ?GetSubDef@CDefClassBase@@QBE_NPAUCDefPointerSnowTroll@@@Z with a same-TU stand-in body). The def side moves onto the shared headers with the witness
//   0x008D7630 / 0x00961CA0's opt-ins: engine/CSnowTrollDef.h (FABLE_RETAIL_CSNOWTROLLDEF), engine/CDefPointer.h and the visible out-of-line body (FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_NOINLINE), which keeps the def in a
//   register as the stand-in did. Its pick-any COMDAT is object-identical to the home 0x008C7A70's and the witness's. The rest of the landed
//   model is unchanged, except the +0x70 word, now typed as the shared def pointer (the stand-in notes above describe the HEAD text).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CSNOWTROLLDEF
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_NOINLINE
#include "rebuild_abi.h"
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/CDefPointer.h"
#include "engine/CThingBaseDef.h"
#include "engine/CDefClassBase_GetSubDef.h"
#include "engine/CSnowTrollDef.h"

class CTCPhysicsBase { public:
    unsigned char _pad00[0x0c];
    C3DVector Position;                         // +0x0c
    C3DVector OldPosition;                      // +0x18
};
class CThing { public:
    unsigned char _pad0[0x60];
    CTCPhysicsBase* m_pPhysics;                 // +0x60
    unsigned char _pad64[0x0c];
    CDefPointer<const CThingBaseDef> PBaseDef;  // +0x70
    CTCPhysicsBase* GetPhysics() const { return m_pPhysics; }
    CDefPointer<const CThingBaseDef> GetPBaseDef() const { return PBaseDef; }
};

namespace {
C3DVector __fastcall GetPredictedTargetPosForThing(const CThing& creature, const CThing& target);
}
// Keeps the internal function emitted (VC7.1 discards an unreferenced one); declared before the definition so the
// call is not inlined.
C3DVector __fastcall GetPredictedTargetPosForThing_Use(const CThing& creature, const CThing& target)
{
    return GetPredictedTargetPosForThing(creature, target);
}
namespace {
C3DVector __fastcall GetPredictedTargetPosForThing(const CThing& creature, const CThing& target)
{
    float predictionTime = 2.0f;
    CDefPointer<const CSnowTrollDef> def;
    if (creature.GetPBaseDef()->GetSubDef(&def))
        predictionTime = def->SecondsIcicleAttackTargetPositionPredictionTime;
    C3DVector position = target.GetPhysics()->Position;
    C3DVector velocity = position - target.GetPhysics()->OldPosition;
    position += velocity * predictionTime;
    return position;
}
}