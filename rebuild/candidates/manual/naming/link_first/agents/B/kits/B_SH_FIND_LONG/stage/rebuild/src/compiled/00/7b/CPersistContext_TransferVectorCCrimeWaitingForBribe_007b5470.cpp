// CPersistContext::TransferVector<CCrimeWaitingForBribe>(const char* name, std::vector<CCrimeWaitingForBribe>& value) -- persist one vector member: CRC-check the key, then by mode text load, text save, binary load, binary save or reset
// Leaf: ??$TransferVector@VCCrimeWaitingForBribe@@@CPersistContext@@QAEXPBDAAV?$vector@VCCrimeWaitingForBribe@@V?$allocator@VCCrimeWaitingForBribe@@@std@@@std@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x007B5470, 180 bytes incl. the 5-entry jump table, `ret 8`.
// Callees: CPersistContext::CheckCRC 0x00404500, vector::clear 0x007B4BB0, GFSerialiseVectorBinaryIn 0x007B5370, GFSerialiseVectorBinaryOut 0x007B3B80, TransferVectorLoadText 0x009BB110, TransferVectorSaveText 0x009BAC80.
// Name: Ego_r.pdb / FableWin.pdb; caller 0x007B3760 binds it. Form of the landed sibling 0x006C9EE0.
// B_SH_FIND_LONG (2026-12-22): the shared engine/CPersistContext.h body, instantiated on the element type. Bytes unchanged.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_STLPORT_HTTP
#define FABLE_RETAIL_STLP_VECTOR_CLEAR_OUTOFLINE
#define FABLE_RETAIL_CPERSISTCONTEXT
#define FABLE_RETAIL_CPERSISTCONTEXT_TRANSFERVECTOR_NAMED_BODY
#define FABLE_RETAIL_CDATAINPUTSTREAM
#define FABLE_RETAIL_CMEMORYDATAINPUTSTREAM
#define FABLE_RETAIL_CDATAOUTPUTSTREAM
#include "engine/fable_nscript_forward.h"
#include "engine/CPersistContext.h"
class CCrimeWaitingForBribe;   // engine/CCrimeWaitingForBribe.h if the element must be complete (size() in GetCount)
template void CPersistContext::TransferVector<CCrimeWaitingForBribe>(const char*, std::vector<CCrimeWaitingForBribe, std::allocator<CCrimeWaitingForBribe> >&);
