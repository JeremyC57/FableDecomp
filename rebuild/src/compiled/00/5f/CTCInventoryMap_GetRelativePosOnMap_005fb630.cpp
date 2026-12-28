// CTCInventoryMap::GetRelativePosOnMap(NUISystem::CComponent* component, const C3DVector& position, C2DVector& relative) const -- scales a world position to the map screen: the bounding box of the maps 1..n-1 gives the extent of the world, the UI misc things definition the size of the map
// Leaf: ?GetRelativePosOnMap@CTCInventoryMap@@IBEXPAVCComponent@NUISystem@@ABVC3DVector@@AAVC2DVector@@@Z
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb (protected const).
// Retail 0x005FB630, 429 bytes (+ int3), `ret 0Ch`, esp frame (speed TU).
// Callees: CCharString(const char*, long) 0x0099EBF0 / ~CCharString 0x0099EAE0, CGameDefinitionManager::Get 0x0044C6B0,
//   CDefinitionManager::GetGlobalIndexFromClassIndex 0x009AD390, CDefinitionManager::GetDef<NUISystem::CUIMiscThingsDef> 0x0042B312
//   (called at 0x005FB67A), CTCBase::PeekWorld 0x00686A80, CWorld slot 13 (+0x34, PeekWorldMap).
// Shape: the world map is fetched again at every use; `component` is not used.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFPOINTER_RELEASE_POINTEE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CDEFINITIONMANAGER_GETDEF_GLOBAL_BODY
#define FABLE_RETAIL_CDEFPOINTER_SETDYNAMICCAST_REREAD
#define FABLE_RETAIL_CDEFINITIONMANAGER_GETDEF_CUIMISCTHINGSDEF_SIZE_BODY
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CWORLDMAP
#define FABLE_RETAIL_CWORLDMAP_GETNOMAPS
#define FABLE_RETAIL_CWORLDMAP_GETMAPBOX
#define FABLE_RETAIL_CTCINVENTORYMAP_REGIONDESCRIPTION
#define FABLE_RETAIL_CTCINVENTORYMAP_RELATIVEPOSONMAP
#include "stlport/fable_containers.h"
#include "fable_string.h"
#include "engine/CDefPointer.h"
#include "engine/CGameDefinitionManager.h"
#include "engine/NUISystem_CUIMiscThingsDef.h"
#include "engine/C3DVector.h"
#include "engine/C2DBoxI.h"
#include "engine/CWorld.h"
#include "engine/CWorldMap.h"
#include "engine/CTCInventoryMap.h"

void CTCInventoryMap::GetRelativePosOnMap(NUISystem::CComponent* component, const C3DVector& position, C2DVector& relative) const
{
    CDefPointer<const NUISystem::CUIMiscThingsDef> def;
    long index = CGameDefinitionManager::Get().GetGlobalIndexFromClassIndex("UI_MISC_THINGS_DEF", 1);
    CGameDefinitionManager::Get().GetDef(index, &def);
    if (PeekWorld().PeekWorldMap().GetNoMaps() > 0) {
        C2DBoxI bounds;
        for (long i = 1; i < PeekWorld().PeekWorldMap().GetNoMaps(); ++i) {
            const C2DBoxI& box = PeekWorld().PeekWorldMap().GetMapBox(i);
            if (i == 1) {
                bounds = box;
            } else {
                if (bounds.TLX > box.TLX)
                    bounds.TLX = box.TLX;
                if (bounds.TLY > box.TLY)
                    bounds.TLY = box.TLY;
                if (bounds.BRX < box.BRX)
                    bounds.BRX = box.BRX;
                if (bounds.BRY < box.BRY)
                    bounds.BRY = box.BRY;
            }
        }
        long width = bounds.BRX - bounds.TLX;
        long height = bounds.BRY - bounds.TLY;
        relative.X = def->WorldMapWidth / width * position.X;
        relative.Y = def->WorldMapHeight / height * position.Y;
    }
}
