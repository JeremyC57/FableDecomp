// CImaAdpcmCodec::~CImaAdpcmCodec() -- the Xbox IMA ADPCM codec's empty destructor.
// Leaf: ??1CImaAdpcmCodec@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C5EFB0, a lone `ret`.
// C32X s2bi respell (2026-12-12): was the placeholder `?M@C00c5efb0@@QAEXXZ` (catalog Nop_ret0_00c5efb0). The Codex pass 32 row
//   0x00C425E0 (DecodeXboxAdpcm) destroys its stack CImaAdpcmCodec through 0x00C5EFB0 after constructing it with 0x00C5EFA0;
//   the class is the shared engine/CImaAdpcmCodec.h (Xbox SDK imaadpcm).
#include "engine/CImaAdpcmCodec.h"

CImaAdpcmCodec::~CImaAdpcmCodec()
{
}
