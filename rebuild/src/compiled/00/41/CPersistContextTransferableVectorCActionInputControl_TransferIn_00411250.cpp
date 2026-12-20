// void CPersistContext_TransferableVector<class CActionInputControl>::TransferIn(class CPersistContext &, class CStringParser &, long) -- parses element `index` of the vector through a CPersistTraits<CActionInputControl> (0x004112A0)
// Leaf: ?TransferIn@?$CPersistContext_TransferableVector@VCActionInputControl@@@@EAEXAAVCPersistContext@@AAVCStringParser@@J@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00411250, slot 3 of the vftable of CPersistContext_TransferableVector<CActionInputControl>.
// Name evidence: Ego_r.pdb 0x0040DB20 + FableWin.pdb 0x01898E90 ?TransferIn@?$CPersistContext_TransferableVector@VCActionInputControl@@@@EAEXAAVCPersistContext@@AAVCStringParser@@J@Z; retail symbol map tier P1 (vt,cdx: the retail vftable slot = the donor vftable slot).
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
#define FABLE_RETAIL_CACTIONINPUTCONTROL_DEFAULT_CTOR
#include "engine/CStringParser.h"
#include "engine/CPersistContext.h"
#include "engine/CDataOutputStream.h"
#include "engine/CPersistTraits.h"
#include "engine/CPersistContext_TransferableVector.h"
#include "engine/CActionInputControl.h"
template <> void CPersistTraits<CActionInputControl>::TransferIn(CPersistContext& context, CStringParser& parser, CActionInputControl& value);   // 0x004112A0
template <class T>
void CPersistContext_TransferableVector<T>::TransferIn(CPersistContext& context, CStringParser& parser, long index)
{
    CPersistTraits<T> traits;
    traits.TransferIn(context, parser, (*TransVector)[index]);
}
template void CPersistContext_TransferableVector<CActionInputControl>::TransferIn(CPersistContext&, CStringParser&, long);
