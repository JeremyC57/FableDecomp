// Flags: /O2 /Oy /W3
// Leaf: ?SetBuffer@CSalOpenALVoice@@UAEHPBVCCodaSource@@@Z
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
