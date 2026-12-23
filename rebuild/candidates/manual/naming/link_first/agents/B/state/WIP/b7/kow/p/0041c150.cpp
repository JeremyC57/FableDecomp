// CGraphicFrame::~CGraphicFrame() -- drop this frame's reference to its shared frame data, deleting the data at the last one
// Leaf: ??1CGraphicFrame@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x0041C150, 94 bytes, plain `ret`, no caller.
// Name: FableWin.pdb ??1CGraphicFrame@@QAE@XZ (0x01D2D2F0), directly before ?ReleaseData@CGraphicFrame@@AAEXXZ (0x01D2D310), both in the sprite unit.
//   Retail holds two uncalled equal bodies in that unit, 0x0041C150 and 0x0041C700; the split follows that order (placement_guesses.tsv).
//   ?UnInitialise@CGraphicFrame@@QAEXXZ is 0x00A00B90, the copy that is called.
// Body: retail expands ReleaseData here, and ~CGraphicFrameData (Uninitialise 0x009FCBA0, the PTexture release) in it.
// Shape: `delete data` calls the out-of-line ??_G, so the destructor call and ::operator delete are written out, as in 0x0041C700.
#define FABLE_RETAIL_CGRAPHICFRAME
#define FABLE_RETAIL_CGRAPHICFRAME_GETTEXTURE
#define FABLE_RETAIL_CGRAPHICFRAME_RELEASE_OWNERS
#include "engine/CGraphicFrame.h"

CGraphicFrame::~CGraphicFrame()
{
    CGraphicFrameData* data = FrameData;
    if (data)
    {
        if (--data->ReferenceCount == 0)
            { data->~CGraphicFrameData(); ::operator delete(data); }
        FrameData = 0;
    }
}
