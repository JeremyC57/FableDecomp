// CSalOpenALBuffer::SetLocalDesc(const _CBUFFERDESC& desc) -- upload a buffer description into the OpenAL buffer: at most stereo (-14 otherwise); a buffer not yet created goes through Create; else clear the AL error, pick the AL format from the sample format and channel count, upload with alBufferData, translate the AL error and, when the buffer has a stereo twin, rebuild it (MakeStereoBuffer)
// Leaf: ?SetLocalDesc@CSalOpenALBuffer@@QAEHABU_CBUFFERDESC@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C4E1B0, length 158 bytes (+ int3 padding); `ret 4`.
// Name: one-source, GameCODA SDK 2.10 CODAApi.lib Release SalOpenALBuffer.obj ?SetLocalDesc@CSalOpenALBuffer@@QAEHABU_CBUFFERDESC@@@Z
//   (engine/CSalOpenALBuffer.h declares it), retail fork: the SDK body (274 bytes) has the same statement sequence -- `m_ffStatus & 1`
//   else Create(desc), GetError, the CodaFormatToOpenFormat switch (dec / dec, setne), BufferData, CheckError, then MakeStereoBuffer
//   when `m_ffStatus & 2` and the result is not negative -- and retail adds the leading channel test (-14) and calls the three
//   platform members out of line where the SDK expands them (bounded compare 93 / 59 instructions, not SDK-identical). No other SDK
//   member has this shape (sdkcmp2 v all five CSalOpenALBuffer members). In no PDB set. Was the stand-in
//   ?SetData@CAudioSoundBuffer@@QAEJPBUSWaveData@@@Z on a row-local CAudioSoundBuffer / SWaveData model (NFB36 run sld).
// Callees: CSalOpenALBuffer::Create 0x00C4DC40 (its self has the SDK name since kit C_PKTABLES_1)
// Caller: CSalBuffer::SetLocalDesc 0x00C3C7A0 (binds this name, same run).
// Model: `this` engine/CSalOpenALBuffer.h (m_uiBuffer[0] +0x00, m_ffStatus +0x08: bit 0 created, bit 1 stereo twin made; m_pDesc
//   +0x0C), the description engine/CodaBufferDesc.h _CBUFFERDESC (ffFormat +0x00: 1 16-bit, 2 8-bit; nChannels +0x04; nSamplesPerSec
//   +0x08; cbSize +0x0C; pvData +0x18).
// AL formats: AL_FORMAT_MONO8 0x1100, MONO16 0x1101, STEREO8 0x1102, STEREO16 0x1103 (any other sample format gives format 0).
// Shape: both description fields are read after the GetError call and before the format switch (an inline helper taking them by
//   value, the SDK's CSalOpenAL::CodaFormatToOpenFormat; locals give the same bytes), so the channel count is loaded once inside the
//   `dec eax` chain; the ternaries are `setne al ; lea eax,[eax+eax+base]`.

#define FABLE_RETAIL_CSALOPENALVOICE_ENVELOPE_PASS29
#define FABLE_RETAIL_CSALOPENALVOICE_CALCPARAMS_PASS31
#define FABLE_RETAIL_CODA_OPENAL_BUFFER_PASS26
#define FABLE_RETAIL_CCODACONTEXT_PROCESS
#define FABLE_RETAIL_CSALOPENAL_BUFFERDATA_OUTOFLINE    // 0x00C4D910
#define FABLE_RETAIL_CSALOPENAL_CHECKERROR_OUTOFLINE    // 0x00C4DBE0
#include "engine/CSalOpenALVoice.h"
#include "engine/CSalOpenALBuffer.h"

static inline int ToALFormat(unsigned int ffFormat, unsigned int nChannels)
{
    switch (ffFormat) {
    case 1:
        return nChannels == 1 ? 0x1101 : 0x1103;    // AL_FORMAT_MONO16 / AL_FORMAT_STEREO16
    case 2:
        return nChannels == 1 ? 0x1100 : 0x1102;    // AL_FORMAT_MONO8 / AL_FORMAT_STEREO8
    }
    return 0;
}

int CSalOpenALBuffer::SetLocalDesc(const _CBUFFERDESC& desc)
{
    if (desc.nChannels > 2)
        return -14;
    if (!(m_ffStatus & 1))
        return Create(desc);
    g_OpenAL.GetError();
    int format = ToALFormat(desc.ffFormat, desc.nChannels);
    g_OpenAL.BufferData(m_uiBuffer[0], format, desc.pvData, desc.cbSize, desc.nSamplesPerSec);
    int result = g_OpenAL.CheckError();
    if (result >= 0 && (m_ffStatus & 2))
        result = MakeStereoBuffer();
    return result;
}
