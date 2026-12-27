// CSalOutputOpenAL::FrameLock() -- slot 7: the frame to fill is the object's own
// Leaf: ?FrameLock@CSalOutputOpenAL@@UAEPAXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C574A0, 4 bytes, thiscall, plain `ret`: `lea eax,[ecx+4] ; ret`; slot 7 of 0x012B8ED4 (cell 0x012B8EF0)
// Name: descriptive: neither the SDK nor a PDB has the class (engine/CSalOutputOpenAL.h); the method name is that of slot 7 of CSalOutput.
// Naming (kit C_PKTABLES_4): the self was ?LockChunk@CVtable_012b8ed4@@UAEPAXXZ.
#define FABLE_RETAIL_CSALPLATFORM_CREATE_MIXER_PASS23
#include "engine/CSalOutputOpenAL.h"

void* CSalOutputOpenAL::FrameLock()
{
    return m_frame;
}
