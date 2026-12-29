// CGridCursor::PostFraction(CVector3* fraction) -- wrap the within-cell fraction in a CGridFractionVisitor and hand its address to the item collection embedded at +0x10 (virtual slot 10)
// Leaf: ?PostFraction@CGridCursor@@QAEXPAUCVector3@@@Z
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C36FB0, 77 bytes, thiscall, `ret 4`, EH state 0 while the visitor lives.
// Identity (descriptive, style): libpk has no PDB or RTTI; only caller CGridCursor::Update 0x00C371C0, which always posts
//   the fraction when a snapshot exists. C32X s4ai: cursor and visitor from the shared libpk headers (was
//   CUnprovenPKAgent_00c36fb0::Post with a CVtable_012b51e0 message).
// Callees: CGridFractionVisitor::CGridFractionVisitor(CVector3*) 0x00C36D80; the collection's virtual slot 10 (+0x28).
// Shape (family K061, representative 0x00C2BCF0): the visitor constructor's body is compiled earlier in this TU, so VC7.1
//   knows it leaves edx alone and parks `this` there (`mov edx,ecx ; ... call ; lea ecx,[edx+10h]`).
#define FABLE_RETAIL_C3DVECTOR_LIBPK_IMPLICIT_COPY_PASS23
#define FABLE_RETAIL_AUDIO_GRID_CURSOR_PASS32
#define FABLE_RETAIL_CGRIDCURSOR_VISITORS
#include "libpk/CGridCursorOwners.h"

// Same-TU body of the visitor constructor (retail 0x00C36D80, landed separately): a noinline stand-in (not under
// `auto_inline(off)`, which would keep the base's implicit constructor out of line too) so that the caller sees its
// register use. Only PostFraction is graded from this file.
__declspec(noinline) CGridFractionVisitor::CGridFractionVisitor(CVector3* fraction)
    : Fraction(fraction)
{
}
void CGridCursor::PostFraction(CVector3* fraction)
{
    CGridFractionVisitor visitor(fraction);
    Items.ForEach(&visitor);
}
