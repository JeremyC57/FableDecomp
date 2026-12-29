#ifndef FABLE_CSALRENDERHRTFSSE2_H
#define FABLE_CSALRENDERHRTFSSE2_H
// GameCODA full-HRTF renderer, SSE2 variant (vtable 0x012BEDE0). Names: descriptive. SDK 2.10 has no SSE2 class of
// this family; they are those of its MMX class (engine/CSalRenderHrtfMMX.h), as CSalRenderPanDelaySSE2 stands beside CSalRenderPanDelayMMX.
// Offsets and array lengths are Fable.exe's: the constructor 0x00C70B00 takes m_audioBuffer + 0x80 rounded up to 16 for m_pAudio (+0x1B8), so 64
// samples of history, 128 of input and the slack are short[200] (SDK short[232], 96 of history); it clears two parameter sets of 0x548 bytes at
// 0x1BC and 0x704; Params3DInit 0x00C70F80 uses the members pCoeffs 0x290 to gainAux 0x2A2 of a filter of 0x2A4 bytes, so coeffData is short[328] (SDK MMX
// short[264]).
#if !defined(FABLE_RETAIL_CSALRENDER_MEMBERS) || !defined(FABLE_RETAIL_CSALPLATFORM_CREATE_MIXER_PASS23)
#error engine/CSalRenderHrtfSSE2.h needs FABLE_RETAIL_CSALRENDER_MEMBERS and FABLE_RETAIL_CSALPLATFORM_CREATE_MIXER_PASS23 (retail CSalRender layout)
#endif
#include "rebuild_abi.h"
#include "engine/CSalRender.h"
struct FirFilter;                     // engine/CSalHrtf.h
struct FilterHrtfSSE2 {
 short coeffData[328];
 short* pCoeffs;                      // +0x290: coeffData, 16-byte aligned
 unsigned itd;                        // +0x294 delay in samples
 unsigned itdMajor;                   // +0x298 the part of it that is a multiple of 8
 unsigned itdMinor;                   // +0x29C the rest
 bool bSilent;                        // +0x2A0
 bool bReverse;                       // +0x2A1: rear louder than front
 unsigned short gainAux;              // +0x2A2: Q15 gain of the quieter output against the louder one
};
struct ParamsHrtfSSE2 {
 FilterHrtfSSE2 left;
 FilterHrtfSSE2 right;                 // +0x2A4
};
class CSalRenderHrtfSSE2:public CSalRender {
public:
 CSalRenderHrtfSSE2();                                                      // 0x00C70B00
 virtual ~CSalRenderHrtfSSE2();                                             // 0x00C70BB0
 virtual void ClearFilterHistory();                                       // slot 1, 0x00C70BC0
 virtual void Process(const short*,int*(&)[4]);                           // slot 2, 0x00C70E50
 virtual void SetGain(float,const float*,bool);                           // slot 3, 0x00C71210
 virtual void SetPosition(float,float,float,float,const float*,bool,bool); // slot 4, 0x00C71270
private:
 static void FABLE_CDECL HrtfFadeIn(const short*,const FilterHrtfSSE2*,int*,int*);          // 0x00C70C10
 static void FABLE_CDECL HrtfFadeOut(const short*,const FilterHrtfSSE2*,int*,int*);         // 0x00C70CB0
 static void FABLE_CDECL Hrtf(const short*,const unsigned,const FilterHrtfSSE2*,int*,int*); // 0x00C70D60
 void Params3DInit(FilterHrtfSSE2*,float,const FirFilter*);                 // 0x00C70F80
 void UpdateFilters(const bool);                                          // 0x00C71120
 short m_audioBuffer[200];            // +0x28
 short* m_pAudio;                     // +0x1B8
 ParamsHrtfSSE2 m_paramsA;             // +0x1BC
 ParamsHrtfSSE2 m_paramsB;             // +0x704
 ParamsHrtfSSE2* m_pParamsCurrent;     // +0xC4C
 ParamsHrtfSSE2* m_pParamsNew;         // +0xC50
 float m_fMacroFXGain[2];             // +0xC54
 float m_fGainFront;                  // +0xC5C
 float m_fGainRear;                   // +0xC60
 const FirFilter* m_pFilterLeft;      // +0xC64
 const FirFilter* m_pFilterRight;     // +0xC68
};
#if defined(_MSC_VER) && defined(_M_IX86)
typedef char FableFilterHrtfSSE2RetailSize[sizeof(FilterHrtfSSE2)==0x2A4?1:-1];
typedef char FableCSalRenderHrtfSSE2RetailSize[sizeof(CSalRenderHrtfSSE2)==0xC6C?1:-1];   // the size CreateRenderer 0x00C55270 allocates
#endif
#endif
