// CSalOutputDsReverb::CreateReverbBuffer(nSamples) -- create the reverb send's DirectSound buffer (CreateDSBuffer 0x00C57140 with 1 channel, nSamples, 3D),
// take its IDirectSound3DBuffer, switch 3D processing off (SetMode DS3DMODE_DISABLE, immediate), mute its direct path through the EAX 3.0 buffer property
// set (IKsPropertySet::Set, all parameters zero but lDirect = -10000) and start it looping. Slot 4 of the vftable 0x012B8D98 (its only reference, 0x012B8DA8).
// Leaf: ?CreateReverbBuffer@CSalOutputDsReverb@@UAE_NI@Z
// Flags: /Ob1
// /Ob1 (NFB36 run ob1, D-NFB35-5): the CSalOutputDsReverb unit's flag (row 0x00C56D60 carries it). The leaf is the same 206 bytes with and
//   without it.
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C56D70, 206 bytes, thiscall `ret 4`.
// Name: descriptive (style). Slot 4 is retail-only: engine/CSalOutputKS.h (account B) declares it on CSalOutput as the descriptive
//   `virtual bool CreateReverbBuffer(unsigned int)`; this is its one override, in the class whose vftable 0x012B8D98 the SDK-identical ??0CSalOutputDsReverb
//   0x00C56D30 stores. The SDK 2.10 CSalOutputDsReverb overrides CreateBuffer instead (?CreateBuffer@CSalOutputDsReverb@@UAE_NII@Z, 257 bytes, 33 structural
//   differences: the closest body). Was ?CreateLoopingBuffer@CDSoundStreamBuffer@@UAE_NK@Z (descriptive).
// Model (NFB35 run ds2): engine/CSalOutputDs.h (new; CSalOutput from engine/CSalOutputKS.h with the retail-only slot 4). Retail member order: m_pDsBuffer +4,
//   m_pDs +8, m_outputOffset +0xC, m_outputBufferSize +0x10, m_outputFrameSize +0x14 (the SDK 2.10 CodeView has m_pDsBuffer last).
// Data: _IID_IDirectSound3DBuffer 0x012AC5E4, _IID_IKsPropertySet 0x012A9714, ?SAL_EAX30_BufferProperties@@3U_GUID@@B 0x012BEEA0 (the SDK's name of the datum).
//   The 0x48-byte property block is EAX40.h's EAXSOURCEPROPERTIES (the EAX 3.0 buffer block has the same 18 fields).
// Shape: every test is an `if (...) return false;` (VC7.1 keeps the shared false block right after the first test and folds the tail to
//   `neg eax ; sbb al,al ; inc al`); the 3D-buffer pointer is homed in the dead nSamples slot; IKsPropertySet is queried twice and neither interface is
//   released (literal retail); the block is zeroed with an inline memset (`rep stosd`).
#include <string.h>
#define FABLE_RETAIL_CSALPLATFORM_CREATE_MIXER_PASS23
#include "engine/CSalOutputDs.h"

extern const GUID SAL_EAX30_BufferProperties;                    // 0x012BEEA0

bool CSalOutputDsReverb::CreateReverbBuffer(unsigned int nSamples)
{
    if (!CreateDSBuffer(1, nSamples, true))
        return false;
    IDirectSound3DBuffer* buffer3d;
    if (m_pDsBuffer->QueryInterface(IID_IDirectSound3DBuffer, (void**)&buffer3d) < 0)
        return false;
    IKsPropertySet* properties;
    if (buffer3d->QueryInterface(IID_IKsPropertySet, (void**)&properties) < 0)
        return false;
    if (buffer3d->SetMode(DS3DMODE_DISABLE, DS3D_IMMEDIATE) < 0)
        return false;
    if (buffer3d->QueryInterface(IID_IKsPropertySet, (void**)&properties) < 0)
        return false;
    EAXSOURCEPROPERTIES eax;
    memset(&eax, 0, sizeof(eax));
    eax.lDirect = -10000;
    if (properties->Set(SAL_EAX30_BufferProperties, 1, 0, 0, &eax, sizeof(eax)) < 0)
        return false;
    if (m_pDsBuffer->Play(0, 0, DSBPLAY_LOOPING) != 0)
        return false;
    return true;
}
