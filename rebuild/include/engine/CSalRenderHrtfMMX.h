#ifndef FABLE_CSALRENDERHRTFMMX_H
#define FABLE_CSALRENDERHRTFMMX_H
// GameCODA full-HRTF renderer, MMX variant (vtable 0x012BEDCC). Names: GameCODA 2.10 SDK, CODAApiDbg.lib Debug/SalRenderHrtfMMX.obj CodeView:
// class, base, member and method names, access and member order.
// Offsets and array lengths are Fable.exe's: the constructor 0x00C70120 takes m_audioBuffer + 0x80 rounded up to 16 for m_pAudio (+0x1B8), so 64
// samples of history, 128 of input and the slack are short[200] (SDK short[232], 96 of history); it clears two parameter sets of 0x248 bytes at
// 0x1BC and 0x404; Params3DInit 0x00C705B0 uses the members pCoeffs 0x110 to gainAux 0x122 of a filter of 0x124 bytes, so coeffData is short[136] (SDK MMX
// short[264]).
#if !defined(FABLE_RETAIL_CSALRENDER_MEMBERS) || !defined(FABLE_RETAIL_CSALPLATFORM_CREATE_MIXER_PASS23)
#error engine/CSalRenderHrtfMMX.h needs FABLE_RETAIL_CSALRENDER_MEMBERS and FABLE_RETAIL_CSALPLATFORM_CREATE_MIXER_PASS23 (retail CSalRender layout)
#endif
#include "rebuild_abi.h"
#include "engine/CSalRender.h"
struct FirFilter;                     // engine/CSalHrtf.h
struct FilterHrtfMMX {
 short coeffData[136];
 short* pCoeffs;                      // +0x110: coeffData, 16-byte aligned
 unsigned itd;                        // +0x114 delay in samples
 unsigned itdMajor;                   // +0x118 the part of it that is a multiple of 4
 unsigned itdMinor;                   // +0x11C the rest
 bool bSilent;                        // +0x120
 bool bReverse;                       // +0x121: rear louder than front
 unsigned short gainAux;              // +0x122: Q15 gain of the quieter output against the louder one
};
struct ParamsHrtfMMX {
 FilterHrtfMMX left;
 FilterHrtfMMX right;                 // +0x124
};
class CSalRenderHrtfMMX:public CSalRender {
public:
 CSalRenderHrtfMMX();                                                      // 0x00C70120
 virtual ~CSalRenderHrtfMMX();                                             // 0x00C701D0
 virtual void ClearFilterHistory();                                       // slot 1, 0x00C701E0
 virtual void Process(const short*,int*(&)[4]);                           // slot 2, 0x00C70480
 virtual void SetGain(float,const float*,bool);                           // slot 3, 0x00C70840
 virtual void SetPosition(float,float,float,float,const float*,bool,bool); // slot 4, 0x00C708A0
private:
 static void FABLE_CDECL HrtfFadeIn(const short*,const FilterHrtfMMX*,int*,int*);          // 0x00C70240
 static void FABLE_CDECL HrtfFadeOut(const short*,const FilterHrtfMMX*,int*,int*);         // 0x00C702E0
 static void FABLE_CDECL Hrtf(const short*,const unsigned,const FilterHrtfMMX*,int*,int*); // 0x00C70390
 void Params3DInit(FilterHrtfMMX*,float,const FirFilter*);                 // 0x00C705B0
 void UpdateFilters(const bool);                                          // 0x00C70750
 short m_audioBuffer[200];            // +0x28
 short* m_pAudio;                     // +0x1B8
 ParamsHrtfMMX m_paramsA;             // +0x1BC
 ParamsHrtfMMX m_paramsB;             // +0x404
 ParamsHrtfMMX* m_pParamsCurrent;     // +0x64C
 ParamsHrtfMMX* m_pParamsNew;         // +0x650
 float m_fMacroFXGain[2];             // +0x654
 float m_fGainFront;                  // +0x65C
 float m_fGainRear;                   // +0x660
 const FirFilter* m_pFilterLeft;      // +0x664
 const FirFilter* m_pFilterRight;     // +0x668
};
#if defined(_MSC_VER) && defined(_M_IX86)
typedef char FableFilterHrtfMMXRetailSize[sizeof(FilterHrtfMMX)==0x124?1:-1];
typedef char FableCSalRenderHrtfMMXRetailSize[sizeof(CSalRenderHrtfMMX)==0x66C?1:-1];   // the size CreateRenderer 0x00C55270 allocates
#endif
#endif
