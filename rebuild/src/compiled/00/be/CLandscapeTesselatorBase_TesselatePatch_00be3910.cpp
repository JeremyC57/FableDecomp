// CLandscapeTesselatorBase::TesselatePatch(CTesselationData* data, CMovableResource* owner) -- remember the patch data (+0x10) and tesselate each of its four edge strips (+0x1c..+0x28 of the data) that exists and is not already tesselated (+0x28 of the strip) through TesselateEdgeGeneric; false as soon as one fails
// Leaf: ?TesselatePatch@CLandscapeTesselatorBase@@QAE_NPAVCTesselationData@@PAVCMovableResource@@@Z
// Naming (PLAN5 agent A, P4A_C7I): PDB spelling ?TesselatePatch@CLandscapeTesselatorBase@@QAE_NPAVCTesselationData@@PAVCMovableResource@@@Z
//   (Ego_r.pdb + FableWin.pdb; placed by Ego_r object order and the FableWin caller match of 0x00BE61B0 UpdateTesselation). The row-local
//   SLandscapePatch_00be3910 / SLandscapeEdge_00be3910 stand-ins go for engine/CLandscapeTesselatorBase.h (Data +0x10),
//   engine/CTesselationData.h (EdgeStrips +0x1c, read through FableWin.pdb's GetEdgeStrip(unsigned long), the opt-in
//   FABLE_RETAIL_CTESSELATIONDATA_GETEDGESTRIP) and engine/CPatchTesselationEdgeStrip.h (Tesselated +0x28). The callee 0x00BE37E0 binds its
//   PDB spelling ?TesselateEdgeGeneric@CLandscapeTesselatorBase@@IAE_NW4LANDSCAPE_EDGE_STRIP_SIDE@@PAVCPatchTesselationEdgeStrip@@PAVCMovableResource@@@Z
//   (was ...@@QAE_NJPAUSLandscapeEdge_00be3910@@PAX@Z). Was ?TesselatePatch@CLandscapeTesselatorBase@@QAE_NPAUSLandscapePatch_00be3910@@PAX@Z.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00BE3910, length 96 bytes.
// Callees: 0x00BE37E0 (bool, thiscall). Shape: the edge index in ebx, the edge offset in esi stepping by 4 from 0x1c to 0x2c, the patch re-read from `this` each iteration (the call may change it), `ret 8`.

#define FABLE_RETAIL_LANDSCAPE_EDGE_STRIP_SIDE_ENUMERATORS
#define FABLE_RETAIL_CTESSELATIONDATA_GETEDGESTRIP
#include "engine/CLandscapeTesselatorBase.h"
#include "engine/CTesselationData.h"
#include "engine/CPatchTesselationEdgeStrip.h"

bool CLandscapeTesselatorBase::TesselatePatch(CTesselationData* data, CMovableResource* owner)
{
    Data = data;
    for (long side = 0; side < 4; ++side) {
        CPatchTesselationEdgeStrip* strip = Data->GetEdgeStrip(side);
        if (strip && !strip->Tesselated) {
            if (!TesselateEdgeGeneric((LANDSCAPE_EDGE_STRIP_SIDE)side, strip, owner))
                return false;
        }
    }
    return true;
}
