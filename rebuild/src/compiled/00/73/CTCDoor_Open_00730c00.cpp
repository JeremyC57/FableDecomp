// CTCDoor::Open(bool) -- start the door opening: play the open sound and the def's open animation, switch the navigation
// blocker off, make it untargetable, optionally set the def's open collision mesh on the physics, and force a frame update
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00730C00, 456 bytes (+ int3 padding), `ret 4`.
// Leaf: ?Open@CTCDoor@@IAEX_N@Z
// Callees: PlaySoundW 0x00730A00, GetSubDef<CAppearanceDef> 0x0042B0A2, CAnimateThing::SetMainAnim 0x0070D580, SetAsBlockingNavigation 0x00787580,
//   CTCPhysicsBase::SetPhysicsMeshBankIndex (slot 85), CThing::SetForceFrameUpdate 0x004C7C60.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFPOINTER_CDEFCLASSBASE_RELEASE_SIZE_BODY
#define FABLE_RETAIL_CIVCOUNTEDPOINTEEBASE_RELEASE_DELETES
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CDEFINITIONMANAGER_GETDEF_GLOBAL_BODY
#define FABLE_RETAIL_CDEFPOINTER_SETDYNAMICCAST_REREAD
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CRESOURCE
#define FABLE_RETAIL_CTHINGBASEDEF
#define FABLE_RETAIL_CAPPEARANCEDEF_COMPLETE
#define FABLE_RETAIL_CANIMFILTER
#define FABLE_RETAIL_CANIMFILTERBASE_SIZE_PASS27
#define FABLE_RETAIL_CANIMATIONENTRY_ACCESSORS
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_BODY
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_CAPPEARANCEDEF_SIZE_BODY
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTHING_STATEACCESS
#define FABLE_RETAIL_CDOORDEF
#define FABLE_RETAIL_CDOORDEF_MEMBERS
#define FABLE_RETAIL_CTCDOOR
#define FABLE_RETAIL_CTCDOOR_OPENCLOSE
#define FABLE_RETAIL_CTCDOOR_PLAYSOUND
#define FABLE_RETAIL_CTCTARGETED
#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_LOOK_HEAD_ANIM
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CThingBaseDef.h"
#include "engine/CAnimationEntry.h"
#include "engine/CAppearanceDef.h"
#include "engine/CAnimFilterBase.h"
// The home of ??_GCAnimFilterNoGroup, 0x00429A45, is a size-mode copy: this TU's pick-any copy is compiled the same way.
#ifdef _MSC_VER
#pragma optimize("s", on)
#endif
#include "engine/CAnimFilterNoGroup.h"
#ifdef _MSC_VER
#pragma optimize("", on)
#endif
#include "engine/CDefinitionManager.h"
#include "engine/CDoorDef.h"
#include "engine/CTCDoor.h"
#include "engine/CThing.h"
#include "engine/CTCAnimationComplex.h"
// The home of the CAnimInit constructor, 0x005B33F4, is a size-mode copy.
#ifdef _MSC_VER
#pragma optimize("s", on)
#endif
#include "engine/CAnimInit.h"
#ifdef _MSC_VER
#pragma optimize("", on)
#endif
#include "engine/CAnimateThing.h"
#include "engine/CTCSwitchableNavigation.h"
#include "engine/CTCTargeted.h"
#include "engine/CTCPhysicsBase.h"

namespace { extern const CCharString SDoorOpenAnim; }    // 0x013BAD34

void CTCDoor::Open(bool fireEvent)
{
    CTCAnimationComplex* ptc_animation;
    ParentThing->GetTC(TCI_ANIMATION, &ptc_animation);
    CAnimateThing& animation = ptc_animation->GetAnimation();
    Opening = true;
    Closing = false;
    PlaySoundW("DOOR_OPEN");
    const CThingBaseDef* base_def = ParentThing->GetPBaseDef().operator->();
    CDefPointer<const CAppearanceDef> appearance;
    base_def->GetSubDef(&appearance);
    const CAnimationEntry& entry = appearance->Animation.GetAnim(SDoorOpenAnim, 0, CAnimFilterNoGroup());
    CAnimInit init(6, 0, entry.BankIndex, ANIM_UPDATE_FROM_SPEED, false, 0, 100);
    animation.SetMainAnim(init, 1, 0);
    CTCSwitchableNavigation* ptc_navigation;
    if (ParentThing->GetTC(TCI_SWITCHABLE_NAVIGATION, &ptc_navigation))
        ptc_navigation->SetAsBlockingNavigation(false);
    CTCTargeted* ptc_targeted;
    if (ParentThing->GetTC(TCI_TARGETED, &ptc_targeted))
        ptc_targeted->SetTargetable(false);
    if (fireEvent) {
        long collision_mesh = PDef->OpenCollisionMesh;
        if (collision_mesh) {
            CTCPhysicsBase* physics = ParentThing->GetPhysicsTC();
            if (physics)
                physics->SetPhysicsMeshBankIndex(collision_mesh);
        }
    }
    ParentThing->SetForceFrameUpdate(true);
}
