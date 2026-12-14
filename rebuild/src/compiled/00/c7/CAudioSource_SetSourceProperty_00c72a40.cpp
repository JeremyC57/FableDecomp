// CSalOpenALVoice::SetBuffer(CSalBuffer& buffer) -- attach a sound buffer to the voice's OpenAL source: translate the buffer to its AL id through the virtual GetBufferID (slot 19; a negative result is returned as is), clear the AL error state, alSourcei(source, AL_BUFFER, id), then return the context's error check
// Leaf: ?SetBuffer@CSalOpenALVoice@@IAEHAAVCSalBuffer@@@Z
// Flags: /O2 /Oy /W3
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C72A40, 170 bytes (+6 int3), thiscall `ret 4`.
// Name: GameCODA 2.10 CODAApi.lib SalOpenALVoice.obj `?SetBuffer@CSalOpenALVoice@@IAEHAAVCSalBuffer@@@Z` (one source, the vendor SDK
//   library; protected non-virtual overload beside the virtual SetBuffer(const CCodaSource*) of slot 3, 0x00C72D00). Pass 33 kit g51
//   respelled the landed descriptive CAudioSource::SetSourceProperty(CItem*) to it, on engine/CSalOpenALVoice.h (body: Codex pass 33
//   respell unit 00c72a40, read as data). Its caller 0x00C72D00 (held Codex row) binds this spelling.
#define FABLE_RETAIL_PASS22_CSALSW_CALCPARAMS
#define FABLE_RETAIL_PASS22_CCODA3D_CREATE
#define FABLE_RETAIL_CSALVOICE_RETAIL_SLOT_ORDER
#define FABLE_RETAIL_CSALVOICE_PURE_SLOTS
#define FABLE_RETAIL_CSALVOICE_IMPLICIT_DTOR
#define FABLE_RETAIL_CSALBASEVOICE_NO_ISCREATED
#define FABLE_RETAIL_CSALOPENALVOICE_ENVELOPE_PASS29
#define FABLE_RETAIL_CSALOPENALVOICE_QUEUE_CORE_PASS31
#define FABLE_RETAIL_CSALOPENALVOICE_SLOT_OVERRIDES
#define FABLE_RETAIL_CSALOPENALVOICE_CALCPARAMS_PASS31
#define FABLE_RETAIL_CODA_OPENAL_BUFFER_PASS26
#define FABLE_RETAIL_CCODACONTEXT_PROCESS
#define FABLE_RETAIL_CSALOPENAL_SOURCE_PLAY_PAUSE
#define FABLE_RETAIL_CSALOPENAL_SOURCE_INLINES
#define FABLE_RETAIL_CSALOPENAL_SOURCE_STOP
#define FABLE_RETAIL_CSALOPENAL_SOURCESTOP_INLINE
#define FABLE_RETAIL_CSALSW_UPDATE_PASS30
#define FABLE_RETAIL_CSALOPENALVOICE_SETBUFFER
#include "engine/CCodaSource.h"
#include "engine/CSalOpenALVoice.h"

int CSalOpenALVoice::SetBuffer(CSalBuffer& buffer)
{
    CSalOpenAL& context = GetOpenAL();
    unsigned int bufferID;
    int result = GetBufferID(buffer, bufferID);
    if (result < 0)
        return result;

    context.GetError();
    context.SourceI(m_uiVoice, 0x1009 /* AL_BUFFER */, bufferID);
    return context.CheckError();
}
