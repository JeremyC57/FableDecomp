// NEntityEvents::CEventHitBase::GetBuildupTime() const -- the build-up time of the shot that hit
// Leaf: ?GetBuildupTime@CEventHitBase@NEntityEvents@@QBEMXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00810F30, length 7 bytes. Caller: CGameScriptThing::MsgIsHitByWithProjectileWeapon (0x008D16A4).
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_NENTITYEVENTS_CEVENTHITBASE_GETBUILDUPTIME_ONE
#define FABLE_RETAIL_CHITPARAMETERS_GETSHOTBUILDUPTIME_ONE
#include "engine/CThing.h"
#include "engine/NEntityEvents_CEventHitBase.h"

float NEntityEvents::CEventHitBase::GetBuildupTime() const
{
    return PHitParams->GetShotBuildupTime();
}
