// CSalOutputKS::FrameIsReady() -- fewer frames queued than the buffer has
// Leaf: ?FrameIsReady@CSalOutputKS@@UAE_NXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C5E2A0, 11 bytes.
// Name: symbol of the GameCODA 2.10 SDK (CODAApi.lib, SalOutputKS.obj); no PDB covers this library. The SDK body has the same 11 bytes; slot 6 of the class table 0x012B914C.
#define FABLE_RETAIL_CSALPLATFORM_CREATE_MIXER_PASS23   // the slot order of Fable.exe
#include "engine/CSalOutputKS.h"

bool CSalOutputKS::FrameIsReady()
{
    return m_nFrameCount < m_nFrames;
}
