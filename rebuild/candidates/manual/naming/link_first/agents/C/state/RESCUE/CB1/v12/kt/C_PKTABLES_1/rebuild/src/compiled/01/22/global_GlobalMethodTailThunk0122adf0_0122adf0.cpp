// exit function of the audio library's allocator object g_DefaultAllocator 0x0143BB34: jumps to its destructor 0x00C16620
// Leaf: ?GlobalMethodTailThunk_0122adf0@@YIXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x0122ADF0, 10 bytes. Registered by the initializer 0x01224B40, whose file makes the same function as a static `_$E`.
// Names (kit C_PKTABLES_1): the object and its class had stand-in names here (AutoTinyThunkTarget); the class comes from libpk/CDefaultAllocator.h now.
#include "libpk/CDefaultAllocator.h"

void __fastcall GlobalMethodTailThunk_0122adf0()
{
    g_DefaultAllocator.CDefaultAllocator::~CDefaultAllocator();
}
