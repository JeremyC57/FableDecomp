// std::sort_heap(first, last, comp) over std::pair<CCharString, CCountedPointer<CEntityScriptBindingBase> > -- STLport heap sort: pop the root to the back until one element remains
// Leaf: ??$sort_heap@PAU?$pair@VCCharString@@V?$CCountedPointer@VCEntityScriptBindingBase@@@@@std@@V?$CCompareString@V?$CCountedPointer@VCEntityScriptBindingBase@@@@@@@std@@YIXPAU?$pair@VCCharString@@V?$CCountedPointer@VCEntityScriptBindingBase@@@@@0@0V?$CCompareString@V?$CCountedPointer@VCEntityScriptBindingBase@@@@@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00CBC580, 130 bytes, __fastcall (first ecx, last edx, the comparator on the stack), `ret 4`.
// Identity: the sort of the map CScriptBase::EntityScriptBindings; its __insertion_sort 0x00CBCF70 and __linear_insert 0x00CBC3C0 are landed under this pair and compare
//   type, which FableWin.pdb and Ego_r.pdb give the map.
// Callees: CCharString's copy constructor 0x0099EC30, __pop_heap 0x00CBBAD0 (called; pop_heap and __pop_heap_aux are expanded).
// Body: the shared STLport 4.6 _heap.c text (stlport/fable_containers.h), explicitly instantiated.
#define FABLE_RETAIL_STLP_SORT_HEAP_BODY
#define FABLE_RETAIL_STLP_SORT_HEAP_POP_HEAP_DECL            // __pop_heap 0x00CBBAD0 is a call
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CSYMBOLMAP
#define FABLE_RETAIL_CSYMBOLMAP_SLONGMAP
#include "stlport/fable_containers.h"
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CSymbolMap.h"
class CEntityScriptBindingBase;

typedef std::pair<CCharString, CCountedPointer<CEntityScriptBindingBase> > TEntry;
typedef CCompareString<CCountedPointer<CEntityScriptBindingBase> > TCompare;
template void FABLE_FASTCALL std::sort_heap<TEntry*, TCompare>(TEntry*, TEntry*, TCompare);
