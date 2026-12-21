// CPersistTraits<long>::TransferOut(CPersistContext&, CCharString&, const long*) -- text persist write of a 4-byte value: copy it and hand it to the long-to-text helper
// Leaf: ?TransferOut@?$CPersistTraits@J@@QAEXAAVCPersistContext@@AAVCCharString@@ABJ@Z
// Name fix (PB1, kit PB1_MAPRESP_1): self respelt from ?TransferOut@?$CPersistTraits@J@@QBEXAAVCPersistContext@@AAVCCharString@@PBJ@Z to
//   the Ego_r.pdb / FableWin.pdb spelling ?TransferOut@?$CPersistTraits@J@@QAEXAAVCPersistContext@@AAVCCharString@@ABJ@Z (symbol map P1/P2)
//   that the landed caller 0x005D8978 already binds (non-const, value by const reference; same code). The landed 0x0040E910 object emits the
//   same instance as a pick-any copy, so the specialization is inline and emitted here through an address-of helper (rule-3 inline +
//   address-of home); comdat_cmp IDENTICAL to 0x0040E910's copy.
// Retail: Fable.exe (TLC, VC7.1) @ 0x005CC6C0, 31 bytes, `__fastcall`, `ret 0Ch`.
// Callee: TransferOutLong @ 0x009E2560 (`__fastcall`: context in ecx, output string in edx, &value on the stack;
//   it formats the value with GFIntToCharString and assigns it to the output string).
// Shape: the traits object (`this`) is never read. The value is copied into a local that VC7.1 homes in the dead
// value-argument slot (`mov [esp+0Ch],ecx ; lea edx,[esp+0Ch]`), then context/string are loaded into ecx/edx.
// The only caller (0x005D8C44, a map text writer) passes a traits object built in a dead argument slot and the
// context's PStringToSaveTo (+0x20), the same pattern as its sibling TransferIn 0x005CC6A0.
class CPersistContext;
class CCharString;
// Naming (DEF76): 0x009E2560 ?TransferOut@CPersistTraitsSLONG@@SIXAAVCPersistContext@@AAVCCharString@@ABJ@Z (Ego_r.pdb + FableWin.pdb; static __fastcall: context ecx, out edx,
//   the value pushed by reference). Was the free stand-in `TransferOutLong`; bytes unchanged.
#define FABLE_RETAIL_CPERSISTTRAITS_SLONG_ONLY
#define FABLE_RETAIL_CPERSISTTRAITS_TRANSFEROUT
#include "engine/CPersistTraits.h"

template <class T> struct CPersistTraits {
    T DefaultVal;
    void TransferOut(CPersistContext& context, CCharString& out, const T& value);
};

template <> inline void CPersistTraits<long>::TransferOut(CPersistContext& context, CCharString& out, const long& value)
{
    long copy = value;
    CPersistTraitsSLONG::TransferOut(context, out, copy);
}

namespace {
// Fidelity: scaffolding, not retail: takes the address of the inline CPersistTraits<long>::TransferOut so this object emits it out of
// line as a pick-any COMDAT, as the landed 0x0040E910 copy is (retail 0x005CC6C0 is that out-of-line copy). Internal; never called.
void (CPersistTraits<long>::* ReferenceTransferOut())(CPersistContext&, CCharString&, const long&)
{
    return &CPersistTraits<long>::TransferOut;
}
}