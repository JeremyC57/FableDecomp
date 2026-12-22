// CReverbFns::operator delete(void*) -- GameCODA: forward to CodaFree
// Leaf: ??3CReverbFns@@SAXPAX@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C763D0, 5 bytes (`jmp _CodaFree`, 0x00C3C370), equal to GameCODA SDK 2.10 CODAApi.lib ReverbFns.obj.
#include "engine/CReverbFns.h"
#include "engine/CodaMemory.h"

void FABLE_CDECL CReverbFns::operator delete(void* p)
{
    CodaFree(p);
}
