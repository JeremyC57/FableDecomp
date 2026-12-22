// CSalOpenAL::Release() -- close the mixer handle, then drop the context's reference
// Leaf: ?Release@CSalOpenAL@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C56490, 22 bytes (the last call is a tail jump).
// Name: descriptive, one source (GameCODA SDK 2.10 CODAApi.lib, SalOpenAL.obj ??_7CSalOpenAL@@6B@): slot 2 of the class table 0x012B8C18.
// Callees: CAudioMixer::CloseAndCleanup 0x00C715D0 on the +0x110 member, CAudioContext::Release 0x00C56420 (both under their landed names).
#define FABLE_RETAIL_CSALOPENAL_CREATE_VOICE
#include "engine/CSalOpenAL.h"

class CAudioMixer { public: void CloseAndCleanup(); };
class CAudioContext { public: void Release(); };

void CSalOpenAL::Release()
{
    ((CAudioMixer*)((unsigned char*)this + 0x110))->CloseAndCleanup();
    ((CAudioContext*)this)->Release();
}
