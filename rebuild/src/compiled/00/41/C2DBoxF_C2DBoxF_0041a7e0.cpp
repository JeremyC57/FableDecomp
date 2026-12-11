// C2DBoxF::C2DBoxF(const C2DVector& topLeft, const C2DExtentsF& extents) -- box from its top-left corner and its size
// Leaf: ??0C2DBoxF@@QAE@ABVC2DVector@@ABVC2DExtentsF@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0041A7E0, length 39 bytes (row padded to 48), `ret 8`.
// Name: FableWin.pdb `??0C2DBoxF@@QAE@ABVC2DVector@@ABVC2DExtentsF@@@Z` (FableWin 0x018B13C0; the old row said Ego_r.pdb, but egor_pdb_names has no line). The catalog's "operator+" is a
// propagated label: the body is a thiscall constructor (`this` in ecx returned in eax, two reference arguments) storing all four floats of
// the 16-byte box; callers 0x006489B5, 0x0065086E, 0x00650A97, 0x00650F35.
// Coordinator fix (C32X, ruling R-LNK2005-HEADER, 2026-12-11): the row defined C2DBoxF::C2DBoxF(const C2DVector&, const C2DExtentsF&)
//   strongly out of line over local C2DVector / C2DExtentsF / C2DBoxF models, so the includers of the shared engine/C2DBoxF.h extents
//   constructor (FABLE_RETAIL_C2DBOXF + _EXTENTS), whose objects can emit it as a pick-any COMDAT (Codex pass 32 row 0x0054E6F0
//   CViewport::Draw emits that copy, its PICKANY list), gave LNK2005 in the /FORCE link. The row now emits that shared inline body through a scaffolding reference, in the
//   form of the corners constructor 0x004371A0, so this object emits the one pick-any COMDAT like every includer (GOTCHAS nf86 / nf88).
//   Was: a strong definition with the second sum written extents-first; the header's body gives the same bytes.
#define FABLE_RETAIL_C2DBOXF
#define FABLE_RETAIL_C2DBOXF_EXTENTS
#include <new>
#include "engine/C2DVector.h"
#include "engine/C2DExtentsF.h"
#include "engine/C2DBoxF.h"

namespace {
// Fidelity: scaffolding, not retail: a placement construction through the header's inline extents constructor with inline expansion switched
// off for this one function, so this object emits the body out of line as a pick-any COMDAT (retail's 0x0041A7E0). Internal; never called.
#pragma inline_depth(0)
void ReferenceExtentsCtor(void* where, const C2DVector& top_left, const C2DExtentsF& extents)
{
    new (where) C2DBoxF(top_left, extents);
}
#pragma inline_depth()
}
