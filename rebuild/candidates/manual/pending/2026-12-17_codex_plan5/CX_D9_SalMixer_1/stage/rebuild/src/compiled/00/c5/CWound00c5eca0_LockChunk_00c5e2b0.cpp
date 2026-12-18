// Leaf: ?FrameLock@CSalOutputKS@@UAEPAXXZ
// Retail 0x00C5E2B0. Kernel streaming slot 7 returns the Data pointer in the current 0x48-byte packet.
#define FABLE_RETAIL_CSALPLATFORM_CREATE_MIXER_PASS23
#include "rebuild_abi.h"
#include "engine/CSalOutputKS.h"

void* CSalOutputKS::FrameLock()
{
    return m_pPacketHeaderTable[m_nFrameIndex].header.Data;
}
