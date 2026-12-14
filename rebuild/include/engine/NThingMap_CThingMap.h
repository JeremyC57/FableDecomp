#ifndef FABLE_RETAIL_NTHINGMAP_LAYERINFO_ONLY // Retail opt-in (Codex pass21): FABLE_RETAIL_CTCTARGETINGPLAYER_UPDATE_LIST exposes original targeting helpers; row00804020 retains both-PDB/donor/native proof.
#ifdef FABLE_RETAIL_MAP_VALIDATE
#ifndef FABLE_ENGINE_NTHINGMAP_CTHINGMAP_H
#define FABLE_ENGINE_NTHINGMAP_CTHINGMAP_H
#include "engine/CBaseClassNonCopyable.h"
#ifdef FABLE_RETAIL_CTCTARGETINGPLAYER_UPDATE_LIST
#include "engine/CRGBColour.h"
#endif
#if defined(FABLE_RETAIL_CTHINGMAP_LAYERINFO) && !defined(FABLE_RETAIL_CTCTARGETINGPLAYER_UPDATE_LIST)
// wf9 opt-in FABLE_RETAIL_CTHINGMAP_LAYERINFO (row 0x0085D180): NThingMap::CLayerInfo / LayerInfo[] alone, without the UPDATE_LIST helpers.
#include "engine/CRGBColour.h"
#endif
#include "stlport/fable_containers.h"
#include "stlport/fable_map.h"
#include "engine/C2DBoxI.h"
#include "engine/C2DExtentsI.h"
class CTCMapwho;class C2DVector;
namespace NThingMap {
class CThingMapManager;class CThingMapCell;
// Layout: original 0x2423e, complete record.
class CMapwhoNode{
public:
 CTCMapwho * PMapwho;
 NThingMap::CMapwhoNode * PNext;
 NThingMap::CMapwhoNode * PPrevious;
 NThingMap::CThingMapCell * PCell;
 CMapwhoNode();
};
// Layout: original 0x24263, complete record.
class CThingMapCell{
public:
#ifdef FABLE_RETAIL_CTHINGMAP_INLINE_CTORS
 // wf9 opt-in (row 0x0085D180 InitMapwhoLevels): Ego_r.pdb ??0CThingMapCell@NThingMap@@QAE@XZ, inline in retail (the zeroed 4-byte
 //   resize temporaries at 0x0085D224 / 0x0085D30F; no out-of-line copy bound in Fable.exe).
 CThingMapCell():PFirstNode(0){}
#else
 CThingMapCell();
#endif
 void Clear();
 const NThingMap::CMapwhoNode * GetPFirstNode() const{return PFirstNode;}
 NThingMap::CMapwhoNode * PFirstNode;
};
// Layout: original 0x243aa, complete record.
class CMapwhoLevelInfo{
public:
 long Size;
 C2DExtentsI Extents;
 long ScaleShift;
 long NoThings;
 CMapwhoLevelInfo(const NThingMap::CMapwhoLevelInfo & p0);
#ifdef FABLE_RETAIL_CTHINGMAP_INLINE_CTORS
 // wf9 opt-in (row 0x0085D180): Ego_r.pdb ??0CMapwhoLevelInfo@NThingMap@@QAE@XZ, inline and empty in retail (the resize value
 //   temporary at 0x0085D18E is passed uninitialised).
 CMapwhoLevelInfo(){}
#else
 CMapwhoLevelInfo();
#endif
};
// Layout: complete original Ego24288/FW262d0; native52 after two vector reductions.
class CThingMap:public CBaseClassNonCopyable{
public:
 CThingMap(const NThingMap::CThingMap & p0);
 CThingMap(NThingMap::CThingMapManager & p0, const C2DBoxI & p1);
 virtual ~CThingMap();
 void GetAllThings(std::set<CTCMapwho *,std::less<CTCMapwho *>,std::allocator<CTCMapwho *> > & p0);
 long GetNoThingsInMapwhoLevel(long p0) const;
 void Validate();
 long GetMemoryFootprint() const;
// Q18 opt-in FABLE_RETAIL_CTHINGMAP_PEEKCELL_INLINE (rows 0x006FE7C0 / 0x008780D0): the same inline PeekCell body without the
//   UPDATE_LIST chain (FableWin.pdb ?PeekCell@CThingMap@NThingMap@@QBEABVCThingMapCell@2@EKK@Z, expanded in retail: `movzx eax,byte
//   ptr [layer]` then the layer*20 / layer*12 offsets, 0x008781B0).
#if defined(FABLE_RETAIL_CTCTARGETINGPLAYER_UPDATE_LIST) || defined(FABLE_RETAIL_CTHINGMAP_PEEKCELL_INLINE)
 const NThingMap::CThingMapCell & PeekCell(unsigned char p0, unsigned long p1, unsigned long p2) const{return Cells[p0][MapwhoLevelInfo[p0].Extents.X*p2+p1];}
#else
 const NThingMap::CThingMapCell & PeekCell(unsigned char p0, unsigned long p1, unsigned long p2) const;
#endif
 NThingMap::CThingMapCell & GetCell(unsigned char p0,unsigned long p1,unsigned long p2){return Cells[p0][MapwhoLevelInfo[p0].Extents.X*p2+p1];}
#ifdef FABLE_RETAIL_TARGET_MAP_AREA_PASS33
 // The map search reads Area directly at +0x20.
 const C2DBoxI& GetArea() const { return Area; }
#else
 const C2DBoxI & GetArea() const;
#endif
#ifdef FABLE_RETAIL_CTCTARGETINGPLAYER_UPDATE_LIST
 const C2DExtentsI & GetLayerExtents(long p0) const{return MapwhoLevelInfo[p0].Extents;}
#else
 const C2DExtentsI & GetLayerExtents(long p0) const;
#endif
 void Clear();
 void DebugDraw(const C2DVector & p0, long p1);
protected:
 std::vector<NThingMap::CMapwhoLevelInfo,std::allocator<NThingMap::CMapwhoLevelInfo> > MapwhoLevelInfo;
 NThingMap::CThingMapManager & Manager;
 std::vector<std::vector<NThingMap::CThingMapCell,std::allocator<NThingMap::CThingMapCell> >,std::allocator<std::vector<NThingMap::CThingMapCell,std::allocator<NThingMap::CThingMapCell> > > > Cells;
 C2DBoxI Area;
 long NoThings;
 void InitMapwhoLevels();
 void ValidateCell(const NThingMap::CThingMapCell & cell) const {
 for(const CMapwhoNode* ploop_node1=cell.GetPFirstNode();ploop_node1;ploop_node1=ploop_node1->PNext) {
  long c1=0;
  for(const CMapwhoNode* ploop_node2=ploop_node1->PNext;ploop_node2;ploop_node2=ploop_node2->PNext)++c1;
 }
 }
public:
 CThingMap & operator=(const NThingMap::CThingMap & p0);
};
FABLE_STATIC_ASSERT_AT(102, sizeof(CThingMap)==52);
#ifdef FABLE_RETAIL_CTCTARGETINGPLAYER_UPDATE_LIST
class CLayerInfo {public:long Size,ScaleShift;CRGBColour UsedColour,UnusedColour;};
extern const CLayerInfo LayerInfo[];
#endif
#if defined(FABLE_RETAIL_CTHINGMAP_LAYERINFO) && !defined(FABLE_RETAIL_CTCTARGETINGPLAYER_UPDATE_LIST)
class CLayerInfo {public:long Size,ScaleShift;CRGBColour UsedColour,UnusedColour;};
extern const CLayerInfo LayerInfo[];                         // 0x0137DAD8
#endif
extern long MaxLayers;
}
#endif

#else
#ifndef FABLE_ENGINE_NTHINGMAP_CTHINGMAP_H
#define FABLE_ENGINE_NTHINGMAP_CTHINGMAP_H
// NThingMap::CThingMap (chunk 768, for the CThingSearchTools rough-area body FABLE_RETAIL_CTHINGSEARCHTOOLS_ROUGHAREABODY).
// Ego_r.pdb members (0x3C with the debug 16-byte vectors; 0x34 in retail with STLport 4.6 vectors): the +0x00 word is the vfptr
// (RTTI .?AVCThingMap@NThingMap@@, vtable 0x01276B00 with one slot, the scalar deleting dtor 0x0085ECF0), MapwhoLevelInfo +0x04,
// Manager +0x10, Cells +0x14, Area +0x20, NoThings +0x30 (the offsets the landed rough-area rows 0x0075BC40 / 0x00969FB0 read).
// NThingMap::CMapwhoLevelInfo (0x14) and CThingMapCell (4) are Ego_r.pdb records. The level count and the layer table are the PDB
// NThingMap::MaxLayers 0x013BA848 / NThingMap::LayerInfo 0x0137DAD8 (element NThingMap::CLayerInfo; NF103 retired the old stand-ins
// g_NoMapwhoLevels / LayerInfo_0137dad8). Needs FABLE_RETAIL_CTCMAPWHO (NThingMap::CMapwhoNode) for the cell's node list.
#include "rebuild_abi.h"
#if defined(FABLE_RETAIL_CTHINGSEARCHTOOLS_BESTROUGH_BODY) || defined(FABLE_RETAIL_CTHINGSEARCHTOOLS_ORIGINAL_ROUGHAREA) || defined(FABLE_RETAIL_CTHINGSEARCHTOOLS_ROUGHAREABODY) || defined(FABLE_RETAIL_CTHINGSEARCHTOOLS_TCSINROUGHAREA_BODY)
#include "engine/CRGBColour.h"
#endif
#include "stlport/fable_containers.h"
#include "engine/C2DBoxI.h"
#include "engine/C2DExtentsI.h"
#ifdef FABLE_RETAIL_CTHINGMAPMANAGER_DEBUGDRAW
class C2DVector;
#endif
namespace NThingMap {
class CThingMapManager;
class CMapwhoNode;
class CMapwhoLevelInfo {
public:
    long        Size;                                        // +0x00
    C2DExtentsI Extents;                                     // +0x04
    long        ScaleShift;                                  // +0x0c
    long        NoThings;                                    // +0x10
};
class CThingMapCell {
public:
    CMapwhoNode* PFirstNode;                                 // +0x00
};
class CThingMap {
public:
#ifdef FABLE_RETAIL_CTHINGMAPMANAGER_DEBUGDRAW
 // Retail opt-in (Codex pass18): FableWin029d90d0, native0085cbd0.
 void DebugDraw(const class C2DVector&,long);
#endif
#ifdef FABLE_RETAIL_CTHINGMAP_GETAREA
    // Retail opt-in (Codex pass 17): FableWin GetArea and the original debug caller return Area by const reference.
    const C2DBoxI& GetArea() const { return Area; }
#endif
    virtual ~CThingMap();                                    // slot 0 (scalar deleting dtor 0x0085ECF0)
#ifdef FABLE_RETAIL_CTHINGMAP_PEEKCELL_INLINE
    // Q18 opt-in (rows 0x006FE7C0 / 0x008780D0): FableWin.pdb ?PeekCell@CThingMap@NThingMap@@QBEABVCThingMapCell@2@EKK@Z, inline in
    //   retail (0x008781B0 `movzx eax,byte ptr [esp+14h]`: the layer narrowed to the unsigned char parameter, then the layer*20 /
    //   layer*12 element offsets). Body only: no layout change.
#ifdef FABLE_RETAIL_MELEE_TRAP_SEARCH_COPIES_PASS33
    const CThingMapCell& PeekCell(unsigned char layer, unsigned long x, unsigned long y) const;
#else
    const CThingMapCell& PeekCell(unsigned char layer, unsigned long x, unsigned long y) const { return Cells[layer][MapwhoLevelInfo[layer].Extents.X*y+x]; }
#endif
#endif
    std::vector<CMapwhoLevelInfo>              MapwhoLevelInfo;   // +0x04
    CThingMapManager*                          Manager;           // +0x10
    std::vector<std::vector<CThingMapCell> >   Cells;             // +0x14
    C2DBoxI                                    Area;              // +0x20
    long                                       NoThings;          // +0x30
};
FABLE_STATIC_ASSERT_AT(172, sizeof(CThingMap) == 0x34);
#if defined(FABLE_RETAIL_CTHINGSEARCHTOOLS_BESTROUGH_BODY) || defined(FABLE_RETAIL_CTHINGSEARCHTOOLS_ORIGINAL_ROUGHAREA) || defined(FABLE_RETAIL_CTHINGSEARCHTOOLS_ROUGHAREABODY) || defined(FABLE_RETAIL_CTHINGSEARCHTOOLS_TCSINROUGHAREA_BODY)
extern long MaxLayers;
class CLayerInfo {public:long Size,ScaleShift;CRGBColour UsedColour,UnusedColour;};
extern const CLayerInfo LayerInfo[];
}
#else
// NF103 (round 10, header claim): the stand-ins g_NoMapwhoLevels / LayerInfo_0137dad8 / SearchCount_013b89a8 / SearchWork_013b89ac /
// SearchID_013b89b0 that stood here are retired (no landed row uses them through this header): NThingMap::MaxLayers / LayerInfo and
// the CThingSearchTools statics are declared above and in engine/CThingSearchTools.h.
}
#endif
#endif

#endif
#if defined(FABLE_RETAIL_CTHINGMAP_INITLAYERINFO) && !defined(FABLE_RETAIL_CTHINGMAP_INITLAYERINFO_DECLARED)
#define FABLE_RETAIL_CTHINGMAP_INITLAYERINFO_DECLARED
// hand4e opt-in (row 0x006379D0): the thing_map_manager.cpp layer globals and their initialiser. Ego_r.pdb / FableWin.pdb
// ?InitLayerInfo@NThingMap@@YIXXZ (thing_map_manager.obj #3), ?MaxLayerCellSize@NThingMap@@3JA (FableWin public; retail 0x013BA84C),
// ?MaxLayers@NThingMap@@3JA (0x013BA848). Declarations only; use with FABLE_RETAIL_MAP_VALIDATE + FABLE_RETAIL_CTHINGMAP_LAYERINFO
// (NThingMap::LayerInfo 0x0137DAD8).
namespace NThingMap {
extern long MaxLayerCellSize;
void FABLE_FASTCALL InitLayerInfo();
}
#endif
#endif // FABLE_RETAIL_NTHINGMAP_LAYERINFO_ONLY (the whole header above)
#ifdef FABLE_RETAIL_NTHINGMAP_LAYERINFO_ONLY
#ifndef FABLE_ENGINE_NTHINGMAP_LAYERINFO_ONLY_H
#define FABLE_ENGINE_NTHINGMAP_LAYERINFO_ONLY_H
// NF100 opt-in (round 9, q11463 / q11282): the layer table alone, for the landed rough-area rows that still model the rest of NThingMap
// (CThingMap, CMapwhoLevelInfo, CThingMapCell ...) locally. With this macro the header declares ONLY NThingMap::CLayerInfo (Ego_r.pdb record,
// 0x10 bytes: Size +0, ScaleShift +4, UsedColour +8, UnusedColour +0xC; FableWin.pdb ??0CLayerInfo@NThingMap@@QAE@JJABVCRGBColour@@0@Z) and
// NThingMap::LayerInfo (Ego_d.pdb data symbol ?LayerInfo@NThingMap@@3QBVCLayerInfo@1@B, retail 0x0137DAD8; the landed 0x0085D180 / 0x006379D0 /
// 0x00436500 bind it), the same declarations as the FABLE_RETAIL_CTHINGMAP_LAYERINFO block, and none of the classes above, so it cannot
// clash with a row's pre-existing local NThingMap model. A TU that defines it never sees the rest of this header.
#include "engine/CRGBColour.h"
namespace NThingMap {
class CLayerInfo {public:long Size,ScaleShift;CRGBColour UsedColour,UnusedColour;};
extern const CLayerInfo LayerInfo[];                         // 0x0137DAD8
}
#endif
#endif
