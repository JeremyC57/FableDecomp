// CPersistTraits<unsigned long>::TransferIn(CPersistContext& context, CStringParser& parser, unsigned long& value) -- the generic text load for an
// unsigned long: read it through CPersistTraitsSLONG::TransferIn and store it
// Leaf: ?TransferIn@?$CPersistTraits@K@@QAEXAAVCPersistContext@@AAVCStringParser@@AAK@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x005D8167, 30 bytes, `ret 0Ch` (size-optimised TU; the empty traits `this` is unused; the long lives in the
//   dead parser argument slot).
// NF136 (2026-11-20, q5199 / q5220): was the free stand-in CPersistTraits_TransferIn(CPersistTraits*, int, CPersistContext*, CStringParser*,
//   EInputKey*) calling the free Persist_ReadValue declaration of 0x009E2590 (catalog CPersistTraits<EInputKey>::TransferIn, propagated).
//   Identity: its only landed caller 0x009E8C10 binds ?TransferIn@?$CPersistTraits@J@@QAEXAAVCPersistContext@@AAVCStringParser@@AAJ@Z here
//   (exe scan + reloc_bindings.tsv), the FableWin.pdb generic member of CPersistTraits<long>. Re-authored as the explicit instantiation of the
//   generic inline body of engine/CPersistTraits.h (the 0x009E9080 CPersistTraits<unsigned char> recipe); 0x009E2590 now binds the
//   Ego_r.pdb / FableWin.pdb ?TransferIn@CPersistTraitsSLONG@@SIXAAVCPersistContext@@AAVCStringParser@@AAJ@Z.
#pragma optimize("s",on)
#define FABLE_RETAIL_CDATAOUTPUTSTREAM
#include "engine/CPersistContext.h"
#include "engine/CDataOutputStream.h"
#include "engine/CPersistTraits.h"

// Pass 33 kit g57 (identity, evidence over the earlier caller binding): this address is the unsigned long instantiation, not the long one.
//   Retail places it at 0x005D8167 directly before CPersistTraits<unsigned long>::TransferOut 0x005D8185 (engine/CPersistTraits.h), in the
//   size-optimised input-key persist TU; FableWin.pdb has the same pair adjacent (?TransferIn@?$CPersistTraits@K@@... 0x0189B010, TransferOut<K>
//   0x0189B040) in the TU that first instantiates them (CActionInputControl / ETutorialCategory persistence). The long twin is the O2 copy
//   0x005CC6A0 (same statements), directly before CPersistTraits<long>::TransferOut 0x005CC6C0 (FableWin: TransferIn<J> 0x018986E0 near
//   TransferOut<J> 0x01898790). Retail has no identical-code folding (GOTCHAS nf380): its callers 0x00677F05 (the ControlledCount count of
//   Codex row 0x00677970) and 0x009E8DBC / 0x009E8DFF (CRGBColour channels, landed 0x009E8C10) use the unsigned long instantiation.
template void CPersistTraits<unsigned long>::TransferIn(CPersistContext& context, CStringParser& parser, unsigned long& value);
