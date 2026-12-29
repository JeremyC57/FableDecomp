// CTCTalk::GetAttitude() const -- the attitude of the speaker (Attitude, +0x18); 10 while the creature is in the caged mode
// Leaf: ?GetAttitude@CTCTalk@@QBE?AW4EConversationAttitude@@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006E3180, length 86 bytes. Name: Ego_r.pdb and FableWin.pdb.
// Callees: CVectorMap<ETCInterfaceType, CTCBase*>::LowerBound 0x004365B0, CTCCreatureModeManager::GetCurrentMode 0x0073A6E0, the mode's GetType (slot 1).
// Shape: the 10 is loaded before the jump; the fall-through reloads Attitude. The enumerators of EConversationAttitude are in no name set on disk.
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CMODEBASE_ORIGINAL_GETTYPE_PASS26
#define FABLE_RETAIL_CTCTALK
#define FABLE_RETAIL_CTCTALK_CONVERSATION
#define FABLE_RETAIL_CTCTALK_GETATTITUDE_DECL
#include "engine/CThing.h"
#include "engine/CVectorMap.h"
#include "engine/NCreatureMode.h"
#include "engine/CTCCreatureModeManager.h"
#include "engine/CTCTalk.h"

EConversationAttitude CTCTalk::GetAttitude() const
{
    const CTCCreatureModeManager* mode_manager;
    if (GetParentThing().PeekTC(&mode_manager)) {
        if (mode_manager->GetCurrentMode().GetType() == NCreatureMode::MODE_CAGED)
            return (EConversationAttitude)10;
    }
    return Attitude;
}
