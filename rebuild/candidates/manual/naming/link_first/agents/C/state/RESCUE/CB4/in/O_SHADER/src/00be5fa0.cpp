// CLandscapeBackgroundPatch::CLandscapeBackgroundPatch(CLandscapeBackgroundTreeNode* parent) -- construct an empty landscape patch: four edge strips, no buffers or texture, z-sorter handle -1
// Leaf: ??0CLandscapeBackgroundPatch
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00BE5FA0, length 229 bytes (`ret 4`), vtable 0x012A803C.
// Callees: CPatchTesselationEdgeStrip::CPatchTesselationEdgeStrip() @ 0x00BFC370 (labelled CManagedTextureData), once per strip.
// Layout: engine/CLandscapeBackgroundPatch.h offsets (they agree with retail), modelled locally with the same member names because the
// generated header's `void* __vftable` cannot carry the virtuals (same choice as the landed dtor 0x00BE6090).
// Shape: the vtable store precedes the member-array construction (a counted `dec ebx` loop: the strip has a ctor and no dtor in this TU);
// Parent and every zero are BODY assignments (stored after the strips, in source order, one zero register); WaterOnlyPatch is left alone;
// the bridge-buffer clearing loop is unrolled with the two arrays interleaved.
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

CLandscapeBackgroundPatch::CLandscapeBackgroundPatch(CLandscapeBackgroundTreeNode* parent)
{
    Parent = parent;
    Texture = 0;
    VertexBuffer = 0;
    IndexBuffer = 0;
    TextureWidthNeeded = 0;
    TextureHeightNeeded = 0;
    Width = 0;
    Height = 0;
    MapX = 0;
    MapY = 0;
    LODBand = 0;
    UVLockTreeU = 0;
    UVLockTreeV = 0;
    LockedGridSpacingX = 0;
    LockedGridSpacingY = 0;
    MinZ = 0;
    MaxZ = 0;
    WaterSubPatch = 0;
    SharedIndexBuffer = false;
    ZSorterHandle = -1;
    for (long i = 0; i < 4; ++i) {
        BridgeIndexBuffers[i] = 0;
        BridgeVertexBuffers[i] = 0;
    }
    IsDefaultSection = false;
}
