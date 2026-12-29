// CCreatureAction_BalverineLungeAttack::Initialise() -- starts the lunge: its animation, the balverine is no longer pushable by the hero, and a hit-on-collision component with the damage of the balverine's definition
// Leaf: ?Initialise@CCreatureAction_BalverineLungeAttack@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x008CC8E0, 214 bytes, virtual.
// Name: Ego_r.pdb and FableWin.pdb.
// Callees: CCharString(const char*, long) 0x0099EBF0 / ~CCharString 0x0099EAE0, CCombatActionBase::SetCombatAnimation 0x008574D0, CBaseIntelligentPointer::GetPItem
//   0x00A01B50, slot 84 of the physics component (SetAsPushableByHero), CThing::AddTC 0x004C9D60, CDefClassBase::GetSubDef<CBalverineBattleDef> 0x008CD0D0,
//   NBalverineCombat::SetLungedThisFrame 0x009054F0, CCombatActionBase::Initialise 0x00857520.
// Shape: the body of GetSubDef has to be in sight: VC7.1 then knows that the address of the handle is not kept, and the two strings share its slot.
#define FABLE_RETAIL_CTCHITONCOLLISION_SETTERS
#define FABLE_RETAIL_CTCHITONCOLLISION_BLOCK_SETTERS
#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_CCREATUREACTION_BALVERINELUNGEATTACK_VIRTUAL_MODEL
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
#include "engine/CTCPhysicsBase.h"
#include "engine/CTCHitOnCollision.h"
#include "engine/CBalverineBattleDef.h"
#include "engine/CCreatureAction_BalverineLungeAttack.h"

namespace NBalverineCombat { void FABLE_FASTCALL SetLungedThisFrame(); }   // 0x009054F0

void CCreatureAction_BalverineLungeAttack::Initialise()
{
    SetCombatAnimation("STRIKE_MEDIUM_LUNGE");
    PCreature->GetPhysicsTC()->SetAsPushableByHero(false);
    if (!PCreature->HasTC(TCI_HIT_ON_COLLISION)) {
        CTCHitOnCollision* collision = static_cast<CTCHitOnCollision*>(PCreature->AddTC("CTCHitOnCollision", false, 0));
        collision->SetBlockable(true);
        collision->SetPassThroughWhenHit(false);
        CDefPointer<const CBalverineBattleDef> def;
        if (PCreature->PeekBaseDef().GetSubDef(&def))
            collision->SetDamage(def->LungeAttackDamage);
    }
    NBalverineCombat::SetLungedThisFrame();
    CCombatActionBase::Initialise();
}
