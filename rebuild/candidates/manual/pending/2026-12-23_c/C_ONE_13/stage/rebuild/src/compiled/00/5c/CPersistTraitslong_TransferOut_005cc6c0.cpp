// Leaf: ?TransferOut@?$CPersistTraits@J@@QAEXAAVCPersistContext@@AAVCCharString@@ABJ@Z
// CPersistTraits<long>::TransferOut(CPersistContext&, CCharString&, const long&) -- text persist write of a 4-byte value: copy it and hand it to the long-to-text helper
// Retail: Fable.exe (TLC, VC7.1) @ 0x005CC6C0, 31 bytes, `__fastcall`, `ret 0Ch`.
// Callee: CPersistTraitsSLONG::TransferOut @ 0x009E2560 (`__fastcall`: context in ecx, output string in edx, &value on the stack;
//   it formats the value with GFIntToCharString and assigns it to the output string).
// Shape: the traits object (`this`) is never read. The value is copied into a local that VC7.1 homes in the dead
// value-argument slot (`mov [esp+0Ch],ecx ; lea edx,[esp+0Ch]`), then context/string are loaded into ecx/edx.
// The only caller (0x005D8C44, a map text writer) passes a traits object built in a dead argument slot and the
// context's PStringToSaveTo (+0x20), the same pattern as its sibling TransferIn 0x005CC6A0.
// Body: the generic template of engine/CPersistTraits.h, instantiated for long.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDATAOUTPUTSTREAM
#define FABLE_RETAIL_CPERSISTTRAITS_TRANSFEROUT
#include <string.h>
#include "fable_string.h"
#include "engine/CDataOutputStream.h"
#include "engine/CPersistTraits.h"
template void CPersistTraits<long>::TransferOut(CPersistContext& context, CCharString& out, const long& value);
