// CCodaBufferQueue::GetPlayBuffer() const -- the buffer in the play slot, or 0 for an uncreated queue
// Leaf: ?GetPlayBuffer@CCodaBufferQueue@@QBEPAVCSalBuffer@@XZ
// Flags: none
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C35D10, 19 bytes, thiscall:
//   mov eax,[ecx+8] ; test eax,eax ; je Z ; mov eax,[ecx+10h] ; mov ecx,[ecx] ; mov eax,[ecx+eax*4] ; ret ; Z: xor eax,eax ; ret
//   One caller: 0x00C5B40A in CSalSwBaseVoice::SetNextPlayBuffer 0x00C5B300.
// Name: GameCODA 2.10 SDK symbol (CODAApi.lib Release CodaSource.obj COMDAT of the inline, 19 bytes, byte-identical to retail); one source
//   (descriptive_names basis one-source:gamecoda-sdk). No PDB set names it. Was the address-named stand-in CEntryTable_00c35d10::GetCurrentEntry
//   (whose header comment already noted the propagated manifest label CResource::GetUnusedFrames) (NFB19 queue, PRIORITY nfb6).
// Model: engine/CCodaBufferQueue.h. This is the out-of-line copy of the header's inline function: the SDK has it as a pick-any COMDAT, and Fable.exe has it
//   inline in 0x00C43910, 0x00C43DE0 and 0x00C44090. Up to kit C_CODASOURCE_2 this row defined it as a function of its own, which made it a strong definition.
#define FABLE_RETAIL_CSALSW_UPDATE_PASS30
#include "engine/CCodaBufferQueue.h"

namespace {
typedef CSalBuffer* (CCodaBufferQueue::*GetPlayBufferFn)() const;
// Fidelity: scaffolding, not retail: makes this object emit the inline function out of line. File-local; never called.
GetPlayBufferFn EmitGetPlayBuffer()
{
    return &CCodaBufferQueue::GetPlayBuffer;
}
}
