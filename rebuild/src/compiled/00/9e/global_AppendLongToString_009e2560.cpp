// CPersistTraitsSLONG::TransferOut(CPersistContext& context, CCharString& out, const long& value) -- text persist write of a long: appends the decimal text of `value` to `out` (the context argument is unused)
// Leaf: ?TransferOut@CPersistTraitsSLONG@@SIXAAVCPersistContext@@AAVCCharString@@ABJ@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009E2560, length 39 bytes (+9 int3 padding). Name: Ego_r.pdb + FableWin.pdb
//   ?TransferOut@CPersistTraitsSLONG@@SIXAAVCPersistContext@@AAVCCharString@@ABJ@Z (static `__fastcall`, engine/CPersistTraits.h
//   opt-in FABLE_RETAIL_CPERSISTTRAITS_TRANSFEROUT; FableWin.pdb 0x00B2BDD0, 0x30 before TransferIn 0x00B2BE00 = retail 0x009E2590).
//   Every landed caller binds this spelling (71 call sites, e.g. 0x00405A26: context in ecx, out in edx, the value pushed by
//   reference). The row was landed under the descriptive free-function name AppendLongToString (catalog label
//   CPersistContext::TransferOutLong).
// Callees: GFIntToCharString(long) @ 0x0099F830 (`__fastcall`, hidden CCharString result in ecx, value in edx),
// CCharString::operator+=(const CCharString&) @ 0x0099F0A0, CCharString::~CCharString @ 0x0099EAE0.
// Shape: `ret 4` = two register arguments plus the value reference on the stack; the CCharString temporary is homed in the
// dead argument slot (`lea ecx,[esp+8]`) once the reference has been read; speed-optimised TU (no pragma).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CPERSISTTRAITS_TRANSFEROUT
#include "fable_string.h"
#include "engine/CPersistContext.h"
#include "engine/CDataOutputStream.h"
#include "engine/CPersistTraits.h"

CCharString __fastcall GFIntToCharString(long value);                                  // 0x0099F830

void __fastcall CPersistTraitsSLONG::TransferOut(CPersistContext& context, CCharString& out, const long& value)
{
    out += GFIntToCharString(value);
}
