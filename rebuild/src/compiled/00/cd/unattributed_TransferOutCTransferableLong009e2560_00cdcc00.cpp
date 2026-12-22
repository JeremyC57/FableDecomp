// CPersistContext_TransferableComponent<EGameflowPosition>::TransferOut(CPersistContext& context, CCharString& out) -- writes *Object as a long through CPersistTraitsSLONG::TransferOut
// Leaf: ?TransferOut@?$CPersistContext_TransferableComponent@W4EGameflowPosition@@@@EAEXAAVCPersistContext@@AAVCCharString@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00CDCC00, 30 bytes, thiscall `ret 8`.
// Identity: slot 0 of the component table 0x012C2EC4, whose slot 1 is the landed TransferIn 0x00CDCBE0 of the same class; CPersistContext::Transfer<EGameflowPosition>
//   0x00CDCA70 stores the table. FableWin.pdb has this spelling. No code calls the address, only the table holds it.
// Callee: CPersistTraitsSLONG::TransferOut 0x009E2560 (__fastcall: context ecx, out edx, the value by reference).
// Naming (GEN5, 2026-12-22): the self was the generated link-only name ?TransferOut_00cdcc00@CTransferableLong_009e2560@@UAEXPAVCPersistContext@@J@Z.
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

template void CPersistContext_TransferableComponent<EGameflowPosition>::TransferOut(CPersistContext& context, CCharString& out);
