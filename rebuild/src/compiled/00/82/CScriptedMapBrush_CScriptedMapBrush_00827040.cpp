// CScriptedMapBrush::CScriptedMapBrush(const CScriptedMapBrush& other) -- copy constructor: CBaseObject base, the cell vector, the three thing sets/map, the game-area box, the brush name, creation time and pattern
// Leaf: ??0CScriptedMapBrush@@QAE@ABV0@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00827040, length 128 bytes (123 + int3 padding).
// Callees: CBaseObject::CBaseObject(const CBaseObject&) @ 0x0099A390, the Cells vector copy ctor @ 0x00824DD0,
// the set<unsigned __int64> copy ctor @ 0x00826000 (ThingsToDelete, ThingsToAdd), the ThingsToMove map
// copy ctor @ 0x008267C0, CCharString copy ctor @ 0x0099EC30.
// Vtable: 0x01272518 (CScriptedMapBrush, rtti-vtables.tsv). Callers: 0x00820FB0, 0x00827315 .. 0x0082780C.
// Shape: memberwise copy in declaration order; the C2DBoxI game area copies as four direct dword moves
// through its inline memberwise copy ctor (the implicit copy re-bases both pointers with `lea`).
// Layout: engine/CScriptedMapBrush.h is the PDB (debug-STL) layout, 0x64 bytes with 16-byte containers;
// retail's release STLport containers are 12 bytes, so every member after Cells sits 4/8/12/16 bytes lower
// (retail: Cells +0x08, ThingsToDelete +0x14, ThingsToMove +0x20, ThingsToAdd +0x2c, GameArea +0x38,
// BrushName +0x48, CreationTimeSeconds +0x4c, CreationPattern +0x50; sizeof 0x54). Modelled locally with
// the header's member names.
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CSCRIPTEDMAPBRUSH
#define FABLE_RETAIL_CSCRIPTEDMAPBRUSH_CELLS
#define FABLE_RETAIL_CSCRIPTEDMAPBRUSH_THINGSETS
#define FABLE_RETAIL_CSCRIPTEDMAPBRUSH_THINGSTOMOVE
#define FABLE_RETAIL_CSCRIPTEDMAPBRUSH_CTORS
#define FABLE_RETAIL_C2DBOXI
#define FABLE_RETAIL_C2DBOXI_COPY
#define FABLE_RETAIL_STLP_VECTOR_COPY_DECL_ONLY
#define FABLE_RETAIL_STLP_SET_COPY
#define FABLE_RETAIL_STLP_MAP_COPY_OUTOFLINE
#include "stlport/fable_map.h"
#include "stlport/fable_containers.h"
#include "engine/CScriptedMapBrush.h"

namespace {
void CopyOne(void* place, const CScriptedMapBrush& other) { new (place) CScriptedMapBrush(other); }   // Fidelity: scaffolding, not retail; the use that makes the compiler write the copy constructor
}
