// void CPersistContext_TransferableVector<CHeroMarriageInfo>::TransferIn(CPersistContext&, CStringParser&, long) -- parses element `index` of the vector through a CPersistTraits<CHeroMarriageInfo> (0x00580194)
// Leaf: ?TransferIn@?$CPersistContext_TransferableVector@VCHeroMarriageInfo@@@@EAEXAAVCPersistContext@@AAVCStringParser@@J@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00580159, 59 bytes, slot 3 of the vftable of CPersistContext_TransferableVector<CHeroMarriageInfo>.
// Name evidence: Ego_r.pdb 0x005730E4 + FableWin.pdb 0x01E77D51; retail symbol map P1 (vt,cdx). Was the shared stand-in
//   ?TransferIn@CPersistContext_TransferableVector@@UAEXPAVCPersistContext@@PAVCStringParser@@J@Z (group-1 collision).
//   Form: the private TransferIn override of engine/CPersistContext_TransferableVector.h, template member definition + explicit instantiation
//   (as 0x00615E10 / 0x00614230). Callee CPersistTraits<CHeroMarriageInfo>::TransferIn 0x00580194, declared as an explicit specialization.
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
#define FABLE_RETAIL_CHEROMARRIAGEINFO_CTOR
#include "engine/CStringParser.h"
#include "engine/CPersistContext.h"
#include "engine/CDataOutputStream.h"
#include "engine/CPersistTraits.h"
#include "engine/CPersistContext_TransferableVector.h"
#include "engine/CHeroMarriageInfo.h"
template <> void CPersistTraits<CHeroMarriageInfo>::TransferIn(CPersistContext& context, CStringParser& parser, CHeroMarriageInfo& value);   // 0x00580194
template <class T>
void CPersistContext_TransferableVector<T>::TransferIn(CPersistContext& context, CStringParser& parser, long index)
{
    CPersistTraits<T> traits;
    traits.TransferIn(context, parser, (*TransVector)[index]);
}
template void CPersistContext_TransferableVector<CHeroMarriageInfo>::TransferIn(CPersistContext&, CStringParser&, long);
