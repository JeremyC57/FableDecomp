// std::CopyBackward_PairCharStringSymbolInfo_009e6410(PairCharStringSymbolInfo*, PairCharStringSymbolInfo*, PairCharStringSymbolInfo*, SRandomAccessIteratorTag, long*) -- SGI __copy_backward over pair<CCharString, CSymbolMap::CSymbolInfo>, returns the moved-back result
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009E6410, length 108 bytes.
// Callees: CCharString::operator= @ 0x0099EFB0 (three per element).
// SGI-STL `__copy_backward(first, last, result, random_access_iterator_tag, Distance*)`, /Gr TU (__fastcall: first in
// ecx, last in edx, result + the two tag arguments on the stack, `ret 0Ch`): `for (n = last - first; n > 0; --n)
// *--result = *--last;` with the signed count computed once; the moved-back result is returned.
// The manifest label is right: Ego_r.pdb CSymbolInfo (12 bytes) = { CCharString GroupName; CCharString EntryName;
// long Val }, so the 16-byte pair is key +0, GroupName +4, EntryName +8, Val +0xC (`sar 4`). The pair's implicit
// operator= calls the out-of-line CCharString::operator= three times and moves Val; the count lives in the dead
// `result` argument slot and the strength-reduced src+0xC/dst+0xC pointers address the nested CSymbolInfo.
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/009e6410 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ??$__copy_backward@PAU?$pair@VCCharString@@VCSymbolInfo@CSymbolMap@@@std@@PAU12@H@std@@YIPAU?$pair@VCCharString@@VCSymbolInfo@CSymbolMap@@@0@PAU10@00ABUrandom_access_iterator_tag@0@PAH@Z
// Flags: /O2 /Oy /W3 /Gr
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CSYMBOLMAP
#define FABLE_RETAIL_CSYMBOLMAP_SLONGMAP
#define FABLE_RETAIL_ANIMATION_EVENTS_LOAD_PASS29
#define FABLE_RETAIL_LAYERED_NAVIGATION_LINES_PASS32
#define FABLE_RETAIL_STRING_PAIR_ORDER_PASS33
#define FABLE_RETAIL_STLP_SORT_INTERNALS
#include "fable_string.h"
#include "engine/CSymbolMap.h"

typedef std::pair<CCharString, CSymbolMap::CSymbolInfo> Entry;
typedef CCompareString<CSymbolMap::CSymbolInfo> Compare;
template Entry* FABLE_FASTCALL std::__copy_backward<Entry*,Entry*,int>(Entry*,Entry*,Entry*,const std::random_access_iterator_tag&,int*);
