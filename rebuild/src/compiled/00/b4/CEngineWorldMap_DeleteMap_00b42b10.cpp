// CEngineWorldMap::DeleteMap(long index) -- tear down one engine map: detach its game map, drop it from the visible-map list, tell its landscape and local-detail maps it is hidden, unlink it from the world grid, the landscape renderer and the local-detail generator, delete it, clear its slot and trim trailing empty slots from MapList
// Leaf: ?DeleteMap@CEngineWorldMap@@QAEXJ@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00B42B10, length 352 bytes (with int3 padding; body 0x156), `ret 4`.
// PDB: ?DeleteMap@CEngineWorldMap@@QAEXJ@Z.
// Callees: CEngineLandscapeMap @ 0x00BDBFF0 (no-argument member; manifest "$E2", named OnGameMapUnloaded after the PDB
//   method list, unconfirmed), CEngineLandscapeMap::OnMapVisibilityChanged(bool) @ 0x00BDC3C0, CLocalDetailCacheMap::
//   OnMapVisibilityChanged(bool) @ 0x00BDE160, CEngineWorldMap::UnlinkMapFromWorld(CEngineMap*, long) @ 0x00B3EE80,
//   CEngineLandscapeRenderer::DeleteMap(CEngineMap*) @ 0x00B67180 (global @ 0x01436EA8), the local-detail generator's
//   map removal @ 0x00B59840 (global @ 0x01436E88; manifest label "WorldFrameUpdate" is propagated), ~CEngineMap @ 0x00B42A90
//   (manifest "~CBankFileEntryUpdateData", propagated), operator delete @ 0x00BFE9BC, free @ 0x00BFEA14 (list node),
//   memmove @ 0x00BFEAE6, the MapList fill-insert @ 0x00B43F80 (vector<CEngineMap*>::_M_fill_insert).
// Header: the class is that of engine/CEngineWorldMap.h (block FABLE_RETAIL_CENGINEWORLDMAP, the retail layout); CEngineMap and its two maps are modelled here.
// Layout: CEngineWorldMap as the landed CloseStaticMap 0x00B40000 (Map +0x0c, MapList +0x20, VisibleMapList's node
//   pointer +0x2c: retail 12-byte std::vector<CEngineMap*>, STLport list); CEngineMap = Ego_r.pdb less 4 after +0x3c (LandscapeMap +0,
//   LocalDetailCacheMap +4, GameMap +8, VisibleMapListIterator +0x58, IsInVisibleMapList +0x64).
// Shape: every MapList[index] access re-reads the std::vector<CEngineMap*>; the visible-list erase is the inlined STLport list erase
//   (unlink, free the node) and the iterator is reset to end(); the trailing trim is `while (size && back() == 0)
//   resize(size() - 1)` with the STLport resize/erase/__copy_trivial inlines and a zero temporary in the dead index slot.
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CENGINEWORLDMAP
#define FABLE_RETAIL_CENGINEWORLDMAP_VISIBLEMAPLIST
#define FABLE_RETAIL_CENGINEWORLDMAP_LINKMAPS_ONE
#define FABLE_RETAIL_CENGINEWORLDMAP_DELETEMAP_ONE
#include "stlport/fable_containers.h"
#include "engine/CEngineWorldMap.h"
class CEngineMap;

class CEngineLandscapeMap { public:
    void OnGameMapUnloaded();                       // 0x00BDBFF0
    void OnMapVisibilityChanged(bool visible);      // 0x00BDC3C0
};
class CLocalDetailCacheMap { public:
    void OnMapVisibilityChanged(bool visible);      // 0x00BDE160
};
class CEngineLandscapeRenderer { public:
    void DeleteMap(CEngineMap* map);                // 0x00B67180
};
namespace NEngineInternal { extern CEngineLandscapeRenderer* GPLandscapeRenderer; }   // 0x01436EA8 (Ego_r / FableWin / Ego_d PDB spelling)
class CEngineLocalDetailGenerator { public:
    void DeleteMap(CEngineMap* map);                // 0x00B59840
};
// NF479 (Codex pass 29 name fixes): ?GPLocalDetailGenerator@NEngineInternal@@3PAVCEngineLocalDetailGenerator@@A (raw Ego_r / FableWin /
//   Ego_d PDB publics; was the free g_pLocalDetailGenerator).
namespace NEngineInternal { extern CEngineLocalDetailGenerator* GPLocalDetailGenerator; }   // 0x01436E88

class CIDrawMap;
class CEngineMap { public:
    CEngineLandscapeMap*  LandscapeMap;             // +0x00
    CLocalDetailCacheMap* LocalDetailCacheMap;      // +0x04
    CIDrawMap*            GameMap;                  // +0x08
    unsigned char         _pad0c[0x58 - 0x0c];
    std::list<CEngineMap*>::iterator VisibleMapListIterator;   // +0x58
    unsigned char         _pad5c[0x64 - 0x5c];
    bool                  IsInVisibleMapList;       // +0x64
    ~CEngineMap();                                  // 0x00B42A90
    void ReleaseGameMap()
    {
        if (LandscapeMap)
            LandscapeMap->OnGameMapUnloaded();
        GameMap = 0;
    }
};

void CEngineWorldMap::DeleteMap(long index)
{
    if (MapList[index] == 0)
        return;
    MapList[index]->ReleaseGameMap();
    CEngineMap* map = MapList[index];
    if (map->IsInVisibleMapList) {
        VisibleMapList.erase(map->VisibleMapListIterator);
        map->VisibleMapListIterator = VisibleMapList.end();
        map->IsInVisibleMapList = false;
    }
    if (map->LandscapeMap)
        map->LandscapeMap->OnMapVisibilityChanged(false);
    if (map->LocalDetailCacheMap)
        map->LocalDetailCacheMap->OnMapVisibilityChanged(false);
    if (Map)
        UnlinkMapFromWorld(MapList[index], index);
    if (NEngineInternal::GPLandscapeRenderer)
        NEngineInternal::GPLandscapeRenderer->DeleteMap(MapList[index]);
    if (NEngineInternal::GPLocalDetailGenerator)
        NEngineInternal::GPLocalDetailGenerator->DeleteMap(MapList[index]);
    delete MapList[index];
    MapList[index] = 0;
    while (MapList.size() != 0 && MapList[MapList.size() - 1] == 0)
        MapList.resize(MapList.size() - 1);
}