// void CPersistContext_TransferableVector<class CDefString>::TransferOut(class CPersistContext &, class CCharString &, long) -- writes element `index` of the vector through a CPersistTraits<CDefString>
// Leaf: ?TransferOut@?$CPersistContext_TransferableVector@VCDefString@@@@EAEXAAVCPersistContext@@AAVCCharString@@J@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00F334A0, 25 bytes, slot 2 of the class table 0x01301C1C of CPersistContext_TransferableVector<CDefString>.
//   Name: Ego_r.pdb and FableWin.pdb.
// Callee: CPersistTraits<CDefString>::TransferOut 0x007E3930 (landed), reached by a tail jump: the traits object has its place in the index word of the
//   call. VC7.1 does that only when it sees the callee's body, so the body stands here as an inline specialization, the text of the row 0x007E3930.
// Form: as the landed 0x00F33480 (TransferIn of the same class).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCHARSTRING_CONCAT_STRING
#define FABLE_RETAIL_CPARSEDITEM
#define FABLE_RETAIL_CSTRINGPARSER
#define FABLE_RETAIL_CPERSISTCONTEXT
#define FABLE_RETAIL_CPERSISTTRAITS
#define FABLE_RETAIL_CDATAOUTPUTSTREAM
#define FABLE_RETAIL_CDEFSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CPERSISTTRAITS_TRANSFEROUT
#include "fable_string.h"
#include "engine/CDataOutputStream.h"
#include "engine/CDefString.h"
#include "engine/CPersistTraits.h"
#include "engine/CPersistContext_TransferableVector.h"
template <> inline void CPersistTraits<CDefString>::TransferOut(CPersistContext& context, CCharString& out, const CDefString& value)
{
    CCharString text = value.GetString();
    out += CCharString("") + "\"" + text + "\"";
}
template <class T>
void CPersistContext_TransferableVector<T>::TransferOut(CPersistContext& context, CCharString& out, long index)
{
    CPersistTraits<T> traits;
    traits.TransferOut(context, out, (*TransVector)[index]);
}
template void CPersistContext_TransferableVector<CDefString>::TransferOut(CPersistContext&, CCharString&, long);
