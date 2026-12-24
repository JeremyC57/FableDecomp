// std::__median(const pair<CCharString, CTCBase::CRegisteredTCInfo>& a, const pair<CCharString, CTCBase::CRegisteredTCInfo>& b, const pair<CCharString, CTCBase::CRegisteredTCInfo>& c, CKeyPairCompareLess<CCharString, CTCBase::CRegisteredTCInfo> comp) -- SGI median-of-three for the introsort pivot of a string-pair array ordered by the first string (inline CCharString::operator<)
// Leaf: ??$__median@U?$pair@VCCharString@@VCRegisteredTCInfo@CTCBase@@@std@@V?$CKeyPairCompareLess@VCCharString@@VCRegisteredTCInfo@CTCBase@@@@@std@@YIABU?$pair@VCCharString@@VCRegisteredTCInfo@CTCBase@@@0@ABU10@00V?$CKeyPairCompareLess@VCCharString@@VCRegisteredTCInfo@CTCBase@@@@@Z
// Flags: /Oa
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004DFC42, 168 bytes, `ret 8` (__fastcall: a in ecx, b in edx, c and the
// empty comparator's slot on the stack -- the SGI/STLport algorithm TUs are /Gr); the chosen element's address in eax.
// Callee: CBasicString<char>::operator< @ 0x00429950 (the string-data compare behind the inline CCharString::operator<;
// the landed 0x00AF3000 model). Single caller 0x004E827B (the introsort loop).
// Shape: STLport `if (comp(a, b)) { if (comp(b, c)) return b; else if (comp(a, c)) return c; else return a; } else if
// (comp(a, c)) return a; else if (comp(b, c)) return c; else return b;` with CKeyPairCompareLess comparing `.first`
// only; a and b are spilled to the ebp frame for the returns. /Oa (assume no aliasing): the a/b/c string-data pointers
// are loaded once and stay in edi/esi/ebx across the data-compare calls (the same body as 0x00A70020 of chunk 356).
// TU pragmas: this 0x4DFxxx TU keeps the frame pointer and is size-optimised (`push ebp ; mov ebp,esp ; push ecx ; push
// ecx`, the shared `jmp` to one `leave` epilogue): `#pragma optimize("y", off)` + `#pragma optimize("s", on)`; under
// "s" VC7.1 calls the comparator and CCharString::operator< out of line unless they are __forceinline.
// Label: catalogued as Dinkumware `_Med3<pair<CCharString,CCharString>*, CKeyPairCompareLess<CCharString,CCharString> >`;
// the body returns a reference and never swaps, i.e. SGI's `__median`.
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCBASE_REGISTRY
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCHARSTRING_LESS_INLINE
#define FABLE_RETAIL_CCHARSTRING_FORCEINLINE_LESS
#define FABLE_RETAIL_CKEYPAIRCOMPARELESS_FORCEINLINE
#define FABLE_RETAIL_STLP_INTROSORT_LOOP
#define FABLE_RETAIL_SOUND_ATMOS_MEDIAN_OUTOFLINE
#pragma optimize("y", off)
#pragma optimize("s", on)
#include "engine/CTCBase.h"

typedef std::pair<CCharString, CTCBase::CRegisteredTCInfo> CRegisteredTCPair;
typedef CKeyPairCompareLess<CCharString, CTCBase::CRegisteredTCInfo> CRegisteredTCPairLess;

template const CRegisteredTCPair& __fastcall std::__median(const CRegisteredTCPair&, const CRegisteredTCPair&, const CRegisteredTCPair&, CRegisteredTCPairLess);
