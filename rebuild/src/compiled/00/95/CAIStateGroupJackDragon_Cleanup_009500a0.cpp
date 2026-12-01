// CAIStateGroup_JackDragon::Cleanup() -- kill the invisible helper creature if it is still alive.
// Leaf: ?Cleanup@CAIStateGroup_JackDragon@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009500A0, length 49 bytes.
// Callees: CBaseIntelligentPointer::GetPItem @ 0x00A01B50 (three times, on PInvisibleBodgeCreature at +0x44),
// CThing::Kill(bool) @ 0x004C9B80.
//
// Shape: the landed IS_THING_DEAD pattern (GetPItem null, then the dead bit +0x91 & 1) guards a
// `GetPItem()->Kill(true)`; `this` is only needed to form the member address (`lea esi,[ecx+44h]`).
// NF565 (2026-12-01, NF554 slot-named row, slot 9 of vftable 0x0128C170): onto engine/CAIStateGroup_JackDragon.h (FABLE_RETAIL_CAISTATEGROUP_JACKDRAGON), the PDB member ?Cleanup@CAIStateGroup_JackDragon@@UAEXXZ
//   (Ego_r.pdb + FableWin.pdb vftable twins name it at slot 9); NF563-2: retail slots 8 / 10 agree_pdb (evidence/identity/slots_pool.txt).
//   Was the row-local model's stand-in self ?Cleanup@CAIStateGroup_JackDragon@@QAEXXZ.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUPBASE_GETCREATURE
#define FABLE_RETAIL_CAIBRAIN_GETCREATURE
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CCOUNTEDPOINTER_VISIBLE_CALLED_CTOR
#define FABLE_RETAIL_CCOUNTEDPOINTER_VISIBLE_CALLED_DTOR
#define FABLE_RETAIL_STLP_VECTOR_PUSHBACK_OUTOFLINE
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COMPARE_NULL_INT
#define FABLE_RETAIL_CJACKDRAGONDEF
#define FABLE_RETAIL_CAISTATEGROUP_JACKDRAGON
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/C3DVector.h"
#include "engine/CDefPointer.h"
#include "engine/CSubDefClassBase.h"
#include "engine/CJackDragonDef.h"
#include "engine/CTCBase.h"
#include "engine/CTCPhysicsBase.h"
#include "engine/CThing.h"
#include "engine/CThingBaseDef.h"
#include "engine/CDefinitionManager.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CCountedPointer.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CThingAICreature.h"
#include "engine/CAIStateGroupBase.h"
#include "engine/CAIBrain.h"
#include "engine/CCreatureActionBase.h"
#include "engine/CCombatActionBase.h"
#include "engine/ThingAlive.h"
#include "engine/CAIStateGroup_JackDragon.h"

void CAIStateGroup_JackDragon::Cleanup()
{
    if (PInvisibleBodgeCreature.Get() != 0) {
        if (!PInvisibleBodgeCreature.Get()->IsDead())
            PInvisibleBodgeCreature.Get()->Kill(true);
    }
}
