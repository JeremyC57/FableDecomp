// CReverbFnsSSE::Type() -- which kernel set this object is
// Leaf: ?Type@CReverbFnsSSE@@UAE?AW4eReverbType@CReverbFns@@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C88A40; returns 1. Slot 0 of table 0x012BF1F4.
// Name: GameCODA SDK 2.10 CODAApi.lib ReverbFns_SSE.obj, relocation 0 of table ??_7CReverbFnsSSE@@6B@ (one source). The value is eReverb_SSE of the debug CodeView
//   enum CReverbFns::eReverbType. Was the generated link-only stand-in GetIntMember_00c88a40.
#include "engine/CReverbFnsSSE.h"

CReverbFns::eReverbType CReverbFnsSSE::Type()
{
    return eReverb_SSE;
}
