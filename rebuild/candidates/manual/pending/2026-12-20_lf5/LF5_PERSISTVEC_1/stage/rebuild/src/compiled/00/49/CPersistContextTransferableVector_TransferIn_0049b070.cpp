// void CPersistContext_TransferableVector<class CCharString>::TransferIn(class CPersistContext &, class CStringParser &, long) -- parses element `index` of the vector through a CPersistTraits<CCharString> (0x0040E510)
// Leaf: ?TransferIn@?$CPersistContext_TransferableVector@VCCharString@@@@EAEXAAVCPersistContext@@AAVCStringParser@@J@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0049B070, slot 3 of the vftable of CPersistContext_TransferableVector<CCharString>.
// Name evidence: Ego_r.pdb 0x0043D5DF + FableWin.pdb 0x018B91E0 ?TransferIn@?$CPersistContext_TransferableVector@VCCharString@@@@EAEXAAVCPersistContext@@AAVCStringParser@@J@Z; retail symbol map tier P1 (vt,cdx: the retail vftable slot = the donor vftable slot).
//   Was a shared stand-in spelling (group-1 collision). Form: the private TransferIn override of engine/CPersistContext_TransferableVector.h,
//   template member definition + explicit instantiation (as the landed 0x00615920).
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
#include "engine/CStringParser.h"
#include "engine/CPersistContext.h"
#include "engine/CDataOutputStream.h"
#include "engine/CPersistTraits.h"
#include "engine/CPersistContext_TransferableVector.h"
template <> void CPersistTraits<CCharString>::TransferIn(CPersistContext& context, CStringParser& parser, CCharString& value);   // 0x0040E510
template <class T>
void CPersistContext_TransferableVector<T>::TransferIn(CPersistContext& context, CStringParser& parser, long index)
{
    CPersistTraits<T> traits;
    traits.TransferIn(context, parser, (*TransVector)[index]);
}
template void CPersistContext_TransferableVector<CCharString>::TransferIn(CPersistContext&, CStringParser&, long);
