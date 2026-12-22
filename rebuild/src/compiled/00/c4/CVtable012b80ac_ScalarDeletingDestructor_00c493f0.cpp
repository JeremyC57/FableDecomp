// CFrameStreamer::`scalar deleting destructor'(flags) -- slot 6 of the base table.
// Leaf: ??_GCFrameStreamer@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C493F0, oracle length 31 bytes.
// Retail bytes:  test byte ptr [esp+4],1 ; push esi ; mov esi,ecx ; mov dword ptr [esi],offset CVtable_012b80ac::`vftable' ; je K ; push esi ; call operator delete ; add esp,4 ; K: mov eax,esi ; pop esi ; ret 4
// Class: CFrameStreamer of libpk/CCodaFrameStreamer.h, the streamer's abstract base, table 0x012B80AC; descriptive.
// Fidelity: the helper below is scaffolding, not retail: it runs the base destructor, so that VC7.1 emits the table 0x012B80AC and with it this function. Never called.
#define FABLE_RETAIL_CCODAFRAMESTREAMER_PASS23
#include "libpk/CCodaFrameStreamer.h"

namespace {
void EmitBaseTable(CFrameStreamer* streamer)
{
    streamer->CFrameStreamer::~CFrameStreamer();
}
}
