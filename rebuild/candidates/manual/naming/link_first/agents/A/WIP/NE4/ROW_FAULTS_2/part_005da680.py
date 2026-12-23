# 6. CTCWeapon::IncrementNumThingsKilled without the export order, on the shared classes
p=R+'00/5d/CTCWeapon_IncrementNumThingsKilled_005da680.cpp'
open(p,'w').write('''// CTCWeapon::IncrementNumThingsKilled(CThing* thing) -- counts a kill of this weapon when the thing is alive and carries type flag 8
// Leaf: ?IncrementNumThingsKilled@CTCWeapon@@QAEXPAVCThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005DA680, length 29 bytes. Leaf function.
// Identity: Ego_r.pdb / FableWin.pdb ?IncrementNumThingsKilled@CTCWeapon@@QAEXPAVCThing@@@Z; called by CThingGameObject::OnHit 0x00839940.
// Members: CThing::Dead (IsDead(), bit 0 of +0x91), CThing::ThingTypeFlags (GetTypeFlags(), +0x6C), CTCWeapon::NumThingsKilled +0x1C.
#define FABLE_RETAIL_CTCWEAPON
#define FABLE_RETAIL_CTCWEAPON_MEMBERS
#define FABLE_RETAIL_CTHINGGAMEOBJECT_ONHIT
#define FABLE_RETAIL_CTHING_ISDEAD_DIRECT
#define FABLE_RETAIL_CTHING
#include "engine/CTCWeapon.h"
#include "engine/CThing.h"

void CTCWeapon::IncrementNumThingsKilled(CThing* thing)
{
    if (thing == 0) return;
    if (thing->IsDead()) return;
    if (!(thing->GetTypeFlags() & 0x8)) return;
    ++NumThingsKilled;
}
''')
