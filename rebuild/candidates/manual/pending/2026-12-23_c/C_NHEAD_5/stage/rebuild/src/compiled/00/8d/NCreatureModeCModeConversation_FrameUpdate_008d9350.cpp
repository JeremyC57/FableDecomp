// NCreatureMode::CModeConversation::FrameUpdate() -- follow the talk component's attitude: when it changes, make it current, re-target the filter at the attitude's animation group and ask for an idle reset; then the base frame update
// Leaf: ?FrameUpdate@CModeConversation@NCreatureMode@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x008D9350, 99 bytes (+ int3 padding), `ret`; vtable 0x01285990 slot 3.
// Name: FableWin.pdb ?FrameUpdate@CModeConversation@NCreatureMode@@UAEXXZ.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CMODEBASE_VIRTUALS
#define FABLE_RETAIL_CMODEBASE_PARENTTHING
#define FABLE_RETAIL_CTCCREATUREMODEMANAGER
#define FABLE_RETAIL_CMODESTANDBASE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CCONVERSATIONATTITUDE_GETANIMGROUPNAME
#define FABLE_RETAIL_CTCTALK
#define FABLE_RETAIL_CTCTALK_CONVERSATION
#define FABLE_RETAIL_CANIMFILTEROFGROUP_SETCURRENTGROUPNAME_DECL
#define FABLE_RETAIL_CTCTALK_GETATTITUDE_DECL
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/CThing.h"
#include "engine/CConversationAttitude.h"
#include "engine/CTCTalk.h"
#include "engine/CTCCreatureModeManager.h"
#include "engine/CAnimFilterOfGroup.h"

namespace NCreatureMode {
// No shared header has this class. Members: Ego_r.pdb, sizeof 0x34 as in retail.
class CModeConversation : public CTCCreatureModeManager::CModeBase {
public:
    virtual void FrameUpdate();                   // slot 3, 0x008D9350
private:
    EConversationAttitude CurrentAttitude;        // +0x1c
    EConversationAttitude InitialAttitude;        // +0x20
    CAnimFilterOfGroup Filter;                    // +0x24
    bool ResetIdleAnim;                           // +0x30
};
}

void NCreatureMode::CModeConversation::FrameUpdate()
{
    const CTCTalk* talk;
    if (ParentThing.PeekTC(TCI_TALK, &talk)) {
        EConversationAttitude attitude = talk->GetAttitude();
        if (attitude != CurrentAttitude) {
            CurrentAttitude = attitude;
            Filter.SetCurrentGroupName(CConversationAttitude::GetAnimGroupName(attitude));
            ResetIdleAnim = true;
        }
    }
    CModeBase::FrameUpdate();
}
