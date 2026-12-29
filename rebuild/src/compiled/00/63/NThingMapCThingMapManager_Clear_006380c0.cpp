// NThingMap::CThingMapManager::Clear() -- deletes the thing maps, empties the lists of active maps and sets the counters and the dimensions back to 0
// Leaf: ?Clear@CThingMapManager@NThingMap@@IAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x006380C0, 188 bytes. Name: Ego_r.pdb and FableWin.pdb. Caller: Init 0x00638540.
// Layout: the shared engine/CThingMapManager.h: ThingMaps +0x08, ActiveThingMaps +0x14, ActiveGameMaps +0x20, NoThings +0x2C, Dimensions +0x30.
// Callees: the virtual destructor of CThingMap (slot 0), memmove, std::_Rb_tree<long, ...>::_M_erase 0x004A9CB0 (inside std::set<long>::clear).
#define FABLE_RETAIL_STLP_TREE_ERASE   // STLport _set.h clear() (`_M_t.clear()`)
#define FABLE_RETAIL_STLP_TREE_MERASE_NOINLINE   // retail calls _M_erase 0x004A9CB0 out of line (no recursion level in place)
#define FABLE_RETAIL_C2DEXTENTSI_INITIALISE
#define FABLE_RETAIL_CTHINGMAPMANAGER_PLACE_PASS27
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTCMAPWHO
#define FABLE_RETAIL_CTCMAPWHO_PASS22_SHARED_NODE
#define FABLE_RETAIL_CTCMAPWHO_SETINMAP
#define FABLE_RETAIL_MAP_VALIDATE
#define FABLE_RETAIL_CTHINGMAPMANAGER
#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DVECTOR_TO2D
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_ASSERT_DEAD_ARM
#define FABLE_RETAIL_CTHINGMAP_LAYERINFO
#define FABLE_RETAIL_C2DCOORDI_TOFLOAT
#define FABLE_RETAIL_C2DCOORDI_NOTEQUAL
#define FABLE_RETAIL_C2DCOORDI_ORIGINAL_COMPARE_PASS27
#include "fable_assert.h"
#include "engine/CThing.h"
#include "engine/CTCMapwho.h"
#include "engine/CTCPhysicsBase.h"
#define FABLE_RETAIL_CTHINGMAPMANAGER_CLEAR_DECL
#include "engine/CThingMapManager.h"

void NThingMap::CThingMapManager::Clear()
{
    for (unsigned long i = 0; i < ThingMaps.size(); ++i) {
        if (ThingMaps[i].PThingMap) {
            delete ThingMaps[i].PThingMap;
            ThingMaps[i].PThingMap = 0;
        }
    }
    ThingMaps.clear();
    ActiveThingMaps.clear();
    ActiveGameMaps.clear();
    NoThings = 0;
    Dimensions.Initialise(0, 0);
}
