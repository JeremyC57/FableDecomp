// CCodaFrame::`scalar deleting destructor'(flags).
// Leaf: ??_GCCodaFrame@@QAEPAXI@Z
// Class: CCodaFrame of libpk/CCodaFrameStreamer.h, the 16-bit PCM frame of .\CFrame.cpp; descriptive.
// The streamer's destructor 0x00C49650, which deletes the frames, has its own copy.
// Fidelity: the helper below is scaffolding, not retail: it destroys a frame, so that VC7.1 emits this function. Never called.
#define FABLE_RETAIL_CCODAFRAMESTREAMER_PASS23
#define FABLE_RETAIL_CCODAFRAMESTREAMER_DESTRUCTOR
#include "libpk/CCodaFrameStreamer.h"

namespace {
void EmitFrameDeletingDestructor(CCodaFrame* frame)
{
    frame->~CCodaFrame();
}
}
