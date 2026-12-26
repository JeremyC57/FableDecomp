// CPersistContext_TransferableComponent<EScriptingStateGroups>::TransferOut(CPersistContext& context, CCharString& out) -- widens the enum into a long local and writes it through the __fastcall writer 0x009E2560
// Leaf: ?TransferOut@?$CPersistContext_TransferableComponent@W4EScriptingStateGroups@@@@EAEXAAVCPersistContext@@AAVCCharString@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x007AD7D0, 30 bytes, `ret 8`. PDB:
// ?TransferOut@?$CPersistContext_TransferableComponent@W4EScriptingStateGroups@@@@EAEXAAVCPersistContext@@AAVCCharString@@@Z.
// Callee: 0x009E2560 TransferOutLong(CPersistContext&, CCharString&, long*) (__fastcall: context in ecx, out in edx).
// The manifest label at 0x009E2560 (`CTCInventoryBase::GetItemDescription`) is propagated and wrong.
// Persist WRITE hook (vtable slot 0) of the component wrapper { vptr; T* TransferableValue; }: the enum traits'
// TransferOut is inline -- `long v = *value;` in the `push ecx` frame slot, its address to the long writer.
// Class (account C, 2026-12-26): the shared engine/CPersistContext_TransferableComponent.h in place of a local copy; TransferOut and TransferIn are private there, as in the PDBs.
#define FABLE_RETAIL_CPERSISTTRAITS_SLONG_ONLY
#define FABLE_RETAIL_CPERSISTTRAITS_TRANSFEROUT
#include "engine/CPersistTraits.h"
#include "engine/CPersistContext_TransferableComponent.h"
#include "engine/EScriptingStateGroups.h"

template <class T>
void CPersistContext_TransferableComponent<T>::TransferOut(CPersistContext& context, CCharString& out)
{
    long value = (long)*Object;
    CPersistTraitsSLONG::TransferOut(context, out, value);
}

template void CPersistContext_TransferableComponent<EScriptingStateGroups>::TransferOut(CPersistContext& context, CCharString& out);
