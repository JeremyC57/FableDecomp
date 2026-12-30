// _global::GFSerialiseVectorBinaryIn(CMemoryDataInputStream& stream, vector<CExplosionRing>& out) -- read the element count, resize the explosion ring vector to it (new rings default), then read every ring in place through its own TransferBinaryIn
// Leaf: ??$GFSerialiseVectorBinaryIn@VCExplosionRing@@@@YIXAAVCMemoryDataInputStream@@AAV?$vector@VCExplosionRing@@V?$allocator@VCExplosionRing@@@std@@@std@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004EB219, 159 bytes, `ret` (__fastcall: the stream in ecx, the vector in edx).
// Identity: the load arm of the CPersistContext vector transfer at 0x004EB19F, whose save arm calls
//   GFSerialiseVectorBinaryOut<CExplosionRing> @ 0x004EB1A8 (this chunk); the element reader 0x004EB2B8 is the manifest's
//   CExplosionRing::TransferBinaryIn.
// Label correction: the catalog's <CBrainUpdateZone> is propagated (CBrainUpdateZone is 12 bytes; the stride here is 16 and
//   the resize default is CExplosionRing's {1.0, 1, 0.0, 1.0}).
// Callees: CDataInputStream::ReadWithSrcChunkOverflow @ 0x00993CA0 (the inlined count read's slow path),
//   vector<CExplosionRing>::resize(size_type, const CExplosionRing&) @ 0x004EB41F, CExplosionRing::TransferBinaryIn
//   (CDataInputStream&) @ 0x004EB2B8 (thiscall on the element).
// Shape: the generic template (landed 0x00466BEB): the inline 4-byte count Read, STLport's one-argument resize forced inline
//   (`resize(n, T())`: the CExplosionRing() temporary at [ebp-18h] -- Ego_r.pdb {float RingRadius, long NumExplosions,
//   float AngleOffset, float SecondsBeforeSpawnNewRing}, defaults `fld1`, 1, `fldz`, `fld1`), then
//   `traits.TransferBinaryIn(stream, &out[i])` through an empty traits specialization forwarding to the element's member;
//   the index folds into a byte offset, the count runs down, the vector reference is spilled. Size TU with a frame
//   pointer: `optimize("y", off)` + `("s", on)`.
// Model: engine/CMemoryDataInputStream.h + a methods-only reader adapter; CExplosionRing is the PDB's 16-byte record (no
//   engine header); the vector is STLport's three words.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDATAINPUTSTREAM
#define FABLE_RETAIL_CMEMORYDATAINPUTSTREAM
#define FABLE_RETAIL_CDATAOUTPUTSTREAM
#define FABLE_RETAIL_DYNAMIC_EXPLOSION_PASS29
#define FABLE_RETAIL_CEXPLOSIONRING_BINARY_ONE
#define FABLE_RETAIL_CPERSISTTRAITS
#define FABLE_RETAIL_GFSERIALISEVECTORBINARYIN
#define FABLE_RETAIL_STLP_VECTOR_RESIZE_VALUE_DECL_ONLY   // 0x004EB41F
#define FABLE_RETAIL_PALETTE_BUILD_PASS30                // vector::resize(n) expanded
#define FABLE_RETAIL_STLP_VECTOR
#include "engine/CExplosionRing.h"
#include "engine/CMemoryDataInputStream.h"
#include "engine/CDataOutputStream.h"
#include "engine/CPersistTraits.h"
#pragma optimize("y", off)
#pragma optimize("s", on)
template <> FABLE_FORCEINLINE void CPersistTraits<CExplosionRing>::TransferBinaryIn(CMemoryDataInputStream& stream, CExplosionRing& value)
{
    value.TransferBinaryIn(stream);
}
template void __fastcall GFSerialiseVectorBinaryIn<CExplosionRing>(CMemoryDataInputStream&, std::vector<CExplosionRing, std::allocator<CExplosionRing> >&);
