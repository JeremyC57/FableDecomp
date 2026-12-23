// CVectorMap<CCharString, CCountedPointer<CEntityScriptBindingBase> >::LowerBound(const key&) const -- binary search of the sorted 12-byte entries
// Leaf: ?LowerBound@?$CVectorMap@VCCharString@@V?$CCountedPointer@VCEntityScriptBindingBase@@@@V?$CCompareString@V?$CCountedPointer@VCEntityScriptBindingBase@@@@@@@@QBEPBU?$pair@VCCharString@@V?$CCountedPointer@VCEntityScriptBindingBase@@@@@std@@ABVCCharString@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00CBA1F0, thiscall `ret 4`; the iterator is a plain pointer in eax.
// Identity: the const overload of the same map type: called by FindScriptBinding 0x00CB7D60 (const) and the const Find 0x00CBAF50. FableWin.pdb and Ego_r.pdb hold it.
// Model: the shared engine/CVectorMap.h and one explicit instantiation of the member (form of landed 0x009E6910).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CSYMBOLMAP
#define FABLE_RETAIL_CSYMBOLMAP_SLONGMAP
#define FABLE_RETAIL_CSYMBOLMAP_FINDSYMBOL
#define FABLE_RETAIL_ANIMATION_EVENTS_LOAD_PASS29
#define FABLE_RETAIL_LAYERED_NAVIGATION_LINES_PASS32
#define FABLE_RETAIL_SYMBOL_MAP_CONST_COMPARE_PASS33
#define FABLE_RETAIL_CVECTORMAP_CONST_LOWERBOUND_COUNT_FIRST
#include "fable_string.h"
#include "engine/CSymbolMap.h"
#include "engine/CCountedPointer.h"
class CEntityScriptBindingBase;
template std::pair<CCharString, CCountedPointer<CEntityScriptBindingBase> > const* CVectorMap<CCharString, CCountedPointer<CEntityScriptBindingBase>, CCompareString<CCountedPointer<CEntityScriptBindingBase> > >::LowerBound(CCharString const&) const;
