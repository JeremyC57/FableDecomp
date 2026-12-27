// public: virtual __thiscall CCombatAction_GenericResponseToExplosion::~CCombatAction_GenericResponseToExplosion(void)
// Leaf: ??1CCombatAction_GenericResponseToExplosion@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x0066A670.
// Name: FableWin.pdb (one PDB name set). The destructor is the implicit one: retail stores no class table in it.
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CCOMBATACTIONGENERICRESPONSETOEXPLOSION
#define FABLE_RETAIL_CCOMBATACTIONGENERICRESPONSETOEXPLOSION_IMPLICIT_DTOR
#define FABLE_RETAIL_EXPL_RESPONSE_PASS29
#include "engine/CThingCreatureBase.h"
#include "engine/CCombatAction_GenericResponseToExplosion.h"

namespace {
void EmitCCombatAction_GenericResponseToExplosionDestructor(CCombatAction_GenericResponseToExplosion* action)   // emits the implicit destructor; not a retail function
{
    action->CCombatAction_GenericResponseToExplosion::~CCombatAction_GenericResponseToExplosion();
}
}
