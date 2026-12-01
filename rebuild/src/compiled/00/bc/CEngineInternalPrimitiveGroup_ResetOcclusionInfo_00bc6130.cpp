// Leaf: ?ResetOcclusionInfo@CEngineInternalPrimitiveGroup@@UAEXW4EEngineOcclusionLayer@@@Z
// CEngineInternalPrimitiveGroup::ResetOcclusionInfo(EEngineOcclusionLayer layer) -- for a real layer: the occlusion base's reset, then every live child's occlusion primitive (virtual slot 27) is reset (virtual slot 28)
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00BC6130, length 70 bytes.
// Callees: CEngineInternalPrimitiveOcclusionBase::ResetOcclusionInfo(EEngineOcclusionLayer) @ 0x00B90390 (the base, a direct call on `this`), virtual slots 27 and 28
// of the children. Shape: `cmp ebx,-1 ; je` is the "no layer" exit, the layer stays in ebx for the pushes, the end pointer is re-read after each child.
// HP33 (2026-12-01, F560-10): onto engine/CEngineInternalPrimitiveGroup.h (FABLE_RETAIL_CENGINEINTERNALPRIMITIVEGROUP + HP33's _RESETOCCLUSIONINFO
//   opt-in: Ego_r.pdb / FableWin.pdb ?ResetOcclusionInfo@CEngineInternalPrimitiveGroup@@UAEXW4EEngineOcclusionLayer@@@Z) over
//   engine/CEngineInternalPrimitiveOcclusionBase.h (_RESETOCCLUSIONINFO), the 0x00BC62D0 / 0x00B90390 macro set. The base reset is the qualified
//   CEngineInternalPrimitiveOcclusionBase::ResetOcclusionInfo (0x00B90390's PDB self). Was the row-local group model with the stand-in callee
//   ?ResetOcclusionInfoBase@CEngineInternalPrimitiveGroup@@QAEXJ@Z and the self ?ResetOcclusionInfo@CEngineInternalPrimitiveGroup@@UAEXJ@Z.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEBASE_ATTACHED
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEOCCLUSIONBASE
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEOCCLUSIONBASE_RESETOCCLUSIONINFO
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEGROUP
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEGROUP_RESETOCCLUSIONINFO
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_CONVERT
#define FABLE_RETAIL_CARRAY
#include "engine/CEngineInternalPrimitiveGroup.h"
void CEngineInternalPrimitiveGroup::ResetOcclusionInfo(EEngineOcclusionLayer layer)
{
    if (layer == OCCLUSION_LAYER_NONE)
        return;
    CEngineInternalPrimitiveOcclusionBase::ResetOcclusionInfo(layer);
    for (CArray<CEnginePrimitiveHandle>::iterator it = Primitives.begin(); it != Primitives.end(); ++it) {
        if (!it->IsNull()) {
            CEngineInternalPrimitiveOcclusionBase* occlusion = static_cast<CEngineInternalPrimitiveBase&>(it->GetData()).GetAsOcclusionPrimitive();
            if (occlusion)
                occlusion->ResetOcclusionInfo(layer);
        }
    }
}
