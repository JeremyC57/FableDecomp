// CSalMixer::~CSalMixer() -- nothing to release; the store left is that of the inline base destructor (0x012B5868)
// Leaf: ??1CSalMixer@@UAE@XZ
// Name: one source, the GameCODA SDK 2.10 (CODAApi.lib, class CSalMixer); called by the deleting destructor in slot 0 of 0x012B8F38.
// Naming (kit C_SALTABS_1): the self was ??1CMixBuffer@@UAE@XZ.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C57EF0, 7 bytes (+ int3 padding), thiscall, plain `ret`.
// Retail bytes:  mov dword ptr [ecx],012B5868h ; ret
#define FABLE_RETAIL_CCODAOBJECTBASE_INLINE_DTOR
#define FABLE_RETAIL_CSALPLATFORM_CREATE_MIXER_PASS23
#define FABLE_RETAIL_CSALMIXER_CHANNEL_FRAME
#include "rebuild_abi.h"
#include "engine/CSalMixer.h"

CSalMixer::~CSalMixer()
{
}
