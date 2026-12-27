// CTCDoor::FrameUpdate() -- animate the door, then let a person or a script open or close it, by the trigger type of its definition
// Leaf: ?FrameUpdate@CTCDoor@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x007311F0, thiscall; slot 9 of the class table 0x01266DE4 (retail RTTI .?AVCTCDoor@@). Name: Ego_r.pdb and FableWin.pdb.
// Calls: UpdateAnimation 0x007308F0, UpdateOpenStatusTriggerTypePerson 0x00730F90, UpdateOpenStatusTriggerTypeScript 0x007310C0.
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDOORDEF
#define FABLE_RETAIL_CDOORDEF_MEMBERS
#define FABLE_RETAIL_VT_CTCDOOR
#include "engine/ETCInterfaceType.h"
#include "engine/CDoorDef.h"
#include "engine/CTCDoor.h"

void CTCDoor::FrameUpdate()
{
    UpdateAnimation();
    EDoorTriggerType triggerType = PDef->TriggerType;
    if (triggerType == DOOR_TRIGGER_ON_PERSON) {
        UpdateOpenStatusTriggerTypePerson();
        return;
    }
    if (triggerType == DOOR_TRIGGER_MANUAL)
        UpdateOpenStatusTriggerTypeScript();
}
