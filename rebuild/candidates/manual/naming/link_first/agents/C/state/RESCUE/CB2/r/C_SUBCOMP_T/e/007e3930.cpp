// CPersistTraits<CDefString>::TransferOut(CPersistContext*, CCharString*, const CDefString*) -- append the def string's text to the text save, quoted
// Leaf: ?TransferOut@?$CPersistTraits@VCDefString@@@@QAEXAAVCPersistContext@@AAVCCharString@@ABVCDefString@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x007E3930, 149 bytes (+ int3 padding), `ret 0Ch` (__fastcall, the empty traits `this` is unused).
// Callees: CDefStringTable::GetString(long) @ 0x009D49B0 on GDefStringTable 0x013CA828 (hidden CCharString result),
//   CCharString::CCharString(const char*, long) @ 0x0099EBF0, operator+(const CCharString&, const char*) @ 0x0099F600,
//   operator+(const CCharString&, const CCharString&) @ 0x0099F570 (both __fastcall, hidden result in ecx),
//   CCharString::operator+=(const CCharString&) @ 0x0099F0A0, ~CCharString @ 0x0099EAE0. Strings: "\"" 0x0122DF24,
//   "" 0x0122D70E.
// Shape: the text is looked up first and destroyed last, then `out += CCharString("") + "\"" + text + "\"";` (right-to-left evaluation, four
//   temporaries destroyed in reverse order), as the CWideString twin 0x0040E840.
// Form: as the landed 0x007E3820 (TransferIn of the same traits class): an inline specialization on the shared headers, emitted by the explicit instantiation.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCHARSTRING_CONCAT_STRING
#define FABLE_RETAIL_CPARSEDITEM
#define FABLE_RETAIL_CSTRINGPARSER
#define FABLE_RETAIL_CPERSISTCONTEXT
#define FABLE_RETAIL_CPERSISTTRAITS
#define FABLE_RETAIL_CDATAOUTPUTSTREAM
#define FABLE_RETAIL_CDEFSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CPERSISTTRAITS_TRANSFEROUT
#include "fable_string.h"
#include "engine/CDataOutputStream.h"
#include "engine/CDefString.h"
#include "engine/CPersistTraits.h"
template <> inline void CPersistTraits<CDefString>::TransferOut(CPersistContext& context, CCharString& out, const CDefString& value)
{
    CCharString text = value.GetString();
    out += CCharString("") + "\"" + text + "\"";
}
template void CPersistTraits<CDefString>::TransferOut(CPersistContext&, CCharString&, const CDefString&);
