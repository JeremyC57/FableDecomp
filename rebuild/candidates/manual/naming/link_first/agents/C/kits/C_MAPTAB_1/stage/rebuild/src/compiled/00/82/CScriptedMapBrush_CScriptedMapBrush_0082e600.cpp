// CScriptedMapBrush::CScriptedMapBrush(const CScriptedMapBrushInit& init) -- construct a brush from its init block: one cell per game-area square, empty thing sets/map, the area, name, creation time and pattern copied
// Leaf: ??0CScriptedMapBrush@@QAE@ABVCScriptedMapBrushInit@@@Z
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) @ 0x0082E600, 213 bytes (+11 int3), thiscall `ret 4`.
// Identity: Ego_r.pdb name set ??0CScriptedMapBrush@@QAE@ABVCScriptedMapBrushInit@@@Z; CScriptedMapBrushInit (Ego_r.pdb,
//   28 bytes): GameArea (C2DBoxI) +0, Name +0x10, CreationTimeSeconds +0x14, CreationPattern +0x18. The catalog label
//   "CScriptedMapBrush_CreateFromDefinition" is descriptive.
// Callees: CBaseObject::CBaseObject() 0x0099A380, vector<CScriptedMapCell>(size_type n) 0x0082F630, malloc 0x00BFEA0E
//   (the three tree headers), CCharString(const CCharString&) 0x0099EC30.
// Layout: retail CScriptedMapBrush (0x54 bytes; Ego_r.pdb is 0x64 with 16-byte debug containers), as the landed copy
//   constructor 0x00827040: CBaseObject base (vptr, IntelligentPointer +4), Cells +0x08, ThingsToDelete +0x14,
//   ThingsToMove +0x20, ThingsToAdd +0x2c (STLport set/map: header, count, compare), GameArea +0x38, BrushName +0x48,
//   CreationTimeSeconds +0x4c, CreationPattern +0x50. engine/CScriptedMapBrush.h is the donor layout, so the model is local.
// Shape: init list in declaration order -- Cells(width * height) (BRX - TLX times BRY - TLY), the three STLport trees'
//   inline constructors (_Rb_tree_base: header zeroed then malloc(node); count 0; _M_empty_initialize: red colour,
//   null root, leftmost/rightmost = header, each re-reading the header), the area through C2DBoxI's memberwise copy,
//   the name copy constructor, the time and pattern as dword moves.
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CSCRIPTEDMAPBRUSH
#define FABLE_RETAIL_CSCRIPTEDMAPBRUSH_CELLS
#define FABLE_RETAIL_CSCRIPTEDMAPBRUSH_THINGSETS
#define FABLE_RETAIL_CSCRIPTEDMAPBRUSH_THINGSTOMOVE
#define FABLE_RETAIL_CSCRIPTEDMAPBRUSH_CTORS
#define FABLE_RETAIL_C2DBOXI_GETWIDTH
#define FABLE_RETAIL_C2DBOXI_GETHEIGHT
#define FABLE_RETAIL_C2DBOXI
#define FABLE_RETAIL_C2DBOXI_COPY
#define FABLE_RETAIL_STLP_VECTOR_N_OUTOFLINE
#include "stlport/fable_map.h"
#include "stlport/fable_containers.h"
#include "engine/CScriptedMapBrush.h"

CScriptedMapBrush::CScriptedMapBrush(const CScriptedMapBrushInit& init)
    : Cells(init.GameArea.GetWidth() * init.GameArea.GetHeight()), GameArea(init.GameArea), BrushName(init.Name),
      CreationTimeSeconds(init.CreationTimeSeconds), CreationPattern(init.CreationPattern)
{
}
