// CExplosionRing::TransferBinaryIn(CDataInputStream* stream) -- read the ring back in the TransferBinaryOut order: NumExplosions (+4), then RingRadius (+0), AngleOffset (+8) and SecondsBeforeSpawnNewRing (+0xc)
// Leaf: ?TransferBinaryIn@CExplosionRing@@QAEXAAVCMemoryDataInputStream@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004EB2B8, length 359 bytes.
// Pragma: #pragma optimize("s", on) (unaligned entry; ebp frame with `this` spilled to [ebp-4]).
// Callees: CDataInputStream::ReadWithSrcChunkOverflow @ 0x00993CA0 (the slow path of the inlined Read).
// Identity: the landed mirror CExplosionRing::TransferBinaryOut @ 0x004EB1D9 writes the count word (+4) first, then the
//   three floats +0/+8/+0xc. Layout: Ego_r.pdb CExplosionRing (16 bytes) RingRadius +0, NumExplosions +4,
//   AngleOffset +8, SecondsBeforeSpawnNewRing +0xc (no generated engine header).
// Shape: the inlined CMemoryDataInputStream::Read of the landed CReactionMatch_MRPyramid::TransferBinaryIn 0x006FF810
//   (64-bit position range check, chunk fast path copying one dword with movsd, overflow reader) four times into one
//   local homed in the dead stream-argument slot. The reads are by-value `ReadLong()`/`ReadFloat()` inline helpers
//   (a shared address-taken local in the body puts `this` in eax for the first store; the helpers keep it in ecx).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDATAINPUTSTREAM
#define FABLE_RETAIL_CMEMORYDATAINPUTSTREAM
#define FABLE_RETAIL_CDATAOUTPUTSTREAM
#define FABLE_RETAIL_DYNAMIC_EXPLOSION_PASS29
#define FABLE_RETAIL_CEXPLOSIONRING_BINARY_ONE
#include "engine/CExplosionRing.h"
#include "engine/CMemoryDataInputStream.h"
#include "engine/CDataOutputStream.h"
#pragma optimize("s", on)
void CExplosionRing::TransferBinaryIn(CMemoryDataInputStream& stream)
{
    NumExplosions = stream.ReadSLONG();
    RingRadius = stream.ReadFloat();
    AngleOffset = stream.ReadFloat();
    SecondsBeforeSpawnNewRing = stream.ReadFloat();
}
#ifdef _MSC_VER
#pragma optimize("", on)   // the copies of the templates are speed functions in Fable.exe
#endif
