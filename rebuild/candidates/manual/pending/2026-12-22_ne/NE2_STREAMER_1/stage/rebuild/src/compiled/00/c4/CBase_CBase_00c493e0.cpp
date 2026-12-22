// CFrameStreamer::~CFrameStreamer() -- the empty inline destructor's out-of-line copy, called by the unwind code of both streamer units.
// Leaf: ??1CFrameStreamer@@UAE@XZ
// Class: CFrameStreamer of libpk/CCodaFrameStreamer.h, the streamer's abstract base, table 0x012B80AC; descriptive.
// Fidelity: the helper below is scaffolding, not retail: it runs the destructor, so that VC7.1 emits its copy. Never called.
#define FABLE_RETAIL_CCODAFRAMESTREAMER_PASS23
#include "libpk/CCodaFrameStreamer.h"

namespace {
void EmitBaseDestructor(CFrameStreamer* streamer)
{
    streamer->CFrameStreamer::~CFrameStreamer();
}
}
