// std::__adjust_heap(first, holeIndex, len, value, comp) over std::pair<CCharString, CCountedPointer<CEntityScriptBindingBase> > -- STLport heap: move the hole down to a leaf, then push `value` up from there
// Flags: /O2 /Oy /W3 /Gr
// Leaf: ??$__adjust_heap@PAU?$pair@VCCharString@@V?$CCountedPointer@VCEntityScriptBindingBase@@@@@std@@HU12@V?$CCompareString@V?$CCountedPointer@VCEntityScriptBindingBase@@@@@@@std@@YIXPAU?$pair@VCCharString@@V?$CCountedPointer@VCEntityScriptBindingBase@@@@@0@HHU10@V?$CCompareString@V?$CCountedPointer@VCEntityScriptBindingBase@@@@@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00CBB4D0, 304 bytes, __fastcall (first ecx, holeIndex edx; len, the 12-byte value and the comparator on the stack).
// Identity: the sort of the map CScriptBase::EntityScriptBindings; its __insertion_sort 0x00CBCF70 and __linear_insert 0x00CBC3C0 are landed under this pair and compare
//   type, which FableWin.pdb and Ego_r.pdb give the map.
// Callees: CCharString::FastCompare 0x009E6530, the pair's operator= 0x00CBA700, CCharString's copy constructor 0x0099EC30 and destructor 0x0099EAE0, __push_heap
//   0x00CBAC70, operator delete 0x00BFE9BC.
// Body: the shared STLport 4.6 _heap.c text (stlport/fable_containers.h), explicitly instantiated.
#define FABLE_RETAIL_STLP_HEAP
#define FABLE_RETAIL_STLP_ADJUST_HEAP_BODY
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_ANIMATION_EVENTS_LOAD_PASS29           // CCharString::FastCompare
#define FABLE_RETAIL_CSYMBOLMAP
#define FABLE_RETAIL_CSYMBOLMAP_SLONGMAP
#define FABLE_RETAIL_LAYERED_NAVIGATION_LINES_PASS32        // CCompareString::operator()
#define FABLE_RETAIL_STRING_PAIR_ORDER_PASS33               // .. on two pairs
#include "stlport/fable_containers.h"
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CSymbolMap.h"
class CEntityScriptBindingBase;

typedef std::pair<CCharString, CCountedPointer<CEntityScriptBindingBase> > TEntry;
typedef CCompareString<CCountedPointer<CEntityScriptBindingBase> > TCompare;
template void FABLE_FASTCALL std::__adjust_heap<TEntry*, int, TEntry, TCompare>(TEntry*, int, int, TEntry, TCompare);
