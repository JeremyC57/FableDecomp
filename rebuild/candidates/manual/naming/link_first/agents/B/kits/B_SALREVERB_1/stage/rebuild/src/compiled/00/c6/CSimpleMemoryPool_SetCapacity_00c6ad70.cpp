// CSalBaseReverb::CSalBaseReverb() -- stores the class's vftable 0x012B95C4 and points the mix pointer (+0x21C) at the first 16-byte boundary of the mix block inside the object
// Leaf: ??0CSalBaseReverb@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C6AD70, 21 bytes, thiscall, returns `this`: lea ecx,[eax+1Bh] ; and ecx,-16.
// Name: GameCODA SDK 2.10 CODAApi.lib SalBaseReverb.obj defines this symbol (one source, descriptive line); was SetCapacity of CSimpleMemoryPool, an engine class with another table.
// Identity: the constructors of CSalOpenALReverb 0x00C71710 and CSalSwReverb 0x00C54090 call it first; ~CSalBaseReverb is 0x00C6AC50.
// TU: VC7.1 emits the vftable and the deleting destructor 0x00C6AD90 here (Option S: the row 0x00C6AD90 includes this source).
#define FABLE_RETAIL_CCODAOBJECTBASE_INLINE_DTOR
#define FABLE_RETAIL_CSALBASEREVERB_CTOR
#include "engine/CSalOpenALReverb.h"

CSalBaseReverb::CSalBaseReverb()
{
    m_pMixBuffer = (int*)(((unsigned long)&Opaque008[4] + 15) & ~15);      // the mix block starts at +0x0C
}
