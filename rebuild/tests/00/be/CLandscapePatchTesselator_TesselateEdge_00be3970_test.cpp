#include <stdio.h>
#include <string.h>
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

long CLandscapePatchTesselator::GetBridgeVertexBufferSize() { return BridgeVertexBuffer.size(); }
unsigned char* CLandscapePatchTesselator::GetBridgeVertexBufferAsCArray() { return 0; }
long CLandscapePatchTesselator::GetSizeOfVertex() { return sizeof(CTVertexLandscapeBackground); }
void CLandscapePatchTesselator::SetBridgeVertexBufferSize(long) { }
template<> void std::vector<CTVertexLandscapeBackground>::_M_clear() {
    if (this->_M_start) free(this->_M_start);
}
void CLandscapeBackgroundPatch::SetTargetVertexNormal(CTVertexLandscapeBackground& vertex, unsigned long normal) {
    vertex.NormalX = static_cast<float>(normal & 255);
    vertex.NormalY = static_cast<float>((normal >> 8) & 255);
    vertex.NormalZ = static_cast<float>((normal >> 16) & 255);
}
static CPatchTesselationEdgeStrip* next_strip[4];
static long lookups, expected_coordinate[4], expected_length[4];
static bool calls_ok, along_y;
CPatchTesselationEdgeStrip* CEngineLandscapeMap::GetEdgeStrip(long x, long y, long length, LANDSCAPE_EDGE_STRIP_SIDE) {
    if (lookups >= 4) { calls_ok = false; return 0; }
    calls_ok = calls_ok && (along_y ? y : x) == expected_coordinate[lookups] && length == expected_length[lookups];
    return next_strip[lookups++];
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

static void Fill(CPatchTesselationEdgeStrip& strip, CPatchTesselationEdgeStrip::CVertex* verts,
                 const unsigned short* positions, unsigned count, bool vertical) {
    strip.Vertical = vertical; strip.Size = 8; strip.StartPos = 0;
    strip.Verts.Data = verts; strip.Verts.Count = count;
    for(unsigned k = 0; k < count; ++k) {
        CPatchTesselationEdgeStrip::CVertex& v = verts[k];
        memset(&v, 0, sizeof(v));
        v.WorldX = vertical ? 11 : positions[k]; v.WorldY = vertical ? positions[k] : 11;
        v.WorldZ = 32.0f + positions[k]; v.Normal = 0x030201 + k;
        v.IndexBufferIndex = static_cast<unsigned short>(k);
        v.VertexBufferIndex = static_cast<unsigned short>(70 + k);
        v.FanBaseIndex = static_cast<unsigned short>(k);
        v.U = static_cast<unsigned char>(100 + k * 10);
        v.V = static_cast<unsigned char>(60 + k * 10);
    }
}
static bool CheckCase(int mode, bool vertical, bool flip) {
    CPatchTesselationEdgeStrip original, adjacent, next;
    CPatchTesselationEdgeStrip::CVertex verts[3], av[5], bv[4];
    CPatchTesselationEdgeStrip::CFanBaseVertex fans[2];
    unsigned short coords[]={0,4,8}, acoords[]={0,1,3,4,8}, bcoords[]={4,6,8};
    if(mode==5) coords[1]=1;
    Fill(original,verts,coords,mode==6?1:3,vertical);
    Fill(adjacent,av,acoords,mode==1?4:5,vertical); Fill(next,bv,bcoords,3,vertical);
    memset(fans,0,sizeof(fans));
    for(unsigned k=0;k<2;++k) {
        fans[k].WorldZ=90.0f+k; fans[k].WorldX=20+k; fans[k].WorldY=40+k;
        fans[k].Normal=0x0a0b0c; fans[k].VertexBufferIndex=120+k; fans[k].U=13; fans[k].V=29;
    }
    original.FanBaseVerts.Data=fans; original.FanBaseVerts.Count=2;
    if(mode==3) { unsigned short outside[]={0,4,8}; Fill(adjacent,av,outside,3,vertical); }
    if(mode==4) { unsigned short none_after[]={0,1,3}; Fill(adjacent,av,none_after,3,vertical); }
    for(int i=0;i<4;++i) { next_strip[i]=0; expected_coordinate[i]=0; expected_length[i]=0; }
    next_strip[0]=(mode==2?0:&adjacent); next_strip[1]=(mode==1?&next:0);
    expected_length[0]=8;
    if(mode==1) { expected_coordinate[1]=4; expected_length[1]=4; }
    if(mode==4) { expected_coordinate[1]=3; expected_length[1]=5; }
    calls_ok=true; lookups=0; along_y=vertical;
    CEngineLandscapeMap landscape; CEngineMap map(0,0,0,0,0,0,CCharString(),false);
    map.SetLandscapeMap(&landscape); CTesselationData data(&map,0,0,8,8);
    CLandscapePatchTesselator tess;
    unsigned short output[]={10,11,12};
    Run(tess,original,data,vertical,flip,output);
    if(!calls_ok || lookups!=((mode==1 || mode==4)?2:1) || output[2]!=12) return false;
    if(mode==2 || mode==6) return !tess.BridgeIndexBuffer.size() && output[0]==10 && output[1]==11;
    if(mode==3) return !tess.BridgeIndexBuffer.size() && output[0]==70 && output[1]==71;
    if(mode==5) return output[0]==10 && output[1]==121 && tess.BridgeIndexBuffer.size()==9;
    bool both=mode==1;
    const unsigned short expected[]={0,1,2,0,2,3,0,3,4,5,4,6,5,6,7};
    const unsigned n=both?15:9;
    if(output[0]!=120 || output[1]!=(both?121:(mode==4?11:71)) || tess.BridgeIndexBuffer.size()!=n || tess.BridgeVertexBuffer.size()!=(both?8:5)) return false;
    for(unsigned i=0;i<n;i++) {
        unsigned j=i;
        if(flip && i%3==1) j=i+1;
        if(flip && i%3==2) j=i-1;
        if(tess.BridgeIndexBuffer[i]!=expected[j])return false;
    }
    const CTVertexLandscapeBackground& fan=tess.BridgeVertexBuffer[0];
    if(fan.X!=20 || fan.Y!=40 || fan.Z!=90.0f || fan.U1!=13 || fan.V1!=29 || fan.NormalX!=12.0f || fan.NormalY!=11.0f || fan.NormalZ!=10.0f) return false;
    const unsigned char interpolated[]={2,8};
    for(unsigned i=0;i<2;i++) {
        const CTVertexLandscapeBackground& v=tess.BridgeVertexBuffer[2+i];
        if(v.Z!=32.0f+acoords[i+1] || v.X!=av[i+1].WorldX || v.Y!=av[i+1].WorldY || v.NormalX!=2.0f+i || v.NormalY!=2.0f || v.NormalZ!=3.0f) return false;
        if(v.U1!=100+(vertical?0:interpolated[i]) || v.V1!=60+(vertical?interpolated[i]:0)) return false;
    }
    const CTVertexLandscapeBackground& dup=tess.BridgeVertexBuffer[4];
    return dup.U1==110 && dup.V1==70 && dup.Z==36.0f;
}
int main() {
    for(int mode=0;mode<7;mode++) for(int axis=0;axis<2;axis++) for(int winding=0;winding<2;winding++)
        if(!CheckCase(mode,axis!=0,winding!=0)) { printf("case %d %d %d failed\n",mode,axis,winding); return 1; }
    puts("00be3970_TEST PASS");
    return 0;
}