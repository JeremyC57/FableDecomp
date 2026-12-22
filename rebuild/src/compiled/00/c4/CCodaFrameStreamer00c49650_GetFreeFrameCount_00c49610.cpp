// CCodaFrameStreamer::GetFreeFrameCount() -- slot 1: how many frames wait in the mailbox of free frames at +0x1c.
// Leaf: ?GetFreeFrameCount@CCodaFrameStreamer@@UAEJXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C49610, 8 bytes, thiscall, plain `ret` through the tail call: `add ecx,1Ch ; jmp 0x00C49C30`.
// Class: CCodaFrameStreamer of libpk/CCodaFrameStreamer.h, table 0x012B8138; its trace strings name .\CCodaFrameStreamer.cpp. Member names are descriptive.
#define FABLE_RETAIL_CCODAFRAMESTREAMER_PASS23
#include "libpk/CCodaFrameStreamer.h"

long CCodaFrameStreamer::GetFreeFrameCount()
{
    return m_freeFrames.GetCount();
}
