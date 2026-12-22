// CPersistContext::TransferVector<CSoundBankEntry>(vector<CSoundBankEntry>&) -- CheckCRC(""), then read the vector from the load stream in binary-load mode, else write it to the save stream
// Leaf: ??$TransferVector@VCSoundBankEntry@@@CPersistContext@@QAEXAAV?$vector@VCSoundBankEntry@@V?$allocator@VCSoundBankEntry@@@std@@@std@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0046AA63. 46 bytes, `ret 4`
// Identity: descriptive (rebuild/oracles/descriptive_names.tsv): called by CSoundDef::Transfer 0x0046A9CE on its vector<CSoundBankEntry>. Ego_r.pdb and FableWin.pdb
//   name only the two-argument TransferVector<CSoundBankEntry>(const char*, vector&); retail's takes the vector alone, as the landed 0x00466A47 and 0x004720C3.
// Callees: CheckCRC 0x00404500, GFSerialiseVectorBinaryOut 0x0046AA91, GFSerialiseVectorBinaryIn 0x0046AB33.
#include "fable_compiler.h"
#define FABLE_RETAIL_CPERSISTCONTEXT
#define FABLE_RETAIL_CPERSISTCONTEXT_TRANSFERVECTOR_NAMED_BODY
#include "engine/CPersistContext.h"
#pragma optimize("s", on)
class CSoundBankEntry;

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

template void CPersistContext::TransferVector<CSoundBankEntry>(std::vector<CSoundBankEntry, std::allocator<CSoundBankEntry> >& vec);
