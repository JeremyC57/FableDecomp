// CSalOpenALVoice::SetBuffer(const CCodaSource* pcSource) -- (vtable slot 3) stop the OpenAL source if it is playing or paused, then attach the source's sound: its whole buffer through the protected SetBuffer(CSalBuffer&) 0x00C72A40, else its created stream queue through CreateQueue, else AL_BUFFER 0; release the voice on a negative result
// Leaf: ?SetBuffer@CSalOpenALVoice@@UAEHPBVCCodaSource@@@Z
// Flags: /O2 /Oy /W3
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C72D00, 256 bytes, thiscall `ret 4`. Codex pass 33 row (text read as data).
// Name: GameCODA 2.10 CODAApi.lib SalOpenALVoice.obj `?SetBuffer@CSalOpenALVoice@@UAEHPBVCCodaSource@@@Z` (one source, vendor SDK library); its
//   callee 0x00C72A40 is the protected overload ?SetBuffer@CSalOpenALVoice@@IAEHAAVCSalBuffer@@@Z (landed, respelled in pass 33 kit g51).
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

enum { AL_BUFFER = 0x1009, AL_SOURCE_STATE = 0x1010, AL_PLAYING = 0x1012, AL_PAUSED = 0x1013 };

int CSalOpenALVoice::SetBuffer(const CCodaSource* pcSource)
{
    int result = 0;
    int state;
    GetOpenAL().GetSourceI(m_uiVoice, AL_SOURCE_STATE, &state);
    if (state == AL_PLAYING || state == AL_PAUSED)
        GetOpenAL().SourceStop(m_uiVoice);

    if (pcSource->GetBuffer())
        result = SetBuffer(*pcSource->GetBuffer());
    else if (pcSource->Queue().IsCreated())
        result = CreateQueue(pcSource->Queue());
    else
        GetOpenAL().SourceI(m_uiVoice, AL_BUFFER, 0);

    if (result < 0)
        Release();
    return result;
}
