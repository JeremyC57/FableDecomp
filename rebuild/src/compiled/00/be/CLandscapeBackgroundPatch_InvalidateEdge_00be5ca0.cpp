// CLandscapeBackgroundPatch::InvalidateEdge(LANDSCAPE_EDGE_STRIP_SIDE side) -- clear the Tesselated flag of one of the patch's four edge strips (an out-of-range edge does nothing)
// Retail: Fable.exe (TLC, VC7.1) @ 0x00BE5CA0, 68 bytes incl. the 4-entry jump table, `ret 4`. Called four times from 0x00BE6450..0x00BE6580.
// Callees: none.
// Shape: a 4-way switch on the edge (`cmp eax,3 ; ja` + table) whose every case stores `Tesselated = false`
//   (CPatchTesselationEdgeStrip +0x28) at its own constant offset (+0x30, +0x5C, +0x88, +0xB4) and returns; the
//   default jumps straight to the `ret 4`. Written through an inlined GetEdgeStrip (the out-of-line 0x00BE5C60 is the
//   same switch returning the strip or 0) VC7.1 does not fold the null test into the cases.
// Leaf: ?InvalidateEdge@CLandscapeBackgroundPatch@@QAEXW4LANDSCAPE_EDGE_STRIP_SIDE@@@Z
// Naming (2026-12-22, kit B_DELDTOR_3): ?InvalidateEdge@CLandscapeBackgroundPatch@@QAEXW4LANDSCAPE_EDGE_STRIP_SIDE@@@Z (Ego_r.pdb + FableWin.pdb), on the shared class.
#define FABLE_RETAIL_CENGINELANDSCAPEMEMORYMANAGER
#define FABLE_RETAIL_CENGINELANDSCAPERENDERER
#define FABLE_RETAIL_CENGINELANDSCAPERENDERER_GPLANDSCAPERENDERER
#define FABLE_RETAIL_CMOVABLERESOURCE
#define FABLE_RETAIL_LANDSCAPE_BACKGROUND_SUB_NODE_BASE
#define FABLE_RETAIL_LANDSCAPE_BACKGROUND_SUB_NODE_BASE_PASS22_ISPATCH
#define FABLE_RETAIL_LANDSCAPE_BACKGROUND_SUB_NODE_BASE_SLOTS_5_TO_8
#define FABLE_RETAIL_LANDSCAPE_BACKGROUND_PATCH
#define FABLE_RETAIL_LANDSCAPE_BACKGROUND_PATCH_VIRTUALS
#include "engine/CEngineLandscapeMemoryManager.h"
#include "engine/CEngineLandscapeRenderer.h"
#include "engine/CLandscapeBackgroundPatch.h"

void CLandscapeBackgroundPatch::InvalidateEdge(LANDSCAPE_EDGE_STRIP_SIDE side)
{
    switch (side) {
    case 0: EdgeStrips[0].Tesselated = false; break;
    case 1: EdgeStrips[1].Tesselated = false; break;
    case 2: EdgeStrips[2].Tesselated = false; break;
    case 3: EdgeStrips[3].Tesselated = false; break;
    }
}
