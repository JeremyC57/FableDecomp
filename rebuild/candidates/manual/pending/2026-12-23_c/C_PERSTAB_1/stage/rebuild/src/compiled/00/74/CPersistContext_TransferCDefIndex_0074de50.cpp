// CPersistContext::TransferVector<CDefIndex>(const char* name, std::vector<CDefIndex>& value) -- persist one vector member ("CreatureFamilies"): CRC-check the key, then by mode text load / text save / binary load / binary save / reset to empty
// Leaf: ??$TransferVector@VCDefIndex@@@CPersistContext@@QAEXPBDAAV?$vector@VCDefIndex@@V?$allocator@VCDefIndex@@@std@@@std@@@Z
// Name: Ego_r.pdb (0x00503804) + FableWin.pdb (0x01BF733B) ??$TransferVector@VCDefIndex@@@CPersistContext@@...; the only TransferVector<CDefIndex> in
//   either set, and the binder CTCCreatureGenerator::OnSerialise 0x0074B900 passes its CArray<CDefIndex> (a std::vector<CDefIndex>) here.
// Retail: Fable.exe (TLC, VC7.1) @ 0x0074DE50 (the switch table follows the code), `ret 8`. Called from CTCCreatureGenerator serialise (0x0074B900) with the key "CreatureFamilies".
// Callees: CPersistContext::CheckCRC 0x00404500, CPersistContext::TransferVectorLoadText 0x009BB110 and TransferVectorSaveText
//   0x009BAC80 (both take the CPersistContext_TransferableVector<T> wrapper, vtable 0x01268AF0), GFSerialiseVectorBinaryIn<T>
//   0x004E89F7 and GFSerialiseVectorBinaryOut<T> 0x004E89C5 (both `__fastcall` stream, vector), and for the reset mode
//   `value.clear()`, emitted out of line in this module (0x0074D5D0).
// Shape: the persist mode (CPersistContext +0x18: 0 text load, 1 text save, 2 binary load, 3 binary save, 4 reset) is a
//   closed enum, so the switch ends in `default: __assume(0)` and VC7.1 emits the bare `jmp [eax*4+table]` with no range
//   check; VC7.1 lays the case bodies out in source order, and retail has them 4,3,2,1,0, so the source lists them in that
//   order. The 8-byte frame is the {vtable, vector*} wrapper shared by the two text arms; the key stays in edi from the
//   CheckCRC push. CPersistContext layout from Ego_r.pdb (0x2C bytes): UseDefaults +0x14, Mode +0x18, PLoadStream +0x24,
//   PSaveStream +0x28. The element type comes from the PDB member that owns the key where one exists.
#define FABLE_RETAIL_CPERSISTCONTEXT
#define FABLE_RETAIL_CPERSISTCONTEXT_TRANSFERVECTOR_NAMED_BODY
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#include "engine/CDefIndex.h"
#include "engine/CPersistContext.h"

template <> void std::vector<CDefIndex, std::allocator<CDefIndex> >::clear();   // 0x0074D5D0: out of line in this module (declared, not defined)
template void CPersistContext::TransferVector<CDefIndex>(const char* name, std::vector<CDefIndex>& value);
