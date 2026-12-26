// Leaf: ?Restart@CGridCursor@@QAEXXZ
// Naming (kit C_PKTABLES_5, 2026-12-25): the visitor is CGridRestartVisitor (libpk/CGridCursorVisitors.h).
// Flags: /O2 /Oy /W3 /EHsc
// 0x00C36DB0. When rebuilding, UpdateCell calls this before Begin. The 012b51c8 visitor goes to Items at +0x10.
#define FABLE_RETAIL_C3DVECTOR_LIBPK_IMPLICIT_COPY_PASS23
#define FABLE_RETAIL_AUDIO_GRID_CURSOR_PASS32
#define FABLE_RETAIL_CGRIDCURSOR_VISITORS
#include "libpk/CGridCursor.h"
#include "libpk/CGridCursorVisitors.h"

CGridRestartVisitor::~CGridRestartVisitor()  // 0x00C37360
{
}

void CGridCursor::Restart()
{
    CGridRestartVisitor parameter;
    Items.ForEach(&parameter);
}
