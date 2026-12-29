// CGridFractionVisitor::CGridFractionVisitor(CVector3* fraction) -- installs the visitor vtable 0x012B51E0 and keeps the within-cell fraction pointer at +0x4
// Leaf: ??0CGridFractionVisitor@@QAE@PAUCVector3@@@Z
// Flags: /EHsc
// /EHsc: the grid cursor file is built /EHsc (the EH owners 0x00C36FB0 / 0x00C37000 carry same-TU copies of its ctor
//   bodies; 0x00C36E00 / 0x00C37050 are /EHsc too). The ctor's own bytes are the same either way; the ??_G copy this TU emits matches retail 0x00C37410 only under /EHsc.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C36D80, oracle length 18 bytes.
// Retail bytes:  mov eax,ecx ; mov ecx,[esp+4] ; mov dword ptr [eax],offset vftable 0x012B51E0 ; mov [eax+0x4],ecx ; ret 4
// Identity (descriptive, style): libpk has no PDB or RTTI; CGridCursor::PostFraction 0x00C36FB0 builds this visitor on its
//   frame and native slot 0 0x00C36CB0 consumes the pointer. Class from the shared libpk/CGridCursorOwners.h (C32X s4ai
//   respell; was CVtable_012b51e0).
#define FABLE_RETAIL_C3DVECTOR_LIBPK_IMPLICIT_COPY_PASS23
#define FABLE_RETAIL_AUDIO_GRID_CURSOR_PASS32
#define FABLE_RETAIL_CGRIDCURSOR_VISITORS
#include "libpk/CGridCursorOwners.h"

CGridFractionVisitor::CGridFractionVisitor(CVector3* fraction)
    : Fraction(fraction)
{
}
