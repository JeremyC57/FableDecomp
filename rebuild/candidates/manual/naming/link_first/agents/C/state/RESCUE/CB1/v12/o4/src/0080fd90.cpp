// CTCNymph::OnInitialActivate() -- fetches the definition of the nymph and sets the flight back to its start
// Leaf: ?OnInitialActivate@CTCNymph@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x0080FD90, 108 bytes, slot 6 of the class table 0x01242AD4.
// Callees: CTCBase::OnInitialActivate 0x00686870, CDefClassBase::GetSubDef<CNymphDef> 0x0080FE60, vector<C3DVector>::resize 0x0075C040.
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_PASS22_CPSCLIGHT_DATABASE_SERIALISE   // vector::_M_fill_insert is protected, as in the name of its home 0x0075BB00
#define FABLE_RETAIL_CTHINGBASEDEF
#define FABLE_RETAIL_CCARDINALSPLINE_SETCONTROLPOINTSIZE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFPOINTER_RELEASE_SELFDELETING_POINTEE
#define FABLE_RETAIL_CIVCOUNTEDPOINTEEBASE_RELEASE_DELETES
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_NYMPH_ATTACK_PASS27
#define FABLE_RETAIL_CTCNYMPH_LIFETIME
#include "fable_string.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CThingBaseDef.h"
#include "engine/CTCNymph.h"

void CTCNymph::OnInitialActivate()
{
    CTCBase::OnInitialActivate();
    ParentThing->GetPBaseDef()->GetSubDef(&PDef);
    CanAttack = true;
    ReadyToAttack = false;
    ReadyToSummon = false;
    LastTargetTick = 0;
    HasBeenInLimbo = false;
    FlyingAround = false;
    HasSpline = false;
    BeenHit = false;
    FadeCounter = 0;
    TotalFadeTime = 0;
    FlightSpline.SetControlPointSize(5);
}
