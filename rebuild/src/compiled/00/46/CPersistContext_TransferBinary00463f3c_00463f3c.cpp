// Leaf: ??$TransferVector@W4EWeaponClass@@@CPersistContext@@QAEXAAV?$vector@W4EWeaponClass@@V?$allocator@W4EWeaponClass@@@std@@@std@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00463F3C.
// Form: as row 0x004720C3 (the same template function, other types), shared headers.
#include "fable_compiler.h"
// The global vector serialisers are the shared header's declarations (FABLE_RETAIL_CPERSISTCONTEXT_TRANSFERVECTOR_NAMED_BODY declares
//   GFSerialiseVectorBinaryIn / Out; the named two-argument body it also carries is not instantiated here), so the compiler's
//   /alternatename lines for them name header declarations (NF531-1).
#define FABLE_RETAIL_CPERSISTCONTEXT
#define FABLE_RETAIL_CPERSISTCONTEXT_TRANSFERVECTOR_NAMED_BODY
#include "engine/CPersistContext.h"
#include "engine/EWeaponClass.h"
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

template void CPersistContext::TransferVector<EWeaponClass>(std::vector<EWeaponClass, std::allocator<EWeaponClass> >& vec);
