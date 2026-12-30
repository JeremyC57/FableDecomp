// std::pair<const long, CScriptConversation>::`scalar deleting destructor'(unsigned int) -- ~CScriptConversation 0x004AE0E0 on second (+0x04), then operator delete
//   when bit 0 of the flags is set
// Leaf: ??_G?$pair@$$CBJVCScriptConversation@@@std@@QAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004AE300; nothing refers to it (VC7.1 writes it beside an explicit destructor call, as for the map's node 0x004AE490).
// Name: the value type of CScriptConversationManager::Conversations. Was the stand-in ScalarDeletingDestructor_004ae300.
#define FABLE_RETAIL_CSCRIPTCONVERSATION_DCSCRIPTCONVERSATION_ONE
#include "engine/CScriptConversationManager.h"
namespace {
// Fidelity: scaffolding, not retail; never called, its `delete` makes the compiler write the deleting destructor.
void DeleteOne(std::pair<const long, CScriptConversation>* p) { delete p; }
}
