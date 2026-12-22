// CReverbFns::Type() -- which kernel set this object is
// Leaf: ?Type@CReverbFns@@UAE?AW4eReverbType@1@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C73FB0; returns 0. Slot 0 of table 0x012BF02C.
// Name: GameCODA SDK 2.10 CODAApi.lib ReverbFns_SSE.obj, relocation 0 of table ??_7CReverbFns@@6B@ (one source). The value is eReverb_Float of the debug CodeView
//   enum CReverbFns::eReverbType. Was the generated link-only stand-in ReturnZero_00c73fb0.
#include "engine/CReverbFns.h"

CReverbFns::eReverbType CReverbFns::Type()
{
    return eReverb_Float;
}
