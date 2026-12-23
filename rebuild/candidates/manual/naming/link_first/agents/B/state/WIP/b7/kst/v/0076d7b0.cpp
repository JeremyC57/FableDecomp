// std::list<CIntelligentPointer<const CThing> >::remove(const CIntelligentPointer<const CThing>& value) -- erase every intelligent thing pointer that refers to the same thing as `value`
// Leaf: ?remove@?$list@V?$CIntelligentPointer@$$CBVCThing@@@@V?$allocator@V?$CIntelligentPointer@$$CBVCThing@@@@@std@@@std@@QAEXABV?$CIntelligentPointer@$$CBVCThing@@@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0076D7B0, 87 bytes, thiscall, `ret 4`, speed TU.
// Identity: its two callers are CTCEnemy::RemoveAllyThing 0x0076C850 (binds this name) and CTCEnemy::RemoveEnemyThing 0x0076CC00; Ego_r.pdb's CTCEnemy::EnemyThings and
//   AllyThings are std::list<CIntelligentPointer<const CThing> >. The row had the name of the list<CIntelligentPointer<CThing> > instance, which is 0x0065DE8A.
// Callees: CBaseIntelligentPointer::GetPItem 0x00A01B50 (the element's, then the value's), the element's virtual deleting destructor (flags 0), free 0x00BFEA14 (the node).
// Form: explicit instantiation of the shared stlport/fable_containers.h list over engine/CIntelligentPointer.h (the row-local STLport model is gone).
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_EQUAL_MIXED
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_LIST_REMOVE_NOINLINE
#define FABLE_RETAIL_STLP_LIST_ERASE_FORCEINLINE      // retail expands erase here
#include "fable_compiler.h"
class CThing;
#include "engine/CIntelligentPointer.h"
#include "stlport/fable_containers.h"
void EmitRemove(std::list<CIntelligentPointer<const CThing> >& l, const CIntelligentPointer<const CThing>& v) { l.remove(v); }
