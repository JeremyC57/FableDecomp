// CMessageEventManager::`scalar deleting destructor'(unsigned int) -- the implicit destructor destroys Messages (+4), then operator delete
// Leaf: ??_GCMessageEventManager@@QAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004AD650, length 52 bytes.
// Name: FableWin.pdb ??_GCMessageEventManager@@QAEPAXI@Z and ??1CMessageEventManager@@QAE@XZ; layout Ego_r (World reference, then
//   std::list<CMessageEvent>). The list is the landed list<CMessageEvent>: its clear is 0x004A9CF0.
// Callees: _List_base<CMessageEvent>::clear 0x004A9CF0, free 0x00BFEA14, operator delete 0x00BFE9BC.
// Shape: no vtable store and no base destructor: a non-polymorphic class deleted through `delete`.
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_LIST_CLEAR_OUTOFLINE
#include "rebuild_abi.h"
#include "engine/CMessageEventManager.h"

void DeleteMessageEventManager(CMessageEventManager* manager)
{
    delete manager;
}
