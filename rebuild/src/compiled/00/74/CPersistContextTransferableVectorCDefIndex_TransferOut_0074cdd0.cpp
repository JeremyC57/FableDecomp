// void CPersistContext_TransferableVector<class CDefIndex>::TransferOut(class CPersistContext &, class CCharString &, long) -- writes element `index` of the vector through a CPersistTraits<CDefIndex> (0x00A3E180)
// Leaf: ?TransferOut@?$CPersistContext_TransferableVector@VCDefIndex@@@@EAEXAAVCPersistContext@@AAVCCharString@@J@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0074CDD0, 44 bytes, slot 2 of the vftable of CPersistContext_TransferableVector<CDefIndex>.
// Name evidence: Ego_r.pdb 0x004FE04E + FableWin.pdb 0x01BFF7DB; retail symbol map P1 (vt,cdx). Was the shared stand-in
//   ?TransferOut@CPersistContext_TransferableVector@@UAEXPAVCPersistContext@@PAVCCharString@@J@Z (group-1 collision).
//   Form: the private TransferOut override of engine/CPersistContext_TransferableVector.h, template member definition + explicit instantiation
//   (as 0x0040F9D0). The traits writer takes a non-const reference for T = CDefIndex (retail symbol map P1 for 0x00A3E180:
//   ?TransferOut@?$CPersistTraits@VCDefIndex@@@@QAEXAAVCPersistContext@@AAVCCharString@@AAVCDefIndex@@@Z), the NONCONST opt-in.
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
#define FABLE_RETAIL_CDEFINDEX_INLINE_DEFAULT_CTOR
#define FABLE_RETAIL_CPERSISTTRAITS_TRANSFEROUT_NONCONST
#include "engine/CStringParser.h"
#include "engine/CPersistContext.h"
#include "engine/CDataOutputStream.h"
#include "engine/CPersistTraits.h"
#include "engine/CPersistContext_TransferableVector.h"
#include "engine/CDefIndex.h"
template <> void CPersistTraits<CDefIndex>::TransferOut(CPersistContext& context, CCharString& out, CDefIndex& value);   // 0x00A3E180
template <class T>
void CPersistContext_TransferableVector<T>::TransferOut(CPersistContext& context, CCharString& out, long index)
{
    CPersistTraits<T> traits;
    traits.TransferOut(context, out, (*TransVector)[index]);
}
template void CPersistContext_TransferableVector<CDefIndex>::TransferOut(CPersistContext&, CCharString&, long);
