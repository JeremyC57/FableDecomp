// _global::GFSerialiseVectorBinaryOut(CDataOutputStream& stream, vector<CExplosionRing>& value) -- write the element count, then every explosion ring through its own TransferBinaryOut
// Leaf: ??$GFSerialiseVectorBinaryOut@VCExplosionRing@@@@YIXAAVCDataOutputStream@@AAV?$vector@VCExplosionRing@@V?$allocator@VCExplosionRing@@@std@@@std@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004EB1A8, 49 bytes, `ret` (__fastcall: the stream in ecx, the vector in edx).
// Identity: the save arm of the CPersistContext vector transfer at 0x004EB17A.. (load arm: GFSerialiseVectorBinaryIn
//   <CExplosionRing> @ 0x004EB219, this chunk); the 16-byte stride (`sar esi,4`, Ego_r.pdb CExplosionRing {float RingRadius,
//   long NumExplosions, float AngleOffset, float SecondsBeforeSpawnNewRing}) and the element writer 0x004EB1D9 (manifest
//   CExplosionRing::TransferBinaryOut) agree with the catalog's <CExplosionRing>.
// Callees: CDataOutputStream::WriteSLONG @ 0x00993EB0 (the count), CExplosionRing::TransferBinaryOut(CDataOutputStream&)
//   @ 0x004EB1D9 (thiscall on the element).
// Shape: the generic template (landed 0x0046AFF4) with an empty traits specialization whose inline TransferBinaryOut forwards
//   to the element's member (`value->TransferBinaryOut(stream)`: ecx = &value[i], the stream kept in ebp and pushed); the
//   index folds into a byte offset (ebx), the count runs down (esi). Size TU without a frame pointer:
//   `#pragma optimize("s", on)`.
// Model: engine/CDataOutputStream.h + a methods-only writer adapter; CExplosionRing is the PDB's 16-byte record (no engine
//   header); the vector is STLport's three words.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDATAINPUTSTREAM
#define FABLE_RETAIL_CMEMORYDATAINPUTSTREAM
#define FABLE_RETAIL_CDATAOUTPUTSTREAM
#define FABLE_RETAIL_DYNAMIC_EXPLOSION_PASS29
#define FABLE_RETAIL_CEXPLOSIONRING_BINARY_ONE
#define FABLE_RETAIL_CPERSISTTRAITS
#define FABLE_RETAIL_CPERSISTTRAITS_BINARYOUT_CONSTREF
#define FABLE_RETAIL_GFSERIALISEVECTORBINARYOUT
#include "engine/CExplosionRing.h"
#include "engine/CDataOutputStream.h"
#include "engine/CPersistTraits.h"
#pragma optimize("s", on)
template <> FABLE_FORCEINLINE void CPersistTraits<CExplosionRing>::TransferBinaryOut(CDataOutputStream& stream, const CExplosionRing& value)
{
    ((CExplosionRing&)value).TransferBinaryOut(stream);
}
template void __fastcall GFSerialiseVectorBinaryOut<CExplosionRing>(CDataOutputStream&, std::vector<CExplosionRing, std::allocator<CExplosionRing> >&);
