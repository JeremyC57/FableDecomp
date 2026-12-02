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
//   engine/C2DVector.h (the landed 0x004107E0 / 0x007E3AA0 recipe: the header's inline two-argument member template
//   FABLE_RETAIL_CPERSISTCONTEXT_NAMED_DEFAULTS with the CPersistTraits<T> GetDefaultVal body, explicitly instantiated as the pick-any
//   COMDAT the landed 0x008008B0 also carries, with its FableWin-proven CPersistTraits<C2DVector> zero default
//   FABLE_RETAIL_CPERSISTTRAITS_VECTOR_DEFAULT_PASS26; the three-argument call is declaration-only); the self was the descriptive non-template ?Transfer@CPersistContext@@QAEXPBDAAVC2DVector@@@Z.
// Shape: an 8-byte frame temporary C2DVector(0.0f, 0.0f) whose two float members are stored as IMMEDIATES after the
// pushes (float zeroes do not claim a register); `this` stays in ecx; `add esp,8 ; ret 8`.
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_CPERSISTTRAITS
#define FABLE_RETAIL_CPERSISTTRAITS_VECTOR_DEFAULT_PASS26
#define FABLE_RETAIL_CPERSISTCONTEXT
#define FABLE_RETAIL_CPERSISTCONTEXT_NAMED_DEFAULTS
#define FABLE_RETAIL_CPERSISTCONTEXT_GETDEFAULTVAL_BODY
#define FABLE_RETAIL_CMEMORYDATAINPUTSTREAM
#define FABLE_RETAIL_CDATAINPUTSTREAM
#define FABLE_RETAIL_CDATAINPUTSTREAM_READ2DVECTOR
#define FABLE_RETAIL_CDATAOUTPUTSTREAM
#include "engine/C2DVector.h"
#include "engine/CMemoryDataInputStream.h"
#include "engine/CDataOutputStream.h"
#include "engine/CPersistTraits.h"
#include "engine/CPersistContext.h"

template void CPersistContext::Transfer<C2DVector>(const char* name, C2DVector& value);
