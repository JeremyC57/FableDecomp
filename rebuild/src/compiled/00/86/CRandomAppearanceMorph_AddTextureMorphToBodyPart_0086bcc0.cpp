// CRandomAppearanceMorph::AddTextureMorphToBodyPart(unsigned long, unsigned long, unsigned long, unsigned long) -- add a texture morph for one texture of a body part and raise the highest texture group
// Leaf: ?AddTextureMorphToBodyPart@CRandomAppearanceMorph@@QAEXKKKK@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0086BCC0, 82 bytes, thiscall, `ret 10h`.
// Identity: Ego_r.pdb / FableWin.pdb ?AddTextureMorphToBodyPart@CRandomAppearanceMorph@@QAEXKKKK@Z.
// Callee: AddTextureToTextureMorph 0x0086BC10.
// Shape: the maximum is a value ternary with the member on the left (`cmp eax,edi ; jbe`), its self-store kept.
// Text: the shared CRandomAppearanceMorph header.
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CRANDOMAPPEARANCEMORPH_ADD
#include "engine/CRandomAppearanceMorph.h"

void CRandomAppearanceMorph::AddTextureMorphToBodyPart(unsigned long bodyPart, unsigned long originalTexture, unsigned long newTexture, unsigned long groupID)
{
    CTextureMorph morph;
    morph.NewTexture = newTexture;
    morph.GroupID = groupID;
    AddTextureToTextureMorph(BodyPartTextureMorphs[bodyPart], originalTexture, morph);
    MaxTextureGroupID = MaxTextureGroupID > groupID ? MaxTextureGroupID : groupID;
}
