// CPersistContext::TransferVector<CExplosionRing>(std::vector<CExplosionRing>& value) -- the binary-only transfer without a key
// Leaf: ??$TransferVector@VCExplosionRing@@@CPersistContext@@QAEXAAV?$vector@VCExplosionRing@@V?$allocator@VCExplosionRing@@@std@@@std@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004EB17A, 46 bytes. Callees: CheckCRC 0x00404500 with the empty key, GFSerialiseVectorBinaryIn 0x004EB219 on the load
//   stream in mode 2, else GFSerialiseVectorBinaryOut 0x004EB1A8 on the save stream.
// Name: Ego_r.pdb and FableWin.pdb have TransferVector<CExplosionRing> with the key argument; the overload without it is spelled as the landed 0x0046AA63.
#include "fable_compiler.h"
#define FABLE_RETAIL_CPERSISTCONTEXT
#define FABLE_RETAIL_CPERSISTCONTEXT_TRANSFERVECTOR_NAMED_BODY
#include "engine/CPersistContext.h"
#pragma optimize("s", on)
class CExplosionRing;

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

template void CPersistContext::TransferVector<CExplosionRing>(std::vector<CExplosionRing, std::allocator<CExplosionRing> >& vec);
