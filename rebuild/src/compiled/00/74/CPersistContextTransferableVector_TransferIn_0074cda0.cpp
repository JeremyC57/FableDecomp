// void CPersistContext_TransferableVector<class CDefIndex>::TransferIn(class CPersistContext &, class CStringParser &, long) -- parses element `index` of the vector through a CPersistTraits<CDefIndex> (0x00A3E0D0)
// Leaf: ?TransferIn@?$CPersistContext_TransferableVector@VCDefIndex@@@@EAEXAAVCPersistContext@@AAVCStringParser@@J@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0074CDA0, 44 bytes, slot 3 of the vftable of CPersistContext_TransferableVector<CDefIndex>.
// Name evidence: Ego_r.pdb 0x004FE01F + FableWin.pdb 0x01BFF757; retail symbol map P1 (vt,cdx). Was the shared stand-in
//   ?TransferIn@CPersistContext_TransferableVector@@UAEXPAVCPersistContext@@PAVCStringParser@@J@Z (group-1 collision).
//   Form: the private TransferIn override of engine/CPersistContext_TransferableVector.h, template member definition + explicit instantiation
//   (as 0x00615E10). Callee CPersistTraits<CDefIndex>::TransferIn 0x00A3E0D0.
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
#include "engine/CStringParser.h"
#include "engine/CPersistContext.h"
#include "engine/CDataOutputStream.h"
#include "engine/CPersistTraits.h"
#include "engine/CPersistContext_TransferableVector.h"
#include "engine/CDefIndex.h"
template <> void CPersistTraits<CDefIndex>::TransferIn(CPersistContext& context, CStringParser& parser, CDefIndex& value);   // 0x00A3E0D0
template <class T>
void CPersistContext_TransferableVector<T>::TransferIn(CPersistContext& context, CStringParser& parser, long index)
{
    CPersistTraits<T> traits;
    traits.TransferIn(context, parser, (*TransVector)[index]);
}
template void CPersistContext_TransferableVector<CDefIndex>::TransferIn(CPersistContext&, CStringParser&, long);
