// CSalRenderDisable::Process(const short* pInput, int*(&output)[4]) -- vtable slot 2 of the GameCODA plain-gain ("HRTF disabled") renderer
// Grade: RELOCATION_MATCH (fg, default flags; first grade)
// Leaf: ?Process@CSalRenderDisable@@UAEXPBFAAY03PAH@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C6E8F0, 673 bytes, thiscall `ret 8`; slot 2 of vtable 0x012BEDB8 (constructor 0x00C6E760).
// Name (two sources): the GameCODA 2.10 SDK CODAApi.lib Release/SalRenderDisable.obj defines ?Process@CSalRenderDisable@@UAEXPBFAAY03PAH@Z with
//   retail's instruction stream except that retail expands CSalMutex::Enter / Leave inline; CODAApiDbg.lib Debug/SalRenderDisable.obj CodeView
//   gives the class, the slot and the body order; NF452 names the vtable 0x012BEDB8 class CSalRenderDisable (engine/CSalRenderDisable.h).
//   Was the placeholder CVtable_012bedb8::Process.
// Source: the SDK SalRenderDisable.cpp order: the file-static intMix and the private static Mix (out of line at retail 0x00C6E8B0, the
//   SDK object order MixFadeIn 0x00C6E790 / MixFadeOut 0x00C6E820 / Mix 0x00C6E8B0 / Process 0x00C6E8F0) precede Process; VC7.1 expands Mix
//   with the constant 128 into Process (the loop unrolled by 4, 0x20 trips) and keeps MixFadeIn / MixFadeOut out of line (landed rows).
//   intMix walks a local copy of the source pointer and the destination pointer (SDK Debug intMix: `mov ecx,[ebp-4]` source copy, `add
//   [ebp+10h],4`); indexing both by the counter instead biases the destination by two elements in the unrolled loop.
// Headers: engine/CSalRenderDisable.h + engine/CSalPlatform.h with two additive opt-ins in the row overlay (hdr/README.md):
//   FABLE_RETAIL_CSALRENDERDISABLE_MIX (declares the SDK private static Mix) and FABLE_RETAIL_CSALPLATFORM_GETSWOUTPUTCHANNELS (the SDK
//   inline public accessor ?GetSWOutputChannels@CSalPlatform@@QBEIXZ, m_nSWOutputChannels +0x1BC); g_pSal = ?g_pSal@@3PAVCSalPlatform@@A
//   (0x0143BC2C, already bound).
#define FABLE_RETAIL_CSALPLATFORM_CREATE_MIXER_PASS23
#define FABLE_RETAIL_CSALRENDER_MEMBERS
#define FABLE_RETAIL_CSALMUTEX_ENTER_LEAVE
#define FABLE_RETAIL_CSALRENDERDISABLE_MIXFADE
#define FABLE_RETAIL_CSALRENDERDISABLE_MIX
#define FABLE_RETAIL_PASS22_CSALSW_CALCPARAMS
#define FABLE_RETAIL_PASS22_CCODACONTEXT_CREATE
#define FABLE_RETAIL_CSALPLATFORM_GETSWOUTPUTCHANNELS
#include "engine/CSalRenderDisable.h"
#include "engine/CSalPlatform.h"

static void intMix(const short* pSrc, unsigned int n, int* pDst, unsigned short gain)
{
    const short* pS = pSrc;
    for (unsigned int i = 0; i < n; i++)
        *pDst++ += (*pS++ * gain) >> 15;
}

void CSalRenderDisable::Mix(const short* pSrc, unsigned int n, const FilterPan* pFilter, int* pDst)
{
    if (pFilter->gain)
        intMix(pSrc, n, pDst, pFilter->gain);
}

void CSalRenderDisable::Process(const short* pInput, int*(&output)[4])
{
    m_mutexUpdate.Enter();
    if (m_bUpdate) {
        m_bUpdate = false;
        MixFadeOut(pInput, &m_pParamsCurrent->pan, output[0]);
        MixFadeOut(pInput, &m_pParamsCurrent->pan, output[1]);
        if (g_pSal->GetSWOutputChannels() >= 4) {
            MixFadeOut(pInput, &m_pParamsCurrent->pan, output[2]);
            MixFadeOut(pInput, &m_pParamsCurrent->pan, output[3]);
        }
        ParamsDisable* temp = m_pParamsCurrent;
        m_pParamsCurrent = m_pParamsNew;
        m_pParamsNew = temp;
        MixFadeIn(pInput, &m_pParamsCurrent->pan, output[0]);
        MixFadeIn(pInput, &m_pParamsCurrent->pan, output[1]);
        if (g_pSal->GetSWOutputChannels() >= 4) {
            MixFadeIn(pInput, &m_pParamsCurrent->pan, output[2]);
            MixFadeIn(pInput, &m_pParamsCurrent->pan, output[3]);
        }
    } else {
        Mix(pInput, 128, &m_pParamsCurrent->pan, output[0]);
        Mix(pInput, 128, &m_pParamsCurrent->pan, output[1]);
        if (g_pSal->GetSWOutputChannels() >= 4) {
            Mix(pInput, 128, &m_pParamsCurrent->pan, output[2]);
            Mix(pInput, 128, &m_pParamsCurrent->pan, output[3]);
        }
    }
    m_mutexUpdate.Leave();
}