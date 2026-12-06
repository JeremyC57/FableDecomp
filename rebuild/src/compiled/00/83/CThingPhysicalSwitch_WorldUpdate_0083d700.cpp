// CThingPhysicalSwitch::WorldUpdate() -- true exactly when CThingGameObject::WorldUpdate returns true
// Leaf: ?WorldUpdate@CThingPhysicalSwitch@@UAE_NXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0083D700, 14 bytes: `call 0x00838BA0 ; dec al ; neg al ; sbb al,al ; inc al ; ret`, retail
//   vftable 0x01245644 slot 19. The tail is VC7.1's byte compare `== true` folded into the two returns (a plain `return ...() == true;` emits
//   `sbb eax,eax ; inc eax`, and a plain `return CThingGameObject::WorldUpdate();` a tail jump: both measured).
// Agent BEH22 (2026-12-06, PRIORITY beh22 item 2, T3 nf315's port): was ?WorldUpdate@CThingPhysicalSwitch@@QAEEXZ calling a made-up byte
//   ?GetState@CThingPhysicalSwitch@@QAEEXZ over a local class -> Ego_r.pdb 0x00812950 + FableWin.pdb 0x028013C0 ?WorldUpdate@CThingPhysicalSwitch@@UAE_NXZ (public
//   virtual) on engine/CThingPhysicalSwitch.h _WORLDUPDATE; the base call binds ?WorldUpdate@CThingGameObject@@UAE_NXZ 0x00838BA0 (Ego_r + FableWin).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCLASS_CTOR
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_ORIGINAL_VTABLE
#define FABLE_RETAIL_CTHING_ORIGINAL_SAVE
#define FABLE_RETAIL_CTHING_DTOR
#define FABLE_RETAIL_CTHING_CLASSTYPE_CTOR
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGPHYSICAL_OVERRIDES
#define FABLE_RETAIL_CTHINGPHYSICAL_HEALTHOVERTIMEHELPER
#define FABLE_RETAIL_CTHINGPHYSICAL_HEALTHOVERTIMEEFFECTS
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGGAMEOBJECT_OVERRIDES
#include "fable_string.h"
#define FABLE_RETAIL_CTHINGPHYSICALSWITCH_WORLDUPDATE
#include "engine/CThingPhysicalSwitch.h"

bool CThingPhysicalSwitch::WorldUpdate()
{
    if (CThingGameObject::WorldUpdate() == true)
        return true;
    return false;
}
