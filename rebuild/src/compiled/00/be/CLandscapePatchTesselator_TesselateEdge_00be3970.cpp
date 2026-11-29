// 00be3970 CLandscapePatchTesselator::TesselateEdge
// Retail-asm-helper: GFFloatToLongNear
// Retail-asm: Donor AddCompositeVertex calls this rounding helper for both texture coordinates.
// Leaf: ?TesselateEdge@CLandscapePatchTesselator@@EAEXPAVCPatchTesselationEdgeStrip@@JJ_N1W4LANDSCAPE_EDGE_STRIP_SIDE@@PAG@Z
// Flags: default
// Inline-budget: The donor identifies the three vertex builders. Retail expands the builders at each call.
#define FABLE_RETAIL_STLP_UNINIT_COPY_FORCEINLINE
#define FABLE_RETAIL_STLP_UNINIT_FILL_N_FORCEINLINE
#define FABLE_RETAIL_QUICK_MENU_PAIR_CONSTRUCT_PASS27
#define FABLE_RETAIL_ASSERT_DEAD_ARM
#include "fable_assert.h"
#define FABLE_RETAIL_PATCH_EDGE_LANDSCAPE_PASS31
#define FABLE_RETAIL_LANDSCAPE_BRIDGE_BODIES_PASS31
#define FABLE_RETAIL_LANDSCAPE_BUILD_DEFAULT_SECTION_PASS28
#define FABLE_RETAIL_BACKGROUND_VERTEX_HELPERS_PASS28
#define FABLE_RETAIL_PASS31_CENGINELANDSCAPEMAP_GETEDGESTRIP
#define FABLE_RETAIL_PASS31_CLANDSCAPETESSELATORBASE_ADDPOLY
class C3DVector;
#define FABLE_RETAIL_CARRAY_PUSHBACK
#define FABLE_RETAIL_CEDGESTIPVERTEXARRAY_ACCESSORS
#define FABLE_RETAIL_CPATCHTESSELATIONEDGESTRIP_ACCESSORS
#define FABLE_RETAIL_CLANDSCAPEPATCHTESSELATOR
#define FABLE_RETAIL_LANDSCAPE_BACKGROUND_PATCH
#define FABLE_RETAIL_CENGINEMAP
#include "engine/CArray.h"
#include "engine/CEngineMap.h"
#include "engine/_quarantine/CEngineLandscapeMap.h"
#include "engine/CTesselationData.h"
#include "engine/CPatchTesselationEdgeStrip.h"
#include "engine/CLandscapePatchTesselator.h"
#include "engine/CLandscapeBackgroundPatch.h"
#include "engine/GFFloatToLongNear.h"

void CLandscapePatchTesselator::TesselateEdge(CPatchTesselationEdgeStrip* strip, long strip_x, long strip_y, bool is_left_right_edge, bool is_right_top_edge, LANDSCAPE_EDGE_STRIP_SIDE opposite_edge, unsigned short* pindex)
{
    long strip_size = is_left_right_edge ? Data->PeekHeight() : Data->PeekWidth();
    const CEngineMap* engine_map = Data->PeekEngineMap();
    long world_x = Data->PeekWorldX();
    long world_y = Data->PeekWorldY();
    long width = Data->PeekWidth();
    long height = Data->PeekHeight();
    CPatchTesselationEdgeStrip* adj_strip = engine_map->GetLandscapeMap()->GetEdgeStrip(strip_x, strip_y, strip_size, opposite_edge);
    long adj_strip_index = 0;
    if (adj_strip) {
        FABLE_RETAIL_ASSERT(adj_strip->PeekIsVertical() == is_left_right_edge);
        adj_strip_index = adj_strip->FindVert(is_left_right_edge ? world_y : world_x);
    }
    long last_new_edge_vertex = -1;
    for (long n = 0; n < strip->PeekVertexCount() - 1; n++) {
        CPatchTesselationEdgeStrip::CVertex& vert0 = strip->GetVert(n);
        CPatchTesselationEdgeStrip::CVertex& vert1 = strip->GetVert(n + 1);
        long vert0_main_axis_pos = strip->GetMainAxisVertexWorldPos(n);
        long vert1_main_axis_pos = strip->GetMainAxisVertexWorldPos(n + 1);
        if (vert1_main_axis_pos - vert0_main_axis_pos <= 1) {
            last_new_edge_vertex = -1;
        } else {
        bool poly_needs_hiding = false;
        long duplicate_fan_vertex = -1;
        if (adj_strip) {
        while (adj_strip->GetMainAxisVertexWorldPos(adj_strip_index) < vert1_main_axis_pos) {
            FABLE_RETAIL_ASSERT(adj_strip_index < adj_strip->PeekVertexCount());
            if (adj_strip->GetMainAxisVertexWorldPos(adj_strip_index) > vert0_main_axis_pos) {
                poly_needs_hiding = true;
                if (duplicate_fan_vertex < 0) duplicate_fan_vertex = AddFanBaseVertex(strip, n);
                if (last_new_edge_vertex < 0) last_new_edge_vertex = AddDuplicateEdgeVertex(strip, n);
                long new_vertex = AddCompositeVertex(strip, n, adj_strip, adj_strip_index);
                if (is_right_top_edge) AddPoly(duplicate_fan_vertex, new_vertex, last_new_edge_vertex);
                else AddPoly(duplicate_fan_vertex, last_new_edge_vertex, new_vertex);
                last_new_edge_vertex = new_vertex;
            }
            long old_pos = adj_strip->GetMainAxisVertexWorldPos(adj_strip_index);
            if (++adj_strip_index == adj_strip->PeekVertexCount()) {
                if (is_left_right_edge) adj_strip = engine_map->GetLandscapeMap()->GetEdgeStrip(strip_x, old_pos, world_y + height - old_pos, opposite_edge);
                else adj_strip = engine_map->GetLandscapeMap()->GetEdgeStrip(old_pos, strip_y, world_x + width - old_pos, opposite_edge);
                if (!adj_strip) break;
                adj_strip_index = adj_strip->FindVert(old_pos) + 1;
            }
        }
        if (poly_needs_hiding) {
            FABLE_RETAIL_ASSERT(last_new_edge_vertex >= 0);
            long new_vertex = AddDuplicateEdgeVertex(strip, n + 1);
            if (is_right_top_edge) AddPoly(duplicate_fan_vertex, new_vertex, last_new_edge_vertex);
            else AddPoly(duplicate_fan_vertex, last_new_edge_vertex, new_vertex);
            last_new_edge_vertex = new_vertex;
            pindex[vert0.IndexBufferIndex] = strip->GetFanBaseVert(vert0.FanBaseIndex).VertexBufferIndex;
        } else {
            last_new_edge_vertex = -1;
            pindex[vert0.IndexBufferIndex] = vert0.VertexBufferIndex;
        }
        }
        }
    }
}