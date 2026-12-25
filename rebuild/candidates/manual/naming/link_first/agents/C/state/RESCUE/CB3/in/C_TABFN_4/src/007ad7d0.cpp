// CPersistContext_TransferableComponent<EScriptingStateGroups>::TransferOut(CPersistContext& context, CCharString& out) -- widens the enum into a long local and writes it through the __fastcall writer 0x009E2560
// Leaf: ?TransferOut@?$CPersistContext_TransferableComponent@W4EScriptingStateGroups@@@@EAEXAAVCPersistContext@@AAVCCharString@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x007AD7D0, 30 bytes, `ret 8`. PDB:
// ?TransferOut@?$CPersistContext_TransferableComponent@W4EScriptingStateGroups@@@@EAEXAAVCPersistContext@@AAVCCharString@@@Z.
// Callee: 0x009E2560 TransferOutLong(CPersistContext&, CCharString&, long*) (__fastcall: context in ecx, out in edx).
// The manifest label at 0x009E2560 (`CTCInventoryBase::GetItemDescription`) is propagated and wrong.
// Persist WRITE hook (vtable slot 0) of the component wrapper { vptr; T* TransferableValue; }: the enum traits'
// TransferOut is inline -- `long v = *value;` in the `push ecx` frame slot, its address to the long writer.
class CPersistContext;
class CStringParser;
class CCharString;

enum EScriptingStateGroups { SCRIPTING_STATE_GROUP_NONE };

// Naming (DEF76): 0x009E2560 ?TransferOut@CPersistTraitsSLONG@@SIXAAVCPersistContext@@AAVCCharString@@ABJ@Z (Ego_r.pdb + FableWin.pdb; static __fastcall: context ecx, out edx,
//   the value pushed by reference). Was the free stand-in `TransferOutLong`; bytes unchanged.
#define FABLE_RETAIL_CPERSISTTRAITS_SLONG_ONLY
#define FABLE_RETAIL_CPERSISTTRAITS_TRANSFEROUT
#include "engine/CPersistTraits.h"

template <class T> struct CPersistTraits {
    T DefaultVal;
    void TransferOut(CPersistContext& context, CCharString& out, T* value)
    {
        long v = *value;
        CPersistTraitsSLONG::TransferOut(context, out, v);
    }
};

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
    CPersistTraits<T> traits;
    traits.TransferOut(context, out, TransferableValue);
}

template void CPersistContext_TransferableComponent<EScriptingStateGroups>::TransferOut(CPersistContext& context, CCharString& out);