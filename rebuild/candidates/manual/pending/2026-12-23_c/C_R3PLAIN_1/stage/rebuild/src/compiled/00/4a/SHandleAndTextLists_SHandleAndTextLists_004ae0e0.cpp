// CScriptConversation::~CScriptConversation() -- destructor of a non-polymorphic record holding two STLport vectors: 16-byte text entries (+0x14) and 8-byte polymorphic handles (+8)
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004AE0E0, 99 bytes.
// Leaf: ??1CScriptConversation@@QAE@XZ
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_SCRIPT_CONVERSATION_UPDATE_PASS31
#include "engine/CScriptConversation.h"
namespace {
void EmitCScriptConversationDestructor(CScriptConversation* conversation)   // emits the implicit destructor; not a retail function
{
    conversation->CScriptConversation::~CScriptConversation();
}
}
