// CPersistContext_TransferableComponent<int>::TransferOut(CPersistContext& context, CCharString& out) -- write the object's value as text through the long writer
// Leaf: ?TransferOut@?$CPersistContext_TransferableComponent@H@@EAEXAAVCPersistContext@@AAVCCharString@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004B8680, 30 bytes, thiscall, `ret 8`; slot 0 of the class table 0x01239378, slot 1 is the landed
//   TransferIn 0x004B8660. The landed CPersistContext::Transfer<int> 0x004B8D70 (CQuestManager::TransferBoasts' "NumAcceptedBoasts") stores that table.
// Name: FableWin.pdb (one PDB). The type descriptor of that table says `int` too (@H@). The row named the type by a made-up enum.
// Callee: CPersistTraitsSLONG::TransferOut @ 0x009E2560.
// Shape: the value copied into the one `push ecx` frame word and passed by address.
class CPersistContext;
class CStringParser;
class CCharString;

// Naming (DEF76): 0x009E2560 ?TransferOut@CPersistTraitsSLONG@@SIXAAVCPersistContext@@AAVCCharString@@ABJ@Z (Ego_r.pdb + FableWin.pdb; static __fastcall: context ecx, out edx,
//   the value pushed by reference). Was the free stand-in `TransferOutLong`; bytes unchanged.
#define FABLE_RETAIL_CPERSISTTRAITS_SLONG_ONLY
#define FABLE_RETAIL_CPERSISTTRAITS_TRANSFEROUT
#include "engine/CPersistTraits.h"

class CPersistContext_TransferableComponentGenericType { public:
    virtual void TransferOut(CPersistContext& context, CCharString& out) = 0;
    virtual void TransferIn(CPersistContext& context, CStringParser& parser) = 0;
};

template <class T> struct CPersistContext_TransferableComponent : CPersistContext_TransferableComponentGenericType {
    T* TransferableValue;                              // +0x4
private:
    virtual void TransferOut(CPersistContext& context, CCharString& out);
    virtual void TransferIn(CPersistContext& context, CStringParser& parser);
};

template <class T>
void CPersistContext_TransferableComponent<T>::TransferOut(CPersistContext& context, CCharString& out)
{
    long v = *TransferableValue;
    CPersistTraitsSLONG::TransferOut(context, out, v);
}

template void CPersistContext_TransferableComponent<int>::TransferOut(CPersistContext& context, CCharString& out);
