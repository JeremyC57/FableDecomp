// std::__pop_heap(first, last, result, value, comp, int*) over std::pair<CCharString, CCountedPointer<CEntityScriptBindingBase> > -- STLport heap: *result = *first, then sift `value` down from the root
// Leaf: ??$__pop_heap@PAU?$pair@VCCharString@@V?$CCountedPointer@VCEntityScriptBindingBase@@@@@std@@U12@V?$CCompareString@V?$CCountedPointer@VCEntityScriptBindingBase@@@@@@H@std@@YIXPAU?$pair@VCCharString@@V?$CCountedPointer@VCEntityScriptBindingBase@@@@@0@00U10@V?$CCompareString@V?$CCountedPointer@VCEntityScriptBindingBase@@@@@@PAH@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00CBBAD0, 153 bytes, __fastcall (first ecx, last edx; result, the 12-byte value, the comparator and the distance pointer on
//   the stack, `ret 18h`).
// Identity: the sort of the map CScriptBase::EntityScriptBindings; its __insertion_sort 0x00CBCF70 and __linear_insert 0x00CBC3C0 are landed under this pair and compare
//   type, which FableWin.pdb and Ego_r.pdb give the map.
// Callees: the pair's operator= 0x00CBA700 (called), CCharString's copy constructor 0x0099EC30 and destructor 0x0099EAE0, __adjust_heap 0x00CBB4D0, operator delete
//   0x00BFE9BC.
// Body: the shared STLport 4.6 _heap.c text (stlport/fable_containers.h), explicitly instantiated.
#define FABLE_RETAIL_STLP_HEAP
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
template void FABLE_FASTCALL std::__pop_heap<TEntry*, TEntry, TCompare, int>(TEntry*, TEntry*, TEntry*, TEntry, TCompare, int*);
