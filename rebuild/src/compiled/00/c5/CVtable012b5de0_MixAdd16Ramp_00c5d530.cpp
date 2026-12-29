// CSalMixerLimiterSSE2::MixFrameFade -- sixteen blocks of eight 16-bit samples with a gain ramp, through the kernel in this file
// Leaf: ?MixFrameFade@CSalMixerLimiterSSE2@@UAEXPBFPAHGF@Z
// Name: one source, the GameCODA SDK 2.10 (CODAApi.lib, class CSalMixerLimiterSSE2); the class table 0x012B5DE0 holds this function in slot 9.
// Naming (kit C_SALTABS_1): the self was ?MixAdd16Ramp@CVtable_012b5de0@@UAEXPBFPAJFF@Z.
// Flags: /GS
// Retail-asm: 0x00C5D294 `pmulhw xmm0,xmm7` -- the kernel this thunk calls (0x00C5D1F0, landed) runs retail's hand-written SSE2 loop as inline asm; it sits in this TU only
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C5D530, 32 bytes, thiscall `ret 10h` (`this` unused): step and dst pushed, `initial` loaded into
#define FABLE_RETAIL_CSALPLATFORM_CREATE_MIXER_PASS23
#define FABLE_RETAIL_CSALMIXER_CHANNEL_FRAME
#include "rebuild_abi.h"
#include "engine/CSalMixer.h"
#include "libpk/MixKernelsSIMD.h"
#ifndef _MSC_VER
#define __cdecl
#define __declspec(x)
#endif
// The kernel 0x00C5D1F0 exactly as its landed row spells it (not graded here).
namespace SalMixerSSE2 {
static __declspec(noinline) void __cdecl sse2MixFade(const short* src,unsigned long count,long* dst,short initial,short step){
#ifdef _MSC_VER
__declspec(align(16)) short gains[8];__declspec(align(16)) short increments[8];
gains[0]=(short)(initial+0*step);
gains[1]=(short)(initial+1*step);
gains[2]=(short)(initial+2*step);
gains[3]=(short)(initial+3*step);
gains[4]=(short)(initial+4*step);
gains[5]=(short)(initial+5*step);
gains[6]=(short)(initial+6*step);
gains[7]=(short)(initial+7*step);
increments[0]=(short)(step*8);
increments[1]=(short)(step*8);
increments[2]=(short)(step*8);
increments[3]=(short)(step*8);
increments[4]=(short)(step*8);
increments[5]=(short)(step*8);
increments[6]=(short)(step*8);
increments[7]=(short)(step*8);
LIBPK_SSE2_SCALE_ACCUMULATE16_RAMP(count, src, dst, gains, increments);
#else
int gains[8];for(int i=0;i<8;++i)gains[i]=(short)(initial+i*step);
for(unsigned long block=0;block<count;++block){for(int lane=0;lane<8;++lane){int product=(int)src[block*8+lane]*gains[lane];int high=product/65536;if(product<0&&product%65536)--high;dst[block*8+lane]+=high*2;int next=gains[lane]+(short)(step*8);gains[lane]=next>32767?32767:(next < -32768?-32768:next);}}
#endif
}
}

void CSalMixerLimiterSSE2::MixFrameFade(const short* pInput, int* pOutput, unsigned short gain, short step)
{
    SalMixerSSE2::sse2MixFade(pInput, 16, reinterpret_cast<long*>(pOutput), gain, step);
}
