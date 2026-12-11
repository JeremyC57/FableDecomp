// Leaf: ?CalcParams@CSalOpenALVoice@@AAEXPBVCCodaSource@@_J@Z
#define FABLE_RETAIL_PASS22_CSALSW_CALCPARAMS
#define FABLE_RETAIL_PASS22_CCODA3D_CREATE
#define FABLE_RETAIL_CSALVOICE_RETAIL_SLOT_ORDER
#define FABLE_RETAIL_CSALVOICE_PURE_SLOTS
#define FABLE_RETAIL_CSALVOICE_IMPLICIT_DTOR
#define FABLE_RETAIL_CCODAOBJECT_CTOR
#define FABLE_RETAIL_CSALBASEVOICE_CTOR
#define FABLE_RETAIL_CSALBASEVOICE_NO_ISCREATED
#define FABLE_RETAIL_CSALOPENALVOICE_ENVELOPE_PASS29
#define FABLE_RETAIL_CSALOPENALVOICE_QUEUE_CORE_PASS31
#define FABLE_RETAIL_CSALOPENALVOICE_CALCPARAMS_PASS31
#define FABLE_RETAIL_CSALOPENALVOICE_PLAYQUEUE_PASS31
#define FABLE_RETAIL_CODA_OPENAL_BUFFER_PASS26
#define FABLE_RETAIL_CSALOPENALVOICE_EAX_OVERRIDES
#define FABLE_RETAIL_CSALOPENALVOICE_CTOR
#define FABLE_RETAIL_CSALOPENALVOICE_SLOT_OVERRIDES
#define FABLE_RETAIL_CSALSW_UPDATE_PASS30
#include "engine/CCodaSource.h"
#include "engine/CSalOpenALVoice.h"
#include "engine/CSalOpenALBuffer.h"
#include "engine/CSalOpenAL2DVoice.h"
#include "engine/CSalOpenAL3DVoice.h"
#include "engine/CCoda3DSource.h"
#include "engine/CSalPlatform.h"

void CSalOpenALVoice::CalcParams(const CCodaSource* source, CREFTIME now)
{
    const CODASOURCE& params = source->GetParams();
    unsigned int flags;
    if (IsStarting())
        flags = InitParams(source, params, now);
    else
        flags = params.ffUpdate;
    flags |= GetOpenAL().GetUpdateFlags();
    if (flags & 1) {
        int looping;
        if (source->GetBuffer() && source->IsLooping())
            looping = 1;
        else
            looping = 0;
        GetOpenAL().SourceI(m_uiVoice, 0x1007, looping);
    }
    if (IsReleasing() && m_rtRelease <= now) {
        m_ffParams &= ~0x200;
        m_ffStatus &= ~0x5e;
        if (params.pLevelEnv && !(m_ffStatus & 0x20)) {
            m_ffStatus |= 0x20;
            CalcLevelEnvDecay(now, params.pLevelEnv->fRelease);
        }
    }
    if (!IsLevelEnvReleased()) {
        if (CalcLevelEnvelope(params.pLevelEnv, (flags & 8) != 0, now))
            flags |= 8;
    }
    if ((flags & 0x20) && !IsStarting())
        UpdatePitchLFO(params.pPitchLFO, now);
    if (params.pPitchLFO) {
        CalcPitchLFO(params.pPitchLFO, now);
        flags |= 0x20;
    }
    if (flags || g_pSal->GetUpdate()) {
        if (Is3D()) {
            CCoda3DSource* source3D = source->Get3D();
            static_cast<CSalOpenAL3DVoice*>(this)->CalcParams(source3D, flags);
        } else {
            CCoda2DSource* source2D = source->Get2D();
            static_cast<CSalOpenAL2DVoice*>(this)->CalcParams(source2D, flags);
        }
    }
    m_ffStatus &= ~1;
}
