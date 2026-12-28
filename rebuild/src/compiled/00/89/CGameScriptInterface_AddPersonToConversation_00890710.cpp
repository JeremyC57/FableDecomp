// CGameScriptInterface::AddPersonToConversation(long, const CScriptThing&) const -- one more thing takes part in a conversation
// Leaf: ?AddPersonToConversation@CGameScriptInterface@@UBEXJABVCScriptThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00890710, slot 365 of the class table 0x01260F0C (its one reference).
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CWORLD_SCRIPTCONVERSATIONMANAGER
#define FABLE_RETAIL_CSCRIPTCONVERSATIONMANAGER_ADDPERSONTOCONVERSATION
#include "engine/CGameScriptInterface.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/CWorld.h"
#include "engine/CScriptConversationManager.h"

void CGameScriptInterface::AddPersonToConversation(long conversation, const CScriptThing& thing) const
{
    if (thing.IsAlive())
        World->GetScriptConversationManager().AddPersonToConversation(conversation, *thing.GetPThing());
}
