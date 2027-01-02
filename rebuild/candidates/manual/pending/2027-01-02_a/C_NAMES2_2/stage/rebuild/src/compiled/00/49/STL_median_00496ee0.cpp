// std::__median<CWideString, NGameComponentHelpers::CCaseInsensitiveStringCompare>(a, b, c, comp) -- STLport stl/_algo.c: the middle one of three wide strings, without regard to case
// Leaf: ??$__median@VCWideString@@VCCaseInsensitiveStringCompare@NGameComponentHelpers@@@std@@YIABVCWideString@@ABV1@00VCCaseInsensitiveStringCompare@NGameComponentHelpers@@@Z
// Flags: /O2 /Oy /W3 /Gr
// Retail: Fable.exe (TLC, VC7.1) @ 0x00496EE0, 175 bytes, fastcall, `ret 8`.
// Name: descriptive (no PDB has STLport); the template function in std, as 0x00496FD0 of the same sort. It was a plain function outside std before. Caller: __introsort_loop 0x00497740.
// Callees: CWideString::GetAsCharArray 0x0099AF10, _wcsicmp 0x00F3FB84; the comparator is expanded five times.
#define FABLE_RETAIL_STLP_INTROSORT_LOOP
#define FABLE_RETAIL_SOUND_ATMOS_MEDIAN_OUTOFLINE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#include "fable_string.h"
#include "engine/NGameComponentHelpers_CCaseInsensitiveStringCompare.h"

typedef NGameComponentHelpers::CCaseInsensitiveStringCompare TCompare;
inline bool TCompare::operator()(const CWideString& a, const CWideString& b) const { return _wcsicmp(a.GetAsCharArray(), b.GetAsCharArray()) < 0; }
template const CWideString& __fastcall std::__median(const CWideString&, const CWideString&, const CWideString&, TCompare);
