// CSalOutputDs::CreateBuffer(nChannels, nSamples) -- create the DirectSound buffer (CreateDSBuffer 0x00C57140, not 3D) and start it looping:
// IDirectSoundBuffer::Play(0, 0, DSBPLAY_LOOPING); true only when both succeed. Slot 3 of the vftables 0x012B8DF8 / 0x012B8D98.
// Leaf: ?CreateBuffer@CSalOutputDs@@UAE_NII@Z
// Flags: none
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C57380, 55 bytes, thiscall `ret 8`.
// Name: slot position, one source (the SDK). GameCODA SDK 2.10 SalOutputDs.obj defines ?CreateBuffer@CSalOutputDs@@UAE_NII@Z (86 bytes, 29 structural
//   differences: the SDK passes its own m_pDsBuffer by reference); retail's body is the fork's. It is slot 3 of the vftable 0x012B8DF8 that ??0CSalOutputDs
//   0x00C572F0 stores, the CreateBuffer slot of engine/CSalOutputKS.h's CSalOutput. Was ?CreateAndPlay@CDSoundStreamBuffer@@UAE_NKK@Z (descriptive).
// Model (NFB35 run ds2): engine/CSalOutputDs.h (new; CSalOutput from engine/CSalOutputKS.h with the retail-only slot 4). Retail member order: m_pDsBuffer +4,
//   m_pDs +8, m_outputOffset +0xC, m_outputBufferSize +0x10, m_outputFrameSize +0x14 (the SDK 2.10 CodeView has m_pDsBuffer last).
// Shape: retail's byte `neg eax ; sbb al,al ; inc al` comes from the if / return-false form. Parameter names are mine.
#define FABLE_RETAIL_CSALPLATFORM_CREATE_MIXER_PASS23
#include "engine/CSalOutputDs.h"

bool CSalOutputDs::CreateBuffer(unsigned int nChannels, unsigned int nSamples)
{
    if (!CreateDSBuffer(nChannels, nSamples, false))
        return false;
    if (m_pDsBuffer->Play(0, 0, DSBPLAY_LOOPING) != 0)
        return false;
    return true;
}
