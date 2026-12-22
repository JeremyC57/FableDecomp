// GFSerialiseVectorBinaryIn<CTextureReplacementDef::CEntry>(CMemoryDataInputStream& stream, vector<CTextureReplacementDef::CEntry>& vec) -- read the element count, resize the vector, then read every entry through its traits
// Leaf: ??$GFSerialiseVectorBinaryIn@VCEntry@CTextureReplacementDef@@@@YIXAAVCMemoryDataInputStream@@AAV?$vector@VCEntry@CTextureReplacementDef@@V?$allocator@VCEntry@CTextureReplacementDef@@@std@@@std@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00469CB2, 155 bytes, `ret` (__fastcall).
// Identity: Ego_r.pdb / FableWin.pdb name this instance; called by CPersistContext::TransferVector<CTextureReplacementDef::CEntry> 0x00469C3E.
// Callees: CDataInputStream::ReadWithSrcChunkOverflow 0x00993CA0, vector<T>::resize 0x00469E00 (two arguments, out of line), CPersistTraits<T>::TransferBinaryIn 0x00469D47.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFSTRING
#define FABLE_RETAIL_CDEFSTRING_TRANSFER
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CDATAINPUTSTREAM
#define FABLE_RETAIL_CMEMORYDATAINPUTSTREAM
#define FABLE_RETAIL_CDATAOUTPUTSTREAM
#define FABLE_RETAIL_CPERSISTTRAITS
#define FABLE_RETAIL_GFSERIALISEVECTORBINARYIN
#define FABLE_RETAIL_STLP_VECTOR_RESIZE_VALUE_DECL_ONLY
#define FABLE_RETAIL_PALETTE_BUILD_PASS30             // resize(n) expanded here
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CMemoryDataInputStream.h"
#include "engine/CDataOutputStream.h"
#include "engine/CPersistTraits.h"
class CTextureReplacementDef { public:
    class CEntry { public:                                  // 8 bytes (Ego_r.pdb)
        long OriginalTexture;                               // +0x00
        long NewTexture;                                    // +0x04
        CEntry() {}                                         // resize(n)'s temporary stays unset (retail)
        CEntry(long original_texture, long new_texture) : OriginalTexture(original_texture), NewTexture(new_texture) {}
    };
};
template <> FABLE_FORCEINLINE CPersistTraits<CTextureReplacementDef::CEntry>::CPersistTraits() : DefaultVal(0, 0) {}   // the default record of the traits is zero
#pragma optimize("y", off)                       // after the includes (GOTCHAS F519-3)
#pragma optimize("s", on)

template void FABLE_FASTCALL GFSerialiseVectorBinaryIn(CMemoryDataInputStream&,std::vector<CTextureReplacementDef::CEntry>&);
