// CSalOutputOpenALReverb::~CSalOutputOpenALReverb() -- the class table 0x012B8E20, then the base destructor 0x00C577B0 (tail jump)
// Leaf: ??1CSalOutputOpenALReverb@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C57410, 11 bytes: `mov dword ptr [ecx],offset vtable 0x012B8E20 ; jmp 0x00C577B0`.
// Name: descriptive (engine/CSalOutputOpenAL.h); the destructor stores the class table 0x012B8E20.
// Naming (kit C_SALTABS_1): the self was ??1CVtable_012b8e20@@UAE@XZ.
#define FABLE_RETAIL_CSALPLATFORM_CREATE_MIXER_PASS23
#include "engine/CSalOutputOpenAL.h"

// noinline: slot 0 calls this destructor and does not expand it, as in Fable.exe (0x00C57443)
__declspec(noinline) CSalOutputOpenALReverb::~CSalOutputOpenALReverb()
{
}
