// CSalSwBaseVoice::ConvertFormat(CSalSwBuffer& rcSource, const void* pvData, unsigned int nSamples, unsigned int nChannel) -- convert one
//   channel of the play buffer's samples (16-bit or 8-bit PCM, interleaved) to 16-bit mono in the static format buffer, commit them, and
//   consume the source objects once the last channel is done
// Leaf: ?ConvertFormat@CSalSwBaseVoice@@MAEXAAVCSalSwBuffer@@PBXII@Z
// Flags: none
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C5A5B0, 250 bytes, thiscall `ret 0x10`.
// Name: GameCODA SDK 2.10 symbol (CODAApi.lib Release SalSwBaseVoice.obj defines ?ConvertFormat@CSalSwBaseVoice@@MAEXAAVCSalSwBuffer@@PBXII@Z;
//   protected virtual; ProcessSamples 0x00C5B480 calls the slot with (m_PlayBuffer, data, samples, channel)). One source: descriptive_names
//   basis one-source:gamecoda-sdk. Was the stand-in ?ReadChannel@CSoftwareVoice@@UAEXPAVCAudioRingBuffer@@PBEKK@Z (NFB22 flipb, SalSw wave
//   step 03, R-NFB2-2: the function writes the protected static CSalSwBaseVoice::m_FormatBuffer 0x0143BF88).
// Identity: slot 23 (+0x5C) of the software voice vtables 0x012B5C60 / 0x012B5CD0 / 0x012B5D70 / 0x012B8AE0 (the four data references);
//   no code reference.
// Model: `this` is engine/CSalSwBaseVoice.h; only m_pcBuffer (+0x0C) is read. The buffer description is read through
//   CSalBufferBase::GetDesc 0x00C3C4A0 (engine/CSalBuffer.h; the format 1 = 16-bit, 2 = 8-bit).
// Callees: CSalSwBuffer::Add 0x00C5CF00 on m_FormatBuffer, CSalSwBuffer::Remove 0x00C5CF20 on the source buffer.
// Shape: the write pointer is the inline GetWriteBuffer (buffer + write cursor * object size); the 8-bit sample is read as `signed char`
//   (retail `movsx`); the channel count is re-read through the const description each strided iteration (the 16-bit store may alias it);
//   the mono 16-bit arm is the memcpy intrinsic.
#define FABLE_RETAIL_PASS22_CSALSW_CALCPARAMS
#define FABLE_RETAIL_CSALSWBUFFER_ISEMPTY
#define FABLE_RETAIL_CSALSW_UPDATE_PASS30
#define FABLE_RETAIL_CODA_OPENAL_BUFFER_PASS26
#include "engine/CSalBuffer.h"
#include "engine/CSalSwBaseVoice.h"
#include <string.h>

void CSalSwBaseVoice::ConvertFormat(CSalSwBuffer& rcSource, const void* data, unsigned int frames, unsigned int channel)
{
    const _CBUFFERDESC* desc = &m_pcBuffer->GetDesc();
    short* dst = (short*)m_FormatBuffer.GetWriteBuffer();
    switch (desc->ffFormat) {
    case 1: {
        const short* src = (const short*)data + channel;
        if (desc->nChannels == 1) {
            memcpy(dst, src, frames * 2);
        } else {
            for (unsigned int i = 0; i < frames; i++) {
                dst[i] = *src;
                src += desc->nChannels;
            }
        }
        break;
    }
    case 2: {
        const signed char* src = (const signed char*)data + channel;
        if (desc->nChannels == 1) {
            for (unsigned int i = 0; i < frames; i++)
                dst[i] = (short)((src[i] - 0x80) << 8);
        } else {
            for (unsigned int i = 0; i < frames; i++)
                dst[i] = (short)((src[desc->nChannels * i] - 0x80) << 8);
        }
        break;
    }
    }
    m_FormatBuffer.Add(frames);
    if (channel == desc->nChannels - 1)
        rcSource.Remove(frames);
}