// fabs(float x) -- VC7.1 <math.h> C++ float overload: |x| through the double intrinsic (`fld ; fabs ; ret`)
// Leaf: ?fabs@@YAMM@Z
// Retail: Fable.exe @ 0x00415A10, 7 bytes, __cdecl: `fld dword [esp+4] ; fabs ; ret`.
// Identity (probable): the out-of-line copy of the VC7.1 math.h overload `inline float fabs(float _X)
// {return ((float)fabs((double)_X)); }` (Ego_r.pdb / FableWin.pdb name sets hold ?fabs@@YAMM@Z; the sibling overload
// ?abs@@YAMM@Z compiles to the same seven bytes, so the choice between the two is by name frequency, not by bytes).
// No direct caller in retail (gap-scan COMDAT); libpk carries a byte-identical copy at 0x00C70010.
// Coordinator fix (C32W, ruling R-LNK2005-HEADER, 2026-12-11): retail emitted this <math.h> inline once, where used (pick-any COMDAT).
//   The row defined it strongly out of line, so every includer that emits the same inline (Codex pass 32 rows 0x00698170,
//   0x00A18FC0) gave LNK2005 in the /FORCE link. The row now includes the toolchain header's body and takes its address in an
//   anonymous-namespace helper, so it emits the one pick-any COMDAT like every includer (GOTCHAS nf86 / nf88; form of 0x008C7A70).
//   Was: a row-local strong definition of the overload over the double intrinsic.
#include <math.h>
namespace {
// Fidelity: scaffolding, not retail: takes the address of the VC7.1 <math.h> fabs(float) overload so this object emits it out of
// line as a pick-any COMDAT (retail 0x00415A10 is that out-of-line copy). Internal to this TU; never called.
float (__cdecl* ReferenceFabsFloat())(float)
{
    return static_cast<float (__cdecl*)(float)>(&fabs);
}
}
