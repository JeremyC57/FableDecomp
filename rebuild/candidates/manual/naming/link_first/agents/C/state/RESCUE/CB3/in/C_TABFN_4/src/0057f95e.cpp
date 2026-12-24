// CPersistContext_TransferableComponent<EHeroTrainingStatus>::TransferOut(CPersistContext& context, CCharString& out) -- widens the enum into a long local and writes it through the long writer
// Leaf: ?TransferOut@?$CPersistContext_TransferableComponent@W4EHeroTrainingStatus@@@@EAEXAAVCPersistContext@@AAVCCharString@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0057F95E, `ret 8`; slot 0 of the class table 0x0124F2F4. Name: FableWin.pdb (one PDB).
// Callee: CPersistTraitsSLONG::TransferOut @ 0x009E2560.
#pragma optimize("s",on)
class CPersistContext;
class CStringParser;
class CCharString;

enum EHeroTrainingStatus { HERO_TRAINING_STATUS_FORCE_DWORD = 0x7fffffff };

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

template void CPersistContext_TransferableComponent<EHeroTrainingStatus>::TransferOut(CPersistContext& context, CCharString& out);
