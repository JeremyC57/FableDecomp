// CVector3::GetXY() const -- returns the horizontal components (x, y) of the three-coordinate record by value
// Leaf: ?GetXY@CVector3@@QBE?AVC2DVector@@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C25790, oracle length 17 bytes, thiscall, hidden result pointer, `ret 4`.
// Callers: CGridCursor::Update 0x00C37242 / 0x00C37260, CGridCursor::UpdateCell 0x00C36EDF, the ambient-event row 0x00C61E6B.
// Identity (descriptive, style): libpk has no PDB or RTTI; the record and getter keep the names of the shared
//   libpk/CGridCursor.h (C32X s4ai respell; was CPairOwner_Retail::GetPair).
// Retail bytes:  fld dword ptr [ecx+4] ; mov ecx,[ecx] ; mov eax,[esp+4] ; fstp dword ptr [eax+4] ; mov [eax],ecx ; ret 4
#define FABLE_RETAIL_C3DVECTOR_LIBPK_IMPLICIT_COPY_PASS23
#define FABLE_RETAIL_AUDIO_GRID_CURSOR_PASS32
#include "libpk/CGridCursor.h"

C2DVector CVector3::GetXY() const
{
    return C2DVector(Coordinates.X, Coordinates.Y);
}
