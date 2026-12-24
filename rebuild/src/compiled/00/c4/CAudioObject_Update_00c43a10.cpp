// CCodaSource::Process(CREFTIME rtNow) -- one step of the source: start, resume or update its voice and take over the new play state
// Leaf: ?Process@CCodaSource@@QAEX_J@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C43A10, 274 bytes, thiscall `ret 8`. Callers: CCodaContext::Process 0x00C3D470, at 0x00C3D56D and 0x00C3D59E.
// Name: GameCODA SDK 2.10, CODAApi.lib CodaSource.obj (one source, descriptive_names line): 274 bytes in the SDK too, the same three calls in the same order.
// Callees: slots 7 to 10 of CSalVoice (PlayBuffer, PlayQueue, Update, Resume); SetPlayMode 0x00C43570, FlushQueue 0x00C437C0, QueueCallback 0x00C432F0.
#define FABLE_RETAIL_PASS22_CCODA3D_CREATE
#define FABLE_RETAIL_PASS22_CSALSW_CALCPARAMS
#define FABLE_RETAIL_CSALVOICE_RETAIL_SLOT_ORDER
#define FABLE_RETAIL_CSALVOICE_PURE_SLOTS
#define FABLE_RETAIL_CSALCONTEXT_VOICES
#define FABLE_RETAIL_CCODASOURCE_SETNOTPLAYING
#define FABLE_RETAIL_CCODACONTEXT_GETUPDATE
#define FABLE_RETAIL_CSALSW_UPDATE_PASS30
#define FABLE_RETAIL_CCODASOURCE_QUEUE_API
#define FABLE_RETAIL_CCODASOURCE_PLAYBACK
#include "engine/CCodaSource.h"
#include "engine/CSalPlatform.h"
#include "engine/CSalVoice.h"

void CCodaSource::Process(CREFTIME rtNow)
{
    unsigned int ffPlayMode = GetPlayMode();
    m_Params.ffUpdate |= CODA.GetUpdate();
    unsigned int ffStatus = ffPlayMode;
    if (ffPlayMode == 1) {
        if (m_pBuffer)
            ffStatus = m_pVoice->PlayBuffer(this);
        else
            ffStatus = m_pVoice->PlayQueue(this, rtNow);
    } else if (ffPlayMode == 0x10) {
        ffStatus = m_pVoice->Resume(rtNow);
    }
    if ((ffStatus & 6) || (ffPlayMode & 6) || IsMixing())
        ffStatus = m_pVoice->Update(this, rtNow);
    if (ffStatus != GetPlayStatus()) {
        SetPlayMode(ffStatus);
        if ((ffStatus & 0x200) && !IsMixing()) {
            m_ffStatus |= 0x200;
            if (m_pfnPlayCallback)
                m_pfnPlayCallback(this, GetPlayStatus(), m_PlayCallbackData);
        }
        if (ffStatus == 0 && m_Queue.IsCreated() && !m_Queue.IsEmpty()) {
            FlushQueue();
            QueueCallback();
        }
    }
    m_Params.ffUpdate = 0;
}
