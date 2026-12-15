// IsThingInRangeOfPound(const CThing& creature, const CThing& target) -- the snow troll's ground-pound range test: true when the target's predicted position is within DistancePoundGroundRange (6.0 without a snow-troll def) of the creature in XY
// Leaf: ?IsThingInRangeOfPound@?A0x
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) @ 0x00961B90, 177 bytes (+ int3 padding to 192), plain `ret`. Anonymous-namespace
//   __fastcall (Ego_r.pdb ?IsThingInRangeOfPound@?A0x9e6dcc01@@YI_NABVCThing@@0@Z): creature in ecx, target in edx.
// Callees: CDefClassBase::GetSubDef<CSnowTrollDef> @ 0x008C7A70, the def class's and the def's virtual slot 1 (count
//   release), GetPredictedTargetPosForThing @ 0x00961AB0 (same anonymous namespace; not inlined), CThing::GetPos
//   @ 0x004C73D0.
// Shape: the range is a float local preset to 6.0f (`mov [esp+10h],40C00000h`) and overwritten from the def with an
//   integer move; the predicted position is a NAMED C3DVector local passed by hidden pointer (`lea ecx,[esp+1Ch]`);
//   `dx*dx + dy*dy < range*range` is `fcompp ; test ah,41h`, the bool kept in bl across the def release.
//   GetPredictedTargetPosForThing is only declared here so the call stays out of line, and a `_Use` caller keeps this
//   internal function emitted.
// Layout: Ego_r.pdb CSnowTrollDef::DistancePoundGroundRange +0x30; CThing counted def class +0x70.
// Label: catalog name confirmed (its callers are CAIStateGroup_IceTrollPoundGroundAttack::IsStillRunnable 0x00961C50
//   and ::IsRunnable 0x00961E80).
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

class CTCPhysicsBase;
class CThing { public:
    unsigned char _pad0[0x60];
    CTCPhysicsBase* m_pPhysics;                 // +0x60
    unsigned char _pad64[0x0c];
    CDefPointer<const CThingBaseDef> PBaseDef;  // +0x70
    CDefPointer<const CThingBaseDef> GetPBaseDef() const { return PBaseDef; }
    const C3DVector& GetPos() const;       // 0x004C73D0
};

namespace {
C3DVector __fastcall GetPredictedTargetPosForThing(const CThing& creature, const CThing& target);   // 0x00961AB0
bool __fastcall IsThingInRangeOfPound(const CThing& creature, const CThing& target);
}
// Keeps the internal function emitted (VC7.1 discards an unreferenced one).
bool __fastcall IsThingInRangeOfPound_Use(const CThing& creature, const CThing& target)
{
    return IsThingInRangeOfPound(creature, target);
}
namespace {
bool __fastcall IsThingInRangeOfPound(const CThing& creature, const CThing& target)
{
    float range = 6.0f;
    CDefPointer<const CSnowTrollDef> def;
    if (creature.GetPBaseDef()->GetSubDef(&def))
        range = def->DistancePoundGroundRange;
    C3DVector predicted = GetPredictedTargetPosForThing(creature, target);
    const C3DVector& me = creature.GetPos();
    float dx = me.X - predicted.X;
    float dy = me.Y - predicted.Y;
    return dx * dx + dy * dy < range * range;
}
}