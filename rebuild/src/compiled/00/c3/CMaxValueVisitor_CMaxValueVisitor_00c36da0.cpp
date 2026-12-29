// CMaxValueVisitor::CMaxValueVisitor() -- constructs the stack visitor CGridCursor::GetMaxRadius walks its items with: vtable 0x012B51E8, the running maximum at +4 starting from 0.0f
// Leaf: ??0CMaxValueVisitor@@QAE@XZ
// Flags: /EHsc
// /EHsc: the grid cursor file is built /EHsc (the EH owners 0x00C36FB0 / 0x00C37000 carry same-TU copies of its ctor
//   bodies; 0x00C36E00 / 0x00C37050 are /EHsc too). The ctor's own bytes are the same either way; the ??_G copy this TU emits matches retail 0x00C37440 only under /EHsc.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C36DA0, 16 bytes, __thiscall `ret`, returns `this`.
// C32X s4ai: the class comes from the shared libpk/CGridCursorOwners.h (was a local model with the same layout).
#define FABLE_RETAIL_C3DVECTOR_LIBPK_IMPLICIT_COPY_PASS23
#define FABLE_RETAIL_AUDIO_GRID_CURSOR_PASS32
#define FABLE_RETAIL_CGRIDCURSOR_VISITORS
#include "libpk/CGridCursorOwners.h"

CMaxValueVisitor::CMaxValueVisitor()
    : m_max(0)
{
}
