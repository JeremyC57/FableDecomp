// std::__unguarded_linear_insert(CWideString*, CWideString, NGameComponentHelpers::CCaseInsensitiveStringCompare) -- STLport insertion step over wide strings ordered case-insensitively: shift larger elements up until the slot for val is found
// Leaf: ??$__unguarded_linear_insert@PAVCWideString@@V1@VCCaseInsensitiveStringCompare@NGameComponentHelpers@@@std@@YIXPAVCWideString@@V1@VCCaseInsensitiveStringCompare@NGameComponentHelpers@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00496FD0. Callees: 0x0099AF10 CWideString::GetAsCharArray(), 0x00F3FB84 _wcsicmp (CRT), 0x0099B7D0 CWideString::operator=, 0x0099B510 ~CWideString.
// Form: as row 0x00623E90 (the same template function), the types as in row 0x00497350, shared headers.
#define FABLE_RETAIL_STLP_SORT_INTERNALS
#define FABLE_RETAIL_STLP_UNGUARDED_LINEAR_INSERT_BODY
#define FABLE_RETAIL_CTESTQUEST_NAMECOMPARE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#include "fable_string.h"
#include "stlport/fable_containers.h"
namespace NGameComponentHelpers {
class CCaseInsensitiveStringCompare { public:
    char m_tag;
    bool operator()(const CWideString& a, const CWideString& b) const { return _wcsicmp(a.GetAsCharArray(), b.GetAsCharArray()) < 0; }
};
}
template void __fastcall std::__unguarded_linear_insert<CWideString *, CWideString, NGameComponentHelpers::CCaseInsensitiveStringCompare>(CWideString *, CWideString, NGameComponentHelpers::CCaseInsensitiveStringCompare);
