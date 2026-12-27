// CSalOutputOpenAL::GetMinBufferSamples() -- slot 9: 0x1180 samples, as CSalOutputDs
// Leaf: ?GetMinBufferSamples@CSalOutputOpenAL@@UBEIXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C57400.
// Name: descriptive: neither the SDK nor a PDB has the class (engine/CSalOutputOpenAL.h); the method name is that of slot 9 of CSalOutput.
// Naming (kit C_PKTABLES_4): the self was ?ReturnConstant_00c57400@T@@QAEHXZ.
#define FABLE_RETAIL_CSALPLATFORM_CREATE_MIXER_PASS23
#include "engine/CSalOutputOpenAL.h"

unsigned int CSalOutputOpenAL::GetMinBufferSamples() const
{
    return 0x1180;
}
