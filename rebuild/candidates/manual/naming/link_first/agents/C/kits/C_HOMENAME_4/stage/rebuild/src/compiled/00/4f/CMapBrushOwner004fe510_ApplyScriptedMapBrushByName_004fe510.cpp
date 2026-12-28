// CWorldMap::ApplyScriptedMapBrush(const CCharString& name, bool use_script_time) -- look up the map that holds the scripted map brush of this name and have that map apply it
// Leaf: ?ApplyScriptedMapBrush@CWorldMap@@QAEXABVCCharString@@_N@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004FE510, 54 bytes. Callees: std::_Rb_tree<CCharString, ..>::_M_find 0x0042B467 (the const std::map<CCharString, long>::find, 0x0042BEF2, is expanded); CMap::ApplyScriptedMapBrush 0x00820B80.
// Name: Ego_r.pdb and FableWin.pdb (world_map.cpp 1662-1678). The PDBs have two overloads; the one for a CScriptedMapBrush stands directly behind, 0x004FE550.
//   Was landed as CMapBrushOwner004fe510::ApplyScriptedMapBrushByName.
#define FABLE_RETAIL_MAP_CACHED_VOLUMES_PASS26
#define FABLE_RETAIL_CMAP_CLASS
#define FABLE_RETAIL_CMAP_THEMEPALETTE
#define FABLE_RETAIL_CMAP_SCRIPTEDMAPBRUSHES
#define FABLE_RETAIL_CIDRAWMAP
#define FABLE_RETAIL_CIDRAWMAP_DRAW
#define FABLE_RETAIL_CHEIGHTMAPCELL
#define FABLE_RETAIL_CHEIGHTMAP_GETCELL
#define FABLE_RETAIL_C2DBOXI
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_SCOPED_PTR
#define FABLE_RETAIL_CWORLDMAP
#define FABLE_RETAIL_CWORLDMAP_APPLYSCRIPTEDMAPBRUSH
#define FABLE_RETAIL_CWORLDMAP_GETMAPBOX
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_STLP_TREE_MFIND_DECL
#define FABLE_RETAIL_STLP_TREE_CONSTFIND
#include "fable_string.h"
#include "stlport/fable_map.h"
#include "stlport/fable_containers.h"
#include "engine/CContainmentVolume.h"
#include "engine/CMapInfo.h"
#include "engine/CMap.h"
#include "engine/CWorldMap.h"

void CWorldMap::ApplyScriptedMapBrush(const CCharString& name, bool use_script_time)
{
    const std::map<CCharString, long>& brushes = LoadedScriptedMapBrushes;
    std::map<CCharString, long>::const_iterator scr_it = brushes.find(name);
    if (scr_it != brushes.end())
        Maps[scr_it->second].PMap->ApplyScriptedMapBrush(name, use_script_time);
}
