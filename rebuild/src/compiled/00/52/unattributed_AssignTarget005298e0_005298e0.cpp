// CThingGameObject::SetThingStandingOn(CThing*) -- point PThingStandingOn (+0xC0) at the given thing
// Leaf: ?SetThingStandingOn@CThingGameObject@@UAEXPAVCThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005298E0, length 74 bytes, `ret 4`. Vftables CThingGameObject 0x01244F7C and its derived
//   classes' slot 37 (the CThing ?SetThingStandingOn@CThing@@UAEXPAV1@@Z override).
// Agent BEH21 (2026-12-06, PRIORITY beh21, with T3 nf374's port 0x005299C0): was the made-up
//   ?AssignTarget_005298e0@CClass_005298e0@@QAEXPAVCBaseObject@@@Z over local models -> Ego_r.pdb (0x005326D0) + FableWin.pdb (0x01D3E610)
//   ?SetThingStandingOn@CThingGameObject@@UAEXPAVCThing@@@Z (public virtual) on engine/CThingGameObject.h _OVERRIDES. Body:
//   `PThingStandingOn = thing` through CIntelligentPointer<CThing>'s converting ctor (base ctor 0x00A01B10, vftable 0x01238C6C, SetPItem
//   0x00A01B90) and the inline ASSIGN operator= (GetPItem 0x00A01B50, SetPItem on the member), then the temporary's dtor 0x00A01C10;
//   the same expression as 0x00838A40 CThingGameObject::OnCreate's reset.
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
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#include "engine/CThingGameObject.h"

void CThingGameObject::SetThingStandingOn(CThing* thing)
{
    PThingStandingOn = CIntelligentPointer<CThing>(thing);
}
