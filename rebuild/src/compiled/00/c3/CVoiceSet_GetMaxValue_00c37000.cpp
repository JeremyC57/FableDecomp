// CGridCursor::GetMaxRadius() -- walks the item collection at +0x10 with a stack visitor that keeps the largest item value (from 0) and returns it
// Leaf: ?GetMaxRadius@CGridCursor@@QAEMXZ
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C37000, 74 bytes, thiscall, no arguments, result in st0.
// Identity (descriptive, style): libpk has no PDB or RTTI; CGridCursor::UpdateRadius 0x00C37050 passes the result as the
//   radius of the CRegionMap(float radius, float cellSize) constructor 0x00C467D0. C32X s4ai: cursor and visitor from the
//   shared libpk headers (was CVoiceSet::GetMaxValue, a propagated label).
// Visitor: vtable 0x012B51E8, 8 bytes {vtable, max}; slot 0 Visit 0x00C36CC0; constructor 0x00C36DA0 (max = 0); abstract
//   base vtable 0x012B4160, whose destructor 0x00C37430 is the EH state-0 unwind action. The collection's slot 10 calls the
//   visitor for every item.
// Shape: `this` stays in edx across the constructor call because the constructor's body is in this translation unit
//   (it touches only eax/ecx); a same-TU noinline stand-in (not under `auto_inline(off)`, which would keep the base's
//   implicit constructor out of line) gives VC7.1 the same knowledge.
#define FABLE_RETAIL_C3DVECTOR_LIBPK_IMPLICIT_COPY_PASS23
#define FABLE_RETAIL_AUDIO_GRID_CURSOR_PASS32
#define FABLE_RETAIL_CGRIDCURSOR_VISITORS
#include "libpk/CGridCursorOwners.h"

__declspec(noinline) CMaxValueVisitor::CMaxValueVisitor()
    : m_max(0)
{
}

float CGridCursor::GetMaxRadius()
{
    CMaxValueVisitor visitor;
    Items.ForEach(&visitor);
    return visitor.m_max;
}
