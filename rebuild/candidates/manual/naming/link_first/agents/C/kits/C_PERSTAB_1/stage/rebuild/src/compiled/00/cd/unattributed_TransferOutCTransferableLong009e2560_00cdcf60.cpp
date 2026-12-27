// CPersistContext_TransferableComponent<EPlaceInHeroSouls>::TransferOut(CPersistContext& context, CCharString& out) -- writes *Object as a long through CPersistTraitsSLONG::TransferOut
// Leaf: ?TransferOut@?$CPersistContext_TransferableComponent@W4EPlaceInHeroSouls@@@@EAEXAAVCPersistContext@@AAVCCharString@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00CDCF60, 30 bytes, thiscall, `ret 8`.
// Identity: slot 0 of the component table that the landed CPersistContext::Transfer<EPlaceInHeroSouls> 0x00CDCDD0 stores. The row had a made-up class before.
// Callee: CPersistTraitsSLONG::TransferOut 0x009E2560 (__fastcall: context ecx, out edx, the value by reference).
// Class (account C, 2026-12-26): the shared engine/CPersistContext_TransferableComponent.h in place of a local copy; TransferOut and TransferIn are private there, as in the PDBs.
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDATAOUTPUTSTREAM
#define FABLE_RETAIL_CPERSISTTRAITS_TRANSFEROUT
#include "engine/CPersistContext.h"
#include "engine/CDataOutputStream.h"
#include "engine/CPersistTraits.h"
#include "engine/CPersistContext_TransferableComponent.h"
#include "engine/CQ_SunnyvaleMasterData.h"

template <class T>
void CPersistContext_TransferableComponent<T>::TransferOut(CPersistContext& context, CCharString& out)
{
    long value = (long)*Object;
    CPersistTraitsSLONG::TransferOut(context, out, value);
}

template void CPersistContext_TransferableComponent<EPlaceInHeroSouls>::TransferOut(CPersistContext& context, CCharString& out);
