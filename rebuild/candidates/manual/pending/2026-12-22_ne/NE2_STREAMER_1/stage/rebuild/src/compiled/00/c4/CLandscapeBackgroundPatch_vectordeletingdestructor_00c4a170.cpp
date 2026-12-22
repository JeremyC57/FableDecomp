// CCodaFrameStreamer::`scalar deleting destructor'(flags) -- slot 6.
// Leaf: ??_GCCodaFrameStreamer@@UAEPAXI@Z
// Flags: /EHsc
// Class: CCodaFrameStreamer of libpk/CCodaFrameStreamer.h, table 0x012B8138; its trace strings name .\CCodaFrameStreamer.cpp. Member names are descriptive.
// Fidelity: the helper below is scaffolding, not retail: it copies a streamer, so that VC7.1 emits the table 0x012B8138 and with it this function. Never called.
#define FABLE_RETAIL_CCODAFRAMESTREAMER_PASS23
#define FABLE_RETAIL_CCODAFRAMESTREAMER_DESTRUCTOR
#include "libpk/CCodaFrameStreamer.h"

namespace {
void EmitStreamerTable(const CCodaFrameStreamer& streamer)
{
    CCodaFrameStreamer copy(streamer);
}
}
