// CSalOutputNull::ReleaseBuffer() -- slot 5: no frames ready
// Leaf: ?ReleaseBuffer@CSalOutputNull@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C5EE50.
// Name: one source, the GameCODA SDK 2.10 (CODAApi.lib, SalOutputNull.obj): the class whose table 0x012B9174 holds this function in slot 5.
// Naming (kit C_SALTABS_1): the self was ?M@C00c5ee50@@QAEXXZ.
#define FABLE_RETAIL_CSALPLATFORM_CREATE_MIXER_PASS23
#include "rebuild_abi.h"
#include "engine/CSalOutputNull.h"

void CSalOutputNull::ReleaseBuffer()
{
    m_readyCount = 0;
}
