// CVectorMap<CCharString, CCountedPointer<CEntityScriptBindingBase> >::LowerBound(const key&) -- binary search of the sorted 12-byte entries
// Leaf: ?LowerBound@?$CVectorMap@VCCharString@@V?$CCountedPointer@VCEntityScriptBindingBase@@@@V?$CCompareString@V?$CCountedPointer@VCEntityScriptBindingBase@@@@@@@@QAEPAU?$pair@VCCharString@@V?$CCountedPointer@VCEntityScriptBindingBase@@@@@std@@ABVCCharString@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00CBA190, thiscall `ret 4`; the iterator is a plain pointer in eax.
// Identity: CScriptBase::EntityScriptBindings (Ego_r.pdb); the non-const one: called by CScriptBase::OnScriptedEntityActivated 0x00CB8960 and the non-const Find 0x00CBAF20. FableWin.pdb holds both overloads.
// Model: the shared engine/CVectorMap.h and one explicit instantiation of the member (form of landed 0x00A747B0).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CSYMBOLMAP
#define FABLE_RETAIL_CSYMBOLMAP_SLONGMAP
#define FABLE_RETAIL_CSYMBOLMAP_FINDSYMBOL
#define FABLE_RETAIL_ANIMATION_EVENTS_LOAD_PASS29
#define FABLE_RETAIL_LAYERED_NAVIGATION_LINES_PASS32
#define FABLE_RETAIL_SYMBOL_MAP_CONST_COMPARE_PASS33
#define FABLE_RETAIL_CVECTORMAP_LOWERBOUND_COUNT_FIRST
#include "fable_string.h"
#include "engine/CSymbolMap.h"
#include "engine/CCountedPointer.h"
class CEntityScriptBindingBase;
template std::pair<CCharString, CCountedPointer<CEntityScriptBindingBase> >* CVectorMap<CCharString, CCountedPointer<CEntityScriptBindingBase>, CCompareString<CCountedPointer<CEntityScriptBindingBase> > >::LowerBound(CCharString const&);
