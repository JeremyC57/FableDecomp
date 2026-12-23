// CPersistTraits<std::list<COpinionTransientOffset> >::TransferBinaryOut(CDataOutputStream& os, const std::list<COpinionTransientOffset>& value) -- write the count, then each 0x18-byte record
// Leaf: ?TransferBinaryOut@?$CPersistTraits@V?$list@VCOpinionTransientOffset@@V?$allocator@VCOpinionTransientOffset@@@std@@@std@@@@QAEXAAVCDataOutputStream@@ABV?$list@VCOpinionTransientOffset@@V?$allocator@VCOpinionTransientOffset@@@std@@@std@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0047931E, 59 bytes, compiled for size.
// Identity: called by 0x004792CF; Ego_r.pdb and FableWin.pdb spell it so. The list size 0x00479359 is called out of line; each record goes through the
//   stream's virtual Write (slot 4). Was a free __fastcall function.
#define FABLE_RETAIL_CTCCREATUREOPINIONOFHERO
#define FABLE_RETAIL_CTCCREATUREOPINIONOFHERO_SERIALISE
#define FABLE_RETAIL_COPINIONTRANSIENTOFFSET_BINARY
#define FABLE_RETAIL_COPINIONTRANSIENTOFFSET_COPY
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_LIST_SIZE_DECL
#define FABLE_RETAIL_CDATAOUTPUTSTREAM
#define FABLE_RETAIL_CPERSISTTRAITS_BINARYOUT_CONSTREF
#include "stlport/fable_containers.h"
#include "engine/CDataOutputStream.h"
#include "engine/CPersistTraits.h"
#include "engine/CTCCreatureOpinionOfHero.h"   // COpinionTransientOffset
#pragma optimize("s", on)
template<> void CPersistTraits<std::list<COpinionTransientOffset> >::TransferBinaryOut(CDataOutputStream& os, const std::list<COpinionTransientOffset>& value)
{
    os.WriteSLONG(value.size());
    for (std::list<COpinionTransientOffset>::const_iterator it = value.begin(); it != value.end(); ++it)
        os.Write(&*it, sizeof(COpinionTransientOffset));
}
