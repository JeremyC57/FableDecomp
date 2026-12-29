// Leaf: ?UpdateBeamExplosion@CTCKraken@@AAEXXZ
// CTCKraken::UpdateBeamExplosion() -- while the target and the beam effect live and the kraken's beam-explosion interval has passed, spawns KRAKEN_BEAM_EXPLOSION along the beam from the mouth dummy (or the effect's own facing) and, when the beam has no line of sight to its end, a BEAM_HIT effect at the hit point
// Retail: Fable.exe (TLC, VC7.1) @ 0x007FBE50, 955 bytes (+ int3 padding), plain `ret`, speed TU (no pragmas, no frame pointer).
// Callees: CWorld::GetFrame 0x0049D870, CBaseIntelligentPointer::GetPItem 0x00A01B50, CThing::GetPos 0x004C73D0,
//   CCharString 0x0099EBF0 / ~CCharString 0x0099EAE0, CTCGraphicAppearance::GetDummyObject 0x004C08C0, physics slot 70 (+0x118)
//   GetFacingVector, CTCBase GetDefinitionManager 0x006869D0, CDefinitionManager::GetDefGlobalIndexFromName 0x009AD410, CTCDExplosion::Create
//   0x0080C500 (`__fastcall`), CTCDExplosion::SetThingAsImmune 0x0080CBF0, CTCKraken::AddStrikeExplosion 0x007FBA20,
//   GetSubDef 0x00669580 / GetEffectFromString 0x00669D30 (shared bodies visible and out of line, as in StartBeamEffect 0x007FB6A0),
//   CTCBase::GetWorld 0x00686A70 (the world's current game camera +0x34, slot 10, hands back the camera manager), NCameraModes::CTools::IsLineOfSight
//   0x00877C40, CTCDParticleEmitter::Create 0x006E0880 (`__fastcall`). Global 0x013BAF10 = frame of the last beam explosion.
// Strings: "MOUTH_DUMMY" 0x0126FA88, "KRAKEN_BEAM_EXPLOSION" 0x01272098, "BEAM_HIT" 0x0127208C; -1.0f at 0x0122DEE0.
// The beam direction * length product is written twice (the end position of the explosion and the end of the line-of-sight test); VC7.1 keeps it in the frame.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTHING_TCDRIVER
#define FABLE_RETAIL_CTHING_GETTCDRIVER
#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COMPARE_NULL_INT
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CRIGHTHANDEDSET
#define FABLE_RETAIL_CINTELLIGENTPOINTER_DEREFERENCE
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_CSPECIALEFFECTSDEF_TYPENAME
#define FABLE_RETAIL_CSPECIALEFFECTSDEF_GETEFFECT_BODY
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_NOINLINE
#define FABLE_RETAIL_CDEFPOINTER_CDEFCLASSBASE_RELEASE_SIZE_BODY
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTCGRAPHICAPPEARANCE
#define FABLE_RETAIL_CTCGRAPHICAPPEARANCE_DUMMYOBJECT
#define FABLE_RETAIL_CTCSHOTDEFINITIONBASE_COLLISION
#define FABLE_RETAIL_CTCDEXPLOSION_CREATE_START_END
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CAIGAMECAMERABASE
#define FABLE_RETAIL_CGAMECAMERAMANAGER_FULL
#define FABLE_RETAIL_CGAMECAMERAMANAGER_CONST_ACCESSORS
#define FABLE_RETAIL_CCAMERA_CTORS
#define FABLE_RETAIL_NCAMERAMODES_CTOOLS_CTOR
#define FABLE_RETAIL_CTCDPARTICLEEMITTER_CREATE
#define FABLE_RETAIL_NCAMERAMODES_CTOOLS_PASS22_LOS
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/C3DVector.h"
#include "engine/CRightHandedSet.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CDefPointer.h"
#include "engine/CThing.h"
#include "engine/CTCBase.h"
#include "engine/CTCPhysicsBase.h"
#include "engine/CThingCreatureBase.h"
#include "engine/NGraphicAppearance_CTCGraphicAppearance.h"
#include "engine/CDefinitionManager.h"
#include "engine/CGameDefinitionManager.h"
#include "engine/CDefClassBase.h"
#include "engine/CThingBaseDef.h"
#include "engine/CSpecialEffectsDef.h"
#include "engine/CDefClassBase_GetSubDef.h"
#include "engine/CTCDriverBase.h"
#include "engine/CTCDExplosion.h"
#include "engine/CTCDParticleEmitter.h"
#include "engine/CWorld.h"
#include "engine/CAIGameCameraBase.h"
#include "engine/CGameCameraManager.h"
#include "engine/NCameraModes_CTools.h"
#include "engine/ThingAlive.h"
#include "engine/CKrakenDef.h"
#include "engine/CTCKraken.h"

extern long g_LastBeamExplosionFrame;                 // 0x013BAF10

void CTCKraken::UpdateBeamExplosion()
{
    long now = CWorld::GetFrame();
    if (!IS_THING_ALIVE(PTarget))
        return;
    if (now - g_LastBeamExplosionFrame <= PKrakenDef->TicksBetweenBeamExplosions)
        return;
    if (!IS_THING_ALIVE(PBeamWeaponEffect))
        return;
    float range;
    if (Mode == 4)
        range = PKrakenDef->BeamMouthDistLow;
    else
        range = PKrakenDef->BeamMouthDistHigh;
    C3DVector start = PBeamWeaponEffect->GetPos();
    C3DVector dir;
    CRightHandedSet orientation;
    if (!ParentThing->GetTCGraphicAppearance()->GetDummyObject("MOUTH_DUMMY", 0, 0, start, orientation, 1.0f)) {
        dir = PBeamWeaponEffect->GetPhysicsTC()->GetFacingVector();
        start = PBeamWeaponEffect->GetPos();
    } else {
        dir = orientation.GetUp() * -1.0f;
    }
    float length = range + PKrakenDef->BeamExplosionRadius;
    CThing* explosion = CTCDExplosion::Create(GetDefinitionManager().GetDefGlobalIndexFromName("KRAKEN_BEAM_EXPLOSION"),
                                              start + dir * range, start + dir * length);
    if (explosion) {
        CTCDExplosion* ptcd_explosion;
        explosion->GetTCDriver(&ptcd_explosion);
        ptcd_explosion->SetThingAsImmune(*ParentThing);
        AddStrikeExplosion(explosion);
        g_LastBeamExplosionFrame = now;
    }
    CDefPointer<const CSpecialEffectsDef> effects;
    long effectType = 0;
    if (ParentThing->GetPBaseDef()->GetSubDef(&effects) &&
        effects->GetEffectFromString("BEAM_HIT", effectType)) {
        const CGameCameraManager* cameras;
        GetWorld().GetGameCamera()->GetCameraManager(&cameras);
        C3DVector hitPos;
        C3DVector hitNormal;
        float distance;
        const CThing* hitThing;
        if (!cameras->GetCameraTools().IsLineOfSight(start, start + dir * length, hitPos, hitNormal, distance, &hitThing, NCameraModes::CTools::TEST_ALL, false))
            CTCDParticleEmitter::Create(effectType, hitPos, false);
    }
}
