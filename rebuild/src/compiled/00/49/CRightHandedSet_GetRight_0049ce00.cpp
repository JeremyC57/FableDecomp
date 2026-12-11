// CRightHandedSet::GetRight() const -- the right vector of the frame: the cross product Forward x Up, returned by value
// Leaf: ?GetRight@CRightHandedSet@@QBE?AVC3DVector@@XZ
// Plan phase 4 (2026-11-05), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0049CE00, length 55 bytes.
// Retail bytes:  fld [ecx+0Ch] ; mov eax,[esp+4] ; fmul [ecx+4] ; fld [ecx+10h] ; fmul [ecx] ; fsubp st(1),st ; fld [ecx+14h] ;
//                fmul [ecx] ; fld [ecx+8] ; fmul [ecx+0Ch] ; fsubp st(1),st ; fld [ecx+10h] ; fmul [ecx+8] ; fld [ecx+14h] ;
//                fmul [ecx+4] ; fsubp st(1),st ; fstp [eax] ; fstp [eax+4] ; fstp [eax+8] ; ret 4
// PDB layout (struct_layouts_egor.tsv, CRightHandedSet = 24 bytes): +0 C3DVector Up, +0xC C3DVector Forward.
// Result: x = Up.Z*Forward.Y - Up.Y*Forward.Z, y = Up.X*Forward.Z - Up.Z*Forward.X, z = Up.Y*Forward.X - Up.X*Forward.Y.
// Shape: an inline CrossProduct(a, b) helper called as CrossProduct(Forward, Up) builds the result with C3DVector's (x, y, z)
// constructor straight into the hidden return slot; its arguments are evaluated right to left (z first), so the three
// components sit on the x87 stack and are stored x, y, z. The x87 load order of each product follows the helper's
// reference parameters: the same products written directly on the members load Up.Y before Forward.X in the first
// product (VC7.1 does not keep the source operand order of a `*` there).
// Coordinator fix (C32W, ruling R-LNK2005-HEADER, 2026-12-11): retail emitted this header inline once, where used (pick-any COMDAT).
//   The row defined it strongly out of line, so every includer that emits the same inline (Codex pass 32 rows 0x00941900,
//   0x008F12D0) gave LNK2005 in the /FORCE link. The row now includes the shared engine/CRightHandedSet.h body (FABLE_RETAIL_
//   CRIGHTHANDEDSET: `Forward ^ Up` over C3DVector's grouped operator^, the text row 0x00941900 emits) and takes its address in an
//   anonymous-namespace helper, so it emits the one pick-any COMDAT like every includer (GOTCHAS nf86 / nf88; form of 0x008C7A70).
//   Was: a local CRightHandedSet model with an out-of-line GetRight over a local CrossProduct helper.
#define FABLE_RETAIL_C3DVECTOR_ORIGINAL_COPY_FORMAL
#define FABLE_RETAIL_C3DVECTOR_ORIGINAL_GROUPED_CROSS_PASS22
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CRIGHTHANDEDSET
#include "engine/C3DVector.h"
#include "engine/CRightHandedSet.h"
namespace {
// Fidelity: scaffolding, not retail: takes the address of the shared CRightHandedSet::GetRight so this object emits it out of line
// as a pick-any COMDAT (retail 0x0049CE00 is that out-of-line copy). Internal to this TU; never called.
C3DVector (CRightHandedSet::* ReferenceGetRight())() const
{
    return &CRightHandedSet::GetRight;
}
}
