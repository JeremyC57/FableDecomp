// C3DVector::Cross(const C3DVector& other) const -- returns this x other through the hidden result pointer
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C25860, length 57 bytes.
// Leaf: ?Cross@C3DVector@@QBE?BV1@ABV1@@Z
// Name: FableWin.pdb ?Cross@C3DVector@@QBE?BV1@ABV1@@Z (0x01D8E950; the only C3DVector cross-product member of either PDB; the body is the
//   cross product with the hidden result pointer, const this, `ret 8`). Naming wave 19: landed as the descriptive CrossProduct.
// Retail bytes: mov eax,[esp+8] ; fld [ecx] ; fmul [eax+4] ; fld [ecx+4] ; fmul [eax] ; fsubp ; (Y) ; (X) ; mov eax,[esp+4] ; fsubp ; fstp [eax] ; fstp [eax+4] ; fstp [eax+8] ; ret 8
// The manifest label "CRightHandedSet::GetRight" is propagated: the body reads `this` as a bare C3DVector and
// takes one more vector by reference (`ret 8` = hidden result + argument), so it is the vector cross product.
// Coordinator fix (C32W, ruling R-LNK2005-HEADER, 2026-12-11): retail emitted this header inline once, where used (pick-any COMDAT).
//   The row defined it strongly out of line, so every includer that emits the same inline (Codex pass 32 rows) gave LNK2005
//   in the /FORCE link. The row now includes the shared header body and takes its address in an anonymous-namespace helper,
//   so it emits the one pick-any COMDAT like every includer (GOTCHAS nf86 / nf88; form of 0x008C7A70).
//   Was: the declaration-only FABLE_RETAIL_C3DVECTOR_LIBPK_OUTOFLINE route with a row-local Cross body. The shared body is the
//   FableWin form (Cross at 0x01D8E950 delegates to operator^ at 0x01B40A20), the text held row 0x006AF7D0 emits.
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DVECTOR_ORIGINAL_GROUPED_CROSS_PASS22
#define FABLE_RETAIL_C3DVECTOR_CROSS_GROUP_LEADING_PRODUCTS
#define FABLE_RETAIL_C3DVECTOR_CROSS_OPERATOR_PASS29
#include "engine/C3DVector.h"
namespace {
// Fidelity: scaffolding, not retail: takes the address of the shared C3DVector::Cross so this object emits it out of line as a
// pick-any COMDAT (retail 0x00C25860 is that out-of-line copy). Internal to this TU; never called.
const C3DVector (C3DVector::* ReferenceCross())(const C3DVector&) const
{
    return &C3DVector::Cross;
}
}
