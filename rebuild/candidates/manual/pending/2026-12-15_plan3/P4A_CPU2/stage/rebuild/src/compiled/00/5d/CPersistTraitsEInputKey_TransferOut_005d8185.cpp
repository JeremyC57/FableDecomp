// CPersistTraits<unsigned long>::TransferOut(CPersistContext& context, CCharString& out, const unsigned long& value) -- text persist write of an unsigned long (an input-key enum's storage) through the long-to-text helper
// Leaf: ?TransferOut@?$CPersistTraits@K@@QAEXAAVCPersistContext@@AAVCCharString@@ABK@Z
// Naming (PLAN5 P4A_MIX16 / CPersistTraits<> unit): the PDB spelling (Ego_r.pdb / FableWin.pdb; the value by const reference, not a const
//   member; the callers bind it); the instance is CPersistTraits<unsigned long> (was ?TransferOut@?$CPersistTraits@W4EInputKey@@@@QBEXAAVCPersistContext@@AAVCCharString@@PBW4EInputKey@@@Z).
// Retail: Fable.exe (TLC, VC7.1) @ 0x005D8185, 30 bytes, `__fastcall`, `ret 0Ch`; size-optimised body (the ebp frame of the /Os unit that
//   also holds CPersistTraits<EInputKey>::TransferIn at 0x005D8167).
// Callee: CPersistTraitsSLONG::TransferOut @ 0x009E2560 (static `__fastcall`: context in ecx, output string in edx, &value on the stack).
// Shape: the value is copied as a long into the dead value-argument slot ([ebp+10h]) whose address goes to the helper.
// Home (PLAN5 CPersistTraits<> unit, S2_SUBDEF-4): retail's member is the generic header inline (engine/CPersistTraits.h
//   FABLE_RETAIL_CPERSISTTRAITS_TRANSFEROUT), whose pick-any copies TransferMap<long,unsigned long> 0x005D8978 and
//   CPersistContext_TransferableComponent<unsigned long>::TransferOut 0x0040F970 also emit; this row emits it through the size-mode
//   specialisation FABLE_RETAIL_CPERSISTTRAITS_ULONG_TRANSFEROUT_SIZE and an address-taking scaffolding helper (comdat_cmp IDENTICAL to
//   0x005D8978's copy). Was a row-local CPersistTraits template under SLONG_ONLY.
#pragma optimize("s", on)
#define FABLE_RETAIL_CDATAOUTPUTSTREAM
#define FABLE_RETAIL_CPERSISTTRAITS_TRANSFEROUT
#define FABLE_RETAIL_CPERSISTTRAITS_ULONG_TRANSFEROUT_SIZE
#include "engine/CDataOutputStream.h"
#include "engine/CPersistTraits.h"
#pragma optimize("s", on)

namespace {   // Fidelity: scaffolding, not retail (emits the inline specialization's pick-any COMDAT, as its callers' copies; never called; r16's form)
typedef void (CPersistTraits<unsigned long>::*TransferOutULongPtr)(CPersistContext&, CCharString&, const unsigned long&);
TransferOutULongPtr AddressOfTransferOutULong() { return &CPersistTraits<unsigned long>::TransferOut; }
}
