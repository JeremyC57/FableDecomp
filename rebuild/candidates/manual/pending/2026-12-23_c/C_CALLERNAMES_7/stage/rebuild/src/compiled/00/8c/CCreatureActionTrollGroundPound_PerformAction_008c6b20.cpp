// CCreatureAction_TrollGroundPound::PerformAction() -- with the troll's area-of-effect sub-def: create its trap at the troll and trigger it, create its explosion, and for a positive radius create a physical obstruction with the def's life time; trap and explosion spare the troll
// Leaf: ?PerformAction@CCreatureAction_TrollGroundPound@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008C6B20.
// Callees: CDefClassBase::GetSubDef<CAreaOfEffectAttackDef> 0x008C79B0, CVectorMap::LowerBound 0x0040F020 (component lookup).
// Model: the shared headers; the bodies of GetSubDef and LowerBound come from them and are visible, so VC7.1 knows that the out pointers do
//   not escape and shares the frame slots, as retail does.
#define FABLE_RETAIL_CTCSHOTDEFINITIONBASE_COLLISION
#define FABLE_RETAIL_CTHING_TCDRIVER
#define FABLE_RETAIL_CTCTRAPBASE
#define FABLE_RETAIL_CTHINGOBJECT_CREATE
#define FABLE_RETAIL_CTCDPHYSICALOBSTRUCTION_CREATE
#define FABLE_RETAIL_CCREATUREACTION_TROLLGROUNDPOUND_PERFORMACTION
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_BODY
#define FABLE_RETAIL_CDEFPOINTER_CDEFCLASSBASE_RELEASE_SIZE_BODY
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COMPARE_NULL_INT
#define FABLE_RETAIL_CINTELLIGENTPOINTER_DEREFERENCE
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CCREATUREACTIONBASE_FULL_MEMBERS
#define FABLE_RETAIL_CCOMBATACTIONBASE_MELEE
#define FABLE_RETAIL_CCOMBATACTIONBASE_INITIALISE
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CRESOURCELIST
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CDefPointer.h"
#include "engine/CCountedPointer.h"
#include "stlport/fable_containers.h"
#include "engine/ThingAlive.h"
#include "engine/CThing.h"
#include "engine/CTCBase.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CThingBaseDef.h"
#include "engine/CDefinitionManager.h"
#include "engine/CCreatureActionBase.h"
#include "engine/CCombatActionBase.h"
#include "engine/CAreaOfEffectAttackDef.h"
#include "engine/CTCDriverBase.h"
#include "engine/CTCDExplosion.h"
#include "engine/CTCDPhysicalObstruction.h"
#include "engine/CTCTrapBase.h"
#include "engine/CThingObject.h"
#include "engine/CCreatureAction_TrollGroundPound.h"

void CCreatureAction_TrollGroundPound::PerformAction()
{
    CDefPointer<const CAreaOfEffectAttackDef> def;
    if (PCreature->PeekBaseDef().GetSubDef(&def)) {
        if (def->TrapIndex) {
            C3DVector position = PCreature->GetPos();
            CThing* trap = CThingObject::Create(def->TrapIndex, position, PCreature->GetPlayerNumber(), 0, 0, "");
            CTCTrapBase* trap_tc;
            trap->GetTC(TCI_TRAP, &trap_tc);
            trap_tc->SetThingAsImmune(*PCreature);
            trap_tc->ManualTrigger();
        }
        if (def->ExplosionIndex) {
            C3DVector position = PCreature->GetPos();
            CThing* explosion = CTCDExplosion::Create(def->ExplosionIndex, position);
            CTCDExplosion* explosion_tcd;
            if (explosion->HasTC(TCI_EXPLOSION))
                explosion_tcd = static_cast<CTCDExplosion*>(&explosion->GetTCDriver());
            explosion_tcd->SetThingAsImmune(*PCreature);
        }
        if (def->ObstructionRadius > 0.0001f) {
            C3DVector position = PCreature->GetPos();
            CThing* obstruction = CTCDPhysicalObstruction::Create(position, position, def->ObstructionRadius);
            if (obstruction) {
                CTCDPhysicalObstruction* obstruction_tcd;
                if (obstruction->HasTC(TCI_PHYSICAL_OBSTRUCTION))
                    obstruction_tcd = static_cast<CTCDPhysicalObstruction*>(&obstruction->GetTCDriver());
                obstruction_tcd->SetLifeTimeSeconds(def->ObstructionLifeTime);
            }
        }
    }
}
