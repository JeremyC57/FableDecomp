// CRandomAppearanceMorph::AddTextureMorphToMesh(unsigned long, unsigned long, unsigned long, unsigned long) -- add a texture morph for one texture of every body-part mesh with the given index and raise the highest texture group
// Leaf: ?AddTextureMorphToMesh@CRandomAppearanceMorph@@QAEXKKKK@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0086BD20, 185 bytes, thiscall, `ret 10h`.
// Identity: Ego_r.pdb / FableWin.pdb ?AddTextureMorphToMesh@CRandomAppearanceMorph@@QAEXKKKK@Z.
// Callee: AddTextureToTextureMorph 0x0086BC10.
// Shape: the three body parts by a counted loop, the meshes by an index against size(); the maximum as in 0x0086BCC0.
// Text: the shared CRandomAppearanceMorph header.
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CRANDOMAPPEARANCEMORPH_ADD
#include "engine/CRandomAppearanceMorph.h"

void CRandomAppearanceMorph::AddTextureMorphToMesh(unsigned long meshIndex, unsigned long originalTexture, unsigned long newTexture, unsigned long groupID)
{
    for (long part = 0; part < 3; ++part) {
        CArray<CBodyPartMesh>& meshes = BodyParts[part];
        for (unsigned long i = 0; i < meshes.size(); ++i) {
            if (meshes[i].MeshIndex == meshIndex) {
                CTextureMorph morph;
                morph.NewTexture = newTexture;
                morph.GroupID = groupID;
                AddTextureToTextureMorph(meshes[i].TextureMorphs, originalTexture, morph);
            }
        }
    }
    MaxTextureGroupID = MaxTextureGroupID > groupID ? MaxTextureGroupID : groupID;
}
