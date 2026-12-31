// Leaf: ??$GFSerialiseVectorBinaryIn@VCAttackHistoryCombo@@@@YIXAAVCMemoryDataInputStream@@AAV?$vector@VCAttackHistoryCombo@@V?$allocator@VCAttackHistoryCombo@@@std@@@std@@@Z
// GFSerialiseVectorBinaryIn<CAttackHistoryCombo>(CMemoryDataInputStream& stream, vector<CAttackHistoryCombo>& out) -- read the element count, resize the vector to it, then read every 16-byte combo in place through its persist traits
// Retail: Fable.exe (TLC, VC7.1) @ 0x006DD580, 133 bytes, `__fastcall` (stream in ecx, vector in edx), plain `ret`; a
//   speed TU (no frame pointer: `sub esp,14h` = the count word at +0 and the 16-byte traits object at +4).
// Callers: CHeroExperienceDef's transfer 0x006D91B9 (load arm of its +0xA8 AttackHistoryCombos member) and the two
//   CPersistContext::Transfer<vector<CAttackHistoryCombo> > arms 0x006DD638 / 0x006DD678, whose save arms call
//   GFSerialiseVectorBinaryOut 0x006DC550. The catalog's <CBrainUpdateZone> is propagated (that record is 12 bytes; this
//   stride is 16).
// Callees: CDataInputStream::ReadWithSrcChunkOverflow @ 0x00993CA0 (the count read's slow path),
//   vector<CAttackHistoryCombo>::resize(size_type) @ 0x006DD4A0 (out of line here), CPersistTraits<CAttackHistoryCombo>::
//   TransferBinaryIn @ 0x006DC6A0.
// Layout: engine/CMemoryDataInputStream.h (position +4, chunkBase +0xC, chunkLength +0x14). PDB CAttackHistoryCombo =
//   { vector<pair<..> > AttackCombo; float Multiplier; }; retail never writes the traits frame, so its DefaultVal is a
//   plain record (the vector as three raw words).
// Shape: the landed GFSerialiseVectorBinaryIn template (0x00569B30 speed form): the inline 4-byte count Read (64-bit
//   position range check, the fast path forwards the chunk word straight into ebx), the one-argument resize called out
//   of line, then `traits.TransferBinaryIn(stream, &out[i])` with a byte offset in edi and a down-counter in ebx.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CPARSEDITEM
#define FABLE_RETAIL_CSTRINGPARSER
#define FABLE_RETAIL_CDATAINPUTSTREAM
#define FABLE_RETAIL_CDATAINPUTSTREAM_READ_ISVALIDPOSITION
#define FABLE_RETAIL_CMEMORYDATAINPUTSTREAM
#define FABLE_RETAIL_CDATAOUTPUTSTREAM
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CPERSISTTRAITS
#define FABLE_RETAIL_GFSERIALISEVECTORBINARYIN
#define FABLE_RETAIL_STLP_VECTOR_RESIZE_VALUE_DECL_ONLY
#define FABLE_RETAIL_STLP_VECTOR_RESIZE_ONE_DECL
#include "fable_string.h"
#include "engine/CMemoryDataInputStream.h"
#include "engine/CDataOutputStream.h"
#include "stlport/fable_containers.h"
#include "engine/CPersistTraits.h"

class CAttackHistoryCombo { public:                                // 16 bytes
    CAttackHistoryCombo() { }                               // Fidelity: scaffolding, not retail. Fable.exe does not write the traits object, so its default value stays unset here.
    void* AttackCombo[3];                                   // +0x00 vector<pair<EAttackHistoryType, EDamageAttribute> > words
    float Multiplier;                                       // +0x0C
};
template<> void CPersistTraits<CAttackHistoryCombo>::TransferBinaryIn(CMemoryDataInputStream& stream, CAttackHistoryCombo& value);   // 0x006DC6A0
template void FABLE_FASTCALL GFSerialiseVectorBinaryIn<CAttackHistoryCombo>(CMemoryDataInputStream&, std::vector<CAttackHistoryCombo, std::allocator<CAttackHistoryCombo> >&);
