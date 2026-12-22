// CReverbFns::operator new(unsigned int) -- GameCODA: forward to CodaMalloc
// Leaf: ??2CReverbFns@@SAPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C763C0, a jump to the library allocator 0x00C3C360. Name: GameCODA SDK 2.10 CODAApi.lib ReverbFns.obj (one source), the
//   twin of operator delete 0x00C763D0; CreateSharedOps 0x00C74360 calls it for both kernel classes. Was the generated link-only stand-in ForwardCall_00c763c0.
#include "engine/CReverbFns.h"
#include "engine/CodaMemory.h"

void* FABLE_CDECL CReverbFns::operator new(unsigned int size)
{
    return CodaMalloc(size);
}
