// C3DVector::Initialise(float x, float y, float z) -- set the three components
// Leaf: ?Initialise@C3DVector@@QAEXMMM@Z
// Retail: Fable.exe @ 0x0043CE90, 23 bytes, __fastcall `ret 0Ch`, no return value: the three arguments copied as dwords
// (`mov eax,[esp+4] ; mov edx,[esp+8] ; mov [ecx],eax ; mov eax,[esp+0Ch] ; mov [ecx+4],edx ; mov [ecx+8],eax`).
// Identity (probable): an unreferenced out-of-line copy of a header inline -- the same 23 bytes stand at ~400 other
// retail addresses (0x0040D970, 0x004476A0, 0x0050C190, ... none called), i.e. a three-member setter that nearly every
// TU instantiates. Of the PDB name sets' void three-argument setters (QAEXMMM / QAEXJJJ), C3DVector::Initialise is the
// one of a ubiquitous three-member class (C3DCoordI::Initialise(long, long, long) would compile to the same bytes; the
// float vector is by far the more common header inline). The float arguments are copied without x87 traffic.
// Coordinator fix (C32W, ruling R-LNK2005-HEADER, 2026-12-11): retail emitted this header inline once, where used (pick-any COMDAT).
//   The row defined it strongly out of line, so every includer that emits the same inline (Codex pass 32 rows) gave LNK2005
//   in the /FORCE link. The row now includes the shared header body and takes its address in an anonymous-namespace helper,
//   so it emits the one pick-any COMDAT like every includer (GOTCHAS nf86 / nf88; form of 0x008C7A70).
//   Was: a local C3DVector model with an out-of-line Initialise.
#define FABLE_RETAIL_C3DVECTOR
#include "engine/C3DVector.h"
namespace {
// Fidelity: scaffolding, not retail: takes the address of the shared C3DVector::Initialise so this object emits it out of line as
// a pick-any COMDAT (retail 0x0043CE90 is that out-of-line copy). Internal to this TU; never called.
void (C3DVector::* ReferenceInitialise())(float, float, float)
{
    return &C3DVector::Initialise;
}
}
