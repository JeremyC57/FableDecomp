import os
D=os.environ['L']+'/v12/he/'
C='''#define FABLE_RETAIL_FIRE_RANGED_WEAPON
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
'''
H='''#include "engine/ETCInterfaceType.h"
#include "engine/CTCHeroRangedAttacks.h"
'''
TH='''#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_CTHING
'''
M='CTCHeroRangedAttacks::'
R={
'004d4a13':(M+'Alloc(CThing& thing) -- a new component for the thing','?Alloc@CTCHeroRangedAttacks@@SIPAVCTCBase@@AAVCThing@@@Z','Calls: operator new 0x00BFEA1A, the constructor 0x00789BB0.',C+H+'''
#pragma optimize("s", on)
CTCBase* FABLE_FASTCALL CTCHeroRangedAttacks::Alloc(CThing& thing)
{
    return new CTCHeroRangedAttacks(thing);
}
'''),
'004d4a30':(M+'StatGetClassTypeName() -- the name "CTCHeroRangedAttacks"','?StatGetClassTypeName@CTCHeroRangedAttacks@@SI?AVCCharString@@XZ','Calls: CCharString(const char*, long) 0x0099EBF0.',C+'#define FABLE_RETAIL_CTCHERORANGEDATTACKS_CLASSTYPENAME\n#include "fable_string.h"\n'+H+'''
namespace {
// Fidelity: scaffolding, not retail: the function stands in the class; taking its address makes the compiler write it out here, as a copy that the linker may pick. Never called.
CCharString (FABLE_FASTCALL* ReferenceStatGetClassTypeName())()
{
    return &CTCHeroRangedAttacks::StatGetClassTypeName;
}
}
'''),
'0078af40':(M+'GetInterfaceType() const -- the type of the component, 129','?GetInterfaceType@CTCHeroRangedAttacks@@UBE?AW4ETCInterfaceType@@XZ','Slot 21 of the class table 0x0126BAF4.',C+H+'''
ETCInterfaceType CTCHeroRangedAttacks::GetInterfaceType() const
{
    return TCI_HERO_RANGED_ATTACKS;
}
'''),
'0078af50':(M+'GetClassTypeName() const -- the name "CTCHeroRangedAttacks"','?GetClassTypeName@CTCHeroRangedAttacks@@UBE?AVCCharString@@XZ','Slot 22 of the class table 0x0126BAF4. Calls: CCharString(const char*, long) 0x0099EBF0; StatGetClassTypeName is expanded.',C+'#define FABLE_RETAIL_CTCHERORANGEDATTACKS_CLASSTYPENAME\n#include "fable_string.h"\n'+H+'''
CCharString CTCHeroRangedAttacks::GetClassTypeName() const
{
    return StatGetClassTypeName();
}
'''),
'0078afc0':(M+'~CTCHeroRangedAttacks() -- releases the combat definition, then the base class','??1CTCHeroRangedAttacks@@UAE@XZ','Calls: ~CTCBase 0x00686830. No class table is stored, so the class declares no destructor: the compiler writes it.',C+'#define FABLE_RETAIL_CTCHERORANGEDATTACKS_IMPLICIT_DTOR\n'+H+'''
// Fidelity: scaffolding, not retail: a destruction by name makes the compiler write the destructor out.
void DestroyOne(CTCHeroRangedAttacks* object)
{
    object->CTCHeroRangedAttacks::~CTCHeroRangedAttacks();
}
'''),
'007899d0':(M+'AttemptToLoadRangedWeapon() -- the fire cycle begins and the hero aims','?AttemptToLoadRangedWeapon@CTCHeroRangedAttacks@@QAEXXZ','',C+H+'''
void CTCHeroRangedAttacks::AttemptToLoadRangedWeapon()
{
    FireCycleInProgress = true;
    Aiming = true;
}
'''),
'00789a10':(M+'SetProjectileTargetingZoomDelta(float delta) -- moves the zoom by half of delta, within 0 and 1','?SetProjectileTargetingZoomDelta@CTCHeroRangedAttacks@@QAEXM@Z','',C+H+'''
void CTCHeroRangedAttacks::SetProjectileTargetingZoomDelta(float delta)
{
    ProjectileWeaponZoomParameter += delta * 0.5f;
    if (ProjectileWeaponZoomParameter < 0.0f)
        ProjectileWeaponZoomParameter = 0.0f;
    else if (ProjectileWeaponZoomParameter > 1.0f)
        ProjectileWeaponZoomParameter = 1.0f;
}
'''),
'00789a80':(M+'GetShotAccuracyFraction() const -- the accuracy in percent as a fraction','?GetShotAccuracyFraction@CTCHeroRangedAttacks@@QBEMXZ','',C+H+'''
float CTCHeroRangedAttacks::GetShotAccuracyFraction() const
{
    return Accuracy * 0.01f;
}
'''),
'00789b00':(M+'ResetProjectileTargetingZoomParameter() -- the zoom starts at 0 when the definition has the analogue zoom, else at 1','?ResetProjectileTargetingZoomParameter@CTCHeroRangedAttacks@@QAEXXZ','',C+H+'''#include "engine/CHeroCombatDef.h"

void CTCHeroRangedAttacks::ResetProjectileTargetingZoomParameter()
{
    if (!PHeroCombatDef.IsNull() && PHeroCombatDef->ProjectileTargetingUseAnalogueZoom) {
        ProjectileWeaponZoomParameter = 0.0f;
        return;
    }
    ProjectileWeaponZoomParameter = 1.0f;
}
'''),
'00789b30':(M+'ResetProjectileWeaponMode() -- leaves the first-person mode; a fire cycle that is in progress goes on in the third-person mode','?ResetProjectileWeaponMode@CTCHeroRangedAttacks@@QAEXXZ','Calls: CThing::GetPlayer 0x004C7A30, CPlayer::RemoveMode 0x00634190, HasMode 0x00634160, AddMode 0x006345C0.',C+TH+'#define FABLE_RETAIL_PLAYER\n#define FABLE_RETAIL_PLAYER_REMOVEMODE\n'+'#include "engine/CThing.h"\n#include "engine/CPlayer.h"\n#include "engine/EPlayerMode.h"\n'+H+'''
void CTCHeroRangedAttacks::ResetProjectileWeaponMode()
{
    ProjectileWeaponFirstPersonZoomModeIndex = -1;
    GetParentThing().GetPlayer().RemoveMode(MODE19);
    if (FireCycleInProgress) {
        if (!GetParentThing().GetPlayer().HasMode(MODE22) && !GetParentThing().GetPlayer().HasMode(MODE2E))
            GetParentThing().GetPlayer().AddMode(MODE22, false);
    }
}
'''),
'00789c20':(M+'OnCreate() -- keeps the thing as a creature and takes its combat definition','?OnCreate@CTCHeroRangedAttacks@@UAEXXZ','Slot 4 of the class table 0x0126BAF4. Calls: CThingCreatureBase::GetPHeroCombatDef 0x00663340.',C+TH+'''#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGCREATUREBASE_HEROCOMBATDEF
#include "engine/CThingCreatureBase.h"
'''+H+'''#include "engine/CHeroCombatDef.h"

void CTCHeroRangedAttacks::OnCreate()
{
    PParentCreature = static_cast<CThingCreatureBase*>(&GetParentThing());
    PHeroCombatDef = PParentCreature->GetPHeroCombatDef();
}
'''),
'00789c90':(M+'IncrementProjectileWeaponMode() -- the next zoom step of the first-person mode; after the last one the mode ends','?IncrementProjectileWeaponMode@CTCHeroRangedAttacks@@QAEXXZ','Calls: ResetProjectileWeaponMode 0x00789B30 (a jump).',C+H+'''#include "engine/CHeroCombatDef.h"

void CTCHeroRangedAttacks::IncrementProjectileWeaponMode()
{
    ++ProjectileWeaponFirstPersonZoomModeIndex;
    if (ProjectileWeaponFirstPersonZoomModeIndex == PHeroCombatDef->ProjectileWeaponFirstPersonModeMaxFOVValues.size())
        ResetProjectileWeaponMode();
}
'''),
'00789cc0':(M+'GetProjectileWeaponFirstPersonTargetingModeZoomFOV() const -- the angle of view of the present zoom step, in turns','?GetProjectileWeaponFirstPersonTargetingModeZoomFOV@CTCHeroRangedAttacks@@QBEMXZ','',C+H+'''#include "engine/CHeroCombatDef.h"

float CTCHeroRangedAttacks::GetProjectileWeaponFirstPersonTargetingModeZoomFOV() const
{
    return PHeroCombatDef->ProjectileWeaponFirstPersonModeMaxFOVValues[ProjectileWeaponFirstPersonZoomModeIndex] * (1.0f / 360.0f);
}
'''),
}
if __name__=='__main__':
    E=open(os.environ['S']+'/wt_coord/rebuild/include/engine/EPlayerMode.h').read(); import re
    m={int(v):n for n,v in re.findall(r'(PLAYER_MODE_\w+)=(\d+)',E)}
    for a,(w,l,c,b) in R.items():
        for x in('19','22','2E'): b=b.replace('MODE'+x+')',m[int(x,16)]+')').replace('MODE'+x+',',m[int(x,16)]+',')
        open(D+'src/%s.cpp'%a,'w').write('// '+w+'\n// Leaf: '+l+'\n'+('// '+c+'\n' if c else '')+b)
