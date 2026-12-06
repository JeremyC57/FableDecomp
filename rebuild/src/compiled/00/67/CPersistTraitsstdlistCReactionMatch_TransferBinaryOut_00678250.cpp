// CPersistTraits<std::list<CReactionMatch*> >::TransferBinaryOut(CDataOutputStream&, const std::list<CReactionMatch*>&) -- binary persist write of a reaction-match list: the count, then each match's type id and its own binary data
// Leaf: ?TransferBinaryOut@?$CPersistTraits@V?$list@PAVCReactionMatch@@V?$allocator@PAVCReactionMatch@@@std@@@std@@@@QAEXAAVCDataOutputStream@@ABV?$list@PAVCReactionMatch@@V?$allocator@PAVCReactionMatch@@@std@@@std@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00678250, 88 bytes (+8 int3 padding), `ret 8` (the traits object in ecx is never read).
//   Callees: CDataOutputStream::WriteSLONG @ 0x00993EB0 (x2) and two CReactionMatch virtuals: slot 2 GetMatchType (+8,
//   e.g. CReactionMatch_Sphere 0x0067C320) and slot 4 TransferBinaryOut(CDataOutputStream&) const (+0x10, e.g. CReactionMatch_MRPyramid
//   0x006FECA0) -- vtable 0x0125B730 / 0x0125B7C4 slots in rtti-vtables.tsv.
// Identity: Ego_r.pdb 0x006AA3B0 + FableWin.pdb 0x01FF2940 ?TransferBinaryOut@?$CPersistTraits@V?$list@PAVCReactionMatch@@V?$allocator@..@std@@@std@@@@QAEXAAVCDataOutputStream@@ABV..@Z
//   (non-const member, value by const reference); its caller CPersistContext::Transfer<list<CReactionMatch*> > 0x0067BFB0 binds the
//   same spelling, as 0x006782B0's TransferBinaryIn.
// Shape: list::size() is STLport's inline node walk (FABLE_RETAIL_STLP_LIST size(), count in edx); the write loop reloads the sentinel
//   through the list each iteration (`cmp esi,[ebp]`) because the virtual calls may modify it; the match pointer is held in edi
//   across both virtual calls.
// PRIORITY def19 (DEF18): was a made-up self (QBE, a two-argument row-local `list<CReactionMatch*>` with no allocator, row-local
//   _List_node / iterator / CPersistTraits / CReactionMatch stand-ins); now the member specialisation of the primary template over the
//   shared headers (stlport/fable_containers.h list, engine/CPersistTraits.h FABLE_RETAIL_CPERSISTTRAITS_BINARYOUT_CONSTREF as the
//   landed 0x005C0A98, engine/CReactionMatch.h).
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CDATAOUTPUTSTREAM
#define FABLE_RETAIL_CPERSISTTRAITS_BINARYOUT_CONSTREF
#include "stlport/fable_containers.h"
#include "engine/CDataOutputStream.h"
#include "engine/CReactionMatch.h"
#include "engine/CPersistTraits.h"

template<> void CPersistTraits<std::list<CReactionMatch*> >::TransferBinaryOut(CDataOutputStream& os, const std::list<CReactionMatch*>& value)
{
    os.WriteSLONG(value.size());
    for (std::list<CReactionMatch*>::const_iterator it = value.begin(); it != value.end(); ++it) {
        CReactionMatch* match = *it;
        os.WriteSLONG(match->GetMatchType());
        match->TransferBinaryOut(os);
    }
}
