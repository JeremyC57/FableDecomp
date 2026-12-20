// void CPersistContext_TransferableVector<CHeroMarriageInfo>::TransferOut(CPersistContext&, CCharString&, long) -- writes element `index` of the vector through a CPersistTraits<CHeroMarriageInfo> (0x0057F78F)
// Leaf: ?TransferOut@?$CPersistContext_TransferableVector@VCHeroMarriageInfo@@@@EAEXAAVCPersistContext@@AAVCCharString@@J@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0057F754, 59 bytes, slot 2 of the vftable of CPersistContext_TransferableVector<CHeroMarriageInfo>.
// Name evidence: Ego_r.pdb 0x0057297F + FableWin.pdb 0x01E78AFD; retail symbol map P1 (vt,cdx). Was the shared stand-in
//   ?TransferOut@CPersistContext_TransferableVector@@UAEXPAVCPersistContext@@PAVCCharString@@J@Z (group-1 collision).
//   Form: the private TransferOut override of engine/CPersistContext_TransferableVector.h, template member definition + explicit instantiation
//   (as 0x00615E10 / 0x00614230). Callee CPersistTraits<CHeroMarriageInfo>::TransferOut 0x0057F78F, declared as an explicit specialization.
// EBP frame + size TU, as the HEAD row (retail `leave ; ret 0Ch`).
#pragma optimize("y", off)
#pragma optimize("s", on)
#define FABLE_RETAIL_CPARSEDITEM
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CSTRINGPARSER
#define FABLE_RETAIL_CPERSISTCONTEXT
#define FABLE_RETAIL_CPERSISTTRAITS
#define FABLE_RETAIL_CDATAOUTPUTSTREAM
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CPERSISTTRAITS_TRANSFEROUT
#define FABLE_RETAIL_CHEROMARRIAGEINFO_CTOR
#include "engine/CStringParser.h"
#include "engine/CPersistContext.h"
#include "engine/CDataOutputStream.h"
#include "engine/CPersistTraits.h"
#include "engine/CPersistContext_TransferableVector.h"
#include "engine/CHeroMarriageInfo.h"
template <> void CPersistTraits<CHeroMarriageInfo>::TransferOut(CPersistContext& context, CCharString& out, const CHeroMarriageInfo& value);   // 0x0057F78F
template <class T>
void CPersistContext_TransferableVector<T>::TransferOut(CPersistContext& context, CCharString& out, long index)
{
    CPersistTraits<T> traits;
    traits.TransferOut(context, out, (*TransVector)[index]);
}
template void CPersistContext_TransferableVector<CHeroMarriageInfo>::TransferOut(CPersistContext&, CCharString&, long);
