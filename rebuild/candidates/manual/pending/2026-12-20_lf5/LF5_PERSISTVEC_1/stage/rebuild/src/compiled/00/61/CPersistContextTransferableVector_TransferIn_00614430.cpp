// void CPersistContext_TransferableVector<unsigned __int64>::TransferIn(CPersistContext&, CStringParser&, long) -- reads element `index` as an unsigned 64-bit number (CStringParser::ReadAsUHUGE 0x009BA5B0)
// Leaf: ?TransferIn@?$CPersistContext_TransferableVector@_K@@EAEXAAVCPersistContext@@AAVCStringParser@@J@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00614430, slot 3 of the vftable of CPersistContext_TransferableVector<unsigned __int64>.
// Name evidence: Ego_r.pdb 0x00665640 + FableWin.pdb 0x020C8B00 ?TransferIn@?$CPersistContext_TransferableVector@_K@@EAEXAAVCPersistContext@@AAVCStringParser@@J@Z; retail symbol map tier P1 (vt,cdx: the retail vftable slot = the donor vftable slot).
//   Was a shared stand-in spelling (group-1 collision). Form: the private TransferIn override of engine/CPersistContext_TransferableVector.h,
//   explicit specialization for unsigned __int64 (the CPersistTraits<unsigned __int64> reader inline, as the landed component reader 0x0044B7E0).
#define FABLE_RETAIL_CPARSEDITEM
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CSTRINGPARSER
#define FABLE_RETAIL_CSTRINGPARSER_READASUHUGE
#include "engine/CStringParser.h"
#include "engine/CPersistContext_TransferableVector.h"
template <> void CPersistContext_TransferableVector<unsigned __int64>::TransferIn(CPersistContext& context, CStringParser& parser, long index)
{
    unsigned __int64& value = (*TransVector)[index];
    value = parser.ReadAsUHUGE();
}
