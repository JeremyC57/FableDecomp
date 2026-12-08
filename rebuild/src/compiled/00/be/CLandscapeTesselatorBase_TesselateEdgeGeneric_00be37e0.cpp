// CLandscapeTesselatorBase::TesselateEdgeGeneric(LANDSCAPE_EDGE_STRIP_SIDE edge, CPatchTesselationEdgeStrip* strip, CMovableResource* resource) -- rebuild one edge strip of the current patch: free the edge's old bridge buffers, tesselate the strip from the edge's start corner into the locked patch index buffer, build the new bridge buffers, clear the bridge arrays
// Leaf: ?TesselateEdgeGeneric@CLandscapeTesselatorBase@@IAE_NW4LANDSCAPE_EDGE_STRIP_SIDE@@PAVCPatchTesselationEdgeStrip@@PAVCMovableResource@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00BE37E0, 287 bytes, `ret 0Ch`.
// Shape: FableWin.pdb /Od 0x02CBC6B0 statement for statement, Ego_d.pdb locals (bridge_index_buffer, bridge_vertex_buffer, world_x,
//   world_y, is_left_right_edge, is_right_top_edge, strip_x, strip_y, opposite_edge, pindex, success).
// Callees: CEngineLandscapeMemoryManager::DeleteIndexBuffer 0x00BDA090 / DeleteVertexBuffer 0x00BDA0D0 (the manager at +0x6B0 of
//   NEngineInternal::GPLandscapeRenderer 0x01436EA8, through FableWin's inline GetMemoryManager() -- existing opt-in
//   FABLE_RETAIL_PASS22_WATER_PATCH_LOAD, which elsewhere only touches the FABLE_RETAIL_STLP_VECTOR_N_OUTOFLINE branch, not defined here;
//   reading ->MemoryManager directly as the landed 0x00BE6090 also grades RELOCATION_MATCH), CIndexBuffer::Lock 0x00AC1FB0 / Unlock 0x00AC1F00, BuildBridgeVertexAndIndexBuffers 0x00BE3660, std::vector<unsigned
//   short>::resize 0x00517900 (the inline SetBridgeIndexBufferSize), virtual slots 0 TesselateEdge and 4 SetBridgeVertexBufferSize.
// Header opt-ins (new, add-only): FABLE_RETAIL_CTESSELATIONDATA_BUFFER_ACCESSORS (engine/CTesselationData.h),
//   FABLE_RETAIL_LANDSCAPE_EDGE_STRIP_SIDE_ENUMERATORS and FABLE_RETAIL_CLANDSCAPETESSELATORBASE_SETBRIDGEINDEXBUFFERSIZE_INLINE
//   (engine/CLandscapeTesselatorBase.h). Earlier local-model drafts swapped x / y colouring (285v287); the FableWin locals
//   (world_x / world_y copied into strip_x / strip_y after the two flags) give retail's registers.
// Grade: RELOCATION_MATCH (b1208 run 19)
#define FABLE_RETAIL_CINDEXBUFFER
#define FABLE_RETAIL_CENGINELANDSCAPEMEMORYMANAGER
#define FABLE_RETAIL_CENGINELANDSCAPEMEMORYMANAGER_DELETEINDEXBUFFER
#define FABLE_RETAIL_CENGINELANDSCAPEMEMORYMANAGER_DELETEVERTEXBUFFER
#define FABLE_RETAIL_CENGINELANDSCAPERENDERER
#define FABLE_RETAIL_CENGINELANDSCAPERENDERER_GPLANDSCAPERENDERER
#define FABLE_RETAIL_PASS22_WATER_PATCH_LOAD
#define FABLE_RETAIL_CTESSELATIONDATA_BUFFER_ACCESSORS
#define FABLE_RETAIL_LANDSCAPE_EDGE_STRIP_SIDE_ENUMERATORS
#define FABLE_RETAIL_CLANDSCAPETESSELATORBASE_SETBRIDGEINDEXBUFFERSIZE_INLINE
#include "engine/CLandscapeTesselatorBase.h"
#include "engine/CEngineLandscapeMemoryManager.h"
#include "engine/CEngineLandscapeRenderer.h"
#include "engine/CIndexBuffer.h"
#include "engine/CTesselationData.h"

bool CLandscapeTesselatorBase::TesselateEdgeGeneric(LANDSCAPE_EDGE_STRIP_SIDE edge, CPatchTesselationEdgeStrip* strip, CMovableResource* resource)
{
    CIndexBuffer* bridge_index_buffer = Data->GetBridgeIndexBuffer(edge);
    if (bridge_index_buffer) {
        NEngineInternal::GPLandscapeRenderer->GetMemoryManager()->DeleteIndexBuffer(bridge_index_buffer);
        Data->SetBridgeIndexBuffer(edge, 0);
    }
    CVertexBufferWin32* bridge_vertex_buffer = Data->GetBridgeVertexBuffer(edge);
    if (bridge_vertex_buffer) {
        NEngineInternal::GPLandscapeRenderer->GetMemoryManager()->DeleteVertexBuffer(bridge_vertex_buffer);
        Data->SetBridgeVertexBuffer(edge, 0);
    }
    long world_x = Data->PeekWorldX();
    long world_y = Data->PeekWorldY();
    bool is_left_right_edge = false;
    bool is_right_top_edge = false;
    long strip_x = world_x;
    long strip_y = world_y;
    LANDSCAPE_EDGE_STRIP_SIDE opposite_edge;
    if (edge == LANDSCAPE_EDGE_STRIP_SIDE_LEFT) {
        opposite_edge = LANDSCAPE_EDGE_STRIP_SIDE_RIGHT;
        is_left_right_edge = true;
    } else if (edge == LANDSCAPE_EDGE_STRIP_SIDE_RIGHT) {
        opposite_edge = LANDSCAPE_EDGE_STRIP_SIDE_LEFT;
        strip_x += Data->PeekWidth();
        is_left_right_edge = true;
        is_right_top_edge = true;
    } else if (edge == LANDSCAPE_EDGE_STRIP_SIDE_TOP) {
        opposite_edge = LANDSCAPE_EDGE_STRIP_SIDE_BOTTOM;
        is_right_top_edge = true;
    } else {
        opposite_edge = LANDSCAPE_EDGE_STRIP_SIDE_TOP;
        strip_y += Data->PeekHeight();
    }
    unsigned short* pindex = (unsigned short*)Data->GetIndexBuffer()->Lock(0, 0, 0);
    TesselateEdge(strip, strip_x, strip_y, is_left_right_edge, is_right_top_edge, opposite_edge, pindex);
    Data->GetIndexBuffer()->Unlock();
    bool success = BuildBridgeVertexAndIndexBuffers(edge, resource);
    SetBridgeIndexBufferSize(0);
    SetBridgeVertexBufferSize(0);
    return success;
}