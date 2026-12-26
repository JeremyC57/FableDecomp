// Leaf: ?End@CGridCursor@@QAEXXZ
// Naming (kit C_PKTABLES_5, 2026-12-25): the visitor is CGridEndVisitor (libpk/CGridCursorVisitors.h).
// Flags: /O2 /Oy /W3 /EHsc
// 0x00C36E50. UpdateCell ends the walk with this call. The 012b51d8 visitor goes to Items at +0x10.
#define FABLE_RETAIL_C3DVECTOR_LIBPK_IMPLICIT_COPY_PASS23
#define FABLE_RETAIL_AUDIO_GRID_CURSOR_PASS32
#define FABLE_RETAIL_CGRIDCURSOR_VISITORS
#include "libpk/CGridCursor.h"
#include "libpk/CGridCursorVisitors.h"

CGridEndVisitor::~CGridEndVisitor()  // 0x00C373D0
{
}

void CGridCursor::End()
{
    CGridEndVisitor parameter;
    Items.ForEach(&parameter);
}
