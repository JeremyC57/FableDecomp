// Leaf: ?BuildDefaultSection@CLandscapeBackgroundTreeNode@@QAEXJJJJ@Z
// CLandscapeBackgroundTreeNode::BuildDefaultSection(long mapX, long mapY, long width, long height) -- make this node a default section: store its map rectangle, set OptimizedBandRemap of the LOD records 1..7 to 1, create its background patch (allocated from the landscape memory manager) and let it build its default section, then reset the node's bounding box to the rectangle in world map units
// Plan phase 4 (2026-11-05), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00BF6F80, length 375 bytes, `ret 10h`.
// Callees: CLandscapeBackgroundPatch::operator new(unsigned int, CMovableResource*) @ 0x00BE5BB0
//   (`__fastcall`: size in ecx, owner in edx), CLandscapeBackgroundPatch::CLandscapeBackgroundPatch(CLandscapeBackgroundTreeNode*,
//   float, float, long, long, long, long, long, long, long, CSubPatchTreeLODLockElement*, CSubPatchTreeLODLockElement*, long,
//   long, long) @ 0x00BE5E70 (0x11C bytes), CLandscapeBackgroundPatch::BuildDefaultSection @ 0x00BE6880.
// Layout: the retail node layout of the landed constructor 0x00BF6E20 (LODLoadInfo +0x0C, SubNode +0xA0, Map +0xA4,
//   BoundingBox +0xA8, MapX..Height +0xD8..+0xDE); the map's origin WorldPosX / WorldPosY (unsigned shorts) at +0x60/+0x62 of
//   the CEngineMap (+0x14 of the CEngineLandscapeMap).
// Shape (retry 10b): the patch constructor's height bounds come through FableWin.pdb's inline float getters of the node
//   (PeekMinZ()/PeekMaxZ()): VC7.1 evaluates them before the other arguments and parks them in the dead
//   mapX/mapY slots, as retail; the corners are written back through the inline C3DBoundingBox::SetMinMax(min, max) (implicit
//   C3DVector assignment, user copy ctor), giving retail's ecx/eax Min/Max pointers.
#define FABLE_RETAIL_CENGINELANDSCAPEMEMORYMANAGER
#define FABLE_RETAIL_CENGINELANDSCAPERENDERER_GPLANDSCAPERENDERER
#define FABLE_RETAIL_CMOVABLERESOURCE
#define FABLE_RETAIL_LANDSCAPE_BACKGROUND_SUB_NODE_BASE
#define FABLE_RETAIL_LANDSCAPE_BACKGROUND_SUB_NODE_BASE_PASS22_ISPATCH
#define FABLE_RETAIL_LANDSCAPE_BACKGROUND_SUB_NODE_BASE_SLOTS_5_TO_8
#define FABLE_RETAIL_C3DBOUNDINGBOX
#define FABLE_RETAIL_C3DBOUNDINGBOX_SETMINMAX
#define FABLE_RETAIL_LANDSCAPE_BACKGROUND_PATCH
#define FABLE_RETAIL_LANDSCAPE_BUILD_DEFAULT_SECTION_PASS28
#define FABLE_RETAIL_LANDSCAPE_BACKGROUND_PATCH_VIRTUALS
#define FABLE_RETAIL_LANDSCAPE_BACKGROUND_PATCH_CTOR
#define FABLE_RETAIL_LANDSCAPE_BACKGROUND_PATCH_NEW
#define FABLE_RETAIL_CPATCHTESSELATIONEDGESTRIP_DTOR
#define FABLE_RETAIL_CPATCHTESSELATIONEDGESTRIP_CTOR_DECL
#include "engine/CEngineLandscapeMemoryManager.h"
#include "engine/CEngineLandscapeRenderer.h"
#define FABLE_RETAIL_LANDSCAPE_BACKGROUND_TREE_NODE_PASS22
#define FABLE_RETAIL_LANDSCAPE_BACKGROUND_TREE_NODE_PEEKZ
#define FABLE_RETAIL_LANDSCAPE_BACKGROUND_TREE_NODE_UPDATEBACKGROUNDLOD
#include "engine/CLandscapeBackgroundTreeNode.h"
#define FABLE_RETAIL_CENGINEMAP_PEEK
#define FABLE_RETAIL_CBANKFILEASYNCDATA_WATER
#include "engine/CEngineLandscapeMap.h"
#include "engine/CEngineMap.h"

void CLandscapeBackgroundTreeNode::BuildDefaultSection(long mapX, long mapY, long width, long height)
{
    MapX = mapX;
    MapY = mapY;
    Width = width;
    Height = height;
    for (int i = 1; i < 8; ++i)
        LODLoadInfo[i].OptimizedBandRemap = 1;
    CLandscapeBackgroundPatch* patch = new (this) CLandscapeBackgroundPatch(this, PeekMinZ(), PeekMaxZ(), MapX, MapY,
                                                                             Width, Height, 1, 0, 0, 0, 0, 0, 0, 0);
    patch->BuildDefaultSection();
    SubNode = patch;
    const CEngineMap* map = Map->PeekEngineMap();
    C3DVector maxCorner;
    maxCorner.X = (float)(Width + map->PeekWorldX() + MapX);
    C3DVector minCorner;
    minCorner.Z = 0.0f;
    maxCorner.Y = (float)(Height + map->PeekWorldY() + MapY);
    maxCorner.Z = 0.0f;
    minCorner.X = (float)(map->PeekWorldX() + MapX);
    minCorner.Y = (float)(map->PeekWorldY() + MapY);
    BoundingBox.SetMinMax(minCorner, maxCorner);
}
