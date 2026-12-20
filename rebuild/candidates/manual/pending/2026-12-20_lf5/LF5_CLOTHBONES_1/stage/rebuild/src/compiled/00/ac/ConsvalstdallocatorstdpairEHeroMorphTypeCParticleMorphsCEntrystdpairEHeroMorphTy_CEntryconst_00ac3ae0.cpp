// void C3DClothPrimitive::GetUsedBones(CArray<bool>&) const -- marks the bones the cloth's particle program uses (forwards to CParticleProgram::GetUsedBones)
// Leaf: ?GetUsedBones@C3DClothPrimitive@@QBEXAAV?$CArray@_N@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00AC3AE0, `mov ecx,[ecx+4] ; jmp 0x00AE15D0` (the ParticleProgram's object, then CParticleProgram::GetUsedBones, landed).
// Name evidence: Ego_r.pdb 0x00C4B600 + FableWin.pdb 0x03496120 ?GetUsedBones@C3DClothPrimitive@@QBEXAAV?$CArray@_N@@@Z; Ego_r donor order
//   GetUsedBones 0x00C4B600 / RemapBoneIndices 0x00C4B610 / SaveBinary 0x00C4B620 / ~C3DClothPrimitive 0x00C4B6A0 = retail 0x00AC3AE0 / 0x00AC3AF0
//   (landed, P2) / 0x00AC3B00 (P3) / 0x00AC3B80 (P2), the same gaps; the callee is the same-named CParticleProgram method. Was the shared stand-in
//   ?Run@T@@QAEXXZ (local T / Sub models: group-1 collision). Form and include set: the landed sibling forwarder 0x00AC3AF0 C3DClothPrimitive::RemapBoneIndices.
#define FABLE_RETAIL_CPARTICLEPROGRAM
#define FABLE_RETAIL_CPARTICLEPROGRAM_GETUSEDBONES_PUBLIC
#define FABLE_RETAIL_C3DCLOTHPRIMITIVE_GETUSEDBONES
#include "engine/CParticleProgram.h"
#include "engine/C3DClothPrimitive.h"

void C3DClothPrimitive::GetUsedBones(CArray<bool>& used) const
{
    ParticleProgram->GetUsedBones(used);
}
