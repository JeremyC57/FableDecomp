// CCodaBufferQueue::GetPlayBuffer() const -- the buffer in the play slot, or 0 for an uncreated queue
// Leaf: ?GetPlayBuffer@CCodaBufferQueue@@QBEPAVCSalBuffer@@XZ
// Flags: none
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C35D10, 19 bytes, thiscall:
//   mov eax,[ecx+8] ; test eax,eax ; je Z ; mov eax,[ecx+10h] ; mov ecx,[ecx] ; mov eax,[ecx+eax*4] ; ret ; Z: xor eax,eax ; ret
//   One caller: 0x00C5B40A in CSalSwBaseVoice::SetNextPlayBuffer 0x00C5B300.
// Name: GameCODA 2.10 SDK symbol (CODAApi.lib Release CodaSource.obj COMDAT of the inline, 19 bytes, byte-identical to retail); one source
//   (descriptive_names basis one-source:gamecoda-sdk). No PDB set names it. Was the address-named stand-in CEntryTable_00c35d10::GetCurrentEntry
//   (whose header comment already noted the propagated manifest label CResource::GetUnusedFrames) (NFB19 queue, PRIORITY nfb6).
// Model: engine/CCodaBufferQueue.h with the add-only opt-in FABLE_RETAIL_CCODABUFFERQUEUE_GETPLAYBUFFER (the SDK inline declared out of
//   line; the body here is the header inline's).
#define FABLE_RETAIL_CSALSW_UPDATE_PASS30
#define FABLE_RETAIL_CCODABUFFERQUEUE_GETPLAYBUFFER
#include "engine/CCodaBufferQueue.h"

CSalBuffer* CCodaBufferQueue::GetPlayBuffer() const
{
    return IsCreated() ? m_ppBuffer[m_nPlay] : 0;
}
