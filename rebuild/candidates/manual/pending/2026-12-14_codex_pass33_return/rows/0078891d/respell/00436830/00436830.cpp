// Leaf: ?PeekCell@CThingMap@NThingMap@@QBEABVCThingMapCell@2@EKK@Z
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_CTHINGMAP_PEEKCELL_INLINE
#include "engine/NThingMap_CThingMap.h"
namespace {
typedef const NThingMap::CThingMapCell& (NThingMap::CThingMap::*CellLookup)(unsigned char,unsigned long,unsigned long) const;
static CellLookup const& lookup=&NThingMap::CThingMap::PeekCell;
}
