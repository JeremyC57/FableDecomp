#include <stdio.h>
#include <string.h>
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

// Fixture definitions for dependencies of the production template and its public test entry.
bool __fastcall GFAssertFailed(const char*,const char*,const char*,unsigned long) { return false; }
CBaseClass::CBaseClass() {}
CBaseClass::~CBaseClass() {}
CBaseClassNonCopyable::CBaseClassNonCopyable() {}
CBaseClassNonCopyable::~CBaseClassNonCopyable() {}
CCharString::CCharString() {}
CCharString::CCharString(const CCharString&) {}
CCharString::~CCharString() {}
CEngineStaticMapFileBlockManager::~CEngineStaticMapFileBlockManager() {}
CEngineMap::CEngineMap(const CIDrawMap*,long,long,long,long,long,CCharString,bool) : LandscapeMap(0) {}
CEngineMap::~CEngineMap() {}
CTesselationData::CTesselationData(const CEngineMap* map, long x, long y, unsigned short w, unsigned short h)
    : PatchWorldX(x), PatchWorldY(y), Width(w), Height(h), EngineMap(const_cast<CEngineMap*>(map)) {}
CTesselationData::~CTesselationData() {}
CLandscapeTesselatorBase::CLandscapeTesselatorBase() : Data(0) {}
template <> CWaterPatchTesselatorBase<CTVertexWaterBackground>::CWaterPatchTesselatorBase() {}
template <> long CWaterPatchTesselatorBase<CTVertexWaterBackground>::GetBridgeVertexBufferSize() { return BridgeVertexBuffer.size(); }
template <> unsigned char* CWaterPatchTesselatorBase<CTVertexWaterBackground>::GetBridgeVertexBufferAsCArray() { return 0; }
template <> long CWaterPatchTesselatorBase<CTVertexWaterBackground>::GetSizeOfVertex() { return sizeof(CTVertexWaterBackground); }
template <> void CWaterPatchTesselatorBase<CTVertexWaterBackground>::SetBridgeVertexBufferSize(long) {}
template <> void CArray<CTVertexWaterBackground>::push_back(const CTVertexWaterBackground&) {
    CTVertexWaterBackground zero;
    zero.X=zero.Y=0; zero.Z=0.0f;
    for(unsigned i=0;i<12;++i) zero.ShoreLookUpArray[i]=0.0f;
    std::vector<CTVertexWaterBackground>::push_back(zero);
}
static CPatchTesselationEdgeStrip* g_adjacent[4];
static int g_adjacent_count, g_edge_strip_calls;
CPatchTesselationEdgeStrip* CEngineLandscapeMap::GetEdgeStrip(long x,long y,long length,LANDSCAPE_EDGE_STRIP_SIDE) {
    ++g_edge_strip_calls;
    for (int i=0;i<g_adjacent_count;++i) {
        CPatchTesselationEdgeStrip* s=g_adjacent[i];
        long p=s->Vertical ? y:x;
        if (length>0 && p>=s->StartPos && p<s->PeekEndPos()) return s;
    }
    return 0;
}
static CPatchTesselationEdgeStrip* testStrip;
static bool testVertical, testFlip;
static unsigned short* testIndices;
bool CLandscapeTesselatorBase::TesselatePatch(CTesselationData* data, CMovableResource*) {
    Data=data;
    TesselateEdge(testStrip,0,0,testVertical,testFlip,static_cast<LANDSCAPE_EDGE_STRIP_SIDE>(0),testIndices);
    return true;
}
static void Run(CLandscapeTesselatorBase& target, CPatchTesselationEdgeStrip& strip, CTesselationData& data,
                bool vertical, bool flip, unsigned short* indices) {
    testStrip=&strip; testVertical=vertical; testFlip=flip; testIndices=indices;
    target.TesselatePatch(&data,0);
}
static CPatchTesselationEdgeStrip::CVertex V(unsigned short x, unsigned short fan) { CPatchTesselationEdgeStrip::CVertex v = { 0, 0, x, 7, 0, 0, fan, 0, 0 }; return v; }
static CPatchTesselationEdgeStrip::CWaterVertex WV(unsigned short lvi, unsigned short eibi, unsigned short evbi, unsigned short fbi, float z)
{ CPatchTesselationEdgeStrip::CWaterVertex w; memset(&w,0,sizeof(w)); w.Z = z; w.LandscapeVertexIndex = lvi; w.EdgeIndexBufferIndex = eibi; w.EdgeVertexBufferIndex = evbi; w.FanBaseIndex = fbi; return w; }

static void Strip(CPatchTesselationEdgeStrip& s,unsigned short start,unsigned short length,const unsigned short* xs,
                  int count, CPatchTesselationEdgeStrip::CVertex* vertices, CPatchTesselationEdgeStrip::CWaterVertex* water) {
    s.StartPos=start; s.Size=length; s.Vertical=false;
    s.Verts.Data=vertices; s.Verts.Count=count;
    s.WaterVerts.Data=water; s.WaterVerts.Count=count;
    for(int i=0;i<count;++i) { vertices[i]=V(xs[i],0); water[i]=WV(i,0xffff,0,0,10.0f+i); }
}
static int Check(const CArray<unsigned short>& got, const unsigned short* want, int n)
{
    if ((int)got.size() != n) return 0;
    for (int i = 0; i < n; i++) if (got[i] != want[i]) return 0;
    return 1;
}
int main()
{
    int ok = 1;
    // This strip: water vertices at x = 0, 4, 8 (edge indices 0, 1, 2; the middle one has no water fan base), fan base at x = 2 / 6.
    CPatchTesselationEdgeStrip s; s.StartPos = 0; s.Size = 8; s.Vertical = false;
    CPatchTesselationEdgeStrip::CVertex vertices[3] = { V(0,0), V(4,1), V(8,1) }; s.Verts.Data=vertices; s.Verts.Count=3;
    CPatchTesselationEdgeStrip::CFanBaseVertex f0 = { 0, 0, 2, 9, 0, 0, 0 }, f1 = { 0, 0, 6, 9, 0, 0, 0 };
    CPatchTesselationEdgeStrip::CFanBaseVertex fans[2] = {f0,f1}; s.FanBaseVerts.Data=fans; s.FanBaseVerts.Count=2;
    CPatchTesselationEdgeStrip::CWaterVertex water[3]={WV(0,0,50,0,1.0f),WV(1,1,51,0xffff,2.0f),WV(2,2,52,0,3.0f)};
    s.WaterVerts.Data=water; s.WaterVerts.Count=3;
    static CPatchTesselationEdgeStrip::CWaterFanBaseVertex waterFans[65536]; s.WaterFanBaseVerts.Data=waterFans; s.WaterFanBaseVerts.Count=65536;
    s.WaterFanBaseVerts[0].VertexBufferIndex = 200; s.WaterFanBaseVerts[0].Z = 5.0f; s.WaterFanBaseVerts[0xffff].Z = 6.0f;
    // Adjacent strips: A (0..4) water at x = 1, 3; B (4..8) water at x = 6.
    CPatchTesselationEdgeStrip a, b; unsigned short ax[2] = { 1, 3 }, bx[1] = { 6 };
    CPatchTesselationEdgeStrip::CVertex av[2],bv[1]; CPatchTesselationEdgeStrip::CWaterVertex aw[2],bw[1]; Strip(a,0,4,ax,2,av,aw); Strip(b,4,4,bx,1,bv,bw);
    g_adjacent[0] = &a; g_adjacent[1] = &b; g_adjacent_count = 2;
    for(unsigned component=0;component<12;++component) {
        for(unsigned j=0;j<3;++j) water[j].ShoreLookUpArray[component]=float(16*(1+j)+component);
        for(unsigned k=0;k<2;++k) aw[k].ShoreLookUpArray[component]=float(16*(4+k)+component);
        bw[0].ShoreLookUpArray[component]=float(96+component);
        waterFans[0].ShoreLookUpArray[component]=float(112+component);
        waterFans[65535].ShoreLookUpArray[component]=float(128+component);
    }
    CEngineLandscapeMap landscape; CEngineMap map(0,0,0,0,0,0,CCharString(),false); map.SetLandscapeMap(&landscape);
    CTesselationData data(&map,0,0,8,99);
    {
        CWaterPatchTesselatorBase<CTVertexWaterBackground> t; t.Data = &data;
        unsigned short idx[3] = { 9, 9, 9 };
        Run(t,s,data,false,false,idx);
        unsigned short want[15] = { 0, 1, 2, 0, 2, 3, 0, 3, 4, 5, 4, 6, 5, 6, 7 };
        ok &= Check(t.BridgeIndexBuffer, want, 15);
        ok &= idx[0] == 200 && idx[1] == 0xffff && idx[2] == 9;
        ok &= t.BridgeVertexBuffer.size() == 8;
        if (t.BridgeVertexBuffer.size() == 8) {
            const unsigned expected[]={112,16,64,80,32,128,96,48};
            for(unsigned vertex=0;vertex<8;++vertex)
                for(unsigned component=0;component<12;++component)
                    ok &= t.BridgeVertexBuffer[vertex].ShoreLookUpArray[component]==float(expected[vertex]+component);
            ok &= t.BridgeVertexBuffer[0].X == 2.0f && t.BridgeVertexBuffer[0].Y == 9.0f && t.BridgeVertexBuffer[0].Z == 5.0f;   // fan base of span 0
            ok &= t.BridgeVertexBuffer[1].X == 0.0f && t.BridgeVertexBuffer[1].Z == 1.0f;                                        // duplicate of this strip's x = 0
            ok &= t.BridgeVertexBuffer[2].X == 1.0f && t.BridgeVertexBuffer[3].X == 3.0f && t.BridgeVertexBuffer[6].X == 6.0f;  // adjacent vertices
            ok &= t.BridgeVertexBuffer[5].X == 6.0f && t.BridgeVertexBuffer[5].Z == 6.0f && t.BridgeVertexBuffer[7].X == 8.0f;  // fan base of span 1, last edge vertex
        }
    }
    {
        CWaterPatchTesselatorBase<CTVertexWaterBackground> t; t.Data = &data;
        unsigned short idx[3] = { 9, 9, 9 };
        Run(t,s,data,false,true,idx);   // flip: (fan, added, previous)
        unsigned short want[15] = { 0, 2, 1, 0, 3, 2, 0, 4, 3, 5, 6, 4, 5, 7, 6 };
        ok &= Check(t.BridgeIndexBuffer, want, 15);
    }
    {
        // No adjacent vertex strictly inside a span: plain edge vertex indices, no polygons.
        CPatchTesselationEdgeStrip c; unsigned short cx[1] = { 0 }; CPatchTesselationEdgeStrip::CVertex cv[1]; CPatchTesselationEdgeStrip::CWaterVertex cw[1]; Strip(c,0,8,cx,1,cv,cw);
        g_adjacent[0] = &c; g_adjacent_count = 1;
        CWaterPatchTesselatorBase<CTVertexWaterBackground> t; t.Data = &data;
        unsigned short idx[3] = { 9, 9, 9 };
        Run(t,s,data,false,false,idx);
        ok &= t.BridgeIndexBuffer.size() == 0 && t.BridgeVertexBuffer.size() == 0 && idx[0] == 50 && idx[1] == 51 && idx[2] == 9;
        // Skipped spans: an edge index of 0xffff and a non-adjacent landscape vertex leave the indices untouched.
        s.WaterVerts[0].EdgeIndexBufferIndex = 0xffff; s.WaterVerts[1].LandscapeVertexIndex = 2;
        unsigned short idx2[3] = { 9, 9, 9 };
        Run(t,s,data,false,false,idx2);
        ok &= idx2[0] == 9 && idx2[1] == 9 && idx2[2] == 9;
    }
    // Empty adjacency: no strip at all.
    {
        g_adjacent_count = 0; g_edge_strip_calls = 0;
        CWaterPatchTesselatorBase<CTVertexWaterBackground> t; t.Data = &data;
        unsigned short idx[3] = { 9, 9, 9 };
        s.WaterVerts[0].EdgeIndexBufferIndex = 0; s.WaterVerts[1].LandscapeVertexIndex = 1;
        Run(t,s,data,false,false,idx);
        ok &= g_edge_strip_calls == 1 && idx[0] == 50 && idx[1] == 51;
    }
    // The vertical path uses world Y, the height, and the other strip's vertical end position.
    {
        s.Vertical = true; a.Vertical = true; b.Vertical = true;
        for (int k=0;k<3;++k) { vertices[k].WorldY=vertices[k].WorldX; vertices[k].WorldX=2; }
        av[0].WorldY=1; av[1].WorldY=3; bv[0].WorldY=6;
        g_adjacent[0]=&a; g_adjacent[1]=&b; g_adjacent_count=2;
        CWaterPatchTesselatorBase<CTVertexWaterBackground> t;
        unsigned short idx[3]={9,9,9};
        Run(t,s,data,true,false,idx);
        unsigned short want[15]={0,1,2,0,2,3,0,3,4,5,4,6,5,6,7};
        ok &= Check(t.BridgeIndexBuffer,want,15) && idx[0]==200 && idx[1]==0xffff;
        // Vertex on the end boundary, followed by an empty strip.
        bv[0].WorldY=8; b.WaterVerts.Count=0;
        CWaterPatchTesselatorBase<CTVertexWaterBackground> u;
        Run(u,s,data,true,true,idx);
        ok &= u.BridgeIndexBuffer.size()==9 && idx[1]==51;
        // Adjacent main-axis positions one unit apart skip this span.
        vertices[1].WorldY=1;
        idx[0]=87;
        Run(u,s,data,true,true,idx);
        ok &= idx[0]==87;
    }
    printf(ok ? "00be4660_TEST PASS\n" : "00be4660_TEST FAIL\n");
    return ok ? 0 : 1;
}