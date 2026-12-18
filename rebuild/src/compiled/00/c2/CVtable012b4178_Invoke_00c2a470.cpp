// Leaf: ?Visit@CGridCursorUpdateVisitor@@UAEXPAUCGridCursor@@@Z
// 0x00C2A470. Slot 0 at 012b4178 is followed by the deleting destructor. Passes its flag at +4 into CGridCursor::Update at 00c371c0.
#define FABLE_RETAIL_C3DVECTOR_LIBPK_IMPLICIT_COPY_PASS23
#define FABLE_RETAIL_AUDIO_GRID_CURSOR_PASS32
#include "libpk/CGridCursor.h"

class CGridCursorUpdateVisitor {                        // vtable 0x012B4178: { Visit, scalar deleting destructor }
public:
    virtual void Visit(CGridCursor* cursor);
    unsigned char m_flag;                       // +0x04
};

void CGridCursorUpdateVisitor::Visit(CGridCursor* cursor)
{
    cursor->Update(m_flag);
}
