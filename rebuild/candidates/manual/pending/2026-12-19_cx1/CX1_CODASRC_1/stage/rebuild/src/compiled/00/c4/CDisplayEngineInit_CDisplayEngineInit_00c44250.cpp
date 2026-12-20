// CCodaBufferQueue::CCodaBufferQueue() -- the GameCODA source buffer queue's constructor: every member zeroed through one zero register,
//   the buffer count first (the SDK's initialiser), then the rest in declaration order
// Leaf: ??0CCodaBufferQueue@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C44250, length 32 bytes (31 + int3).
// Names (CX1 CX1_CODASRC_1): GameCODA 2.10 SDK, one source (descriptive_names line): CODAApi.lib CodaBufferQueue.obj defines
//   ??0CCodaBufferQueue@@QAE@XZ strong, 31 bytes, byte-identical. Was ??0CCoverMember_00c42d60@@QAE@XZ on a CDisplayEngineInit-shaped model
//   (nine zero stores): the PDB CDisplayEngineInit constructor has the same bytes but is landed at 0x00419270 (one address, one name).
// Model: engine/CCodaBufferQueue.h (FABLE_RETAIL_CCODABUFFERQUEUE_CTOR); the SDK's initialiser stores the count first.
#define FABLE_RETAIL_CCODABUFFERQUEUE_CTOR
#include "engine/CCodaBufferQueue.h"

CCodaBufferQueue::CCodaBufferQueue()
    : m_nBuffers(0)
{
    m_ppBuffer = 0;
    m_pPlayTime = 0;
    m_nAdd = 0;
    m_nPlay = 0;
    m_hLastBuffer = 0;
    m_Format.ffFormat = 0;
    m_Format.nChannels = 0;
    m_Format.nSamplesPerSec = 0;
}
