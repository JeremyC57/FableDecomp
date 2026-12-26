// CScriptedMapBrush::~CScriptedMapBrush() -- scripted map brush destructor: free the brush name, the things-to-add / move / delete trees and the cell vector, then the CBaseObject base
// Leaf: ??1CScriptedMapBrush@@UAE@XZ
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) @ 0x0082E780, 215 bytes, `jmp` to the base destructor.
// Identity (proven): the body stores vtable 0x01272518 (RTTI CScriptedMapBrush : CBaseObject) and ends in ~CBaseObject
//   0x0099A430 (direct base, RTTI); callers: the scalar deleting destructor 0x008270C0 (slot 0 of 0x01272518) and
//   CMap::CreateScriptedMapBrush 0x00820F80 (a by-value brush destroyed by name). Ego_r.pdb ??1CScriptedMapBrush@@UAE@XZ
//   (0x00735640, beside ??0CScriptedMapBrush@@QAE@XZ), FableWin.pdb the same (0x027C9350). Virtual (UAE): the CBaseObject
//   destructor is virtual. The catalog label CPatchTesselationEdgeStrip::~CPatchTesselationEdgeStrip is a propagation;
//   reloc_bindings' ??1CScriptedMapBrush@@QAE@XZ for 0x0082E780 is the wrong (non-virtual) spelling (NAME_FIXES).
// Callees: ~CCharString 0x0099EAE0; std::_Rb_tree<unsigned __int64, unsigned __int64, _Identity, ...>::_M_erase 0x00824830
//   (set<unsigned __int64>, ThingsToAdd and ThingsToDelete share it); std::_Rb_tree<unsigned __int64, pair<const unsigned
//   __int64, CScriptedMapBrush::CThingPosAndOrientation>, ...>::_M_erase 0x00824870; free 0x00BFEA14;
//   CBaseObject::~CBaseObject 0x0099A430.
// Layout: engine/CScriptedMapBrush.h names (its containers are Ego_r's 16 bytes; retail STLport 12): Cells +0x08,
//   ThingsToDelete +0x14, ThingsToMove +0x20, ThingsToAdd +0x2c, GameArea +0x38, BrushName +0x48,
//   CreationTimeSeconds +0x4c, CreationPattern +0x50 (0x54 bytes); modelled locally with the retail sizes.
// Shape: user destructor (vtable store first, empty body); members in reverse order: ~CCharString, three STLport trees
//   (clear() with the shared zero register, header free), the trivially destroyed cell vector's storage (free).
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CSCRIPTEDMAPBRUSH
#define FABLE_RETAIL_CSCRIPTEDMAPBRUSH_CELLS
#define FABLE_RETAIL_CSCRIPTEDMAPBRUSH_THINGSETS
#define FABLE_RETAIL_CSCRIPTEDMAPBRUSH_THINGSTOMOVE
#define FABLE_RETAIL_CSCRIPTEDMAPBRUSH_CTORS
#include "stlport/fable_map.h"
#include "stlport/fable_containers.h"
#include "engine/CScriptedMapBrush.h"

CScriptedMapBrush::~CScriptedMapBrush()
{
}
