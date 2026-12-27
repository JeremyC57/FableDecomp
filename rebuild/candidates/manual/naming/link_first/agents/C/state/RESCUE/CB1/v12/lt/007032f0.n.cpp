#define FABLE_RETAIL_CTHING_GETTCOFLEAFTYPE_HASTC
// CThingObject::OnCreate() -- a live object takes its def's graphic and its own scale into its graphic appearance, runs the game-object
//   creation and the physical-thing validation, takes the def's die-off timer (dying off when it is positive) and, when the def gives a
//   rotation time and the thing's basic graphic-appearance component is a sprite, sets the sprite rotating once per that many seconds
// Leaf: ?OnCreate@CThingObject@@MAE_NXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x007032F0, length 380 bytes (+4 int3), plain `ret`. ??_7CThingObject 0x01264DCC slot 8.
// Port (agent BEH27, 2026-12-06, the 0x007031C0 ctor unit): was a local model (CThing / CThingPhysical / CThingGameObject / CThingObjectDef /
//   CTCGraphicAppearance / sprite stand-ins) under the made-up non-virtual self ?OnCreate@CThingObject@@QAE_NXZ; now the shared headers and
//   the Ego_r + FableWin protected virtual ?OnCreate@CThingObject@@MAE_NXZ (FABLE_RETAIL_CTHINGOBJECT_OVERRIDES). The sprite test is
//   CThing::GetTCOfLeafType<NGraphicAppearance::CTCGraphicAppearanceSprite> (FableWin.pdb ??$GetTCOfLeafType@VCTCGraphicAppearanceSprite@
//   NGraphicAppearance@@@CThing@@QAE_NPAPAVCTCGraphicAppearanceSprite@NGraphicAppearance@@@Z 0x01D87B00, in thing_object's COMDAT run; one PDB
//   set), expanded as retail does: the UsingComponents test (bit 92 TCI_GRAPHIC_APPEARANCE_BASIC_COMPONENT, `test [esi+28h],10000000h`),
//   LowerBound 0x0040F020, StatGetClassTypeName() built first (`push -1 ; push 0x0123BCA0`), the GetClassTypeName virtual (+0x58), the
//   inline CCharString::operator== into bl, both temporaries destroyed, then SetRotationAngle 0x0077C490 on the component.
// Callees (all PDB spellings): ?SetScale@CTCGraphicAppearance@NGraphicAppearance@@QAEXM@Z 0x004BFA50 (SetMainGraphic inline: the 14-byte
//   CEngineGraphic copy into +0x44), ?OnCreate@CThingGameObject@@MAE_NXZ 0x00838A40, ?ValidateInitialisation@CThingPhysical@@IAE_NXZ
//   0x006A4D60 (declared by the existing FABLE_RETAIL_CREATURE_ONCREATE_PASS27 opt-in, declarations only in CThingPhysical.h), the CVectorMap
//   LowerBound 0x0040F020, ??0CCharString@@QAE@PBDJ@Z 0x0099EBF0, Compare 0x00411570, ??1CCharString@@QAE@XZ 0x0099EAE0,
//   ?SetRotationAngle@CTCGraphicAppearanceSprite@NGraphicAppearance@@QAEXM@Z 0x0077C490; data ?DELTA_NOTIONAL_ZERO@@3MB 0x0129BA3C,
//   ?ConstantFPS@CMainGameComponent@@1JA 0x01375550 (through the inline GetConstantFPS), 1.0f 0x0122DED8.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCLASS_CTOR
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_ORIGINAL_VTABLE
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTHING_GETTCOFLEAFTYPE
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CREATURE_ONCREATE_PASS27
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGGAMEOBJECT_OVERRIDES
#define FABLE_RETAIL_CDEFPOINTER_RELEASE_SELFDELETING_POINTEE
#define FABLE_RETAIL_CIVCOUNTEDPOINTEEBASE_RELEASE_DELETES
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CRESOURCE
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_CTHINGOBJECTDEF_VALIDATE
#define FABLE_RETAIL_CTHINGOBJECT_DEFINITION
#define FABLE_RETAIL_CTHINGOBJECT_OVERRIDES
#define FABLE_RETAIL_CTCGRAPHICAPPEARANCE_MOVEMENT
#define FABLE_RETAIL_CTCGRAPHICAPPEARANCE_SETMAINGRAPHIC
#define FABLE_RETAIL_CTCGRAPHICAPPEARANCESPRITE_PASS22
#define FABLE_RETAIL_CTCGRAPHICAPPEARANCESPRITE_ROTATION
#include "fable_string.h"
#include "engine/CThingObject.h"
#include "engine/NGraphicAppearance_CTCGraphicAppearance.h"
#include "engine/NGraphicAppearance_CTCGraphicAppearanceSprite.h"
#include "engine/CMainGameComponent.h"

extern const float DELTA_NOTIONAL_ZERO;                                  // 0x0129BA3C ?DELTA_NOTIONAL_ZERO@@3MB

bool CThingObject::OnCreate()
{
    if (Dead)
        return false;
    DiesOff = false;
    NGraphicAppearance::CTCGraphicAppearance* appearance = PTCGraphicAppearance;
    if (appearance) {
        appearance->SetMainGraphic(PeekDefinition().Graphic);
        appearance->SetScale(Scale);
    }
    if (!CThingGameObject::OnCreate() || !ValidateInitialisation())
        return false;
    DieOffTimer = PeekDefinition().DieOffTimer;
    DiesOff = DieOffTimer > 0;
    NGraphicAppearance::CTCGraphicAppearanceSprite* sprite;
    if (PeekDefinition().RotationTime > DELTA_NOTIONAL_ZERO && GetTCOfLeafType(&sprite))
        sprite->SetRotationAngle(1.0f / (CMainGameComponent::GetConstantFPS() * PeekDefinition().RotationTime));
    return true;
}
