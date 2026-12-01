// CScriptedMapBrush::SetThingToMove(unsigned __int64 thingID, const C3DVector& position, const C3DAngles& facingAngles) -- record where a thing should be moved to: ThingsToMove[id] gets the position, then the facing angles
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) @ 0x0082EA50, 75 bytes (`?SetThingToMove@CScriptedMapBrush@@QAEX_KABVC3DVector@@ABVC3DAngles@@@Z`, Ego_r.pdb).
// Callees: std::map<unsigned __int64, CThingPosAndOrientation>::operator[] @ 0x0082FB90 (key by const
// reference: `lea eax,[esp+8] ; push eax` is the address of the by-value id argument), called twice.
//
// Shape: `ThingsToMove[id].Position = position; ThingsToMove[id].FacingAngles = facingAngles;` -- two
// lookups (the map member's address `lea esi,[ecx+20h]` is kept in esi), each 12-byte POD copied word by
// word through edx/ecx (implicit assignment of three floats), the second through `add eax,0Ch`.
// Layout: engine/CScriptedMapBrush.h (retail STLport sizes, sizeof 0x54 asserted): ThingsToMove +0x20, its value type the nested
// PDB CScriptedMapBrush::CThingPosAndOrientation (C3DVector Position +0, C3DAngles FacingAngles +0xC, 24 bytes).
// wfn2 WN2C (2026-12-01): the row-local CThingsToMoveMap stand-in replaced by engine/CScriptedMapBrush.h's typed ThingsToMove (opt-ins
//   as the landed 0x0082E4E0 GetThingsMovement), so the subscript binds the PDB-shaped
//   std::map<unsigned __int64,CScriptedMapBrush::CThingPosAndOrientation>::operator[] (0x0082FB90's self); the subscript stays
//   declared only (FABLE_RETAIL_STLP_MAP_INDEX_DECL_ONLY: retail calls the out-of-line COMDAT).
// Leaf: ?SetThingToMove@CScriptedMapBrush@@QAEX_KABVC3DVector@@ABVC3DAngles@@@Z
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CSCRIPTEDMAPBRUSH
#define FABLE_RETAIL_CSCRIPTEDMAPBRUSH_THINGSETS
#define FABLE_RETAIL_CSCRIPTEDMAPBRUSH_THINGSTOMOVE
#define FABLE_RETAIL_STLP_MAP_INDEX_DECL_ONLY
#include "stlport/fable_map.h"
#include "engine/CScriptedMapBrush.h"

void CScriptedMapBrush::SetThingToMove(unsigned __int64 thingID, const C3DVector& position, const C3DAngles& facingAngles)
{
    ThingsToMove[thingID].Position = position;
    ThingsToMove[thingID].FacingAngles = facingAngles;
}
