// CVectorMap<CCharString, CCountedPointer<CEntityScriptBindingBase>, CCompareString<..> >::Update() -- sorts the entries if Dirty is set, and clears it
// Leaf: ?Update@?$CVectorMap@VCCharString@@V?$CCountedPointer@VCEntityScriptBindingBase@@@@V?$CCompareString@V?$CCountedPointer@VCEntityScriptBindingBase@@@@@@@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00CBE030.
// Map: CScriptBase::EntityScriptBindings, CVectorMap<CCharString, CCountedPointer<CEntityScriptBindingBase>, CCompareString<..> > (Ego_r.pdb), 12-byte entries.
// Callee: the std::sort 0x00CBDF70 of these entries, which fixes the type.
// Name: FableWin.pdb and Ego_d.pdb have this member. Fable.exe holds no reference to it.
#define FABLE_RETAIL_STLP_SORT_FASTCALL
#define FABLE_RETAIL_CVECTORMAP_SORT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CSYMBOLMAP
#define FABLE_RETAIL_CSYMBOLMAP_SLONGMAP
#include "stlport/fable_containers.h"
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CSymbolMap.h"
class CEntityScriptBindingBase;

typedef CCountedPointer<CEntityScriptBindingBase> TBinding;
typedef CVectorMap<CCharString, TBinding, CCompareString<TBinding> > TMap;
template void TMap::Update();
