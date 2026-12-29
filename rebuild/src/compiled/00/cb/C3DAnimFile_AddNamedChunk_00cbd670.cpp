// CVectorMap<CCharString, CCountedPointer<CEntityScriptBindingBase>, CCompareString<..> >::Insert(const CCharString& key, const CCountedPointer<..>& value) -- append a (key, value) pair and mark the map unsorted
// Leaf: ?Insert@?$CVectorMap@VCCharString@@V?$CCountedPointer@VCEntityScriptBindingBase@@@@V?$CCompareString@V?$CCountedPointer@VCEntityScriptBindingBase@@@@@@@@QAEXABVCCharString@@ABV?$CCountedPointer@VCEntityScriptBindingBase@@@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00CBD670, 129 bytes, `ret 8`; no caller (CScriptBase::AddEntityScriptBinding 0x00CB8230 holds the same code expanded).
// Identity: FableWin.pdb and Ego_d.pdb have this member under exactly this name; the push_back 0x00CBD310 it calls is that of the map's vector, and +0x0D is Dirty.
// Callees: CCharString copy constructor 0x0099EC30, vector::push_back 0x00CBD310, operator delete 0x00BFE9BC, ~CCharString 0x0099EAE0.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CSYMBOLMAP
#define FABLE_RETAIL_CSYMBOLMAP_SLONGMAP
#define FABLE_RETAIL_CVECTORMAP_INSERT_KEYVALUE
#define FABLE_RETAIL_CVECTORMAP_INSERT_VALUE_TYPE
#define FABLE_RETAIL_STLP_VECTOR_PUSHBACK_OUTOFLINE        // 0x00CBD310
#include "stlport/fable_containers.h"
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CSymbolMap.h"
class CEntityScriptBindingBase;

typedef CCountedPointer<CEntityScriptBindingBase> TBinding;
template void CVectorMap<CCharString, TBinding, CCompareString<TBinding> >::Insert(const CCharString&, const TBinding&);
