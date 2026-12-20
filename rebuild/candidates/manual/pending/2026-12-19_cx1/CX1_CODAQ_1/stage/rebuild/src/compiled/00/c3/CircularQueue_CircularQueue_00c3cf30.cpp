// CCodaBufferQueue::~CCodaBufferQueue() -- the queue's inline destructor, out of line: Release the queue (VC7.1 tail-calls it, `jmp`)
// Leaf: ??1CCodaBufferQueue@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C3CF30, 5 bytes (`jmp 00C44550`).
// Identity (CX1_CODAQ_1): GameCODA SDK 2.10 CODAApi.lib emits ??1CCodaBufferQueue@@QAE@XZ as a pick-any COMDAT (selection 2) in
//   CodaSource.obj, CodaContext.obj and Coda2DSource.obj, each `jmp ?Release@CCodaBufferQueue@@AAEXXZ`, byte-identical to retail:
//   the SDK header defines it inline. Retail evidence that it is inline: the source destructor 0x00C3CF40 expands it (a direct call
//   of CCodaBufferQueue::Release 0x00C44550 at +0x54) while its unwind funclet 0x01214F88 calls this out-of-line copy.
//   One source (the SDK): descriptive_names line. Was the descriptive stand-in ??1CircularQueue@@QAE@XZ.
// Model: engine/CCodaBufferQueue.h with the add-only opt-in FABLE_RETAIL_CCODABUFFERQUEUE_SDK (the inline destructor).
#define FABLE_RETAIL_CCODABUFFERQUEUE_SDK
#include "engine/CCodaBufferQueue.h"

namespace {   // Emission harness (not a retail function): a qualified call makes VC7.1 emit the inline destructor's pick-any
              // COMDAT, as the unwind funclet's call does in retail. It references only the home.
void DestroyQueue(CCodaBufferQueue* queue) { queue->CCodaBufferQueue::~CCodaBufferQueue(); }
}
