// CSalOpenAL::Release() -- slot 2 of 0x012B8C18: close the mixer, then drop the reference
// Leaf: ?Release@CSalOpenAL@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C56490.
// Name: GameCODA SDK 2.10 CODAApi.lib SalOpenAL.obj ??_7CSalOpenAL@@6B@ slot 2 (there only the mixer call).
#define FABLE_RETAIL_CSALOPENAL_LOAD_DLL
#define FABLE_RETAIL_CSALOPENAL_DEVICE_API
#define FABLE_RETAIL_CSALOPENAL_CREATE_VOICE
#define FABLE_RETAIL_CSALOPENAL_VIRTUAL_SLOTS
#include "engine/CSalOpenAL.h"

void CSalOpenAL::Release()
{
    m_SysMixer.Release();
    UnloadDLL();
}
