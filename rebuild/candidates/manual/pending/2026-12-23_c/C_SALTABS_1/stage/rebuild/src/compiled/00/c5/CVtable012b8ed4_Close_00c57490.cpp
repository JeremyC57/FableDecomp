// CSalOutputOpenAL::Release() -- slot 2: releases the source and the buffers through slot 5
// Leaf: ?Release@CSalOutputOpenAL@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C57490, 5 bytes (`mov eax,[ecx]; jmp [eax+0x14]`), thiscall; slot 2 of the vtable
// Name: descriptive: neither the SDK nor a PDB has the class (engine/CSalOutputOpenAL.h); the method name is that of slot 2 of CSalOutput.
// Naming (kit C_SALTABS_1): the self was ?Close@CVtable_012b8ed4@@UAEXXZ.
#define FABLE_RETAIL_CSALPLATFORM_CREATE_MIXER_PASS23
#include "engine/CSalOutputOpenAL.h"

void CSalOutputOpenAL::Release()
{
    ReleaseBuffer();
}
