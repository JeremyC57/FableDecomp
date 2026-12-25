// CPersistContext::TransferVector<CObjectFamilyEntry>(std::vector<CObjectFamilyEntry>& value) -- the binary-only transfer without a key
// Leaf: ??$TransferVector@VCObjectFamilyEntry@@@CPersistContext@@QAEXAAV?$vector@VCObjectFamilyEntry@@V?$allocator@VCObjectFamilyEntry@@@std@@@std@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0046C2A4, 46 bytes. Callees: CheckCRC 0x00404500 with the empty key, GFSerialiseVectorBinaryIn 0x0046C31C on the load
//   stream in mode 2, else GFSerialiseVectorBinaryOut 0x0046C2D2 on the save stream.
// Name: Ego_r.pdb and FableWin.pdb have TransferVector<CObjectFamilyEntry> with the key argument; the overload without it is spelled as the landed 0x0046AA63.
#include "fable_compiler.h"
#define FABLE_RETAIL_CPERSISTCONTEXT
#define FABLE_RETAIL_CPERSISTCONTEXT_TRANSFERVECTOR_NAMED_BODY
#include "engine/CPersistContext.h"
#pragma optimize("s", on)
class CObjectFamilyEntry;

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

template void CPersistContext::TransferVector<CObjectFamilyEntry>(std::vector<CObjectFamilyEntry, std::allocator<CObjectFamilyEntry> >& vec);
