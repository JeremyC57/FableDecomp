//
// Body ported onto the shared headers from the Codex pass 33 unit rows/0078891d/respell/00436830 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ?PeekCell@CThingMap@NThingMap@@QBEABVCThingMapCell@2@EKK@Z
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_CTHINGMAP_PEEKCELL_INLINE
#include "engine/NThingMap_CThingMap.h"
namespace {
typedef const NThingMap::CThingMapCell& (NThingMap::CThingMap::*CellLookup)(unsigned char,unsigned long,unsigned long) const;
static CellLookup const& lookup=&NThingMap::CThingMap::PeekCell;
}
