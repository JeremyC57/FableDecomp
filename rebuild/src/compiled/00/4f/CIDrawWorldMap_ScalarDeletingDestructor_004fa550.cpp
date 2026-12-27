// CIDrawWorldMap::`scalar deleting destructor'(unsigned int) -- stores the class table, then operator delete when bit 0 of the flags is set
// Leaf: ??_GCIDrawWorldMap@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004FA550; slot 11 of the class table 0x01244284 (RTTI: CIDrawWorldMap, no base; slots 0 to 10 are pure).
// The class is abstract and its destructor inline and empty (Ego_r.pdb and FableWin.pdb: public, virtual); CWorldMap derives from it.
#define FABLE_RETAIL_CIDRAWWORLDMAP_INLINE_DTOR
#include "engine/CIDrawWorldMap.h"

namespace {
void DestroyOne(CIDrawWorldMap& map)   // Fidelity: scaffolding, not retail; the use of the destructor that makes the compiler write the class table
{
    map.CIDrawWorldMap::~CIDrawWorldMap();
}
}
