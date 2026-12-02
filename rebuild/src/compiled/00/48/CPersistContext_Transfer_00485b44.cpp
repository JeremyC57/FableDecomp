// CPersistContext::Transfer<C3DVector>(const char* name, C3DVector& value) -- the two-argument member template: transfer a 3D vector
// with a default of (0, 0, 0)
// Leaf: ??$Transfer@VC3DVector@@@CPersistContext@@QAEXPBDAAVC3DVector@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00485B44, length 40 bytes.
// Callees: CPersistContext::Transfer<C3DVector>(const char*, C3DVector&, const C3DVector&) @ 0x004859AD (CheckCRC, the
// mode switch with a three-`movsd` default copy, CDataOutputStream::Write3DVector @ 0x00993FD0; labelled
// "Transfer<CFloatRange>", propagated).
// Identity: Ego_r.pdb + FableWin.pdb ??$Transfer@VC3DVector@@@CPersistContext@@QAEXPBDAAVC3DVector@@@Z (the two-argument instance);
//   its landed caller 0x0047F58B already binds it. The callee is the three-argument member template
//   ??$Transfer@VC3DVector@@@CPersistContext@@QAEXPBDAAVC3DVector@@ABV1@@Z (Ego_r + FableWin; the landed 0x0075C670 binds it).
// wfr3 C28 (2026-12-02): moved off the row-local CPersistContext model onto engine/CPersistContext.h (the landed 0x004107E0 /
//   0x007E3AA0 recipe: the header's inline two-argument member template FABLE_RETAIL_CPERSISTCONTEXT_NAMED_DEFAULTS with the
//   CPersistTraits<T> GetDefaultVal body, explicitly instantiated as the pick-any COMDAT the other emitters 0x00B22670 / 0x008008B0 carry;
//   the three-argument call is declaration-only).
// Shape: a frame-pointer size TU (`push dword ptr [ebp+N]`, `leave`): `#pragma optimize("y", off)` + `("s", on)`; the
// 12-byte temporary C3DVector(0.0f, 0.0f, 0.0f) is filled with `fldz ; fstp` (the size form of a float zero store)
// interleaved with the pushes; `this` stays in ecx; `ret 8`.
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CPERSISTTRAITS
#define FABLE_RETAIL_CPERSISTCONTEXT
#define FABLE_RETAIL_CPERSISTCONTEXT_NAMED_DEFAULTS
#define FABLE_RETAIL_CPERSISTCONTEXT_GETDEFAULTVAL_BODY
#include "engine/C3DVector.h"
#include "engine/CDataOutputStream.h"
#include "engine/CPersistTraits.h"
#include "engine/CPersistContext.h"
#pragma optimize("y", off)
#pragma optimize("s", on)

template void CPersistContext::Transfer<C3DVector>(const char* name, C3DVector& value);
