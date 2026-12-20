#pragma optimize("s",on)
// CPersistContext_TransferableComponent<CDefIndex>::TransferIn  @ 005cbe9d
// Leaf: ?TransferIn@?$CPersistContext_TransferableComponent@VCDefIndex@@@@EAEXAAVCPersistContext@@AAVCStringParser@@@Z
// __thiscall private virtual void TransferIn(CPersistContext&, CStringParser&)
// Identity (NF385): retail vftable 0x01253F18 (RTTI CPersistContext_TransferableComponent<CDefIndex>) slot 1 = FableWin slot 1
// ?TransferIn@?$CPersistContext_TransferableComponent@VCDefIndex@@@@EAEXAAVCPersistContext@@AAVCStringParser@@@Z; both PDB name sets
// (definition_manager.obj; Ego_r 29 B = retail); the callee 0x00A3E0D0 is CPersistTraits<CDefIndex>::TransferIn (landed self).
// `this` is the shared engine/CPersistContext_TransferableComponent.h model; the callee is bound under its PDB spelling (kit LF10_PERSISTVEC_3: was the made-up TransferHelper::Apply).
// The traits local is CPersistTraits<CDefIndex> (its DefaultVal, the inline CDefIndex() storing 0: retail's `and [esp],0` local) passed to
// the callee's empty `this`.

#include "rebuild_abi.h"
#define FABLE_RETAIL_CDEFINDEX_INLINE_DEFAULT_CTOR
#include "engine/CDefIndex.h"
#include "engine/CPersistContext_TransferableComponent.h"
template<class T> struct CPersistTraits;
template<> struct CPersistTraits<CDefIndex> {
    CDefIndex DefaultVal;
    void TransferIn(CPersistContext& context, CStringParser& parser, CDefIndex& value);   // 0x00A3E0D0
};

template <> void CPersistContext_TransferableComponent<CDefIndex>::TransferIn(CPersistContext& ctx, CStringParser& parser)
{
    CPersistTraits<CDefIndex> traits;
    traits.TransferIn(ctx, parser, *Object);
}
