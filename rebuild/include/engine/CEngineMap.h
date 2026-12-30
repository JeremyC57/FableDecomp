#ifndef FABLE_ENGINE_CENGINEMAP_H
#define FABLE_ENGINE_CENGINEMAP_H
#include "engine/C3DBoundingBox.h"
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CEngineStaticMapFileBlockManager.h"
#include "engine/CArray.h"
#include "engine/C2DCoordI.h"
#ifdef FABLE_RETAIL_CENGINEMAP_PEEK
#include "engine/GFFloatToLongNear.h"
#endif
class CEngineLandscapeMap;
class CLocalDetailCacheMap;
class CIDrawMap;
class CEngineStaticMapEdgeHeights;
class CDataInputStream;
// Layout: complete original member set from Ego_r TPI 0x5a932. Retail
// uses 12-byte vectors/maps rather than the donor 16-byte containers.
// Native OpenRetailStaticMap confirms +0x1c name,+0x20 state,+0x24 bounds,
// +0x3c counted entry and +0x44 block manager. This row is static.
class CEngineMap {
public:
    enum STATIC_MAP_OPEN_STATE {
        STATIC_MAP_OPEN_STATE_CLOSED=0,
        STATIC_MAP_OPEN_STATE_OPEN_FOR_USE=1,
        STATIC_MAP_OPEN_STATE_OPEN_FOR_UPDATE=2
    };
    CEngineMap(const CIDrawMap*,long,long,long,long,long,CCharString,bool);
    ~CEngineMap();
#ifdef FABLE_RETAIL_CENGINEMAP_OPENRETAILSTATICMAP_PASS26
    // Original Ego_d/FableWin method, actual caller donor02d62360; declaration only.
    void OpenRetailStaticMap(class CStaticMapBankFile&, class CDataInputStream&,
        std::map<CCharString,long>&);
#endif
#ifdef FABLE_RETAIL_CENGINEMAP_OPENDEVELOPMENTSTATICMAP
    // NF65 overlay opt-in (row 0x00B42750 CEngineWorldMap::OpenStaticMaps): Ego_r.pdb 0x009E31E0
    // ?OpenDevelopmentStaticMap@CEngineMap@@QAEXAAVCStaticMapBankFile@@W4STATIC_MAP_OPEN_STATE@1@@Z (public), out of line at 0x00B42530 (the
    // landed self row). Declaration only.
    void OpenDevelopmentStaticMap(class CStaticMapBankFile& file, STATIC_MAP_OPEN_STATE state);   // 0x00B42530
#endif
#ifdef FABLE_RETAIL_CENGINEMAP_CLOSESTATICMAP
    // NF76 opt-in (row 0x00B42530 CEngineMap::OpenDevelopmentStaticMap): Ego_r.pdb 0x009E3120 ?CloseStaticMap@CEngineMap@@QAEXXZ (public,
    // out of line at 0x00B3EF40: `mov ecx,esi ; call` at 0x00B42549). Declaration only.
    void CloseStaticMap();                                               // 0x00B3EF40
#endif
#ifdef FABLE_RETAIL_CENGINEMAP_ONGAMEMAPLOADED
    // NF56 opt-in (row 0x00B401E0 CEngineWorldMap::OnGameMapLoaded, which expands both): Ego_r.pdb / FableWin.pdb
    // ?SetGameMap@CEngineMap@@QAEXPBVCIDrawMap@@@Z (the GameMap +0x08 store) and ?OnGameMapLoaded@CEngineMap@@QAEXJ@Z (Ego_r.pdb 0x009DD5D0 /
    // FableWin.pdb 0x02D5C390; retail has no out-of-line copy: 0x00B401E0 expands it). The row supplies the inline body. Declarations
    // (+ the one-store setter); no layout change.
    void SetGameMap(const CIDrawMap* map) { GameMap = map; }
    void OnGameMapLoaded(long index);
#endif
#ifdef FABLE_RETAIL_CENGINEMAP_ONGAMEMAPUNLOADED
    // NF160 opt-in (row 0x00B40230 CEngineWorldMap::OnGameMapUnloaded, which expands it): Ego_r.pdb 0x009DD2B0 / FableWin.pdb 0x02D5C630
    // ?OnGameMapUnloaded@CEngineMap@@QAEXXZ (no retail out-of-line copy: 0x00B40230 tests LandscapeMap +0x00, calls its
    // OnGameMapUnloaded 0x00BDBFF0 and clears GameMap +0x08). The row supplies the inline body. Declaration only.
    void OnGameMapUnloaded();
#endif
#ifdef FABLE_RETAIL_CENGINEMAP_SETMAPVISIBILITY
    // NF160 opt-in (rows 0x00B42390 / 0x00B423B0 CEngineWorldMap::SetMapVisibility / SetMapVisibilityAllMaps): Ego_r.pdb 0x009E2440 /
    // FableWin.pdb 0x02D5B370 ?SetMapVisibility@CEngineMap@@QAEXAAV?$list@PAVCEngineMap@@V?$allocator@PAVCEngineMap@@@std@@@std@@_N@Z, out of
    // line at 0x00B41DB0 (both callers pass the world map's VisibleMapList +0x2C). Declaration only; needs stlport/fable_containers.h first.
    void SetMapVisibility(std::list<CEngineMap*>& visible_maps, bool visible);   // 0x00B41DB0
#endif
#ifdef FABLE_RETAIL_CENGINEMAP
    // Retail opt-in (chunk 723): the inline LandscapeMap accessors (Ego_r.pdb / FableWin.pdb ?GetLandscapeMap@CEngineMap@@QBEPAVCEngineLandscapeMap@@XZ,
    // ?SetLandscapeMap@CEngineMap@@QAEXPAVCEngineLandscapeMap@@@Z); ~CEngineLandscapeRenderer 0x00B67920 expands both on +0x00.
    CEngineLandscapeMap* GetLandscapeMap() const { return LandscapeMap; }
    void SetLandscapeMap(CEngineLandscapeMap* map) { LandscapeMap = map; }
#endif
#ifdef FABLE_RETAIL_CENGINEMAP_SETLOCALDETAILCACHEMAP_ONE
    // Opt-in (row 0x00B59800, which expands both): Ego_d.pdb and FableWin.pdb, public. No layout change.
#ifndef FABLE_RETAIL_CENGINEMAP_LOCALDETAILCACHEMAP
    CLocalDetailCacheMap* GetLocalDetailCacheMap() const { return LocalDetailCacheMap; }
#endif
    void SetLocalDetailCacheMap(CLocalDetailCacheMap* cache_map) { LocalDetailCacheMap = cache_map; }
#endif
#ifdef FABLE_RETAIL_CENGINEMAP_LOCALDETAILCACHEMAP
    // Opt-in (kit C_NHEAD_3, rows 0x00B599C0 / 0x00B59A30, which expand it): Ego_d.pdb and FableWin.pdb ?GetLocalDetailCacheMap@CEngineMap@@QBEPAVCLocalDetailCacheMap@@XZ.
    CLocalDetailCacheMap* GetLocalDetailCacheMap() const { return LocalDetailCacheMap; }
#endif
#ifdef FABLE_RETAIL_CENGINEMAP_PEEK
    // Retail opt-in (chunk 1013b, rows 0x00B43720 PeekThemeId / 0x00B43870 PeekThemeBlend / 0x00B439C0 PeekLandscapeHeight):
    // the FableWin.pdb inline accessors ?PeekWidth / ?PeekHeight / ?PeekWorldX / ?PeekWorldY @CEngineMap@@QBEJXZ (the unsigned
    // short members widened to long: `movzx`), ?PeekGameMap@CEngineMap@@QBEPBVCIDrawMap@@XZ and ?MapHasDataAtPoint@CEngineMap@@
    // QBE_NJJ@Z (out of line in FableWin only; Ego_r.pdb has no copy, so it is always expanded in release), the three Peek
    // members (Ego_r + FableWin ?PeekThemeId@CEngineMap@@QBEJJJJ@Z, Ego_r ?PeekThemeBlend@CEngineMap@@QBEEJJJ@Z, Ego_r + FableWin
    // ?PeekLandscapeHeight@CEngineMap@@QBEMJJ@Z) and the private inline ?QuantiseLandscapeHeight@CEngineMap@@ABEMM@Z (FableWin).
    long PeekWidth() const { return MapWidth; }
    long PeekHeight() const { return MapHeight; }
#ifdef FABLE_RETAIL_LANDSCAPE_BUILD_DEFAULT_SECTION_PASS28
    // FableWin PeekWorldPosition and Ego_r MapWorldPosition, loaded at +0x0c in 0x00BE6880.
    const C3DVector& PeekWorldPosition() const { return MapWorldPosition; }
#endif
    long PeekWorldX() const { return WorldPosX; }
    long PeekWorldY() const { return WorldPosY; }
    const CIDrawMap* PeekGameMap() const { return GameMap; }
    // engine_world_map_inline.hpp 134-158 (FableWin.pdb).
#ifdef FABLE_RETAIL_CENGINEMAP_PEEK_FORCEINLINE
    FABLE_FORCEINLINE
#endif
    bool MapHasDataAtPoint(long xp, long yp) const
    {
        if (xp >= MapWidth || yp >= MapHeight || xp < 0 || yp < 0)
            return false;
        if (GameMap)
            return true;
        return false;
    }
    long PeekThemeId(long xp, long yp, long level) const;
    unsigned char PeekThemeBlend(long xp, long yp, long level) const;
    float PeekLandscapeHeight(long xp, long yp) const;
#ifdef FABLE_RETAIL_CENGINEMAP_PEEKNORMAL
    // Nested opt-in (chunk 1013b, row 0x00B3FC40): Ego_r.pdb / FableWin.pdb ?PeekMapNormal@CEngineMap@@QBE?AVC3DVector@@JJ@Z (retail
    // 0x00B3F5E0) and ?PeekInterpolatedMapNormal@CEngineMap@@QBE?AVC3DVector@@MM@Z (the row).
    C3DVector PeekMapNormal(long xp, long yp) const;
    C3DVector PeekInterpolatedMapNormal(float xp, float yp) const;
#endif
#ifdef FABLE_RETAIL_CENGINEMAP_PEEKWATER
    // Nested opt-in (chunk 1013b, row 0x00B41770 PeekInterpolatedWaterHeight): Ego_r.pdb / FableWin.pdb ?PeekHasWater@CEngineMap@@QBE_NJJ@Z
    // (retail 0x00B412A0), ?PeekHasWaterFast@..@@QBE_NJJ@Z (0x00B40260), ?PeekWaterDepth@..@@QBEMJJ@Z (0x00B40BD0) and the row itself.
    bool PeekHasWater(const long mapx, const long mapy) const;
#ifdef FABLE_RETAIL_MAP_WATER_TYPE_PASS29
    EWaterType PeekWaterType(long mapx,long mapy) const;
#endif
    bool PeekHasWaterFast(const long mapx, const long mapy) const;
    float PeekWaterDepth(const long mapx, const long mapy) const;
    float PeekInterpolatedWaterHeight(const long mapx, const long mapy, const long distance_to_look) const;
    // ?PeekInterpolatedWaterDepth@CEngineMap@@QBEMJJJ@Z (Ego_r.pdb / FableWin.pdb, retail 0x00B41C30).
    float PeekInterpolatedWaterDepth(const long mapx, const long mapy, const long distance_to_look) const;
#endif
#ifdef FABLE_RETAIL_CENGINEMAP_PEEKWATERHEIGHT
    // hand3c opt-in (row 0x00B41A80): Ego_r.pdb / FableWin.pdb ?PeekWaterHeight@CEngineMap@@QBEMJJ@Z (retail 0x00B41A80, `ret 8`).
    float PeekWaterHeight(const long mapx, const long mapy) const;
#endif
private:
    // 0x00B43AF2: `fmul [128.0f] ; fstp/fld ; fistp ; fild ; fmul [1/128.0f]` -- heights snap to 1/128 of a unit.
    float QuantiseLandscapeHeight(float height) const
    {
        return (float)GFFloatToLongNear(height * 128.0f) * (1.0f / 128.0f);
    }
#endif
private:
    // Layout: original nested struct TPI 0x5a920/complete record. Every
    // destination offset is directly checked against this row's stores.
    struct CStaticMapInfoBlock {
        long VersionID,BankFileIndex,EdgeHeightFilePtr,EdgeHeightFileSize;
        long LandscapeMapPtr,LocalDetailMapPtr,ChecksumBlockFilePtr,ChecksumBlockFileSize;
        long MapWidth,MapHeight,WorldX,WorldY,Quality,ShorePointArraySize,ShorePointArrayStart;
        unsigned long LevelChecksum;
        C3DBoundingBox CameraMapBounds;
        long HeaderEndPtr;
    };
    static void __fastcall ReadMapInfoBlock(CStaticMapInfoBlock&,CDataInputStream&);
    CEngineLandscapeMap* LandscapeMap;
    CLocalDetailCacheMap* LocalDetailCacheMap;
    const CIDrawMap* GameMap;
    C3DVector MapWorldPosition;
    long MapUID;
    CCharString StaticMapName;
    STATIC_MAP_OPEN_STATE StaticMapOpenState;
    C3DBoundingBox CameraMapBounds;
    CCountedPointer<CBankFileAsyncEntry> AsyncFileEntry;
    CEngineStaticMapFileBlockManager FileBlockManager;
    std::list<CEngineMap*>::iterator VisibleMapListIterator;
    unsigned short MapWidth,MapHeight,WorldPosX,WorldPosY;
    bool IsInVisibleMapList;
    CEngineStaticMapEdgeHeights* EdgeHeights;
    CArray<C2DCoordI> ShorePoints;
    bool ShorePointsLoadedForThisMap,MapChecksumPassed,DefChecksumPassed,NeedsRebuild;
    long EdgeHeightFilePtr,EdgeHeightFileSize,ShorePointFilePtr,ShorePointFileSize;
    CArray<long> StaticMapGenerationVisibilityInfoObservingMaps;
};
#ifdef FABLE_RETAIL_CENGINEMAP_PEEK_BODIES
// The bodies of engine_world_map_inline.hpp (FableWin.pdb line numbers): PeekThemeId 163-190, PeekThemeBlend 195-222, PeekLandscapeHeight
// 228-262; names of the parameters and of the local `map` from the same PDB. A cell outside this map, or a map without its game map, is
// looked up in the map that holds the world cell (the self call: a loop in the out-of-line copy, a call of that copy where the body is
// expanded), else clamped to this map's edge. GetMap takes world coordinates and subtracts the map offset itself.
// - One text for all users: the copies 0x00B43720, 0x00B43870, 0x00B439C0 and the bodies expanded in the CEngineMap rows of
//   engine_world_map.cpp and in the CEngineWeatherRenderer rows of engine_weather_renderer.cpp.
// - Plain inline: other files call the copy (CWaterPatchMesh::GetWaterType 0x00BEAB40 calls 0x00B43720 three times). The CEngineMap file
//   expands them by its /d2inlT<N>. FABLE_RETAIL_CENGINEMAP_PEEK_FORCEINLINE (engine_weather_renderer.cpp only) forces MapHasDataAtPoint,
//   PeekLandscapeHeight and CEngineWorldMap::GetMap(x, y): see the Inline-budget line of CEngineWeatherRenderer::ClipBoxToCamera 0x00B51F60.
// Needs FABLE_RETAIL_CENGINEMAP_PEEK, FABLE_RETAIL_CIDRAWMAP(_DRAW) and FABLE_RETAIL_CENGINEWORLDMAP(_GETMAPXY).
#include "engine/CEngineWorldMap.h"
#include "engine/CIDrawMap.h"
namespace NEngineInternal { extern CEngineWorldMap* GPEngineWorldMap; }   // 0x01436E8C

inline long CEngineMap::PeekThemeId(long xp, long yp, long level) const
{
    if (!MapHasDataAtPoint(xp, yp)) {
        CEngineMap* map = NEngineInternal::GPEngineWorldMap->GetMap(WorldPosX + xp, WorldPosY + yp);
        if (map && map->MapHasDataAtPoint(WorldPosX + xp - map->WorldPosX, WorldPosY + yp - map->WorldPosY))
            return map->PeekThemeId(WorldPosX + xp - map->WorldPosX, WorldPosY + yp - map->WorldPosY, level);
        if (xp < 0)
            xp = 0;
        else if (xp > MapWidth - 1)
            xp = MapWidth - 1;
        if (yp < 0)
            yp = 0;
        else if (yp > MapHeight - 1)
            yp = MapHeight - 1;
    }
    if (GameMap)
        return GameMap->DrawGetEngineThemeAt(xp, yp, level);
    return 0;
}

inline unsigned char CEngineMap::PeekThemeBlend(long xp, long yp, long level) const
{
    if (!MapHasDataAtPoint(xp, yp)) {
        CEngineMap* map = NEngineInternal::GPEngineWorldMap->GetMap(WorldPosX + xp, WorldPosY + yp);
        if (map && map->MapHasDataAtPoint(WorldPosX + xp - map->WorldPosX, WorldPosY + yp - map->WorldPosY))
            return map->PeekThemeBlend(WorldPosX + xp - map->WorldPosX, WorldPosY + yp - map->WorldPosY, level);
        if (xp < 0)
            xp = 0;
        else if (xp > MapWidth - 1)
            xp = MapWidth - 1;
        if (yp < 0)
            yp = 0;
        else if (yp > MapHeight - 1)
            yp = MapHeight - 1;
    }
    if (GameMap)
        return GameMap->DrawGetEngineBlendAt(xp, yp, level);
    return 0;
}

#ifdef FABLE_RETAIL_CENGINEMAP_PEEK_FORCEINLINE
FABLE_FORCEINLINE
#else
inline
#endif
float CEngineMap::PeekLandscapeHeight(long xp, long yp) const
{
    if (!MapHasDataAtPoint(xp, yp)) {
        CEngineMap* map = NEngineInternal::GPEngineWorldMap->GetMap(WorldPosX + xp, WorldPosY + yp);
        if (map && map->MapHasDataAtPoint(WorldPosX + xp - map->WorldPosX, WorldPosY + yp - map->WorldPosY))
            return map->PeekLandscapeHeight(WorldPosX + xp - map->WorldPosX, WorldPosY + yp - map->WorldPosY);
        if (xp < 0)
            xp = 0;
        else if (xp > MapWidth - 1)
            xp = MapWidth - 1;
        if (yp < 0)
            yp = 0;
        else if (yp > MapHeight - 1)
            yp = MapHeight - 1;
    }
    if (GameMap)
        return QuantiseLandscapeHeight(GameMap->DrawBlockGetSizeZAt(xp, yp, 1.0f));
    return 0.0f;
}
#ifdef FABLE_RETAIL_CENGINEWORLDMAP_PEEKLANDSCAPE
// Retail opt-in (row 0x00B52DD0 CEngineWeatherRenderer::ClipBoxToLandscape, which expands both four times): engine_world_map_inline.hpp
// 361-392 ?MapHasDataAtPoint@CEngineWorldMap@@QBE_NJJ@Z and 347-356 ?PeekLandscapeHeight@CEngineWorldMap@@QBEMJJ@Z (FableWin.pdb). A world cell on a
// map edge belongs to up to four maps, so MapHasDataAtPoint asks the grid for the map owning (x, y), then (x - 1, y), (x, y - 1) and
// (x - 1, y - 1) (0x00B52E73..0x00B530D0); PeekLandscapeHeight asks only for (x, y) and reads 0 off the maps (0x00B530D8..0x00B53242).
FABLE_FORCEINLINE bool CEngineWorldMap::MapHasDataAtPoint(long xp, long yp) const
{
    CEngineMap* map = GetMap(xp, yp);
    if (map)
        return map->MapHasDataAtPoint(xp - map->PeekWorldX(), yp - map->PeekWorldY());
    map = GetMap(xp - 1, yp);
    if (map)
        return map->MapHasDataAtPoint(xp - map->PeekWorldX(), yp - map->PeekWorldY());
    map = GetMap(xp, yp - 1);
    if (map)
        return map->MapHasDataAtPoint(xp - map->PeekWorldX(), yp - map->PeekWorldY());
    map = GetMap(xp - 1, yp - 1);
    if (map)
        return map->MapHasDataAtPoint(xp - map->PeekWorldX(), yp - map->PeekWorldY());
    return false;
}

FABLE_FORCEINLINE float CEngineWorldMap::PeekLandscapeHeight(long xp, long yp) const
{
    CEngineMap* map = GetMap(xp, yp);
    if (map)
        return map->PeekLandscapeHeight(xp - map->PeekWorldX(), yp - map->PeekWorldY());
    return 0.0f;
}
#endif
#endif
#endif
