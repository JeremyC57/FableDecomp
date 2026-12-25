// CPersistContext::TransferVector<CBrainBehaviour>(std::vector<CBrainBehaviour>& value) -- the binary-only transfer without a key
// Leaf: ??$TransferVector@VCBrainBehaviour@@@CPersistContext@@QAEXAAV?$vector@VCBrainBehaviour@@V?$allocator@VCBrainBehaviour@@@std@@@std@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00467062, 46 bytes. Callees: CheckCRC 0x00404500 with the empty key, GFSerialiseVectorBinaryIn 0x0046712B on the load
//   stream in mode 2, else GFSerialiseVectorBinaryOut 0x00467090 on the save stream.
// Name: Ego_r.pdb and FableWin.pdb have TransferVector<CBrainBehaviour> with the key argument; the overload without it is spelled as the landed 0x0046AA63.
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
