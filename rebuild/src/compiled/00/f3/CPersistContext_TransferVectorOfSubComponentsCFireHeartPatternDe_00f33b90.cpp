// CPersistContext::TransferVectorOfSubComponents<CFireHeartPatternDef>(const char* name, std::vector<CFireHeartPatternDef>& value) -- persist a vector of 0x34-byte CFireHeartPatternDef sub-component defs: CRC-check the key, then by mode text load (through the transferable-vector wrapper) / binary load (count, resize, each element's Transfer) / binary save (count, each element) / per-element pass
// Leaf: ??$TransferVectorOfSubComponents@VCFireHeartPatternDef@@@CPersistContext@@QAEXPBDAAV?$vector@VCFireHeartPatternDef@@V?$allocator@VCFireHeartPatternDef@@@std@@@std@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00F33B90, 364 bytes incl. the 5-entry switch table that follows the code
// (entry 1 is 0: no text-save arm), `ret 8`. PDB: ??$TransferVectorOfSubComponents@VCFireHeartPatternDef@@@CPersistContext@@QAEXPBDAAV?$vector@...
// Called once, from 0x00F32066, with the key "FHPatterns" (0x012FD394) and the owner's vector at +0xC2C. The manifest label
// `CPersistContext::Transfer<signed_char>` is propagated.
// Callees: CPersistContext::CheckCRC 0x00404500, CPersistContext::TransferVectorOfSubComponentsLoadText 0x009BC120 (takes the
// {vtable 0x01301C40, vector*} CPersistContext_TransferableVectorOfSubComponents<CFireHeartPatternDef> wrapper), CDataOutputStream::WriteSLONG
// 0x00993EB0, CMemoryDataInputStream::ReadWithSrcChunkOverflow 0x00993CA0, vector<CFireHeartPatternDef>::resize(n) 0x00F33D90 (one argument,
// out of line -- no default-constructed temporary in this TU), the element's virtual Transfer(CPersistContext&) (slot 18, +0x48).
// Element size 0x34 (0x4EC4EC4F / sar 4 in the count division); Ego_r.pdb gives 60: retail STLport vectors are 12 bytes, not 16.
// HEAD shape: the landed CPersistContext::Transfer<CCreatureEntry> (0x00F274D0) closed-enum switch (`default: __assume(0)`, cases in
// source order 4,3,2,0) with the inline ReadLong; only the binary-load resize differs (the one-argument resize).
// Shape (wfr3 C09, 2026-12-02): the shared engine/CPersistContext.h named body (FABLE_RETAIL_CPERSISTCONTEXT_TRANSFERVECTOROFSUBCOMPONENTS_NAMED,
//   the landed 0x00F334E0 form) instantiated for CFireHeartPatternDef (engine/CFireHeartPatternDef.h) over the STLport std::vector, with the one-argument resize
//   declared only (FABLE_RETAIL_STLP_VECTOR_RESIZE_ONE_DECL: retail calls it out of line). Replaces the row-local CPersistContext / stream /
//   element / global `vector` models (T3 stand-in lines for the resize target).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CPERSISTCONTEXT
#define FABLE_RETAIL_CDATAINPUTSTREAM
#define FABLE_RETAIL_CMEMORYDATAINPUTSTREAM
#define FABLE_RETAIL_CDATAOUTPUTSTREAM
#define FABLE_RETAIL_CPERSISTCONTEXT_TRANSFERVECTOROFSUBCOMPONENTS_NAMED
#define FABLE_RETAIL_CPERSISTCONTEXT_TRANSFERABLEVECTOROFSUBCOMPONENTSGENERICTYPE_NOVTABLE
#define FABLE_RETAIL_STLP_VECTOR_RESIZE_ONE_DECL
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CFireHeartPatternDef.h"
#include "engine/CPersistContext.h"

template <> void CPersistContext_TransferableVectorOfSubComponents<CFireHeartPatternDef>::Resize(long size);
template void CPersistContext::TransferVectorOfSubComponents<CFireHeartPatternDef>(const char* name, std::vector<CFireHeartPatternDef>& value);
