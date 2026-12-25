// CLocalDetailCacheMap::CQuadTreeElement::Update(CEngineStaticMapFileBlockManager*, const CObjectTypeCollectionPalette&, double) -- stream this local-detail quadtree node in/out by camera distance, recurse into loaded children and its cache groups, and gather their render-update flags
// Leaf: ?Update@CQuadTreeElement@CLocalDetailCacheMap@@QAE_NPAVCEngineStaticMapFileBlockManager@@ABVCObjectTypeCollectionPalette@2@N@Z
// Retail 0x00BDEBF0, 355 bytes, ret 0x10 (ebp frame, `and esp,-8`: the double deadline). Callees:
// CEngineLocalDetailGenerator::ModifyFadeDistanceForVideoOptions 0x00B597E0 (generator global 0x01436E88),
// GFGetFastSubFrameTimer 0x009E1C70 (__fastcall double), LoadStaticContents 0x00BDE390, UnloadStaticContents 0x00BDE020,
// itself (children), CObjectCacheGroupCollection::StaticUpdate 0x00BDEB50 (landed twin). Camera global 0x01436EA0
// (world position +0x54).
// Layout = Ego_r.pdb CQuadTreeElement (0x4C): ObjectCacheGroupCollections +4, Children[4] +8, BoundingSphere +0x18,
// MaxFadeDistance +0x2C, PrimitiveTypeMask +0x30, the bitfield byte +0x48 (HasDynamicAreasFlag, RenderUpdateNeeded,
// StaticContentsLoaded, Loading); collections chain through Next +4 with their RenderUpdateNeeded bit at +0x36.
// Shape: the twin of the landed StaticUpdate 0x00BDEB50 for the distance test, except the sphere centre is copied
// into a C3DVector built from its three floats (X/Y stay on the x87 stack, Z in its frame home) before the inline
// `(centre - camera).GetLength()`; `RenderUpdateNeeded = false;` precedes `bool changed = false;` (the reverse order
// puts the flag byte in cl instead of dl); the flag merges are bitfield `|=` (VC's or/xor/and/xor insert).
#include <math.h>
#pragma intrinsic(sqrt)
#define FABLE_RETAIL_CMOVABLERESOURCE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CLOCALDETAILCACHEMAP_SUBOBJECTS
#define FABLE_RETAIL_CLOCALDETAILCACHEMAP_LOADSTATICCONTENTS
#define FABLE_RETAIL_CLOCALDETAILCACHEMAP_UPDATE
#include "stlport/fable_containers.h"
#include "engine/C3DVector.h"
#include "engine/CLocalDetailCacheMap.h"
class CEngineCamera { public:
    unsigned char _pad00[0x54];
    C3DVector     Position;                                 // +0x54
};
class CEngineLocalDetailGenerator { public:
    float ModifyFadeDistanceForVideoOptions(unsigned long typeMask, float distance);   // 0x00B597E0
};
namespace NEngineInternal { extern CEngineCamera* GPCamera; }                      // 0x01436EA0
// NF479 (Codex pass 29 name fixes): ?GPLocalDetailGenerator@NEngineInternal@@3PAVCEngineLocalDetailGenerator@@A (raw Ego_r / FableWin /
//   Ego_d PDB publics; was the free g_pLocalDetailGenerator).
namespace NEngineInternal { extern CEngineLocalDetailGenerator* GPLocalDetailGenerator; } // 0x01436E88
double __fastcall GFGetFastSubFrameTimer();                 // 0x009E1C70

bool CLocalDetailCacheMap::CQuadTreeElement::Update(CEngineStaticMapFileBlockManager* blocks, const CObjectTypeCollectionPalette& palette, double deadline)
{
    RenderUpdateNeeded = false;
    bool changed = false;
    if (!HasDynamicAreasFlag) {
        C3DVector centre(BoundingSphere.Center.X, BoundingSphere.Center.Y, BoundingSphere.Center.Z);
        float distance = (centre - NEngineInternal::GPCamera->Position).GetMagnitude() - BoundingSphere.Radius;
        if (NEngineInternal::GPLocalDetailGenerator->ModifyFadeDistanceForVideoOptions(PrimitiveTypeMask, MaxFadeDistance) > distance) {
            if (GFGetFastSubFrameTimer() < deadline)
                changed = LoadStaticContents(blocks, palette);
        } else
            UnloadStaticContents(blocks);
    }
    if (HasDynamicAreasFlag || StaticContentsLoaded) {
        for (int i = 0; i < 4; ++i) {
            if (Children[i]) {
                changed |= Children[i]->Update(blocks, palette, deadline);
                RenderUpdateNeeded |= Children[i]->RenderUpdateNeeded;
            }
        }
    }
    CObjectCacheGroupCollection* collection;
    for (collection = ObjectCacheGroupCollections; collection; collection = collection->Next)
        RenderUpdateNeeded |= collection->RenderUpdateNeeded;
    if (StaticContentsLoaded)
        for (collection = ObjectCacheGroupCollections; collection; collection = collection->Next)
            changed |= collection->StaticUpdate(blocks, palette, deadline);
    return changed;
}