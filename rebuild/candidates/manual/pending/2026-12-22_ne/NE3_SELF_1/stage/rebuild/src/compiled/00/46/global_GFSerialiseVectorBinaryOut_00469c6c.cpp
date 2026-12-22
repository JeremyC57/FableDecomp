// GFSerialiseVectorBinaryOut<CTextureReplacementDef::CEntry>(CDataOutputStream&, std::vector<CTextureReplacementDef::CEntry>&) -- the count, then every element
// Leaf: ??$GFSerialiseVectorBinaryOut@VCEntry@CTextureReplacementDef@@@@YIXAAVCDataOutputStream@@AAV?$vector@VCEntry@CTextureReplacementDef@@V?$allocator@VCEntry@CTextureReplacementDef@@@std@@@std@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00469C6C, size-optimised unit.
// Identity: called by CPersistContext::TransferVector 0x00469C3E for vector<CTextureReplacementDef::CEntry>; its reader is 0x00469CB2.
// The template body is that of engine/CPersistTraits.h. Was a local copy with the made-up stream class CDataOutputStreamWriter.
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
#define FABLE_RETAIL_CPERSISTTRAITS_BINARYOUT_CONSTREF
#define FABLE_RETAIL_GFSERIALISEVECTORBINARYOUT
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
template <> FABLE_FORCEINLINE void CPersistTraits<CTextureReplacementDef::CEntry>::TransferBinaryOut(CDataOutputStream& os, const CTextureReplacementDef::CEntry& value)
{
    os.WriteSLONG(value.OriginalTexture);
    os.WriteSLONG(value.NewTexture);
}
#pragma optimize("s", on)                         // after the includes (GOTCHAS F519-3)

template void FABLE_FASTCALL GFSerialiseVectorBinaryOut(CDataOutputStream&, std::vector<CTextureReplacementDef::CEntry>&);
