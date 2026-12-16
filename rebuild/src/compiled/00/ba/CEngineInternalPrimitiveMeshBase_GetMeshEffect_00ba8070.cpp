// CEngineInternalPrimitiveMeshBase::GetMeshEffect(CIVCountedPointer<CEngineMeshEffect>& mesh_effect) const -- hands out the mesh effect counted pointer
//   (MeshEffect +0x68) through the counted assignment; always true
// Leaf: ?GetMeshEffect@CEngineInternalPrimitiveMeshBase@@UBE_NAAV?$CIVCountedPointer@VCEngineMeshEffect@@@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00BA8070, length 54 bytes.
// Shape: the inlined CIVCountedPointer::operator= compares the two pointees first (`cmp ecx,[esi+68h] ; je`), releases the caller's old pointee
//   (`dec [ecx+4] ; jne ; call [eax+4]`, then the zero store), then stores the new pointee and tests it before `inc [eax+4]`; `mov al,1` is the bool.
// Identity: CEngineInternalPrimitiveBase declares the virtual (engine/CEngineInternalPrimitiveBase.h); the spelling
//   ?GetMeshEffect@CEngineInternalPrimitiveMeshBase@@UBE_NAAV?$CIVCountedPointer@VCEngineMeshEffect@@@@@Z is in the FableWin.pdb name set, and retail RTTI
//   places 0x00BA8070 in the GetMeshEffect slot of the mesh primitives' vftables (rebuild/manifest/rtti-vtables-full.tsv).
// Naming kit P4A_MIX1 (PLAN4 E3): was ?GetMeshEffect@CEngineInternalPrimitiveMeshBase@@QAE_NAAUCIVCountedPointer@@@Z on a row-local
//   CIVCountedPointeeBase / CIVCountedPointer / mesh-base model; the class models are now engine/CEngineInternalPrimitiveMeshBase.h (preamble of the
//   landed GetTransformFrameEnd 0x00BA7FD0, plus its GETMESHEFFECT declaration opt-in) and engine/CIVCountedPointer.h (the counted copy and assignment
//   opt-ins, FableWin.pdb ??4?$CIVCountedPointer@..@@QAEAAV0@ABV0@@Z, inline in retail).
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_ASSIGN
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_CONVERT
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEOCCLUSIONBASE
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEBASE_ATTACHED
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEMESHBASE_GETMESHEFFECT
#include "engine/CEngineInternalPrimitiveMeshBase.h"

bool CEngineInternalPrimitiveMeshBase::GetMeshEffect(CIVCountedPointer<CEngineMeshEffect>& mesh_effect) const
{
    mesh_effect = MeshEffect;
    return true;
}
