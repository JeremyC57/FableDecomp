// CPersistTraits<std::list<COpinionTransientOffset> >::TransferBinaryIn(CMemoryDataInputStream& stream, std::list<COpinionTransientOffset>& value) -- clear the list, read the count, then read and append each record
// Leaf: ?TransferBinaryIn@?$CPersistTraits@V?$list@VCOpinionTransientOffset@@V?$allocator@VCOpinionTransientOffset@@@std@@@std@@@@QAEXAAVCMemoryDataInputStream@@AAV?$list@VCOpinionTransientOffset@@V?$allocator@VCOpinionTransientOffset@@@std@@@std@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00479369, 143 bytes, compiled for size.
// Identity: called by 0x004792CF; Ego_r.pdb and FableWin.pdb spell it so. The read of the count is expanded; clear 0x00450855, the record's constructor
//   0x006815F0, its reader 0x004793F8 and push_back 0x00479449 are called.
#pragma optimize("y", off)
#define FABLE_RETAIL_CTCCREATUREOPINIONOFHERO
#define FABLE_RETAIL_CTCCREATUREOPINIONOFHERO_SERIALISE
#define FABLE_RETAIL_COPINIONTRANSIENTOFFSET_BINARY
#define FABLE_RETAIL_COPINIONTRANSIENTOFFSET_COPY
#define FABLE_RETAIL_COPINIONTRANSIENTOFFSET_CTOR_DECL
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_LIST_CLEAR_OUTOFLINE
#define FABLE_RETAIL_STLP_LIST_PUSHBACK_DECL_PASS26
#define FABLE_RETAIL_CDATAINPUTSTREAM
#define FABLE_RETAIL_CDATAOUTPUTSTREAM
#define FABLE_RETAIL_CMEMORYDATAINPUTSTREAM
#include "stlport/fable_containers.h"
#include <string.h>
#include "engine/CMemoryDataInputStream.h"
#include "engine/CDataOutputStream.h"
#include "engine/CPersistTraits.h"
#include "engine/CTCCreatureOpinionOfHero.h"   // COpinionTransientOffset
#pragma optimize("s", on)
template<> void CPersistTraits<std::list<COpinionTransientOffset> >::TransferBinaryIn(CMemoryDataInputStream& stream, std::list<COpinionTransientOffset>& value)
{
    value.clear();
    for (long i = stream.ReadSLONG(); i > 0; --i) {
        COpinionTransientOffset offset;
        offset.TransferBinaryIn(stream);
        value.push_back(offset);
    }
}
