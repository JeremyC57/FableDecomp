// CSalOpenAL2DVoice::CalcParams(const CCoda2DSource* source, unsigned int flags) -- push the changed 2D source parameters to OpenAL: the gain (source gain x level envelope x headroom, capped at 1), the pitch (x pitch LFO, stepped down by 0.8 while OpenAL rejects it) and the EAX direct / room levels
// Leaf: ?CalcParams@CSalOpenAL2DVoice@@QAEXPBVCCoda2DSource@@I@Z
// Flags: /O2 /Oy /W3
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C733D0, 610 bytes, thiscall `ret 8`. Codex pass 33 row (text read as data).
// Name: GameCODA 2.10 CODAApi.lib SalOpenALVoice.obj `?CalcParams@CSalOpenAL2DVoice@@QAEXPBVCCoda2DSource@@I@Z` (one source, vendor SDK library);
//   its caller 0x00C72E00 binds this spelling since pass 33 kit g51 (was the stand-in CAudioSource::ApplySoftware).
#define FABLE_RETAIL_PASS22_CSALSW_CALCPARAMS
#define FABLE_RETAIL_PASS22_CCODA3D_CREATE
#define FABLE_RETAIL_CSALVOICE_RETAIL_SLOT_ORDER
#define FABLE_RETAIL_CSALVOICE_PURE_SLOTS
#define FABLE_RETAIL_CSALVOICE_IMPLICIT_DTOR
#define FABLE_RETAIL_CSALBASEVOICE_NO_ISCREATED
#define FABLE_RETAIL_CSALOPENALVOICE_ENVELOPE_PASS29
#define FABLE_RETAIL_CSALOPENALVOICE_QUEUE_CORE_PASS31
#define FABLE_RETAIL_CSALOPENALVOICE_CALCPARAMS_PASS31
#define FABLE_RETAIL_CSALOPENALVOICE_PLAYQUEUE_PASS31
#define FABLE_RETAIL_CSALOPENALVOICE_DIMENSION_PARAMS_PASS31
#define FABLE_RETAIL_CSALOPENAL_EAX3SETSOURCE_SOURCE_FIRST
#define FABLE_RETAIL_CODA_OPENAL_BUFFER_PASS26
#define FABLE_RETAIL_CSALSW3D_CALCPARAMS
#define FABLE_RETAIL_CSALSW2D_CALCPARAMS_PASS29
#define FABLE_RETAIL_PASS22_CCODACONTEXT_CREATE
#include "engine/CCodaSource.h"
#include "engine/CSalOpenAL2DVoice.h"
#include "engine/CCoda2DSource.h"

enum { AL_PITCH=0x1003, AL_GAIN=0x100a, AL_INVALID_VALUE=0xa003,
       DSPROPERTY_EAXBUFFER_DIRECT=5, DSPROPERTY_EAXBUFFER_ROOM=7 };

void CSalOpenAL2DVoice::CalcParams(const CCoda2DSource* source, unsigned int flags)
{
    const CODASOURCE& params = source->GetParams();
    const CODA2DSOURCE& params2D = source->Get2DParams();
    if (flags & 0xa) {
        float gain=params.fGain * m_fLevelEnvGain * GetOpenAL().GetHeadroomGain();
        if (gain > 1.0f) gain = 1.0f;
        GetOpenAL().SourceF(m_uiVoice,AL_GAIN,gain);
    }
    if (flags & 0x24) {
        GetOpenAL().GetError();
        float pitch=params.fPitch * m_fPitchLFOPitch;
        int error = AL_INVALID_VALUE;
        while (error == AL_INVALID_VALUE && pitch > 0.0f) {
            GetOpenAL().SourceF(m_uiVoice,AL_PITCH,pitch);
            error=GetOpenAL().GetError();
            pitch*=0.8f;
        }
    }
    if (flags & 0x2000)
        g_OpenAL.EAX3SetSource(m_uiVoice,DSPROPERTY_EAXBUFFER_DIRECT,(void*)&params2D.iDirectLevel,4);
    if (flags & 0x4000)
        g_OpenAL.EAX3SetSource(m_uiVoice,DSPROPERTY_EAXBUFFER_ROOM,(void*)&params2D.iReverbLevel,4);
}
