// CLandscapeBackgroundPatch::CLandscapeBackgroundPatch(CLandscapeBackgroundTreeNode* parent, float minZ, float maxZ, long mapX, long mapY, long width, long height, long lodBand, long textureWidthNeeded, long textureHeightNeeded, const CSubPatchTreeLODLockElement* uvLockTreeU, const CSubPatchTreeLODLockElement* uvLockTreeV, long lockedGridSpacingX, long lockedGridSpacingY, long waterOnlyPatch) -- background landscape patch: store the vtable, construct the four edge strips, copy the placement / LOD / texture-size parameters, clear the buffers and the bridge arrays, no Z-sorter handle (-1)
// Leaf: ??0CLandscapeBackgroundPatch@@QAE@PAVCLandscapeBackgroundTreeNode@@MMJJJJJJJPBVCSubPatchTreeLODLockElement@@1JJJ@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00BE5E70, 302 bytes, thiscall `ret 3Ch` (15 argument words).
// Identity: Ego_r.pdb ??0CLandscapeBackgroundPatch@@QAE@PAVCLandscapeBackgroundTreeNode@@MMJJJJJJJPBVCSubPatchTreeLODLockElement@@1JJJ@Z
//   (the other ctor takes the parent only); stores the CLandscapeBackgroundPatch vtable 0x012A803C (rtti-vtables.tsv).
// Callees: CPatchTesselationEdgeStrip::CPatchTesselationEdgeStrip() 0x00BFC370 (the four-element member array, `dec ebx` loop).
// Layout: engine/CLandscapeBackgroundPatch.h has the PDB members but flattens the vptr into a data word (and its EdgeStrips is an
//   opaque byte array), so the class is modelled locally with the same offsets and a virtual destructor; the PDB parameters are
//   longs truncated into the ushort / uchar members (`mov dx,word ptr [esp+x]`), the lock trees const pointers.
// Shape (what matched): retail's store order is VC7.1's pairwise schedule of this body order: Parent, Texture, VertexBuffer,
//   IndexBuffer, Width, Height, MapX, MapY, LODBand, TextureWidthNeeded, TextureHeightNeeded, UVLockTree U / V,
//   LockedGridSpacing X / Y, MinZ, MaxZ, SharedIndexBuffer, WaterOnlyPatch, then the bridge loop, WaterSubPatch,
//   IsDefaultSection, ZSorterHandle. Consecutive parameter copies come out swapped in pairs (Height Width MapY MapX ...), the
//   parent is loaded first and stored after MinZ, the zero stores sink below the copies. The parameter-order body and the
//   member-declaration-order body give other permutations (and an initializer list 308 bytes).
#define FABLE_RETAIL_CENGINELANDSCAPEMEMORYMANAGER
#define FABLE_RETAIL_CENGINELANDSCAPERENDERER_GPLANDSCAPERENDERER
#define FABLE_RETAIL_CMOVABLERESOURCE
#define FABLE_RETAIL_LANDSCAPE_BACKGROUND_SUB_NODE_BASE
#define FABLE_RETAIL_LANDSCAPE_BACKGROUND_SUB_NODE_BASE_PASS22_ISPATCH
#define FABLE_RETAIL_LANDSCAPE_BACKGROUND_SUB_NODE_BASE_SLOTS_5_TO_8
#define FABLE_RETAIL_LANDSCAPE_BACKGROUND_PATCH
#define FABLE_RETAIL_LANDSCAPE_BACKGROUND_PATCH_VIRTUALS
#define FABLE_RETAIL_LANDSCAPE_BACKGROUND_PATCH_CTOR
#define FABLE_RETAIL_CPATCHTESSELATIONEDGESTRIP_DTOR
#define FABLE_RETAIL_CPATCHTESSELATIONEDGESTRIP_CTOR_DECL
#include "engine/CEngineLandscapeMemoryManager.h"
#include "engine/CEngineLandscapeRenderer.h"
#include "engine/CLandscapeBackgroundPatch.h"

CLandscapeBackgroundPatch::CLandscapeBackgroundPatch(CLandscapeBackgroundTreeNode* parent, float minZ, float maxZ,
                              long mapX, long mapY, long width, long height,
                              long lodBand, long textureWidthNeeded, long textureHeightNeeded,
                              const CSubPatchTreeLODLockElement* uvLockTreeU, const CSubPatchTreeLODLockElement* uvLockTreeV,
                              long lockedGridSpacingX, long lockedGridSpacingY, long waterOnly)
{
    Parent = parent;
    Texture = 0;
    VertexBuffer = 0;
    IndexBuffer = 0;
    Width = width;
    Height = height;
    MapX = mapX;
    MapY = mapY;
    LODBand = lodBand;
    TextureWidthNeeded = textureWidthNeeded;
    TextureHeightNeeded = textureHeightNeeded;
    UVLockTreeU = const_cast<CSubPatchTreeLODLockElement*>(uvLockTreeU);
    UVLockTreeV = const_cast<CSubPatchTreeLODLockElement*>(uvLockTreeV);
    LockedGridSpacingX = lockedGridSpacingX;
    LockedGridSpacingY = lockedGridSpacingY;
    MinZ = minZ;
    MaxZ = maxZ;
    SharedIndexBuffer = false;
    WaterOnlyPatch = (waterOnly & 1) != 0;
    for (long i = 0; i < 4; ++i) {
        BridgeIndexBuffers[i] = 0;
        BridgeVertexBuffers[i] = 0;
    }
    WaterSubPatch = 0;
    IsDefaultSection = false;
    ZSorterHandle = -1;
}
