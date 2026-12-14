// Leaf: ?SetupTurncoatSpell@CTCSpecialAbilities@@AAE_NXZ
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_CTCTURNCOAT
#define FABLE_RETAIL_CTCTURNCOATSPELL
#define FABLE_RETAIL_CTCSPECIALABILITIES_FULL
#define FABLE_RETAIL_CTCSPECIALABILITIES_USE
#define FABLE_RETAIL_CTCENEMY_ARETHINGSENEMIES
#define FABLE_RETAIL_UPDATE_NEAREST_INTERESTING
#define FABLE_RETAIL_CTHING_ISDEAD_DIRECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTHING_STATEACCESS
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COMPARE_NULL_INT
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DVECTOR_PACKED
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/C3DVector.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CThing.h"
#include "engine/CTCBase.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CTCTurncoat.h"
#include "engine/CTCTurncoatSpell.h"
#include "engine/CTCSpecialAbilities.h"
#include "engine/CTCTargetingBase.h"
#include "engine/CTCEnemy.h"
#include "engine/ThingAlive.h"

bool CTCSpecialAbilities::SetupTurncoatSpell()
{
    const CThing& parent=GetParentThing();
    if (parent.HasTC(TCI_TARGETING)) {
        CThing* target=static_cast<const CTCTargetingBase&>(parent.GetTC(TCI_TARGETING)).GetPTargetedThing();
        if (IS_THING_ALIVE(target) && (target->GetTypeFlags() & 8)
            && CTCEnemy::AreThingsEnemies(GetParentThing(), *target) && target->HasTC(TCI_TURNCOAT)) {
            CTCTurncoat& turncoat=static_cast<CTCTurncoat&>(target->GetTC(TCI_TURNCOAT));
            if (turncoat.IsTurncoatable() && !turncoat.IsTurncoated()) {
                CTCTurncoatSpell* spell=static_cast<CTCTurncoatSpell*>(Creature.AddTC("CTCTurncoatSpell",true,0));
                spell->SetPTarget(static_cast<CThingCreatureBase*>(target));
            }
        }
    }
    return false;
}
