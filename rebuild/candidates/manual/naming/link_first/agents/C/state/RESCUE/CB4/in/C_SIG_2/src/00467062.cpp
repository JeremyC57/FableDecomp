// CPersistContext::TransferVector<CBrainBehaviour>(vector<CBrainBehaviour>&) -- CheckCRC(""), then read the vector from the load stream in binary-load mode, else write it to the save stream
// Leaf: ??$TransferVector@VCBrainBehaviour@@@CPersistContext@@QAEXAAV?$vector@VCBrainBehaviour@@V?$allocator@VCBrainBehaviour@@@std@@@std@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00467062. 46 bytes, `ret 4`
// Identity: descriptive (rebuild/oracles/descriptive_names.tsv): called by CBrainDef::Transfer 0x00466B37 on its vector<CBrainBehaviour>. Ego_r.pdb and FableWin.pdb
//   name only the two-argument TransferVector<CBrainBehaviour>(const char*, vector&); retail's takes the vector alone, as the landed 0x00466B65 and 0x004720C3.
// Callees: CheckCRC 0x00404500, GFSerialiseVectorBinaryOut 0x00467090, GFSerialiseVectorBinaryIn 0x0046712B.
#include "fable_compiler.h"
#define FABLE_RETAIL_CPERSISTCONTEXT
#define FABLE_RETAIL_CPERSISTCONTEXT_TRANSFERVECTOR_NAMED_BODY
#include "engine/CPersistContext.h"
#pragma optimize("s", on)
class CBrainBehaviour;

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

template void CPersistContext::TransferVector<CBrainBehaviour>(std::vector<CBrainBehaviour, std::allocator<CBrainBehaviour> >& vec);
