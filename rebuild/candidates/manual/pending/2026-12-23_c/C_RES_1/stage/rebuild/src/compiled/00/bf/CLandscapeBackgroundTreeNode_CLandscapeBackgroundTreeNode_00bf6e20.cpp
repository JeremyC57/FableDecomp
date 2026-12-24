// CLandscapeBackgroundTreeNode::CLandscapeBackgroundTreeNode(CEngineLandscapeMap* map, CLandscapeBackgroundTreeNode* parent, long creationFlags) -- zero the node's LOD load table, file-block bookkeeping, map rectangle and flags, set the band range to 8/8/8, the occlusion handle to -1 and the camera-update sphere to the origin, and remember the map, parent and creation flags
// Leaf: ??0CLandscapeBackgroundTreeNode@@QAE@PAVCEngineLandscapeMap@@PAV0@J@Z
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00BF6E20, length 349 bytes, `ret 0Ch`. Vtable 0x012A8240 (rtti-vtables.tsv).
// Layout: Ego_r.pdb CLandscapeBackgroundTreeNode (240 bytes) minus the 8 bytes of DynamicBuildTemplate/GPUUpdateTask, which
//   the retail build does not have (the eight 16-byte CLODLoadInfo records start at +0x0C), so every later member sits 8
//   bytes below the debug layout (Parent +0x9C, Map +0xA4, CameraUpdateThreshold +0xC0, OcclusionTestHandle +0xD0,
//   CreationFlags +0xD4, MapX..Height +0xD8..+0xDE, bands +0xE0..+0xE2, flags +0xE3..+0xE6): engine/CLandscapeBackgroundTreeNode.h.
//   The two words at +0x04 / +0x08 are LRUPrev and LRUNext of the base CEngineLandscapeFreeableResource, whose constructor clears
//   them before the class's vtable store.
// Shape: member constructors (base words, the LOD records, the bounding sphere) in declaration order, then the body's
//   assignments in source order; the sphere's centre is re-assigned from a zero C3DVector temporary (its dead frame
//   stores are kept).
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DBOUNDINGBOX
#define FABLE_RETAIL_C3DBOUNDINGSPHERE
#define FABLE_RETAIL_C3DBOUNDINGSPHERE_SET
#define FABLE_RETAIL_CMOVABLERESOURCE
#define FABLE_RETAIL_LANDSCAPE_BACKGROUND_SUB_NODE_BASE
#define FABLE_RETAIL_LANDSCAPE_BACKGROUND_SUB_NODE_BASE_PASS22_ISPATCH
#define FABLE_RETAIL_LANDSCAPE_BACKGROUND_PATCH
#define FABLE_RETAIL_LANDSCAPE_BACKGROUND_TREE_NODE_PASS22
#define FABLE_RETAIL_LANDSCAPE_BACKGROUND_TREE_NODE_UPDATEBACKGROUNDLOD
#define FABLE_RETAIL_LANDSCAPE_BACKGROUND_TREE_NODE_VIRTUALS
#include "engine/CLandscapeBackgroundTreeNode.h"

CLandscapeBackgroundTreeNode::CLandscapeBackgroundTreeNode(CEngineLandscapeMap* map, CLandscapeBackgroundTreeNode* parent, long creationFlags)
{
    CreationFlags = creationFlags;
    Parent = parent;
    Map = map;
    MapX = 0;
    MapY = 0;
    Width = 0;
    Height = 0;
    SubNode = 0;
    FirstBand = 8;
    FirstNonSplitBand = 8;
    LastBand = 8;
    TesselationValid = false;
    FileBlockPos = 0;
    FileBlockSize = 0;
    OffsetIntoFileBlock = 0;
    AsyncLoadTask = 0;
    CameraUpdateThreshold.Set(C3DVector(0.0f, 0.0f, 0.0f), 0.0f);
    VisibleLastFrame = false;
    VisibleLastFrameHasBeenUpdated = false;
    OcclusionTestHandle = -1;
    HasSubPatchLoadInfo = false;
}