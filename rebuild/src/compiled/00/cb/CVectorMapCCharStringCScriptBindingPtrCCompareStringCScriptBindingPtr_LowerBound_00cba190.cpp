// CVectorMap<CCharString, CCountedPointer<CEntityScriptBindingBase>, CCompareString<..> >::LowerBound(key) -- the first entry whose name does not sort before the key
// Leaf: ?LowerBound@?$CVectorMap@VCCharString@@V?$CCountedPointer@VCEntityScriptBindingBase@@@@V?$CCompareString@V?$CCountedPointer@VCEntityScriptBindingBase@@@@@@@@QAEPAU?$pair@VCCharString@@V?$CCountedPointer@VCEntityScriptBindingBase@@@@@std@@ABVCCharString@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00CBA190, 96 bytes, `ret 4`. The const overload is 0x00CBA1F0.
// Map: CScriptBase::EntityScriptBindings, CVectorMap<CCharString, CCountedPointer<CEntityScriptBindingBase>, CCompareString<..> > (Ego_r.pdb), 12-byte entries.
// Name: FableWin.pdb. Callee: CCharString::FastCompare 0x009E6530.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CSYMBOLMAP
#define FABLE_RETAIL_CSYMBOLMAP_SLONGMAP
#define FABLE_RETAIL_ANIMATION_EVENTS_LOAD_PASS29
#define FABLE_RETAIL_LAYERED_NAVIGATION_LINES_PASS32
#define FABLE_RETAIL_CVECTORMAP_LOWERBOUND_COUNT_FIRST
#include "stlport/fable_containers.h"
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CSymbolMap.h"
class CEntityScriptBindingBase;

typedef CCountedPointer<CEntityScriptBindingBase> TBinding;
typedef CVectorMap<CCharString, TBinding, CCompareString<TBinding> > TMap;
template TMap::iterator TMap::LowerBound(const CCharString&);
