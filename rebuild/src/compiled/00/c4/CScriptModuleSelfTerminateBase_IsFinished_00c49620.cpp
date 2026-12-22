// CCodaFrameStreamer::GetQueuedFrameCount() -- slot 2: all frames less the free ones.
// Leaf: ?GetQueuedFrameCount@CCodaFrameStreamer@@UAEJXZ
// Class: CCodaFrameStreamer of libpk/CCodaFrameStreamer.h, table 0x012B8138; its trace strings name .\CCodaFrameStreamer.cpp. Member names are descriptive.
// Was CScriptModuleSelfTerminate::IsFinished, a propagated label: the only reference is slot 2 of the table.
#define FABLE_RETAIL_CCODAFRAMESTREAMER_PASS23
#include "libpk/CCodaFrameStreamer.h"

long CCodaFrameStreamer::GetQueuedFrameCount()
{
    return m_frames - m_freeFrames.GetCount();
}
