// CPersistContext::TransferVector<CTextureReplacementDef::CEntry>(vector<CTextureReplacementDef::CEntry>&) -- CheckCRC(""), then read the vector from the load stream in binary-load mode, else write it to the save stream
// Leaf: ??$TransferVector@VCEntry@CTextureReplacementDef@@@CPersistContext@@QAEXAAV?$vector@VCEntry@CTextureReplacementDef@@V?$allocator@VCEntry@CTextureReplacementDef@@@std@@@std@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00469C3E. 46 bytes, `ret 4`
// Identity: descriptive (rebuild/oracles/descriptive_names.tsv): called by CTextureReplacementDef::Transfer 0x00469C2E on its vector<CTextureReplacementDef::CEntry>. Ego_r.pdb and FableWin.pdb
//   name only the two-argument TransferVector<CTextureReplacementDef::CEntry>(const char*, vector&); retail's takes the vector alone, as the landed 0x00466A47 and 0x004720C3.
// Callees: CheckCRC 0x00404500, GFSerialiseVectorBinaryOut 0x00469C6C, GFSerialiseVectorBinaryIn 0x00469CB2.
#include "fable_compiler.h"
#define FABLE_RETAIL_CPERSISTCONTEXT
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_HERO_MODIFIER_GRAPHICS_PASS29
#define FABLE_RETAIL_CPERSISTCONTEXT_TRANSFERVECTOR_NAMED_BODY
#include "engine/CPersistContext.h"
#include "engine/CTextureReplacementDef.h"
#pragma optimize("s", on)

template <class T> void CPersistContext::TransferVector(std::vector<T, std::allocator<T> >& vec)
{
    CheckCRC("");
    switch (Mode) {
    case MODE_LOAD_BINARY:
        GFSerialiseVectorBinaryIn(*PLoadStream, vec);
        break;
    default:
        GFSerialiseVectorBinaryOut(*PSaveStream, vec);
        break;
    }
}

template void CPersistContext::TransferVector<CTextureReplacementDef::CEntry>(std::vector<CTextureReplacementDef::CEntry, std::allocator<CTextureReplacementDef::CEntry> >& vec);
