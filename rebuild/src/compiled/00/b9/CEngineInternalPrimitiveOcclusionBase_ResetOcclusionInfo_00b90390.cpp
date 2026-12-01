// Leaf: ?ResetOcclusionInfo@CEngineInternalPrimitiveOcclusionBase@@UAEXW4EEngineOcclusionLayer@@@Z
// CEngineInternalPrimitiveOcclusionBase::ResetOcclusionInfo(EEngineOcclusionLayer layer) -- drops the occlusion info counted pointer of `layer` (OcclusionInfo[layer] at +0x48, two layers); a layer of -1 is ignored
// NF560 (2026-11-30, NF554-1 slot-named row; NF557 B2's recipe): onto engine/CEngineInternalPrimitiveOcclusionBase.h (FABLE_RETAIL_CENGINEINTERNALPRIMITIVEOCCLUSIONBASE
//   + _RESETOCCLUSIONINFO: the class's own virtual, vtable 0x012A3ED4 slot 28) with OcclusionInfo the typed CIVCountedPointer<CEnginePrimitiveOcclusionInfo>[2] and the
//   PDB enum engine/EEngineOcclusionLayer.h; Ego_r.pdb / FableWin.pdb ?ResetOcclusionInfo@CEngineInternalPrimitiveOcclusionBase@@UAEXW4EEngineOcclusionLayer@@@Z, retail
//   `ret 4`. Was the row-local non-virtual ?ResetOcclusionInfo@CEngineInternalPrimitiveOcclusionBase@@QAEXJ@Z.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00B90390, length 52 bytes (64 with padding).
// Callees: CIVCountedPointeeBase virtual slot 1 (Delete, +4) when the released count reaches zero. Shape: the inlined Reset(0):
// the release through a local copy of the pointee (`dec [ecx+4] ; jne ; call [eax+4]`) with its own zero store inside the null test, then the unconditional
// zero store of the assignment. The element address is `[esi+edi*4+48h]`.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEBASE_ATTACHED
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_CONVERT
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEOCCLUSIONBASE
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEOCCLUSIONBASE_RESETOCCLUSIONINFO
#include "engine/CEngineInternalPrimitiveOcclusionBase.h"
void CEngineInternalPrimitiveOcclusionBase::ResetOcclusionInfo(EEngineOcclusionLayer layer)
{
    if (layer != OCCLUSION_LAYER_NONE)
        OcclusionInfo[layer].Reset(0);
}
