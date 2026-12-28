// std::list<CIntelligentPointer<const CThing> >::remove(const value_type&) -- erase every pointer that refers to the same thing as the value
// Leaf: ?remove@?$list@V?$CIntelligentPointer@$$CBVCThing@@@@V?$allocator@V?$CIntelligentPointer@$$CBVCThing@@@@@std@@@std@@QAEXABV?$CIntelligentPointer@$$CBVCThing@@@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0076D7B0, 87 bytes, thiscall, `ret 4`.
// Name: Ego_r.pdb and FableWin.pdb. The callers are CTCEnemy::RemoveAllyThing 0x0076C850 and RemoveEnemyThing 0x0076CC00, whose lists hold
//    pointers to const CThing; so do the neighbours 0x0076D760 and 0x0076D810. The list of CIntelligentPointer<CThing> has its own remove, 0x0065DE8A.
// Callees: CBaseIntelligentPointer::GetPItem 0x00A01B50 (twice), the deleting destructor of the element (slot 0), free 0x00BFEA14.
// Inline-budget: none. FABLE_RETAIL_STLP_LIST_REMOVE_NOINLINE only brings STLport's body of remove into sight; the shared header has it under
//    no other switch. Its __declspec(noinline) does nothing here: nothing in this file calls remove, and the object is the same without the keyword.
#include "fable_compiler.h"
#define FABLE_RETAIL_BASE_OBJECT
#include "engine/CBaseObject.h"
class CThing;
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_LIST_REMOVE_NOINLINE
#include "engine/CIntelligentPointer.h"
#include "stlport/fable_containers.h"
template <class T> bool FABLE_FASTCALL operator==(const CIntelligentPointer<T>& a, const CIntelligentPointer<T>& b) { return a.GetPItem() == b.GetPItem(); }
template void std::list<CIntelligentPointer<const CThing> >::remove(const CIntelligentPointer<const CThing>&);
