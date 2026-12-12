// CGridCursor::GetCell(CVector3* fraction) const -- splits the listener position into its grid cell origin (returned by value) and the fractional position inside the cell (in cell units)
// Leaf: ?GetCell@CGridCursor@@QBE?AUCVector3@@PAU2@@Z
// Grade: RELOCATION_MATCH (wave-2 sec6): the third floor result held in a named local (float layer = floor(...);
//   cell.Z = layer * size;), like the parked row local for y, gives retail's mov eax,[fraction] before the fmul
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C36B90, 219 bytes, thiscall `ret 8` (hidden result pointer + fraction), eax =
//   the result. Descriptive name (no PDB covers this library). Caller 0x00C371FA (zero-initialised fraction local, result local).
// C32X s4ai: `this` and the records come from the shared libpk/CGridCursor.h (was a local model of the same layout).
// Callee: MSVCR71 floor through the IAT (0x01440100), on the double-widened products (the explicit double argument keeps
//   <math.h>'s inline floor(float) overload, and its pick-any copy, out of the object).
// Shape: the position {x,y,z} is copied out of the chain World -> Link -> Holder -> Listener (+0x38) -> Position (+8) and
//   the cell size (+4) into a frame float; the cell is a named local copied to the hidden result (VC7.1 has no NRVO).
// Reciprocal: retail's 1/size is a compiler CSE temporary (spilled across the floor calls), not a named local.
// MSVCR71 import: retail is linked against the CRT DLL, so <math.h> (reached through engine/C3DVector.h) declares floor
//   dllimport, as the retail call through the IAT shows.
#define _CRTIMP __declspec(dllimport)
#define FABLE_RETAIL_C3DVECTOR_LIBPK_IMPLICIT_COPY_PASS23
#define FABLE_RETAIL_AUDIO_GRID_CURSOR_PASS32
#include "libpk/CGridCursor.h"

CVector3 CGridCursor::GetCell(CVector3* fraction) const
{
    C3DVector position = World->Link->Holder->Listener->Position.Coordinates;
    float size = CellSize;
    float row = (float)floor((double)((1.0f / size) * position.Y));
    CVector3 cell;
    cell.Coordinates.X = (float)floor((double)((1.0f / size) * position.X)) * size;
    cell.Coordinates.Y = row * size;
    float layer = (float)floor((double)((1.0f / size) * position.Z));
    cell.Coordinates.Z = layer * size;
    fraction->Coordinates.X = (position.X - cell.Coordinates.X) * (1.0f / size);
    fraction->Coordinates.Y = (position.Y - cell.Coordinates.Y) * (1.0f / size);
    fraction->Coordinates.Z = (position.Z - cell.Coordinates.Z) * (1.0f / size);
    return cell;
}
