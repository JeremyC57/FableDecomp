// CCodaBufferQueue::GetBuffer(unsigned int index) const -- the buffer stored in queue slot `index`
// Leaf: ?GetBuffer@CCodaBufferQueue@@QBEAAVCSalBuffer@@I@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C442C0, 12 bytes (+ int3 padding), thiscall `ret 4`.
// Retail bytes:  mov eax,[ecx] ; mov ecx,[esp+4] ; mov eax,[eax+ecx*4] ; ret 4
// Identity (CX1_CODAQ_1): GameCODA SDK 2.10 CODAApi.lib CodaBufferQueue.obj ?GetBuffer@CCodaBufferQueue@@QBEAAVCSalBuffer@@I@Z
//   (strong, 12 bytes) is byte-identical to retail. One source (the SDK; no PDB name set has GameCODA classes): descriptive_names
//   line. Its only caller is CSalOpenALVoice::UpdateQueue 0x00C72C40 (SDK name, SalOpenALVoice.obj). Was the descriptive
//   stand-in CircularQueue::GetItem (sweep1 / agent444).
// Model: engine/CCodaBufferQueue.h with the add-only opt-in FABLE_RETAIL_CCODABUFFERQUEUE_SDK (declares the member).
#define FABLE_RETAIL_CCODABUFFERQUEUE_SDK
#include "engine/CCodaBufferQueue.h"

CSalBuffer& CCodaBufferQueue::GetBuffer(unsigned int index) const
{
    return *m_ppBuffer[index];
}
