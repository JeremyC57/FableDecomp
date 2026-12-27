// CSalOutputMM::FrameIsReady() -- slot 6: true while fewer frames are queued than there are
// Leaf: ?FrameIsReady@CSalOutputMM@@UAE_NXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C5D690, oracle length 11 bytes.
// Retail bytes:  mov eax, dword ptr [ecx + 0x14] ; cmp eax, dword ptr [ecx + 0x10] ; sbb eax, eax ; neg eax ; ret 
// Name: one source, the GameCODA SDK 2.10 (CODAApi.lib, SalOutputMM.obj): the class whose table 0x012B8FCC holds this function in slot 6.
// Naming (kit C_PKTABLES_4): the self was ?IsBelow_00c5d690@CClass_00c5d690@@QAEJXZ.
#define FABLE_RETAIL_CSALPLATFORM_CREATE_MIXER_PASS23
#include "rebuild_abi.h"
#include "engine/CSalOutputMM.h"

bool CSalOutputMM::FrameIsReady()
{
    return m_nFrameCount < m_nFrames;
}
