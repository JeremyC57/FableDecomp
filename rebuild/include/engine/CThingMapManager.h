#ifndef FABLE_ENGINE_CTHINGMAPMANAGER_H
#define FABLE_ENGINE_CTHINGMAPMANAGER_H
#ifdef FABLE_RETAIL_CTHINGMAPMANAGER
// Retail opt-in (chunk 761, row 0x0071A790 ~CTCMapwho): the class lives in namespace NThingMap (Ego_r.pdb / FableWin.pdb
// ?RemoveThing@CThingMapManager@NThingMap@@QAEXAAVCTCMapwho@@@Z etc.). Declarations only for the public members the CTCMapwho
// TU calls, all bound by the retail CTCMapwho bodies: IsToBePlacedInMapwho 0x00637F40 (IsToBePlacedInMapwho 0x0071A6D0 passes
// this + pos), RemoveThing 0x00637A10 (RemoveFromMapwho 0x0071A730 pushes this only), PlaceThing 0x00637FC0 (PlaceInMapwho
// 0x0071A710 pushes pos then this; MoveInMapwho 0x0071A750 calls RemoveThing then PlaceThing). Layout is not modelled here.
#ifdef FABLE_RETAIL_CTHINGMAPMANAGER_PLACE_PASS27
#include "engine/NThingMap_CThingMap.h"
#include "engine/CArray.h"
class CWorld;
#endif
class CTCMapwho;
class C3DVector;
#ifdef FABLE_RETAIL_CTHINGMAPMANAGER_GETALLACTIVETHINGMAPSINAREA
#include "stlport/fable_containers.h"
class C2DBoxI;
#endif
#ifdef FABLE_RETAIL_CTHINGMAPMANAGER_DEBUGDRAW
class C2DCoordI;
#endif
namespace NThingMap {
class CThingMap;
#ifdef FABLE_RETAIL_CTHINGMAPMANAGER_PLACE_PASS27
class CMapCellPosInfo;
class CMapCellPosInfoGroup;
class CThingMapManager : public CBaseClassNonCopyable {
protected:
    class CThingMapInfo {
    public:
        CThingMap* PThingMap;
        long RefCount;
    };
    friend class CMapCellPosInfo;
    CWorld* PWorld;
    CArray<CThingMapInfo> ThingMaps;
    CArray<CThingMapInfo*> ActiveThingMaps;
    std::set<long> ActiveGameMaps;
    long NoThings;
    C2DExtentsI Dimensions;
#ifdef FABLE_RETAIL_CTHINGMAPMANAGER_REMOVEMAPWHONODEFROMCELL
    // Opt-in (rows 0x00637980, 0x00637A10): all three PDBs, protected. Declaration only: no layout change.
    void RemoveMapwhoNodeFromCell(CThingMapCell& cell, CMapwhoNode& node);   // 0x00637980
#endif
    unsigned char GetThingMapwhoLevel(float radius) const;
    const CThingMapInfo* PeekMapInfoAt(const C2DCoordI&) const;
    void InitPos(const C2DCoordI&,CMapCellPosInfo&,long) const;
    void GetThingLayerCellPositions(float radius,const C2DVector& pos,long layer,CMapCellPosInfoGroup& group) const;
    CThingMapCell& GetCell(const CThingMapInfo* info,long layer,const C2DCoordI& pos);
    void GetCellsForThingLayerCellPositions(CMapCellPosInfoGroup& group);
#ifdef FABLE_RETAIL_CTHINGMAPMANAGER_CLEAR_DECL
    // Ego_r.pdb 0x00679090 / FableWin.pdb 0x0221F4F0 ?Clear@CThingMapManager@NThingMap@@IAEXXZ (protected). Declaration only.
    void Clear();                                                        // 0x006380C0
#endif
#ifdef FABLE_RETAIL_CTHINGMAPMANAGER_SETGAMEMAPACTIVE
    // Add-only opt-in (DEF69, row 0x00638180): Ego_r.pdb 0x00678AF0 / FableWin.pdb 0x02220B50
    // ?SetGameMapActive@CThingMapManager@NThingMap@@IAEXJ@Z (protected; `ActiveGameMaps.insert(game_map)`). Declaration only.
    void SetGameMapActive(long game_map);                                // 0x00638180
#endif
#ifdef FABLE_RETAIL_CTHINGMAPMANAGER_GAMEMAPS
    // Add-only opt-in (DEF70, rows 0x006381A0 / 0x00638340): Ego_r.pdb 0x00678D00 / FableWin.pdb 0x0221F850
    // ?AddGameMapWithArea@CThingMapManager@NThingMap@@IAEXJABVC2DBoxI@@@Z and Ego_r.pdb 0x00678E80 / FableWin.pdb 0x02220B90
    // ?SetGameMapInactive@CThingMapManager@NThingMap@@IAEXJ@Z (both protected). Declarations only.
    void AddGameMapWithArea(long game_map, const C2DBoxI& area);         // 0x006381A0
    void SetGameMapInactive(long game_map);
#endif
    void AddMapwhoNodeToCell(CThingMapCell& cell,CMapwhoNode& node) {
        CMapwhoNode* pfirst_node = cell.PFirstNode;
        node.PPrevious = 0;
        node.PNext = pfirst_node;
        if (pfirst_node) pfirst_node->PPrevious = &node;
        cell.PFirstNode = &node;
        node.PCell = &cell;
    }
#else
class CThingMapManager {
#endif
public:
#if defined(FABLE_RETAIL_CTHINGMAPMANAGER_CTOR_DTOR) && defined(FABLE_RETAIL_CTHINGMAPMANAGER_PLACE_PASS27)
    // Opt-in (rows 0x005191E0, 0x0051A080): all three PDBs, public. Declarations only: no layout change.
    CThingMapManager();                                                  // 0x005191E0
    virtual ~CThingMapManager();                                         // 0x0051A0A0
#endif
#ifdef FABLE_RETAIL_CTHINGMAPMANAGER_DEBUGDRAW
 // Retail opt-in (Codex pass18): both PDBs and original donor022222a0 caller.
 CThingMap* GetThingMapAt(const C2DCoordI&) const;
 void DebugDraw(const C2DCoordI&,long) const;
#endif
#ifdef FABLE_RETAIL_CTHINGMAPMANAGER_INIT
    // Retail opt-in (chunk H40g, row 0x00507C30; re-based by agent wfE10): the landed NThingMap::CThingMapManager::Init 0x00638540
    // (the world pushed last, then the map count: 0x00509596). Declaration only; needs `class CWorld;` before the header.
    void Init(CWorld* world, long maps);
#endif
#ifdef FABLE_RETAIL_CTHINGMAPMANAGER_GETALLACTIVETHINGMAPSINAREA
    // NF94 opt-in (round 8, q11280 row 0x0049C6F0 CThingSearchTools::GetAllThingMapsInArea): Ego_r.pdb
    // ?GetAllActiveThingMapsInArea@CThingMapManager@NThingMap@@QBEXABVC2DBoxI@@AAV?$vector@PAVCThingMap@NThingMap@@V?$allocator@PAVCThingMap@NThingMap@@@std@@@std@@@Z
    // (out of line at 0x006384B0, the landed row; the tail jump at 0x0049C6F3). Declaration only.
    void GetAllActiveThingMapsInArea(const C2DBoxI& area, std::vector<CThingMap*>& maps) const;   // 0x006384B0
#endif
#ifdef FABLE_RETAIL_LEVEL_LOADER_OBJECT_LOAD_PASS29
    void AddGameMap(long);
#endif
#ifdef FABLE_RETAIL_CTHINGMAPMANAGER_GAMEMAPS
    // Add-only opt-in (DEF70): Ego_r.pdb 0x00678F40 / FableWin.pdb 0x0221FF20 ?RemoveGameMap@CThingMapManager@NThingMap@@QAEXJ@Z and, where the
    // PASS29 declaration above is not requested, Ego_r.pdb 0x00678F10 / FableWin.pdb 0x0221F600 ?AddGameMap@CThingMapManager@NThingMap@@QAEXJ@Z.
    void RemoveGameMap(long game_map);                                   // 0x00638340
#ifndef FABLE_RETAIL_LEVEL_LOADER_OBJECT_LOAD_PASS29
    void AddGameMap(long game_map);                                      // 0x00638310
#endif
#endif
    bool IsToBePlacedInMapwho(const CTCMapwho&, const C3DVector&) const; // 0x00637F40
    void PlaceThing(CTCMapwho&, const C3DVector&);                       // 0x00637FC0
    void RemoveThing(CTCMapwho&);                                        // 0x00637A10
};
#ifdef FABLE_RETAIL_CTHINGMAPMANAGER_PLACE_PASS27
class CMapCellPosInfo {
public:
    const CThingMapManager::CThingMapInfo* PMapInfo;
    C2DCoordI LocalPos;
    CThingMapCell* PCell;
    CMapCellPosInfo() {}
};
class CMapCellPosInfoGroup {
public:
    long Layer;
    CMapCellPosInfo TLPos,TRPos,BLPos,BRPos;
};
FABLE_STATIC_ASSERT_AT(93, sizeof(CThingMapManager)==0x38);
FABLE_STATIC_ASSERT_AT(94, sizeof(CMapCellPosInfoGroup)==0x44);
#endif
}
#else
// GENERATED by tools/decomp_pipeline/gen_class_headers.py -- do not edit by hand.
// Donor: Ego_r.pdb (ghidra_out/struct_layouts_egor.tsv) sizeof CThingMapManager = 0x44.
// Container layout: retail STLport 4.6 (list 4, vector/map/set/string/CArray 0xc, deque 0x28, CVectorMap 0x10, bases from Fable.exe RTTI): sizeof CThingMapManager = 0x38.
// Retail evidence: 0 trusted landed function(s); reconciliation clean.
// Members are original Lionhead names; `_pad_*` are unnamed bytes; opaque
// `unsigned char X[N]` members carry their real (composite/template) type in a comment.
#include <stddef.h>
#include "rebuild_abi.h"

class CWorld;

#pragma pack(push, 1)
struct CThingMapManager {
    void*         __vftable;                                 // +0x00 vptr, or first dword of a flattened base subobject
    CWorld*       PWorld;                                    // +0x04
    unsigned char ThingMaps[0xc];                            // +0x08 CArray<NThingMap::CThingMapManager::CThingMapInfo>
    unsigned char ActiveThingMaps[0xc];                      // +0x14 CArray<NThingMap::CThingMapManager::CThingMapInfo_*>
    unsigned char ActiveGameMaps[0xc];                       // +0x20 set<long,std::less<long>,std::allocator<long>_>
    long          NoThings;                                  // +0x2c
    long          Dimensions_X;                              // +0x30 C2DExtentsI::X
    long          Dimensions_Y;                              // +0x34 C2DExtentsI::Y
};
#pragma pack(pop)

FABLE_STATIC_ASSERT_AT(53, sizeof(CThingMapManager) == 0x38);
FABLE_STATIC_ASSERT_AT(54, offsetof(CThingMapManager, __vftable) == 0x0);
FABLE_STATIC_ASSERT_AT(55, offsetof(CThingMapManager, PWorld) == 0x4);
FABLE_STATIC_ASSERT_AT(56, offsetof(CThingMapManager, ThingMaps) == 0x8);
FABLE_STATIC_ASSERT_AT(57, offsetof(CThingMapManager, ActiveThingMaps) == 0x14);
FABLE_STATIC_ASSERT_AT(58, offsetof(CThingMapManager, ActiveGameMaps) == 0x20);
FABLE_STATIC_ASSERT_AT(59, offsetof(CThingMapManager, NoThings) == 0x2c);
FABLE_STATIC_ASSERT_AT(60, offsetof(CThingMapManager, Dimensions_X) == 0x30);
FABLE_STATIC_ASSERT_AT(61, offsetof(CThingMapManager, Dimensions_Y) == 0x34);

#endif // FABLE_RETAIL_CTHINGMAPMANAGER

#endif // FABLE_ENGINE_CTHINGMAPMANAGER_H
