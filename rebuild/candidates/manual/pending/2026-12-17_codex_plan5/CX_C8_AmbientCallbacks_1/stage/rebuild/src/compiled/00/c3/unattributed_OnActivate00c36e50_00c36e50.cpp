// Leaf: ?End@CGridCursor@@QAEXXZ
// Flags: /O2 /Oy /W3 /EHsc
// 0x00C36E50. UpdateCell ends the walk with this call. The 012b51d8 visitor goes to Items at +0x10.
#define FABLE_RETAIL_C3DVECTOR_LIBPK_IMPLICIT_COPY_PASS23
#define FABLE_RETAIL_AUDIO_GRID_CURSOR_PASS32
#include "libpk/CGridCursor.h"

struct CParam_012b51d8 {
    virtual void v00();
    CParam_012b51d8() { }
    ~CParam_012b51d8() { }
};

void CGridCursor::End()
{
    CParam_012b51d8 parameter;
    Items.ForEach(reinterpret_cast<CGridCursorVisitor*>(&parameter));
}
