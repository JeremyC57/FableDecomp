// CCodaBufferQueue::IsBufferValid(unsigned int index) const -- whether the queue is created, `index` is in range and its slot holds a buffer
// Leaf: ?IsBufferValid@CCodaBufferQueue@@QBE_NI@Z
// Retail: Fable.exe @ 0x00C44430, 39 bytes, thiscall, `ret 4`, returns bool, no callees. Caller 0x00C72C5A (CSalOpenALVoice::UpdateQueue).
// Identity (CX1_CODAQ_1): GameCODA SDK 2.10 CODAApi.lib CodaBufferQueue.obj ?IsBufferValid@CCodaBufferQueue@@QBE_NI@Z (strong,
//   39 bytes) is byte-identical to retail. One source (the SDK): descriptive_names line. Was the descriptive stand-in
//   CircularQueue::GetItemAtIndex.
// Shape: the created test is the header's inline IsCreated() (GetSize() != 0) in an early return, then the range test: that puts
//   the `xor al,al` fail block between the two tests (`je fail ; cmp ; jb ok`).
// Model: engine/CCodaBufferQueue.h with the add-only opt-in FABLE_RETAIL_CCODABUFFERQUEUE_SDK (declares the member).
#define FABLE_RETAIL_CCODABUFFERQUEUE_SDK
#include "engine/CCodaBufferQueue.h"

bool CCodaBufferQueue::IsBufferValid(unsigned int index) const
{
    if (!IsCreated())
        return false;
    if (index >= m_nBuffers)
        return false;
    return m_ppBuffer[index] != 0;
}
