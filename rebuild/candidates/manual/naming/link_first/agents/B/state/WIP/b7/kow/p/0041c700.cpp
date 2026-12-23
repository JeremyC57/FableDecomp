// CGraphicFrame::ReleaseData() -- drop this frame's reference to its frame data, destroying the data at the last reference
// Leaf: ?ReleaseData@CGraphicFrame@@AAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x0041C700, 94 bytes, plain `ret`, no caller.
// Name: FableWin.pdb ?ReleaseData@CGraphicFrame@@AAEXXZ (0x01D2D310), directly after ??1CGraphicFrame@@QAE@XZ (0x01D2D2F0), both in the sprite unit.
//   Retail holds two uncalled equal bodies in that unit, 0x0041C150 and 0x0041C700; the split follows that order (placement_guesses.tsv).
//   ?UnInitialise@CGraphicFrame@@QAEXXZ is 0x00A00B90, the copy that is called.
// Shape: /O2 (16-aligned entry). `delete data` compiles to a call of the out-of-line ??_G (28 bytes; retail's ??_G
// 0x0041BDF0 has 12 other callers), so the destructor call and ::operator delete are spelled out; the pointer is bound to
// a local once (re-reading FrameData gives 101 bytes).
#define FABLE_RETAIL_CGRAPHICFRAME
#define FABLE_RETAIL_CGRAPHICFRAME_GETTEXTURE
#define FABLE_RETAIL_CGRAPHICFRAME_RELEASE_OWNERS
#include "engine/CGraphicFrame.h"

void CGraphicFrame::ReleaseData()
{
    CGraphicFrameData* data = FrameData;
    if (data)
    {
        if (--data->ReferenceCount == 0)
            { data->~CGraphicFrameData(); ::operator delete(data); }
        FrameData = 0;
    }
}
