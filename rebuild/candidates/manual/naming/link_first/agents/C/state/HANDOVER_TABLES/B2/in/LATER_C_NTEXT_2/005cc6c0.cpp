// CPersistTraits<long>::TransferOut(CPersistContext& context, CCharString& out, const long& value) -- writes the value as text
// Leaf: ?TransferOut@?$CPersistTraits@J@@QAEXAAVCPersistContext@@AAVCCharString@@ABJ@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x005CC6C0, 31 bytes, `ret 0Ch`. Caller: 0x005D8C44. Callee: CPersistTraitsSLONG::TransferOut 0x009E2560.
// Shape: the value goes through a copy that lies in the argument slot.
#define FABLE_RETAIL_CDATAOUTPUTSTREAM
#define FABLE_RETAIL_CPERSISTTRAITS_TRANSFEROUT
#include "engine/CDataOutputStream.h"
#include "engine/CPersistTraits.h"
template void CPersistTraits<long>::TransferOut(CPersistContext&, CCharString&, const long&);
