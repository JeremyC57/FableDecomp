// CCodaFrameStreamer::GetFrame() -- slot 3: wait for a free frame, count it as handed out and return it.
// Leaf: ?GetFrame@CCodaFrameStreamer@@UAEPAVCCodaFrame@@XZ
// Class: CCodaFrameStreamer of libpk/CCodaFrameStreamer.h, table 0x012B8138; its trace strings name .\CCodaFrameStreamer.cpp. Member names are descriptive.
// SubmitFrame 0x00C49470 checks and lowers the same count (+0x70) when the frame comes back.
#define FABLE_RETAIL_CCODAFRAMESTREAMER_PASS23
#include "libpk/CCodaFrameStreamer.h"

CCodaFrame* CCodaFrameStreamer::GetFrame()
{
    CCodaFrame* frame = m_freeFrames.Receive();
    ++m_framesOut;
    return frame;
}
