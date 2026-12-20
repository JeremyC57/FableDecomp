// CEnginePrimitiveRenderer::UpdateRepeatedZSprite(const CEnginePrimitiveHandle& handle, const CAddPrimitiveDesc& desc) -- hand a repeated z-sprite batch's new description to the repeated-z-sprite manager
// Leaf: ?UpdateRepeatedZSprite@CEnginePrimitiveRenderer@@QAEXABVCEnginePrimitiveHandle@@ABUCAddPrimitiveDesc@NEnginePrimitiveManagerRepeatedZSprites@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00B32000, 11 bytes: mov ecx,[ecx+298h] ; jmp 0x00BAA780.
// Name (LF3 link-first, 2026-12-19): Ego_r.pdb + FableWin.pdb (public), MAP P1; the landed caller 0x00BFA8A0
//   CLocalDetailPrimitiveMeshZSpriteBatch::RelocateData calls it (respelt in this kit from a local CEngine_01436e80 view). The callee is
//   ?UpdateRepeatedZSprite@CEnginePrimitiveManagerRepeatedZSprites@@QAEXABVCEnginePrimitiveHandle@@ABUCAddPrimitiveDesc@NEnginePrimitiveManagerRepeatedZSprites@@@Z
//   (Ego_r.pdb + FableWin.pdb, retail 0x00BAA780) through RepeatedZSpriteManager (+0x298, CCountedPointer, Data first).
//   Was the shared stand-in ?Run@T@@QAEXXZ (89 rows, a strong duplicate).
#define FABLE_RETAIL_CENGINEPRIMITIVERENDERER
#define FABLE_RETAIL_CENGINEPRIMITIVERENDERER_MEMBERS
#define FABLE_RETAIL_CENGINEPRIMITIVERENDERER_UPDATEREPEATED
#define FABLE_RETAIL_CENGINEPRIMITIVEMANAGERREPEATEDZSPRITES_UPDATEREPEATEDZSPRITE
#include "engine/CEnginePrimitiveRenderer.h"
#include "engine/CEnginePrimitiveManagerRepeatedZSprites.h"

void CEnginePrimitiveRenderer::UpdateRepeatedZSprite(const CEnginePrimitiveHandle& handle,
                                                     const NEnginePrimitiveManagerRepeatedZSprites::CAddPrimitiveDesc& desc)
{
    RepeatedZSpriteManager->UpdateRepeatedZSprite(handle, desc);
}
