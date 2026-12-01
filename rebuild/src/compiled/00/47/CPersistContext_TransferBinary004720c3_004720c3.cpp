// CPersistContext::TransferVector<EOpinionAttitudeType>(std::vector<EOpinionAttitudeType>& value) -- unnamed binary vector transfer: CheckCRC(""), then the global vector reader (Mode 2, load stream +0x24) or writer (any other mode, save stream +0x28)
// Leaf: ??$TransferVector@W4EOpinionAttitudeType@@@CPersistContext@@QAEXAAV?$vector@W4EOpinionAttitudeType@@V?$allocator@W4EOpinionAttitudeType@@@std@@@std@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004720C3, 46 bytes (size-optimised).
// Retail bytes:  push esi ; push offset "" ; mov esi,ecx ; call CPersistContext::CheckCRC ; mov eax,[esi+18h] ; mov edx,[value] ; dec eax ; dec eax ; je L ; mov ecx,[esi+28h] ; call GFSerialiseVectorBinaryOut<EOpinionAttitudeType> ; jmp R ; L: mov ecx,[esi+24h] ; call GFSerialiseVectorBinaryIn<EOpinionAttitudeType> ; R: pop esi ; ret 4
// Callees: CPersistContext::CheckCRC 0x00404500, ??$GFSerialiseVectorBinaryOut@W4EOpinionAttitudeType@@@@ 0x004720F1 and
//   ??$GFSerialiseVectorBinaryIn@W4EOpinionAttitudeType@@@@ 0x00472123 (Ego_r.pdb / FableWin.pdb spellings; FableWin 0x01826833 / 0x0181E188).
// Name (NF564, NF562-8 registered best guess): the member template instance of the unnamed one-argument overload that
//   engine/CPersistContext.h declares (`template<class T> void TransferVector(std::vector<T>&)`), the spelling its landed siblings carry
//   (0x00466A47 TransferVector<long>, 0x00464CBF, 0x00464841). Body compared instruction for instruction with 0x00466A47 (the same 46 bytes
//   up to the two own-instance callees; the "" key 0x0122D70E is the one the siblings pass to CheckCRC). The PDB sets hold only the named
//   two-argument twin ??$TransferVector@W4EOpinionAttitudeType@@@CPersistContext@@QAEXPBDAAV?$vector@...@Z (Ego_r 0x0045E5E4: the caller
//   pushes the name); TLC's release persist macro drops the name argument. DESCRIPTIVE line (best-evidence name, no PDB set).
//   Was the stand-in ?TransferBinary_004720c3@CPersistContext@@QAEXPAUSValue@@@Z on a local CPersistContext model.
#include "fable_compiler.h"
// The global vector serialisers are the shared header's declarations (FABLE_RETAIL_CPERSISTCONTEXT_TRANSFERVECTOR_NAMED_BODY declares
//   GFSerialiseVectorBinaryIn / Out; the named two-argument body it also carries is not instantiated here), so the compiler's
//   /alternatename lines for them name header declarations (NF531-1).
#define FABLE_RETAIL_CPERSISTCONTEXT
#define FABLE_RETAIL_CPERSISTCONTEXT_TRANSFERVECTOR_NAMED_BODY
#include "engine/CPersistContext.h"
#include "engine/EOpinionAttitudeType.h"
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

template void CPersistContext::TransferVector<EOpinionAttitudeType>(std::vector<EOpinionAttitudeType, std::allocator<EOpinionAttitudeType> >& vec);
