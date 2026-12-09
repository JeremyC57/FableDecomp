// CSalRenderPan::Process(const short* pInput, int*(&output)[4]) -- vtable slot 2 of the GameCODA volume panner: under the update mutex either cross-fade (fade the current pan gains out of outputs 0-1 (2-3), swap the parameter sets, fade the new gains in) or mix the block at constant per-output pan gain into outputs 0-1 (and 2-3 with four or more software output channels)
// Grade: RELOCATION_MATCH (fg, default flags; first grade. The 2026-10-27 local-model draft was DIFFER(689v689) per its own header)
// Leaf: ?Process@CSalRenderPan@@UAEXPBFAAY03PAH@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C6DBA0, 689 bytes, thiscall `ret 8`; slot 2 of vtable 0x012BED90 (constructor 0x00C6D9D0).
// Name (two sources): the GameCODA 2.10 SDK CODAApi.lib Release/SalRenderPan.obj defines ?Process@CSalRenderPan@@UAEXPBFAAY03PAH@Z with
//   retail's instruction stream except that retail expands CSalMutex::Enter / Leave inline (row directory sdk/rel_process.txt; the SDK
//   layout is smaller: m_pParamsCurrent +0x48 there, +0x58 in retail); NF452 names the vtable 0x012BED90 class CSalRenderPan
//   (engine/CSalRenderPan.h, slot 2 = 0x00C6DBA0). Was the placeholder CVtable_012bed90::Process.
// Source: the SDK SalRenderPan.cpp order as in the matched sibling 0x00C6E8F0 CSalRenderDisable::Process: the file-static intMix and the
//   private static Mix (out of line at retail 0x00C6DB60; SDK object order MixFadeIn 0x00C6DA40 / MixFadeOut 0x00C6DAD0 / Mix 0x00C6DB60 /
//   Process 0x00C6DBA0) precede Process; VC7.1 expands Mix with the constant 128 into Process and keeps MixFadeIn / MixFadeOut out of line
//   (landed rows). intMix walks a local copy of the source pointer and the destination pointer (the SDK Debug intMix shape; the run-1 lever).
// Headers: engine/CSalRenderPan.h + engine/CSalPlatform.h; FABLE_RETAIL_CSALPLATFORM_GETSWOUTPUTCHANNELS and the MIXFADE opt-in are in the
//   repo; one NEW additive opt-in in the row overlay (hdr/README.md): FABLE_RETAIL_CSALRENDERPAN_MIX (declares the SDK private static Mix).
//   g_pSal = ?g_pSal@@3PAVCSalPlatform@@A (0x0143BC2C, already bound).
#define FABLE_RETAIL_CSALPLATFORM_CREATE_MIXER_PASS23
#define FABLE_RETAIL_CSALRENDER_MEMBERS
#define FABLE_RETAIL_CSALMUTEX_ENTER_LEAVE
#define FABLE_RETAIL_CSALRENDERPAN_MIXFADE
#define FABLE_RETAIL_CSALRENDERPAN_MIX
#define FABLE_RETAIL_PASS22_CSALSW_CALCPARAMS
#define FABLE_RETAIL_PASS22_CCODACONTEXT_CREATE
#define FABLE_RETAIL_CSALPLATFORM_GETSWOUTPUTCHANNELS
#include "engine/CSalRenderPan.h"
#include "engine/CSalPlatform.h"

static void intMix(const short* pSrc, unsigned int n, int* pDst, unsigned short gain)
{
    const short* pS = pSrc;
    for (unsigned int i = 0; i < n; i++)
        *pDst++ += (*pS++ * gain) >> 15;
}

void CSalRenderPan::Mix(const short* pSrc, unsigned int n, const FilterPan* pFilter, int* pDst)
{
    if (pFilter->gain)
        intMix(pSrc, n, pDst, pFilter->gain);
}

void CSalRenderPan::Process(const short* pInput, int*(&output)[4])
{
    m_mutexUpdate.Enter();
    if (m_bUpdate) {
        m_bUpdate = false;
        MixFadeOut(pInput, &m_pParamsCurrent->pan[0], output[0]);
        MixFadeOut(pInput, &m_pParamsCurrent->pan[1], output[1]);
        if (g_pSal->GetSWOutputChannels() >= 4) {
            MixFadeOut(pInput, &m_pParamsCurrent->pan[2], output[2]);
            MixFadeOut(pInput, &m_pParamsCurrent->pan[3], output[3]);
        }
        ParamsPan* temp = m_pParamsCurrent;
        m_pParamsCurrent = m_pParamsNew;
        m_pParamsNew = temp;
        MixFadeIn(pInput, &m_pParamsCurrent->pan[0], output[0]);
        MixFadeIn(pInput, &m_pParamsCurrent->pan[1], output[1]);
        if (g_pSal->GetSWOutputChannels() >= 4) {
            MixFadeIn(pInput, &m_pParamsCurrent->pan[2], output[2]);
            MixFadeIn(pInput, &m_pParamsCurrent->pan[3], output[3]);
        }
    } else {
        Mix(pInput, 128, &m_pParamsCurrent->pan[0], output[0]);
        Mix(pInput, 128, &m_pParamsCurrent->pan[1], output[1]);
        if (g_pSal->GetSWOutputChannels() >= 4) {
            Mix(pInput, 128, &m_pParamsCurrent->pan[2], output[2]);
            Mix(pInput, 128, &m_pParamsCurrent->pan[3], output[3]);
        }
    }
    m_mutexUpdate.Leave();
}