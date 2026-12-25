// CSalOutputNull::FrameLock() -- slot 7: the frame to fill is the object's own
// Leaf: ?FrameLock@CSalOutputNull@@UAEPAXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C5EEA0.
// Name: one source, the GameCODA SDK 2.10 (CODAApi.lib, SalOutputNull.obj): the class whose table 0x012B9174 holds this function in slot 7.
// Naming (kit C_PKTABLES_4): the self was ?GetMemberAddress_00c5eea0@T@@QAEPAUSub@@XZ.
#define FABLE_RETAIL_CSALPLATFORM_CREATE_MIXER_PASS23
#include "rebuild_abi.h"
#include "engine/CSalOutputNull.h"

void* CSalOutputNull::FrameLock()
{
    return m_frameBuffer;
}
