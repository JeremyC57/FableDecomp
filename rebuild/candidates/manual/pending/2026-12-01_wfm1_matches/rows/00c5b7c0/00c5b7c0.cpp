// 00c5b7c0 CSalSwBaseVoice::Update
// Leaf: ?Update@CSalSwBaseVoice@@UAEIPAVCCodaSource@@_J@Z
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_SAL_SW_BASE_VOICE_UPDATE_INLINES_PASS30
#define FABLE_RETAIL_PASS22_CCODA3D_CREATE
#define FABLE_RETAIL_CSALSW2D_CALCPARAMS_PASS29
#define FABLE_RETAIL_CSALSW_UPDATE_PASS30
#define FABLE_RETAIL_PASS22_CSALSW_CALCPARAMS
#define FABLE_RETAIL_CSALSW3D_CALCPARAMS
#define FABLE_RETAIL_CSALPLATFORM_CREATE_SW_PASS23
#define FABLE_RETAIL_CSALSWBUFFER_ISEMPTY
#define FABLE_RETAIL_CODA_OPENAL_BUFFER_PASS26
#include "engine/CSalSwBaseVoice.h"
#include "engine/CCodaSource.h"
#include "engine/CodaCaps.h"
#include "engine/CSalPlatform.h"
#include "engine/CCodaEAX.h"
#include "engine/CSalOpenALReverb.h"
#include "engine/CSalBuffer.h"
#include "engine/CodaPCM.h"
#include <string.h>

enum { SWV_FRAME_SAMPLES = 128 };

unsigned int CSalSwBaseVoice::Update(CCodaSource* pSource, CREFTIME time)
{
    bool bBufferCallback = pSource->GetBufferCallback() != 0;
    bool bPreMixCallback = pSource->GetPreMixCallback() != 0;
    CalcParams(pSource, time);
    bool bStopped = IsStopped();
    bool bProcess = (IsHistory() || IsFiltering() || IsSrcActive() || bPreMixCallback) ? 1 : 0;
    unsigned int nSamples;
    unsigned int nPlayed = 0;
    unsigned int ffRet = 0;
    while (nPlayed < SWV_FRAME_SAMPLES) {
        nSamples = SWV_FRAME_SAMPLES - nPlayed;
        if (IsStopped() || (IsRunningOut() && !IsHistory())) {
            bProcess = true;
            ProcessSilence(nSamples);
            break;
        }
        bool bPlayBuffer;
        if (IsRunningOut() || !m_PlayBuffer.IsValid())
            bPlayBuffer = false;
        else {
            bPlayBuffer = true;
            if (m_rtBufferPlay > time) {
                unsigned int nSilent = (unsigned int)((m_rtBufferPlay - time) * 44100 / g_SalCaps.RefTimeTicksPerSec) - nPlayed;
                if (nSilent) {
                    bProcess = true;
                    bPlayBuffer = false;
                    if (nSamples > nSilent)
                        nSamples = nSilent;
                }
            }
        }
        if (IsStopping() && m_rtStop <= time + (g_SalCaps.RefTimeTicksPerSec * (nPlayed + nSamples) / 44100)) {
            if (bPlayBuffer)
                nSamples = (unsigned int)((m_rtStop - time) * 44100 / g_SalCaps.RefTimeTicksPerSec) - nPlayed;
            Stop(0);
        }
        if (bPlayBuffer) {
            if (IsFormatConverted() || m_PlayBuffer.GetNumValid() <= nSamples || bBufferCallback)
                bProcess = true;
        } else
            bProcess = true;
        if (bProcess) {
            if (bPlayBuffer || IsHistory())
                nSamples = ProcessSamples(pSource, bPlayBuffer, nSamples);
            else
                ProcessSilence(nSamples);
            SetNextPlayBuffer(pSource);
        }
        nPlayed += nSamples;
    }
    if (IsFiltering()) {
        if (bStopped) {
            m_Filter[0].ClearHistory();
            m_Filter[1].ClearHistory();
        } else {
            short* psData = (short*)m_ProcessBuffer.GetBuffer();
            if (IsStereoFiltering(pSource)) {
                StereoFilter(psData, SWV_FRAME_SAMPLES, 0);
                psData += SWV_FRAME_SAMPLES;
                StereoFilter(psData, SWV_FRAME_SAMPLES, 1);
            } else {
                if (IsLPFiltering())
                    m_Filter[0].ProcessLP(psData, SWV_FRAME_SAMPLES);
                if (IsEQFiltering())
                    m_Filter[1].ProcessEQ(psData, SWV_FRAME_SAMPLES);
            }
        }
    }
    unsigned int nChannels;
    if (bPreMixCallback) {
        _CBUFFERDESC desc;
        CDATACALLBACK pfnCallback = pSource->GetPreMixCallback();
        nChannels = m_pMixBuffer->GetNumChannels();
        if (m_BufferDesc.nChannels == 1 && nChannels > 1)
            for (unsigned int nChannel = 1; nChannel < nChannels; ++nChannel)
                m_ProcessBuffer.CopyChannel(nChannel, 0);
        desc.ffFormat = C_FORMAT_INT16;
        desc.nChannels = m_pMixBuffer->GetNumChannels();
        desc.nSamplesPerSec = g_SalCaps.SWMixer.nSamplesPerSec;
        desc.cbSize = m_ProcessBuffer.GetNumObjects() * m_ProcessBuffer.GetObjectSize() * nChannels;
        desc.cbLoopStart = 0;
        desc.cbLoopEnd = 0;
        desc.pvData = m_ProcessBuffer.GetBuffer();
        pfnCallback(pSource, &desc, 0);
        ffRet |= C_MIXING;
    } else
        nChannels = m_BufferDesc.nChannels;
    CSalSwBuffer* pProcessBuffer;
    if (bProcess)
        pProcessBuffer = &m_ProcessBuffer;
    else
        pProcessBuffer = &m_PlayBuffer;
    bool bReverb = false;
    CCodaEAX* pEAX = CODA.GetEAX();
    if (pSource->GetCaps() & (((pEAX && !pEAX->IsHardwareEAX()) ? C_CAPS_EAX : 0) | C_CAPS_REVERB)) {
        CSalReverb* pReverb = g_pSal->GetReverb();
        if (pReverb)
            if (pReverb->IsActive())
                bReverb = true;
    } else if (pSource->GetCaps() & ((pEAX && pEAX->IsHardwareEAX()) ? C_CAPS_EAX : 0))
        bReverb = true;
    Mix(*pProcessBuffer, nChannels, bReverb);
    SetNextPlayBuffer(pSource);
    if (!m_PlayBuffer.IsCreated()) {
        if (IsRunningOut())
            --m_nRunOutFrames;
        else if (bPreMixCallback)
            return ffRet;
        else
            StartRunOut(time);
        if (!m_nRunOutFrames) {
            m_ffParams = 0;
            return ffRet;
        }
    }
    if (IsStopped()) {
        if (!bPreMixCallback)
            m_ffParams &= ~0x100;
        ffRet |= C_STOPPED;
    } else if (IsReleasingEnvelopes())
        ffRet |= C_RELEASING;
    else
        ffRet |= C_PLAYING;
    return ffRet;
}
