// CEngineWorldMap::CloseStaticMapFile() -- when a static map is open, close it on every engine map after the first, on the water renderer, and on the static-map bank file, then reset the open state and the build status
// Leaf: ?CloseStaticMapFile@CEngineWorldMap@@QAEXXZ
// Naming wave 29 (family ewm): the own row is ?CloseStaticMapFile@CEngineWorldMap@@QAEXXZ (Ego_r.pdb / FableWin.pdb; bound by 0x00B42E70 / 0x00B428E0).
//   Was the catalog name CloseStaticMap (the CEngineMap / CEngineWaterRenderer member it calls).
// Retail: Fable.exe (TLC, VC7.1) @ 0x00B40000, 108 bytes (+ int3 padding).
// Label correction: the manifest's "FrameStart(CEngineComponentParams*)" does not fit -- the body takes no argument (bare
//   `ret`) and calls CloseStaticMap on every map and on the water renderer; named after what it does.
// Callees: CEngineMap::CloseStaticMap @ 0x00B3EF40, CEngineWaterRenderer::CloseStaticMap @ 0x00B6DB80 on the global
//   water renderer @ 0x01436E54, StaticMapFile virtual slot 5 (`call [eax+14h]`, the bank file's Close).
// Layout (retail, the PDB's offsets less the narrower retail CArray / STLport list / CBankFileAsync): MapList (CArray of
//   CEngineMap*) begin/end +0x20/+0x24, StaticMapFile +0x34, StaticMapOpenState +0x1a8, StaticMapBuildStatus +0x1b0.
// Shape: the count is re-derived each pass (`(end - begin) >> 2`, unsigned compare), the loop starts at map 1; the global
//   is tested before its call; the two state words are cleared with immediates.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_STATICBLOCKS_TEXTURE_HELPERS
#define FABLE_RETAIL_CBANKFILE_ENTRIES
#define FABLE_RETAIL_CBANKFILEASYNC_DATA
#define FABLE_RETAIL_CSTATICMAPBANKFILE_CLASS
#define FABLE_RETAIL_CENGINEMAP_CLOSESTATICMAP
#define FABLE_RETAIL_CENGINEWATERRENDERER
#define FABLE_RETAIL_PASS22_WATER_ORIGINAL_COMPLETE_OWNER
#define FABLE_RETAIL_CENGINEWORLDMAP
#define FABLE_RETAIL_CENGINEWORLDMAP_GAMEWORLD
#define FABLE_RETAIL_CENGINEWORLDMAP_STATICMAPFILE
#define FABLE_RETAIL_CENGINEWORLDMAP_OPENSTATICMAPS
#define FABLE_RETAIL_CENGINEWORLDMAP_CLOSESTATICMAPFILE
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CArray.h"
#include "engine/CBankFile.h"
#include "engine/CBankFileAsync.h"
#include "engine/CStaticMapBankFile.h"
#include "engine/CEngineMap.h"
#include "engine/CEngineWaterRenderer.h"
#include "engine/CEngineWorldMap.h"
namespace NEngineInternal { extern CEngineWaterRenderer* GPWaterRenderer; }   // 0x01436E54

void CEngineWorldMap::CloseStaticMapFile()
{
    if (StaticMapOpenState == CEngineMap::STATIC_MAP_OPEN_STATE_CLOSED)
        return;
    for (unsigned long i = 1; i < MapList.size(); ++i) {
        CEngineMap* map = MapList[i];
        if (map)
            map->CloseStaticMap();
    }
    if (NEngineInternal::GPWaterRenderer)
        NEngineInternal::GPWaterRenderer->CloseStaticMap();
    StaticMapFile.Close();
    StaticMapOpenState = CEngineMap::STATIC_MAP_OPEN_STATE_CLOSED;
    StaticMapBuildStatus = STATIC_MAP_BUILD_STATUS_NOT_USED;
}