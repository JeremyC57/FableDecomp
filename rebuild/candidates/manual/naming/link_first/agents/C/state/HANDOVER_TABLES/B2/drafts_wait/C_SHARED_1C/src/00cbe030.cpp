// CVectorMap<CCharString, CCountedPointer<CEntityScriptBindingBase> >::Update() -- sorts the pairs by key if something was put in since the last time (Dirty)
// Leaf: ?Update@?$CVectorMap@VCCharString@@V?$CCountedPointer@VCEntityScriptBindingBase@@@@V?$CCompareString@V?$CCountedPointer@VCEntityScriptBindingBase@@@@@@@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00CBE030, 32 bytes, thiscall.
// Name: FableWin.pdb and Ego_d.pdb. Its one callee is std::sort of these pairs 0x00CBDF70, whose landed name has key and value.
// Callees: sort 0x00CBDF70.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CSYMBOLMAP
#define FABLE_RETAIL_CSYMBOLMAP_SLONGMAP
#define FABLE_RETAIL_STLP_SORT_FASTCALL
#define FABLE_RETAIL_CVECTORMAP_SORT
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CSymbolMap.h"
#include "engine/CVectorMap.h"
class CEntityScriptBindingBase;
template void CVectorMap<CCharString, CCountedPointer<CEntityScriptBindingBase>, CCompareString<CCountedPointer<CEntityScriptBindingBase> > >::Update();
