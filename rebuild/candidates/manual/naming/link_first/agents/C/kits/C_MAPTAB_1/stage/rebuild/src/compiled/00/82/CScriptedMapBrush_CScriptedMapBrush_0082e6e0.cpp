// CScriptedMapBrush::CScriptedMapBrush() -- default constructor: empty cell vector, empty thing sets/map, empty name
// Leaf: ??0CScriptedMapBrush@@QAE@XZ
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) @ 0x0082E6E0, 150 bytes (+10 int3), thiscall `ret`.
// Identity: Ego_r.pdb name set ??0CScriptedMapBrush@@QAE@XZ (vtable 0x01272518 as the landed copy constructor
//   0x00827040). The catalog label "CBaseIntelligentPointer_ctor_WithVectors" is descriptive.
// Callees: CBaseObject::CBaseObject() 0x0099A380, malloc 0x00BFEA0E (the three tree headers), CCharString()
//   0x0099E4B0.
// Layout: retail CScriptedMapBrush (0x54 bytes; Ego_r.pdb is 0x64 with 16-byte debug containers), as the landed copy
//   constructor 0x00827040: CBaseObject base (vptr, IntelligentPointer +4), Cells +0x08, ThingsToDelete +0x14,
//   ThingsToMove +0x20, ThingsToAdd +0x2c (STLport set/map: header, count, compare), GameArea +0x38, BrushName +0x48,
//   CreationTimeSeconds +0x4c, CreationPattern +0x50. engine/CScriptedMapBrush.h is the donor layout, so the model is local.
// Shape: default member construction in declaration order -- the vector's three null pointers, the three STLport trees'
//   inline constructors (as the sibling 0x0082E600), C2DBoxI's empty user constructor, the name's default constructor;
//   the time and pattern are left uninitialised.
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CSCRIPTEDMAPBRUSH
#define FABLE_RETAIL_CSCRIPTEDMAPBRUSH_CELLS
#define FABLE_RETAIL_CSCRIPTEDMAPBRUSH_THINGSETS
#define FABLE_RETAIL_CSCRIPTEDMAPBRUSH_THINGSTOMOVE
#define FABLE_RETAIL_CSCRIPTEDMAPBRUSH_CTORS
#include "stlport/fable_map.h"
#include "stlport/fable_containers.h"
#include "engine/CScriptedMapBrush.h"

CScriptedMapBrush::CScriptedMapBrush()
{
}
