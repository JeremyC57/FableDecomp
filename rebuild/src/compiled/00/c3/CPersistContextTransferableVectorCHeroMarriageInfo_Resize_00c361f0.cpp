// CResourceWorld::SetOrigin(const C3DVector& origin) -- moves the cube of the place to a new cell origin: its distances start again at the far end of the range, then it gets the centre
// Leaf: ?SetOrigin@CResourceWorld@@QAEXABVC3DVector@@@Z
// Naming (kit C_PKTABLES_5, 2026-12-25): the self was ?Resize@Ctx@@QAEXJ@Z. Descriptive: libpk has no PDB or RTTI.
//   Its only caller 0x00C36C90 is the visitor that CGridCursor::Begin 0x00C36E00 sends over the places with the origin of the cell.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C361F0.
// Callees: CAmbientCube::ResetDistances 0x00C457E0 with the range at +0x44, CAmbientCube::SetCentre 0x00C458D0; the cube stands at +0x4C.
#define FABLE_RETAIL_LIBPK_SOUND_RANGES_PASS33
#define FABLE_RETAIL_AMBIENT_CUBE_INTERPOLATE_PASS29
#define FABLE_RETAIL_AMBIENT_CUBE_RESETDISTANCES
#define FABLE_RETAIL_CGRIDCURSOR_LIFETIME
#define FABLE_RETAIL_CRESOURCEWORLD_LIFETIME
#define FABLE_RETAIL_CRESOURCEWORLD_SETORIGIN
#include "libpk/CResourceRegistry.h"

void CResourceWorld::SetOrigin(const C3DVector& origin)
{
    m_cube.ResetDistances(m_44);
    m_cube.SetCentre(origin);
}
