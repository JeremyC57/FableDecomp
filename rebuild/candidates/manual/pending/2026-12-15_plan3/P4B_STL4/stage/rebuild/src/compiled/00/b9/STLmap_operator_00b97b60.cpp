// std::map::operator[](const EEngineRenderLayer& k) -- STLport subscript of map<EEngineRenderLayer, CEngineSceneRenderStats> (Ego_r.pdb; CEngineScene::RenderStats): lower_bound the key, insert {key, zeroed stats} at that hint when absent, return the stats record
// Leaf: ??A?$map@W4EEngineRenderLayer@@VCEngineSceneRenderStats@@U?$less@W4EEngineRenderLayer@@@std@@V?$allocator@U?$pair@$$CBW4EEngineRenderLayer@@VCEngineSceneRenderStats@@@std@@@4@@std@@QAEAAVCEngineSceneRenderStats@@ABW4EEngineRenderLayer@@@Z
// Port (P4B_STL4, PLAN4 rulings R7 / C5-R1: the shared header's emitted spelling is canonical; R7 port class, the callee takes
//   what the ported caller relocates to): the row-local STLport model is replaced by the unmodified stlport/fable_map.h
//   (FABLE_RETAIL_STLP_TREE_INSERT_UNIQUE_HINT_BODY, FABLE_RETAIL_STLP_MAP_ORIGINAL_INSERT_BODY, FABLE_RETAIL_STLP_RB_GLOBAL_INCREMENT_SIZE_BODY_PASS27, FABLE_RETAIL_STLP_RB_GLOBAL_DECREMENT_SIZE_BODY, FABLE_RETAIL_STLP_MAP); the row keeps its element types. LEAFEQ PASS against HEAD (same bytes and
//   relocations under the respell map).
// Retail: Fable.exe (TLC, VC7.1) @ 0x00B97B60, 163 bytes, __fastcall `ret 4`.
// Identity: five call sites (CEngineScene::RenderLayerCells 0x00B93F40 .. CEngineSceneGrid::RenderAll 0x00B943F0); the
//   value is the 28-byte Ego_r.pdb CEngineSceneRenderStats (seven counters). The manifest type agrees.
// Callees: insert_unique(iterator, const value_type&) @ 0x00B97370 (the hint insert; iterator built in its slot, result
//   through the dead `k` slot).
// Shape: STLport 4.6 map::operator[] with _M_lower_bound inlined (the landed twin 0x009913D0 template); the record's
//   default ctor zeroes the seven counters from the xor-zeroed register the tree walk already uses for its null test,
//   and its implicit copy is the 7-dword `rep movsd` into the value_type temporary.
#define FABLE_RETAIL_STLP_TREE_INSERT_UNIQUE_HINT_BODY
#define FABLE_RETAIL_STLP_MAP_ORIGINAL_INSERT_BODY
#define FABLE_RETAIL_STLP_RB_GLOBAL_INCREMENT_SIZE_BODY_PASS27
#define FABLE_RETAIL_STLP_RB_GLOBAL_DECREMENT_SIZE_BODY
#define FABLE_RETAIL_STLP_MAP
#include <new>
#include "stlport/fable_map.h"

class CEngineSceneRenderStats {                 // 28 bytes (Ego_r.pdb; a class in the PDB name sets)
public:
    unsigned long StaticPrimitivesRendered;     // +0x00
    unsigned long MovingPrimitivesRendered;     // +0x04
    unsigned long StaticPrimitivesTouched;      // +0x08
    unsigned long MovingPrimitivesTouched;      // +0x0c
    unsigned long VisibleCells;                 // +0x10
    unsigned long BoundingBoxTests;             // +0x14
    unsigned long BoundingSphereTests;          // +0x18
    CEngineSceneRenderStats()
        : StaticPrimitivesRendered(0), MovingPrimitivesRendered(0), StaticPrimitivesTouched(0),
          MovingPrimitivesTouched(0), VisibleCells(0), BoundingBoxTests(0), BoundingSphereTests(0) { }
};


enum EEngineRenderLayer { };
template CEngineSceneRenderStats& std::map<EEngineRenderLayer, CEngineSceneRenderStats>::operator[](const EEngineRenderLayer&);