// CPersistContext::TransferVector<CDefIndex>(std::vector<CDefIndex>&) -- binary-only, unnamed vector transfer: CheckCRC(""), then GFSerialiseVectorBinaryIn<CDefIndex> 0x004E89F7 on the
//   load stream (mode 2), else GFSerialiseVectorBinaryOut<CDefIndex> 0x004E89C5 on the save stream
// Leaf: ??$TransferVector@VCDefIndex@@@CPersistContext@@QAEXAAV?$vector@VCDefIndex@@V?$allocator@VCDefIndex@@@std@@@std@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004E8997, 46 bytes.
// Form: the landed sibling 0x00464841 (TransferVector<unsigned long>) with CDefIndex; both callees by their landed names.
#pragma optimize("s", on)
#include "fable_compiler.h"
#define FABLE_RETAIL_CPERSISTCONTEXT
#include "engine/CPersistContext.h"
#include "engine/CDefIndex.h"

template <class T> void FABLE_FASTCALL GFSerialiseVectorBinaryIn(CMemoryDataInputStream& is, std::vector<T, std::allocator<T> >& vec);
template <class T> void FABLE_FASTCALL GFSerialiseVectorBinaryOut(CDataOutputStream& os, std::vector<T, std::allocator<T> >& vec);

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

template void CPersistContext::TransferVector<CDefIndex>(std::vector<CDefIndex, std::allocator<CDefIndex> >& vec);
