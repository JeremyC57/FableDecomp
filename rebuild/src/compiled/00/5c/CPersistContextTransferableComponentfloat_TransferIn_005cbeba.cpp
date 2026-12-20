#pragma optimize("s",on)
// CPersistContext_TransferableComponent<CDefIndex>::TransferOut  @ 005cbeba (was modelled as <float>::TransferIn)
// Leaf: ?TransferOut@?$CPersistContext_TransferableComponent@VCDefIndex@@@@EAEXAAVCPersistContext@@AAVCCharString@@@Z
// __thiscall private virtual void TransferOut(CPersistContext&, CCharString&)
// Identity (NF385): retail vftable 0x01253F18 (RTTI CPersistContext_TransferableComponent<CDefIndex>) slot 0 = FableWin slot 0
// ?TransferOut@?$CPersistContext_TransferableComponent@VCDefIndex@@@@EAEXAAVCPersistContext@@AAVCCharString@@@Z; both PDB name sets
// (definition_manager.obj; Ego_r 29 B = retail); its callee 0x00A3E180 is CPersistTraits<CDefIndex>::TransferOut (table witness
// 0x0074CDD0, landed self). `this` is the shared engine/CPersistContext_TransferableComponent.h model. The callee is bound under its
// PDB spelling ?TransferOut@?$CPersistTraits@VCDefIndex@@@@QAEXAAVCPersistContext@@AAVCCharString@@AAVCDefIndex@@@Z (kit LF10_PERSISTVEC_3:
// was the made-up TransferHelper::Apply_00a3e180 with the string passed as a parser pointer). The traits local is CPersistTraits<CDefIndex>
// (its DefaultVal, the inline CDefIndex() storing 0: retail's zeroed local) passed to the callee's empty `this`.

#include "rebuild_abi.h"
#define FABLE_RETAIL_CDEFINDEX_INLINE_DEFAULT_CTOR
#include "engine/CDefIndex.h"
#include "engine/CPersistContext_TransferableComponent.h"
template<class T> struct CPersistTraits;
template<> struct CPersistTraits<CDefIndex> {
    CDefIndex DefaultVal;
    void TransferOut(CPersistContext& context, CCharString& out, CDefIndex& value);   // 0x00A3E180
};

template <> void CPersistContext_TransferableComponent<CDefIndex>::TransferOut(CPersistContext& ctx, CCharString& out)
{
    CPersistTraits<CDefIndex> traits;
    traits.TransferOut(ctx, out, *Object);
}
