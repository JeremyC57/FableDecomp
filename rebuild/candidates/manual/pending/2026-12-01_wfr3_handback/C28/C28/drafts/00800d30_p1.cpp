// CPersistContext::Transfer<C2DVector>(const char* name, C2DVector& value) -- the two-argument member template: transfer a 2D vector
// with a default of (0, 0)
// Leaf: ??$Transfer@VC2DVector@@@CPersistContext@@QAEXPBDAAVC2DVector@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00800D30, length 44 bytes.
// Callees: CPersistContext::Transfer<C2DVector>(const char*, C2DVector&, const C2DVector&) @ 0x00800B90 (CheckCRC, the
// mode switch, CDataOutputStream::Write2DVector @ 0x00993F90; its label "Transfer<signed char>" is propagated).
// Identity: Ego_r.pdb + FableWin.pdb ??$Transfer@VC2DVector@@@CPersistContext@@QAEXPBDAAVC2DVector@@@Z (the two-argument instance;
//   the twin of 0x00485B44 Transfer<C3DVector>); the callee is the three-argument member template
//   ??$Transfer@VC2DVector@@@CPersistContext@@QAEXPBDAAVC2DVector@@ABV1@@Z (Ego_r + FableWin; the landed 0x008006D0 binds it).
// wfr3 C28 (2026-12-02): moved off the row-local CPersistContext / C2DVector models onto engine/CPersistContext.h and
//   engine/C2DVector.h (the 0x005CC300 recipe: an explicit specialization of the header's declared two-argument member template; the
//   three-argument call is declaration-only); the self was the descriptive non-template ?Transfer@CPersistContext@@QAEXPBDAAVC2DVector@@@Z.
// Shape: an 8-byte frame temporary C2DVector(0.0f, 0.0f) whose two float members are stored as IMMEDIATES after the
// pushes (float zeroes do not claim a register); `this` stays in ecx; `add esp,8 ; ret 8`.
#define FABLE_RETAIL_CPERSISTCONTEXT
#define FABLE_RETAIL_C2DVECTOR
#include "engine/CPersistContext.h"
#include "engine/C2DVector.h"

template<> void CPersistContext::Transfer<C2DVector>(const char* name, C2DVector& value)
{
    Transfer(name, value, C2DVector(0.0f, 0.0f));
}
