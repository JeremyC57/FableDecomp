// CRightHandedSet::CRightHandedSet(const C3DVector& up, const C3DVector& forward) -- constructor: copy the up and forward vectors
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00487050, length 46 bytes.
// Leaf: ??0CRightHandedSet@@QAE@ABVC3DVector@@0@Z
// Plan phase 4 (2026-11-05), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail bytes:  mov eax,ecx ; mov ecx,[esp+4] ; mov edx,[ecx] ; mov [eax],edx ; mov edx,[ecx+4] ; mov [eax+4],edx ; mov ecx,[ecx+8] ;
//                mov [eax+8],ecx ; mov ecx,[esp+8] ; mov edx,[ecx] ; mov [eax+0Ch],edx ; mov edx,[ecx+4] ; mov [eax+10h],edx ;
//                mov ecx,[ecx+8] ; mov [eax+14h],ecx ; ret 8
// PDB layout (struct_layouts_egor.tsv, CRightHandedSet = 24 bytes): +0 C3DVector Up, +0xC C3DVector Forward.
// Shape: both members copy-constructed in the initialiser list through the engine's memberwise C3DVector copy constructor
// (three dword moves each through edx, every store off the `this` copy in eax, as in the landed 0x007AB450); the
// implicit copy constructor or assignment routes each member through its own address register instead (push esi,
// `mov edx,eax` / `lea edx,[eax+0Ch]`).
// Coordinator fix (C32W, ruling R-LNK2005-HEADER, 2026-12-11): retail emitted this header inline once, where used (pick-any COMDAT).
//   The row defined it strongly out of line, so every includer that emits the same inline (Codex pass 32 row 0x0072FB70) gave
//   LNK2005 in the /FORCE link. The row now includes the shared engine/CRightHandedSet.h body (FABLE_RETAIL_CRIGHTHANDEDSET_CTOR_INLINE:
//   `: Up(up), Forward(forward) {}`) and constructs one through placement new in an anonymous-namespace helper compiled at
//   inline_depth(0), so it emits the one pick-any COMDAT like every includer (GOTCHAS nf86 / nf88; the form of 0x00873A10 / NF542).
//   Was: a local CRightHandedSet model with an out-of-line constructor.
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CRIGHTHANDEDSET
#define FABLE_RETAIL_CRIGHTHANDEDSET_CTOR_INLINE
#include "engine/CRightHandedSet.h"
#include <new>
namespace {
// Fidelity: scaffolding, not retail: constructs a CRightHandedSet in place, not inlined, so this object emits the shared constructor
// out of line as a pick-any COMDAT (retail 0x00487050 is that out-of-line copy). Internal to this TU; never called.
#pragma inline_depth(0)
void EmitCRightHandedSetConstructor(void* where, const C3DVector& up, const C3DVector& forward)
{
    new (where) CRightHandedSet(up, forward);
}
#pragma inline_depth()
}
