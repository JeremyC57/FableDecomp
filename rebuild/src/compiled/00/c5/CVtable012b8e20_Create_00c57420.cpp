// CSalOutputOpenALReverb::CreateReverbBuffer(nSamples) -- slot 4 of 0x012B8E20: one channel through CreateBuffer (0x00C57800)
// Leaf: ?CreateReverbBuffer@CSalOutputOpenALReverb@@UAE_NI@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C57420, 20 bytes (+ int3 padding), thiscall `ret 4`; slot 4 of the
// Name: descriptive; the slot has this name in CSalOutput and CSalOutputDsReverb (engine/CSalOutputKS.h, engine/CSalOutputDs.h).
// Naming (kit C_SALTABS_1): the self was ?Create@CVtable_012b8e20@@UAE_NK@Z.
#define FABLE_RETAIL_CSALPLATFORM_CREATE_MIXER_PASS23
#include "engine/CSalOutputOpenAL.h"

bool CSalOutputOpenALReverb::CreateReverbBuffer(unsigned int nSamples)
{
    if (!CreateBuffer(1, nSamples))
        return false;
    return true;
}
