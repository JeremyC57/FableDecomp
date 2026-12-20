// void CPersistContext_TransferableVector<std::pair<CCharString, long> >::TransferOut(CPersistContext&, CCharString&, long) -- writes element `index` of the vector through a CPersistTraits<std::pair<CCharString, long> > (0x006D3880)
// Leaf: ?TransferOut@?$CPersistContext_TransferableVector@U?$pair@VCCharString@@J@std@@@@EAEXAAVCPersistContext@@AAVCCharString@@J@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x006D3810, 101 bytes, slot 2 of the vftable of CPersistContext_TransferableVector<std::pair<CCharString, long> >.
// Name evidence: Ego_r.pdb 0x00708D40 + FableWin.pdb 0x024916D0; retail symbol map P1 (vt,cdx). Was the shared stand-in
//   ?TransferOut@CPersistContext_TransferableVector@@UAEXPAVCPersistContext@@PAVCCharString@@J@Z (group-1 collision).
//   Form: the private TransferOut override of engine/CPersistContext_TransferableVector.h, template member definition + explicit instantiation
//   (as 0x00615E10 / 0x00614230). Callee CPersistTraits<std::pair<CCharString, long> >::TransferOut 0x006D3880, declared by the header opt-in PAIR_CCHARSTRING_LONG.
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
#define FABLE_RETAIL_CPERSISTTRAITS_PAIR_CCHARSTRING_LONG
#include "engine/CStringParser.h"
#include "engine/CPersistContext.h"
#include "engine/CDataOutputStream.h"
#include "engine/CPersistTraits.h"
#include "engine/CPersistContext_TransferableVector.h"

template <class T>
void CPersistContext_TransferableVector<T>::TransferOut(CPersistContext& context, CCharString& out, long index)
{
    CPersistTraits<T> traits;
    traits.TransferOut(context, out, (*TransVector)[index]);
}
template void CPersistContext_TransferableVector<std::pair<CCharString, long> >::TransferOut(CPersistContext&, CCharString&, long);
