// std::__median(const std::pair<CCharString, CScriptInfo >& a, const std::pair<CCharString, CScriptInfo >& b, const std::pair<CCharString, CScriptInfo >& c, CKeyPairCompareLess<CCharString, CScriptInfo > comp) -- STLport median-of-three (introsort pivot choice) over the CScriptInfoManager script-info entries
// Leaf: ??$__median@U?$pair@VCCharString@@VCScriptInfo@@@std@@V?$CKeyPairCompareLess@VCCharString@@VCScriptInfo@@@@@std@@YIABU?$pair@VCCharString@@VCScriptInfo@@@0@ABU10@00V?$CKeyPairCompareLess@VCCharString@@VCScriptInfo@@@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00CB66E0, 194 bytes (+int3 pad to 208), `__fastcall` `ret 8` (a in ecx, b in edx;
//   c and the empty comparator slot on the stack); returns the chosen reference in eax.
// Callee: CBasicString<char>::operator< 0x00429950 (the string-data compare behind the inline CCharString::operator<).
// Identity (proven): _Tp = std::pair<CCharString, CScriptInfo >, _Compare = CKeyPairCompareLess<CCharString, CScriptInfo >. Its only caller 0x00CB7310 (__introsort_loop: 24-byte elements, `lea edx,[edi-18h]`) is reached from sort 0x00CB7780, which CScriptInfoManager::Init 0x00CB5D80 calls on this+4 = Scripts, Ego_r CVectorMap<CCharString, CScriptInfo, CKeyPairCompareLess<CCharString, CScriptInfo> > (pair = 4 + 20 bytes).
//   Family H002 (7 byte-identical bodies; retail has no identical-code folding, so each address is exactly one instantiation);
//   the manifest label "_Med3<pair<CCharString,CCharString>*, CKeyPairCompareLess<...> >" is a propagated Dinkumware spelling.
// Shape: STLport 4.6 _algo.c __median verbatim (nested if/else returning a, b or c); CKeyPairCompareLess::operator() and
//   CCharString::operator< inline (equal data -> false, null left -> true, null right -> false, else the data compare).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCHARSTRING_LESS_INLINE
#define FABLE_RETAIL_CBASICSTRING_LESS_BODY
#define FABLE_RETAIL_STLP_INTROSORT_LOOP
#define FABLE_RETAIL_SOUND_ATMOS_MEDIAN_OUTOFLINE
#include "engine/CVectorMap.h"
#include "engine/CScriptInfo.h"

typedef std::pair<CCharString, CScriptInfo> CScriptInfoEntry;
template const CScriptInfoEntry& __fastcall std::__median(const CScriptInfoEntry&, const CScriptInfoEntry&, const CScriptInfoEntry&, CKeyPairCompareLess<CCharString, CScriptInfo>);
