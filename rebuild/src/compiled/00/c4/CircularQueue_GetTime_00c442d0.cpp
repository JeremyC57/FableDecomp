// CCodaBufferQueue::GetBufferTime(unsigned int index) const -- the 64-bit play time stored for queue slot `index`
// Leaf: ?GetBufferTime@CCodaBufferQueue@@QBE_JI@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C442D0, 17 bytes (+ int3 padding), thiscall `ret 4`, edx:eax result.
// Retail bytes:  mov edx,[ecx+4] ; mov ecx,[esp+4] ; mov eax,[edx+ecx*8] ; mov edx,[edx+ecx*8+4] ; ret 4
// Identity (CX1_CODAQ_1): GameCODA SDK 2.10 CODAApi.lib CodaBufferQueue.obj ?GetBufferTime@CCodaBufferQueue@@QBE_JI@Z (strong,
//   17 bytes) is byte-identical to retail. One source (the SDK): descriptive_names line. Its only caller is
//   CSalOpenALVoice::UpdateQueue 0x00C72C40. Was the descriptive stand-in CircularQueue::GetTime (sweep1 / agent444).
// Model: engine/CCodaBufferQueue.h with the add-only opt-in FABLE_RETAIL_CCODABUFFERQUEUE_SDK (declares the member).
#define FABLE_RETAIL_CCODABUFFERQUEUE_SDK
#include "engine/CCodaBufferQueue.h"

CREFTIME CCodaBufferQueue::GetBufferTime(unsigned int index) const
{
    return m_pPlayTime[index];
}
