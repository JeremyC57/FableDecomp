// CPersistContext::TransferVector<unsigned __int64>(const char* name, std::vector<unsigned __int64>& value) -- check the key, then load or save the vector as text or binary, or clear it
// Leaf: ??$TransferVector@_K@CPersistContext@@QAEXPBDAAV?$vector@_KV?$allocator@_K@std@@@std@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x006192F0, 180 bytes, thiscall `ret 8`; the switch table follows the code.
// Identity: in the PDB name sets (Ego_r.pdb, FableWin.pdb); CTCInventoryMap::OnSerialise 0x00606300 calls it with this spelling for the key "ActiveTeleportUID".
//   Every callee of the vector is an unsigned __int64 instance, and the text arms build CPersistContext_TransferableVector<unsigned __int64> (vtable 0x0125718C).
// Callees: CheckCRC 0x00404500, clear 0x00616C30, GFSerialiseVectorBinaryOut 0x00612D30, GFSerialiseVectorBinaryIn 0x00619130, TransferVectorSaveText
//   0x009BAC80, TransferVectorLoadText 0x009BB110.
// Body: engine/CPersistContext.h's shared TransferVector body opt-in, explicitly instantiated; clear is out of line in this TU.
// Naming (GEN5, 2026-12-21, hand kit 1): the self was the stand-in ??$Transfer@UCTeleportUIDRecord@@@CPersistContext@@QAEXPBDAAU?$vector@UCTeleportUIDRecord@@@@@Z.
#define FABLE_RETAIL_STLP_VECTOR_CLEAR_OUTOFLINE
#define FABLE_RETAIL_CPERSISTCONTEXT
#define FABLE_RETAIL_CPERSISTCONTEXT_TRANSFERVECTOR_NAMED_BODY
#include "engine/CPersistContext.h"

template void CPersistContext::TransferVector<unsigned __int64>(const char* name, std::vector<unsigned __int64>& value);
