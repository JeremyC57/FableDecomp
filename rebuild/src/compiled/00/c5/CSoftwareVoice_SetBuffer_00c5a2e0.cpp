// CSalSwBaseVoice::SetPlayBuffer(const CSalBuffer& rBuffer, bool bResume) -- slot 18 of the GameCODA software voice vtables: copy the
//   buffer's description into the voice, work out the object size (2 bytes a sample for format 1, 1 for format 2, else the platform
//   object size, times the channel count), create the play buffer over the buffer's data window (from the loop start when the same buffer
//   resumes, to the loop end when resuming a looped buffer), then the base SetPlayBuffer
// Leaf: ?SetPlayBuffer@CSalSwBaseVoice@@MAEXABVCSalBuffer@@_N@Z
// Flags: none
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C5A2E0, 222 bytes, thiscall `ret 8`.
// Name: GameCODA SDK 2.10 symbol (CODAApi.lib Release SalSwBaseVoice.obj defines ?SetPlayBuffer@CSalSwBaseVoice@@MAEXABVCSalBuffer@@_N@Z,
//   protected virtual). One source: descriptive_names basis one-source:gamecoda-sdk; body comparison in NFB23 evidence/SDKCMP.txt (SDK
//   COMDAT of the same length, displacement-only differences). Was the stand-in ?SetBuffer@CSoftwareVoice@@UAEXPAVCSoundBuffer@@_N@Z
//   (NFB23 run create, SalSw wave step 04).
// Identity: slot 18 (+0x48) of the software voice vtables 0x012B5C60 / 0x012B5CD0 / 0x012B5D70 / 0x012B8AE0 (data references only); no
//   code reference, no binding as a target. It overrides CSalBaseVoice::SetPlayBuffer 0x00C59880, which it calls last.
// Model: `this` is engine/CSalSwBaseVoice.h: m_pcBuffer +0x0C, m_BufferDesc +0x58, m_PlayBuffer +0xB4.
// Callees: CSalBufferBase::GetDesc 0x00C3C4A0 (the header's spelling, one of the four bound to that address, F-NFB22-3),
//   CSalSwBuffer::Create 0x00C5CE00 (respelt in this run), CSalBaseVoice::SetPlayBuffer 0x00C59880, virtual slots 19 / 20 / 21
//   GetPlatformObjectSize / GetPlatformBufferLoopStart / GetPlatformBufferEnd.
// Shape (kept from the landed row): the description copy is the implicit 28-byte struct assignment (`rep movsd`, 7); the object-size
//   switch keeps the default (virtual) arm on the fall-through.
#define FABLE_RETAIL_PASS22_CSALSW_CALCPARAMS
#define FABLE_RETAIL_CSALSWBUFFER_ISEMPTY
#define FABLE_RETAIL_CSALSW_UPDATE_PASS30
#define FABLE_RETAIL_CSALPLATFORM_CREATE_SW_PASS23
#define FABLE_RETAIL_CSALSWBUFFER_CREATE
#define FABLE_RETAIL_CODA_OPENAL_BUFFER_PASS26
#include "engine/CSalSwBaseVoice.h"
#include "engine/CSalBuffer.h"

void CSalSwBaseVoice::SetPlayBuffer(const CSalBuffer& rBuffer, bool bResume)
{
    m_BufferDesc = rBuffer.GetDesc();
    unsigned int cbSample;
    switch (m_BufferDesc.ffFormat) {
    case 1:
        cbSample = 2;
        break;
    case 2:
        cbSample = 1;
        break;
    default:
        cbSample = GetPlatformObjectSize();
        break;
    }
    unsigned int cbStart;
    if (&rBuffer == m_pcBuffer && bResume) {
        cbStart = m_BufferDesc.cbLoopStart;
        if (cbStart == 0) {
            if (m_BufferDesc.ffFormat > 0 && m_BufferDesc.ffFormat <= 2)
                cbStart = 0;
            else
                cbStart = GetPlatformBufferLoopStart();
        }
    } else {
        cbStart = 0;
    }
    unsigned int cbEnd;
    if (bResume && m_BufferDesc.cbLoopEnd != 0)
        cbEnd = m_BufferDesc.cbLoopEnd;
    else if (m_BufferDesc.ffFormat > 0 && m_BufferDesc.ffFormat <= 2)
        cbEnd = m_BufferDesc.cbSize;
    else
        cbEnd = GetPlatformBufferEnd();
    unsigned int nChannels = m_BufferDesc.nChannels;
    unsigned int cbObject = nChannels * cbSample;
    unsigned int nObjects = (cbEnd - cbStart) / cbObject;
    m_PlayBuffer.Create((unsigned char*)m_BufferDesc.pvData + cbStart, nObjects, cbObject, nChannels, 0, nObjects);
    CSalBaseVoice::SetPlayBuffer(rBuffer, bResume);
}
