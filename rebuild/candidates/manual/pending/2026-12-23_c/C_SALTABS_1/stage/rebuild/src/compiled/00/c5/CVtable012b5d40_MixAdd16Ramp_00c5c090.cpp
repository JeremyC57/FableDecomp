// CSalMixerLimiterMMX::MixFrameFade -- sixteen blocks of eight 16-bit samples with a gain ramp, through the kernel in this file
// Leaf: ?MixFrameFade@CSalMixerLimiterMMX@@UAEXPBFPAHGF@Z
// Name: one source, the GameCODA SDK 2.10 (CODAApi.lib, class CSalMixerLimiterMMX); the class table 0x012B5D40 holds this function in slot 9.
// Naming (kit C_SALTABS_1): the self was ?MixAdd16Ramp@CVtable_012b5d40@@UAEXPBFPAJFF@Z.
// Flags: /GS
// Retail-asm: 0x00C5BF53 `pmulhw mm0,mm7` -- the kernel this thunk calls (0x00C5BEF0, landed) runs retail's hand-written MMX loop as inline asm; it sits in this TU only
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C5C090, 32 bytes, thiscall `ret 10h` (`this` unused): step and dst pushed, `initial` loaded into
#define FABLE_RETAIL_CSALPLATFORM_CREATE_MIXER_PASS23
#define FABLE_RETAIL_CSALMIXER_CHANNEL_FRAME
#include "rebuild_abi.h"
#include "engine/CSalMixer.h"
#include "libpk/MixKernelsSIMD.h"
#ifndef _MSC_VER
#define __cdecl
#define __declspec(x)
#endif
// The kernel 0x00C5BEF0 exactly as its landed row spells it (not graded here).
namespace SalMixerMMX {
static __declspec(noinline) void __cdecl mmxMixFade(const short* src,unsigned long count,long* dst,short initial,short step){
#ifdef _MSC_VER
__declspec(align(16)) short gains[4];__declspec(align(16)) short increments[4];
gains[0]=(short)(initial+0*step);
gains[1]=(short)(initial+1*step);
gains[2]=(short)(initial+2*step);
gains[3]=(short)(initial+3*step);
increments[0]=(short)(step*4);
increments[1]=(short)(step*4);
increments[2]=(short)(step*4);
increments[3]=(short)(step*4);
LIBPK_MMX_SCALE_ACCUMULATE16_RAMP(count, src, dst, gains, increments);
#else
int gains[4];for(int i=0;i<4;++i)gains[i]=(short)(initial+i*step);
for(unsigned long block=0;block<count*2;++block){for(int lane=0;lane<4;++lane){int product=(int)src[block*4+lane]*gains[lane];int high=product>>16;dst[block*4+lane]+=high*2;}for(int lane=0;lane<4;++lane){int next=gains[lane]+(short)(step*4);gains[lane]=next>32767?32767:(next<-32768?-32768:next);}}
#endif
}
} // namespace SalMixerMMX

void CSalMixerLimiterMMX::MixFrameFade(const short* pInput, int* pOutput, unsigned short gain, short step)
{
    SalMixerMMX::mmxMixFade(pInput, 16, reinterpret_cast<long*>(pOutput), gain, step);
}
