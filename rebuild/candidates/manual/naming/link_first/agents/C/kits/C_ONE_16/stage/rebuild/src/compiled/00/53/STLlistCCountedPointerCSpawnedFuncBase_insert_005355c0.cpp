// std::list<CCountedPointer<NUISystem::CAction> >::insert(iterator, const CCountedPointer<NUISystem::CAction>&) -- STLport 4.6: a new node with a copy of the value, linked before the position
// Leaf: ?insert@?$list@V?$CCountedPointer@VCAction@NUISystem@@@@V?$allocator@V?$CCountedPointer@VCAction@NUISystem@@@@@std@@@std@@QAE?AU?$_List_iterator@V?$CCountedPointer@VCAction@NUISystem@@@@U?$_Nonconst_traits@V?$CCountedPointer@VCAction@NUISystem@@@@@std@@@2@U32@ABV?$CCountedPointer@VCAction@NUISystem@@@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005355C0, 136 bytes.
// Element type: the callers are NUISystem::CEditBox::AddActionOnEnter 0x00540D70 and AddActionOnEscape 0x00540DA0 (FableWin.pdb).
// Callee: malloc 0x00BFEA0E.
#define FABLE_RETAIL_CCOUNTEDPOINTER
#include "engine/CCountedPointer.h"
#define FABLE_RETAIL_STLP_LIST
#include "stlport/fable_containers.h"
namespace NUISystem { class CAction; }
typedef std::list<CCountedPointer<NUISystem::CAction> > TActionList;
template TActionList::iterator TActionList::insert(TActionList::iterator, const CCountedPointer<NUISystem::CAction>&);
