// CPersistContext_TransferableComponent<int>::TransferOut(CPersistContext& context, CCharString& out) -- write the object's value as text through the long writer
// Leaf: ?TransferOut@?$CPersistContext_TransferableComponent@H@@EAEXAAVCPersistContext@@AAVCCharString@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004B8680, 30 bytes, thiscall, `ret 8`.
// Identity: slot 0 (TransferOut) of the vtable 0x01239378, whose slot 1 is the landed TransferIn 0x004B8660; the vtable is
//   stored by the landed CPersistContext::Transfer<int> 0x004B8D70 (CQuestManager::TransferBoasts' "NumAcceptedBoasts"). The RTTI of the table has the argument int.
// Callees: CPersistTraitsSLONG::TransferOut 0x009E2560 (__fastcall: context ecx, out edx, the value by reference).
// Shape (family K075, representative 0x0040E910): the value copied into the one `push ecx` frame word and passed by address
//   (the inline CPersistTraits<ENumAcceptedBoasts>::TransferOut).
// Class (account C, 2026-12-26): the shared engine/CPersistContext_TransferableComponent.h in place of a local copy; TransferOut and TransferIn are private there, as in the PDBs.
#define FABLE_RETAIL_CPERSISTTRAITS_SLONG_ONLY
#define FABLE_RETAIL_CPERSISTTRAITS_TRANSFEROUT
#include "engine/CPersistTraits.h"
#include "engine/CPersistContext_TransferableComponent.h"

template <class T>
void CPersistContext_TransferableComponent<T>::TransferOut(CPersistContext& context, CCharString& out)
{
    long value = (long)*Object;
    CPersistTraitsSLONG::TransferOut(context, out, value);
}

template void CPersistContext_TransferableComponent<int>::TransferOut(CPersistContext& context, CCharString& out);
