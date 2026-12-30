// Leaf: ?Process@CCodaEnvironment@@QAEXXZ
// CCodaEnvironment::Process() -- let the reverb of this environment process a frame (virtual slot 6)
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C40E20, length 8 bytes (16 with padding). Caller 0x00C3D5CB.
// The catalogue row 00c40e20 (56 bytes) held this body and three float maths wrappers (0x00C40E30 atan2,
// 0x00C40E40 log10, 0x00C40E50 pow) (skipped ledger, chunk 901). Name: SDK 2.10 of CODA.
// Shape: `mov ecx,[ecx+7Ch] ; mov eax,[ecx] ; jmp [eax+18h]`.
#define FABLE_RETAIL_CCODACONTEXT_PROCESS
#include "engine/CSalOpenALReverb.h"

void CCodaEnvironment::Process()
{
    m_pReverb->Process();
}
