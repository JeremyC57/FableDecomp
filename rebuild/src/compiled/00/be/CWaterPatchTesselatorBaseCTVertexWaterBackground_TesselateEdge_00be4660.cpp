// 00be4660 CWaterPatchTesselatorBase<CTVertexWaterBackground>::TesselateEdge
// Flags: default
// Leaf: ?TesselateEdge@?$CWaterPatchTesselatorBase@VCTVertexWaterBackground@@@@EAEXPAVCPatchTesselationEdgeStrip@@JJ_N1W4LANDSCAPE_EDGE_STRIP_SIDE@@PAG@Z
// Inline-budget: B24 donor-shaped inline helpers; the package records plain-inline calls absent from retail.
#define FABLE_RETAIL_ASSERT_DEAD_ARM
#include "fable_assert.h"
#define FABLE_RETAIL_PASS31_CWATERPATCHTESSELATORBASE_COMPOSITE
#define FABLE_RETAIL_CARRAY_PUSHBACK
#define FABLE_RETAIL_CEDGESTIPVERTEXARRAY_ACCESSORS
#define FABLE_RETAIL_CPATCHTESSELATIONEDGESTRIP_ACCESSORS
#define FABLE_RETAIL_WATER_SEARCH_COUNT_GUARD_PASS31
#define FABLE_RETAIL_PASS31_CPATCHTESSELATIONEDGESTRIP_FINDWATERVERT_EARLYOUT
#define FABLE_RETAIL_CENGINEMAP
#define FABLE_RETAIL_PASS31_CENGINELANDSCAPEMAP_GETEDGESTRIP
#define FABLE_RETAIL_PASS31_CLANDSCAPETESSELATORBASE_ADDPOLY
#define FABLE_RETAIL_CWATERPATCHTESSELATORBASE_HELPERS
#define FABLE_RETAIL_PASS31_CWATERPATCHTESSELATORBASE_HELPER_BODIES
#include "engine/CArray.h"
#include "engine/CEngineMap.h"
#include "engine/_quarantine/CEngineLandscapeMap.h"
#include "engine/CTesselationData.h"
#include "engine/CPatchTesselationEdgeStrip.h"
#include "engine/CWaterPatchTesselatorBase.h"
#define FABLE_RETAIL_WATER_VERTEX_HIERARCHY_PASS31
#include "engine/CTVertexWaterBackground.h"

template <> void CArray<CTVertexWaterBackground>::push_back(const CTVertexWaterBackground& x);   // 0x00BE4F90

template <>
FABLE_FORCEINLINE unsigned short CWaterPatchTesselatorBase<CTVertexWaterBackground>::AddDuplicateEdgeVertex(CPatchTesselationEdgeStrip* strip, long index)
{
    long new_index = BridgeVertexBuffer.size();
    BridgeVertexBuffer.push_back();
    CTVertexWaterBackground& v = BridgeVertexBuffer[new_index];
    CPatchTesselationEdgeStrip::CWaterVertex& water = strip->GetWaterVertex(index);
    CPatchTesselationEdgeStrip::CVertex& vert = strip->GetVert(water.LandscapeVertexIndex);
    FABLE_RETAIL_ASSERT(vert.WorldX < 0x7fff);
    FABLE_RETAIL_ASSERT(vert.WorldY < 0x7fff);
    v.X = vert.WorldX;
    v.Y = vert.WorldY;
    v.Z = water.Z;
    memcpy(v.ShoreLookUpArray, water.ShoreLookUpArray, sizeof(v.ShoreLookUpArray));
    return (unsigned short)new_index;
}

template <>
FABLE_FORCEINLINE unsigned short CWaterPatchTesselatorBase<CTVertexWaterBackground>::AddFanBaseVertex(CPatchTesselationEdgeStrip* strip, long index)
{
    long new_index = BridgeVertexBuffer.size();
    BridgeVertexBuffer.push_back();
    CTVertexWaterBackground& v = BridgeVertexBuffer[new_index];
    CPatchTesselationEdgeStrip::CWaterVertex& water = strip->GetWaterVertex(index);
    CPatchTesselationEdgeStrip::CWaterFanBaseVertex& water_fan = strip->GetWaterFanBaseVert(water.FanBaseIndex);
    CPatchTesselationEdgeStrip::CVertex& vert = strip->GetVert(water.LandscapeVertexIndex);
    CPatchTesselationEdgeStrip::CFanBaseVertex& fan = strip->GetFanBaseVert(vert.FanBaseIndex);
    FABLE_RETAIL_ASSERT(fan.WorldX < 0x7fff);
    FABLE_RETAIL_ASSERT(fan.WorldY < 0x7fff);
    v.X = fan.WorldX;
    v.Y = fan.WorldY;
    v.Z = water_fan.Z;
    memcpy(v.ShoreLookUpArray, water_fan.ShoreLookUpArray, sizeof(v.ShoreLookUpArray));
    return (unsigned short)new_index;
}

template <>
FABLE_FORCEINLINE unsigned short CWaterPatchTesselatorBase<CTVertexWaterBackground>::AddCompositeVertex(CPatchTesselationEdgeStrip* strip, long index, CPatchTesselationEdgeStrip* adjacent_strip, long adjacent_index, bool vertical)
{
    long new_index = BridgeVertexBuffer.size();
    BridgeVertexBuffer.push_back();
    CTVertexWaterBackground& v = BridgeVertexBuffer[new_index];
    CPatchTesselationEdgeStrip::CWaterVertex& water = adjacent_strip->GetWaterVertex(adjacent_index);
    CPatchTesselationEdgeStrip::CVertex& vert = adjacent_strip->GetVert(water.LandscapeVertexIndex);
    FABLE_RETAIL_ASSERT(vert.WorldX < 0x7fff);
    FABLE_RETAIL_ASSERT(vert.WorldY < 0x7fff);
    v.X = vert.WorldX;
    v.Y = vert.WorldY;
    v.Z = water.Z;
    memcpy(v.ShoreLookUpArray, water.ShoreLookUpArray, sizeof(v.ShoreLookUpArray));
    return (unsigned short)new_index;
}

template <class T>
void CWaterPatchTesselatorBase<T>::TesselateEdge(CPatchTesselationEdgeStrip* strip, long strip_x, long strip_y, bool is_left_right_edge, bool is_right_top_edge, LANDSCAPE_EDGE_STRIP_SIDE opposite_edge, unsigned short* pindex)
{
    long strip_size = is_left_right_edge ? Data->PeekHeight() : Data->PeekWidth();
    const CEngineMap* engine_map = Data->PeekEngineMap();
    CPatchTesselationEdgeStrip* adj_strip = 0;
    long adj_strip_index = 0;
    FindFirstWaterAdjacentVertex(adj_strip, adj_strip_index, engine_map, is_left_right_edge, strip_x, strip_y, strip_size, opposite_edge);
    long last_new_edge_vertex = -1;
    for (long n = 0; n < strip->PeekWaterVertexCount() - 1; n++) {
        CPatchTesselationEdgeStrip::CWaterVertex& water_vert0 = strip->GetWaterVertex(n);
        CPatchTesselationEdgeStrip::CWaterVertex& water_vert1 = strip->GetWaterVertex(n + 1);
        if (water_vert0.EdgeIndexBufferIndex == 0xffff) {
            last_new_edge_vertex = -1;
        } else {
            CPatchTesselationEdgeStrip::CVertex& vert0 = strip->GetVert(water_vert0.LandscapeVertexIndex);
            CPatchTesselationEdgeStrip::CVertex& vert1 = strip->GetVert(water_vert1.LandscapeVertexIndex);
            long vert0_main_axis_pos = strip->GetMainAxisVertexWorldPos(water_vert0.LandscapeVertexIndex);
            long vert1_main_axis_pos = strip->GetMainAxisVertexWorldPos(water_vert1.LandscapeVertexIndex);
            if (vert1_main_axis_pos - vert0_main_axis_pos <= 1 || water_vert1.LandscapeVertexIndex != water_vert0.LandscapeVertexIndex + 1) {
                last_new_edge_vertex = -1;
            } else {
                bool poly_needs_hiding = false;
                long duplicate_fan_vertex = -1;
                while (adj_strip && adj_strip->GetMainAxisVertexWorldPos(adj_strip->GetWaterVertex(adj_strip_index).LandscapeVertexIndex) < vert1_main_axis_pos) {
                    FABLE_RETAIL_ASSERT(adj_strip_index < adj_strip->PeekWaterVertexCount());
                    if (adj_strip->GetMainAxisVertexWorldPos(adj_strip->GetWaterVertex(adj_strip_index).LandscapeVertexIndex) > vert0_main_axis_pos) {
                        poly_needs_hiding = true;
                        if (duplicate_fan_vertex < 0) duplicate_fan_vertex = AddFanBaseVertex(strip, n);
                        if (last_new_edge_vertex < 0) last_new_edge_vertex = AddDuplicateEdgeVertex(strip, n);
                        long new_vertex = AddCompositeVertex(strip, n, adj_strip, adj_strip_index, is_left_right_edge);
                        if (is_right_top_edge) AddPoly(duplicate_fan_vertex, new_vertex, last_new_edge_vertex);
                        else AddPoly(duplicate_fan_vertex, last_new_edge_vertex, new_vertex);
                        last_new_edge_vertex = new_vertex;
                    }
                    IterateThroughAdjacentVerts(adj_strip, adj_strip_index, engine_map, strip_x, strip_y, strip_size, opposite_edge);
                }
                if (poly_needs_hiding) {
                    FABLE_RETAIL_ASSERT(last_new_edge_vertex >= 0);
                    long new_vertex = AddDuplicateEdgeVertex(strip, n + 1);
                    if (is_right_top_edge) AddPoly(duplicate_fan_vertex, new_vertex, last_new_edge_vertex);
                    else AddPoly(duplicate_fan_vertex, last_new_edge_vertex, new_vertex);
                    last_new_edge_vertex = new_vertex;
                    if (water_vert0.FanBaseIndex != 0xffff) {
                        CPatchTesselationEdgeStrip::CWaterFanBaseVertex& water_fan_base_vert0 = strip->GetWaterFanBaseVert(water_vert0.FanBaseIndex);
                        pindex[water_vert0.EdgeIndexBufferIndex] = water_fan_base_vert0.VertexBufferIndex;
                    } else pindex[water_vert0.EdgeIndexBufferIndex] = 0xffff;
                } else {
                    last_new_edge_vertex = -1;
                    pindex[water_vert0.EdgeIndexBufferIndex] = water_vert0.EdgeVertexBufferIndex;
                }
            }
        }
    }
}

template void CWaterPatchTesselatorBase<CTVertexWaterBackground>::TesselateEdge(CPatchTesselationEdgeStrip*, long, long, bool, bool, LANDSCAPE_EDGE_STRIP_SIDE, unsigned short*);