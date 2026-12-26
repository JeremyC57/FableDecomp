// Leaf: ?CPersistContext_TransferableComponent_TransferOut@@YIXPAUCPersistContext_TransferableComponent@@HPAVCPersistContext@@PAVCCharString@@@Z
#pragma optimize("s",on)
// Byte-exact reconstruction of
// CPersistContext_TransferableComponent<NUISystem::ETextAlignement>::TransferOut @ 0x0057f95e

class CPersistContext;
class CCharString;
typedef int ETextAlignement;

struct CPersistContext_TransferableComponent {
    void* vtbl;
    ETextAlignement* pValue; // field at +4: pointer to the transferable value
};

// callee @ 0x9e2560 : __fastcall(CPersistContext* ctx, CCharString* name, ETextAlignement* pval)
// Naming (DEF76): 0x009E2560 ?TransferOut@CPersistTraitsSLONG@@SIXAAVCPersistContext@@AAVCCharString@@ABJ@Z (Ego_r.pdb + FableWin.pdb; static __fastcall: context ecx, out edx,
//   the value pushed by reference). Was the free stand-in `Transfer_9e2560`; bytes unchanged.
#define FABLE_RETAIL_CPERSISTTRAITS_SLONG_ONLY
#define FABLE_RETAIL_CPERSISTTRAITS_TRANSFEROUT
#include "engine/CPersistTraits.h"

// this in ecx, ctx+name on stack, ret 8. Model with __fastcall + dummy edx so the
// two real args land on the stack and get cleaned by the callee (retN).
void __fastcall CPersistContext_TransferableComponent_TransferOut(CPersistContext_TransferableComponent* transferable, int /*edx*/, CPersistContext* ctx, CCharString* name)
{
    long v = *(transferable->pValue);
    CPersistTraitsSLONG::TransferOut(*ctx, *name, v);
}