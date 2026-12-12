// CImaAdpcmCodec::CImaAdpcmCodec() -- the Xbox IMA ADPCM codec's empty constructor (returns this).
// Leaf: ??0CImaAdpcmCodec@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C5EFA0, `mov eax, ecx; ret`.
// C32X s2bi respell (2026-12-12): was the placeholder `?M@C00c5efa0@@QAEPAU1@XZ` (catalog CFourierAnalysis::CFourierAnalysis).
//   The Codex pass 32 row 0x00C425E0 (DecodeXboxAdpcm) calls 0x00C5EFA0 on its stack CImaAdpcmCodec before
//   CImaAdpcmCodec::Initialize / Convert 0x00C5FA50 and calls 0x00C5EFB0 after; the address opens the 12-TU codec group
//   (0x00C5F000 CalculateEncodeAlignment onward). The class is the shared engine/CImaAdpcmCodec.h (Xbox SDK imaadpcm).
#include "engine/CImaAdpcmCodec.h"

CImaAdpcmCodec::CImaAdpcmCodec()
{
}
