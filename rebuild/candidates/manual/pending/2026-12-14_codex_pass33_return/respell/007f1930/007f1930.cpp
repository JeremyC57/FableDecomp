// Leaf: ?OnInitialActivate@CTCDRumble@@UAEXXZ
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_RUMBLE_ACTIVATION_PASS33
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_MOREACCESS
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGPLAYERCREATURE
#define FABLE_RETAIL_PLAYER
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CAIGAMECAMERABASE
#define FABLE_RETAIL_CGAMECAMERAMANAGER
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_CJOYSTICK
#define FABLE_RETAIL_CJOYSTICK_VIRTUALS
#define FABLE_RETAIL_CINPUTMANAGER_JOYSTICKS
#define FABLE_RETAIL_CJOYSTICK_INITRUMBLE_BODY_PASS26
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_NOINLINE
#define FABLE_RETAIL_CDEFINITIONMANAGER_GETDEF_NAME_BODY
#define FABLE_RETAIL_CDEFINITIONMANAGER_GETDEF_NAME_ORIGINAL_PASS26
#define FABLE_RETAIL_CDEFPOINTER_SETDYNAMICCAST_REREAD
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_RUMBLE_CREATE_PASS31
#define FABLE_RETAIL_CTHINGBASEDEF
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_CONSTFIND_TEMPLATE_NOINLINE
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/CThingBaseDef.h"

#include "engine/CTCDRumble.h"

#include "engine/CGameDefinitionManager.h"
#include "engine/CDefClassBase_GetSubDef.h"
#include "engine/CSubDefClassBase.h"
#include "engine/NCreatureActionEvents.h"
#include "stlport/fable_map.h"
class CRumbleDef : public CSubDefClassBase {
public:
    static CCharString FABLE_FASTCALL StatGetTypeName() { return CCharString("CRumbleDef"); }
    std::map<EQuakeStrength,float> QuakeIntensities;
    std::map<EQuakeLength,float> QuakeDurations;
};
FABLE_STATIC_ASSERT(sizeof(CRumbleDef)==0x40);

#include "engine/CThingPlayerCreature.h"
#include "engine/CPlayer.h"
#include "engine/CPlayerManager.h"
#include "engine/CWorld.h"
#include "engine/CAIGameCameraBase.h"
#include "engine/CGameCameraManager.h"
#include "engine/CMainGameComponent.h"
#include "engine/CInputManager.h"
#include "engine/NRumble.h"

extern CInputManager* GPInputManager;
void CTCDRumble::OnInitialActivate()
{
    CDefPointer<const CRumbleDef> def;
    ParentThing->PeekBaseDef().GetSubDef(&def);
    PDef = def;
    CGameCameraManager* cameraManager;
    if (GetWorld().GetGameCamera()->GetCameraManager(&cameraManager)) {
        CThing* thing = ParentThing;
        cameraManager->SetEarthquakeAt(thing->GetPos(), Strength, Length, GlobalRumble);
    }
    float decayTime = Length * 0.8f;
    float attackTime = Length * 0.2f;
    CThing* hero = GetPlayerManager().GetMainPlayer().GetPControlledCreature();
    if (hero && !hero->IsDead()) {
        float scale = 1.0f;
        if (!GlobalRumble) {
            CThing* thing = ParentThing;
            scale = NRumble::GetRumbleDistanceAttenuationAtPos(thing->GetPos(), hero->GetPos());
        }
        long joystick = hero->GetJoystickDeviceNumber();
        CJoystick& device = GPInputManager->GetJoystick(joystick);
        CJoystick::CInitRumble init(scale * Strength, 0.5f, attackTime, decayTime, false);
        device.AddRumble(4, init, false);
        LifeTimer = (long)(CMainGameComponent::GetConstantFPS() * Length);
        return;
    }
    LifeTimer = -1;
}