// CSalRenderHrtfSSE2::CSalRenderHrtfSSE2() -- both parameter sets and the filters empty; the audio buffer and the four coefficient arrays used from their first 16-byte boundary
// Leaf: ??0CSalRenderHrtfSSE2@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C70B00, 167 bytes. The deleting destructor calls the destructor instead of having it in line, hence /Ob1.
// Name: GameCODA 2.10 SDK, CODAApi.lib SalRenderHrtfMMX.obj, the MMX class's function of this name against Fable.exe: 42 instructions, all the same. Descriptive: SDK 2.10 has no SSE2 class of this family, the names are those of the MMX twin 0x00C70120.
// Callees: CSalRender::CSalRender 0x00C6E6A0.
// Flags: /Ob1
#define FABLE_RETAIL_CSALPLATFORM_CREATE_MIXER_PASS23
#define FABLE_RETAIL_CSALRENDER_MEMBERS
#include "engine/CSalRenderHrtfSSE2.h"
#include <string.h>
#ifdef _MSC_VER
#pragma intrinsic(memset)
#endif
static inline short* Align16(short* p) { return (short*)(((unsigned long)p + 15) & ~15); }

CSalRenderHrtfSSE2::CSalRenderHrtfSSE2()
{
    m_pAudio = Align16(m_audioBuffer + 64);
    memset(&m_paramsA, 0, sizeof(m_paramsA));
    memset(&m_paramsB, 0, sizeof(m_paramsB));
    m_paramsA.left.pCoeffs = Align16(m_paramsA.left.coeffData);
    m_paramsA.right.pCoeffs = Align16(m_paramsA.right.coeffData);
    m_paramsB.left.pCoeffs = Align16(m_paramsB.left.coeffData);
    m_paramsB.right.pCoeffs = Align16(m_paramsB.right.coeffData);
    m_pParamsCurrent = &m_paramsA;
    m_pParamsNew = &m_paramsB;
    m_pFilterLeft = 0;
    m_pFilterRight = 0;
    m_fMacroFXGain[0] = 0.0f;
    m_fMacroFXGain[1] = 0.0f;
}
