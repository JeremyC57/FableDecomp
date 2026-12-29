// CCreatureAction_SnapDragon::PerformAction() -- at the dragon's mouth (at the height of the dragon) create an obstruction for 1.5 seconds that ignores the dragon, then the explosion THING_EXPLOSION_JACK_DRAGON_BITE 2.5 units back from the mouth, to which the dragon is immune
// Leaf: ?PerformAction@CCreatureAction_SnapDragon@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008F5060, length 445 bytes.
// Callees: CBaseIntelligentPointer constructor 0x00A01B10 / GetPItem 0x00A01B50 / SetPItem 0x00A01B90 / destructor 0x00A01C10, CThing::GetPos 0x004C73D0,
//          CTCDPhysicalObstruction::Create 0x007FD4B0 / SetLifeTimeSeconds 0x007FD3D0, std::vector<CIntelligentPointer<CThing> >::push_back 0x004AD520,
//          CTCGraphicAppearance::GetDummyObject 0x004C08C0, CTCPhysicsBase::GetFacingVector (class table 0x0125D2C4 slot 70),
//          CGameDefinitionManager::Get 0x0044C6B0, CDefinitionManager::GetDefGlobalIndexFromName 0x009AD410, CTCDExplosion::Create 0x0080C500 / SetThingAsImmune 0x0080CBF0.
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
#define FABLE_RETAIL_CTHING_HASTC_FORCEINLINE
#define FABLE_RETAIL_SCORPION_KING_ACTIVATE_PASS30   // the GetTCDriver<CTCDPhysicalObstruction> copy takes the size-mode body of its home 0x007890EA
#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COMPARE_NULL_INT
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CRIGHTHANDEDSET
#define FABLE_RETAIL_CTCDPHYSICALOBSTRUCTION_CREATE
#define FABLE_RETAIL_CTCDPHYSICALOBSTRUCTION_IGNORE_VECTOR
#define FABLE_RETAIL_CINTELLIGENTPOINTER_DEREFERENCE
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_PUSHBACK_OUTOFLINE
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTCGRAPHICAPPEARANCE
#define FABLE_RETAIL_CTCGRAPHICAPPEARANCE_DUMMYOBJECT
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CCREATUREACTIONBASE_FULL_MEMBERS
#define FABLE_RETAIL_CCREATUREACTIONBASE_PCREATURE
#define FABLE_RETAIL_KRAKEN_ROAR
#define FABLE_RETAIL_CCREATUREACTION_SNAPDRAGON_VIRTUAL_MODEL
#define FABLE_RETAIL_CTCSHOTDEFINITIONBASE_COLLISION
#define FABLE_RETAIL_CTCDEXPLOSION_CREATE_START_END
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER
#define FABLE_RETAIL_CRESOURCELIST
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/C3DVector.h"
#include "engine/CRightHandedSet.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CDefPointer.h"
#include "engine/CThing.h"
#include "engine/CTCBase.h"
#include "engine/CTCPhysicsBase.h"
#include "engine/ThingAlive.h"
#include "engine/CTCDriverBase.h"
#include "engine/CTCDPhysicalObstruction.h"
#include "engine/CThingCreatureBase.h"
#include "engine/NGraphicAppearance_CTCGraphicAppearance.h"
#include "engine/CDefinitionManager.h"
#include "engine/CGameDefinitionManager.h"
#include "engine/CTCDExplosion.h"
#include "engine/CCreatureAction_SnapDragon.h"

void CCreatureAction_SnapDragon::PerformAction()
{
    C3DVector mouth_pos = PCreature->GetPos();
    CRightHandedSet orientation;
    PCreature->GetTCGraphicAppearance()->GetDummyObject("DRAGON_MOUTH_DUMMY", 0, 0, mouth_pos, orientation, 1.0f);
    mouth_pos.Z = PCreature->GetPos().Z;
    CThing* obstruction = CTCDPhysicalObstruction::Create(mouth_pos, PCreature->GetPos(), 1.5f);
    if (obstruction) {
        CTCDPhysicalObstruction* ptcd_obstruction = 0;
        obstruction->GetTCDriver(&ptcd_obstruction);
        ptcd_obstruction->SetLifeTimeSeconds(1.5f);
        ptcd_obstruction->ThingsToIgnoreObstruction.push_back(PCreature.Get());
    }
    long explosion_def = CGameDefinitionManager::Get().GetDefGlobalIndexFromName("THING_EXPLOSION_JACK_DRAGON_BITE");
    C3DVector explosion_pos = mouth_pos - PCreature->GetPhysicsTC()->GetFacingVector() * 2.5f;
    CThing* explosion = CTCDExplosion::Create(explosion_def, explosion_pos, PCreature->GetPos());
    if (explosion) {
        CTCDExplosion* ptcd_explosion;
        explosion->GetTCDriver(&ptcd_explosion);
        ptcd_explosion->SetThingAsImmune(*PCreature);
    }
}
