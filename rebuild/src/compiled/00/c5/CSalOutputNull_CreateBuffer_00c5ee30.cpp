// CSalOutputNull::CreateBuffer(unsigned int nSamplesPerSec, unsigned int nBufferSamples) -- the silent output's buffer setup: the ready
//   threshold becomes nBufferSamples / 128 frames, the frame count and the ready flag are cleared; always succeeds
// Leaf: ?CreateBuffer@CSalOutputNull@@UAE_NII@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C5EE30, 32 bytes, thiscall, ret 8; slot 3 of the CSalOutputNull vtable 0x012B9174 (cell 0x012B9180),
//   the CreateBuffer slot of CSalOutput (CSalOutputDs slot 3 0x00C57380, between Release and CreateReverbBuffer).
// Name: GameCODA SDK 2.10 CSalOutput member, as engine/CSalOutputNull.h declares it (one source, like the landed siblings Release 0x00C5EE20 /
//   FrameIsReady 0x00C5EE60). Parameter names descriptive.
// Shape: `shr 7` of the second argument into m_readyCount (+0x604), then m_frameReady (+0x60C) and m_frameCount (+0x608) from one zero.
#define FABLE_RETAIL_CSALPLATFORM_CREATE_MIXER_PASS23
#include "rebuild_abi.h"
#include "engine/CSalOutputNull.h"

bool CSalOutputNull::CreateBuffer(unsigned int nSamplesPerSec, unsigned int nBufferSamples)
{
    m_readyCount = nBufferSamples / 128;
    m_frameReady = false;
    m_frameCount = 0;
    return true;
}
