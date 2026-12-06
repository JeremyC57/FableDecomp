// CThingGameObject::WorldUpdate() -- run the CThingPhysical update; when it reports true return true, else update the thing this object
//   stands on and return false
// Leaf: ?WorldUpdate@CThingGameObject@@UAE_NXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00838BA0, 27 bytes, thiscall: `push esi ; mov esi,ecx ; call 0x006A6880 ; test al,al ; je ;
//   mov al,1 ; pop esi ; ret ; mov ecx,esi ; call 0x00838AA0 ; xor al,al ; pop esi ; ret`. Retail vftable slot 19 of ??_7CThingGameObject
//   0x01244F7C and ??_7CThingVillage 0x012451BC; called by the HolySite / Marker / PhysicalSwitch overrides 0x0083B9E0 / 0x0083D060 / 0x0083D700.
// Agent BEH22 (2026-12-06, PRIORITY beh22 item 2, T3 nf315 / nf386's port): was ?EditWorldUpdate@CThingCreatureBase@@QAE_NXZ over a
//   made-up local CThingCreatureBase (Helper1 / Helper2) -> Ego_r.pdb 0x00813830 + FableWin.pdb 0x027EC100 ?WorldUpdate@CThingGameObject@@UAE_NXZ
//   on engine/CThingGameObject.h _OVERRIDES (public virtual, slot 19). Callees: ?WorldUpdate@CThingPhysical@@UAE_NXZ 0x006A6880 (Ego_r 0x00685DC0 +
//   FableWin 0x01F20760, the 0x006A6880 self; a qualified base call, so direct) and ?UpdateStandingOnThing@CThingGameObject@@IAEXXZ 0x00838AA0
//   (Ego_r 0x00813720 + FableWin 0x027EC140, the 0x00838AA0 self) through CThingGameObject.h _UPDATESTANDINGONTHING. No vptr store: the
//   object emits no vftable.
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
#define FABLE_RETAIL_CTHINGGAMEOBJECT_UPDATESTANDINGONTHING
#include "engine/CThingGameObject.h"

bool CThingGameObject::WorldUpdate()
{
    if (CThingPhysical::WorldUpdate())
        return true;
    UpdateStandingOnThing();
    return false;
}
