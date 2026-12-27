// CPersistContext_TransferableComponent<EHeroTrainingStatus>::TransferOut(CPersistContext& context, CCharString& out) -- writes *Object as a long through CPersistTraitsSLONG::TransferOut
// Leaf: ?TransferOut@?$CPersistContext_TransferableComponent@W4EHeroTrainingStatus@@@@EAEXAAVCPersistContext@@AAVCCharString@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0057F95E, thiscall, `ret 8`.
// Identity: slot 0 of the component table that the landed CPersistContext::Transfer<EHeroTrainingStatus> 0x00580371 stores; the RTTI of the table names the argument.
//   The row had the argument NUISystem::ETextAlignement before.
// Callee: CPersistTraitsSLONG::TransferOut 0x009E2560 (__fastcall: context ecx, out edx, the value by reference).
// Class (account C, 2026-12-26): the shared engine/CPersistContext_TransferableComponent.h in place of a local copy; TransferOut and TransferIn are private there, as in the PDBs.
#pragma optimize("s",on)
#define FABLE_RETAIL_CPERSISTTRAITS_SLONG_ONLY
#define FABLE_RETAIL_CPERSISTTRAITS_TRANSFEROUT
#include "engine/CPersistTraits.h"
#include "engine/CPersistContext_TransferableComponent.h"
#include "engine/EHeroTrainingStatus.h"

template <class T>
void CPersistContext_TransferableComponent<T>::TransferOut(CPersistContext& context, CCharString& out)
{
    long value = (long)*Object;
    CPersistTraitsSLONG::TransferOut(context, out, value);
}

template void CPersistContext_TransferableComponent<EHeroTrainingStatus>::TransferOut(CPersistContext& context, CCharString& out);
