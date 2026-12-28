// CAIStateGroup_MazeShieldedChase::Cleanup() -- clear the target pointer held by the creature's interface-8 (targeting) component
// Leaf: ?Cleanup@CAIStateGroup_MazeShieldedChase@@UAEXXZ
// Plan phase 3 (2026-11-04), CVectorMap wave: the local CVectorMap / CKeyPairCompareLess / CArray / STLport stand-ins replaced by the shared engine/CVectorMap.h (Ego_r: CVectorMap<K,V,CompareType> derives CArray<pair<K,V> >, Compare +0x0C, Dirty +0x0D); map ends read through the inherited end().
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00954900, length 124 bytes (+ int3 padding).
// Callees: CVectorMap::LowerBound @ 0x0040F020 (inlined interface lookup, type 8, `mov ecx,[eax+20h] ; test ch,1`),
// CBaseIntelligentPointer ctor/SetPItem/GetPItem/dtor @ 0x00A01B10/0x00A01B90/0x00A01B50/0x00A01C10. Vtable
// 0x0123E7D8 = CIntelligentPointer<CThingCreatureBase>.
//
// Shape: the out-parameter GetInterface with its result ignored (the arms join in esi; the miss arm reads the
// never-written local from the key slot), then `component->m_target = CIntelligentPointer<CThingCreatureBase>(0)`
// through the stack temporary that shares the key's 8-byte frame slot (base ctor, push 0, vtable, SetPItem; copied
// with SetPItem(GetPItem()) into the member at +0x40; base destructor). The component class (interface type 8) is
// not identified: descriptive names.
// NF565 (2026-12-01, NF554 slot-named row, slot 9 of vftable 0x0128C260): onto engine/CAIStateGroup_MazeShieldedChase.h (VIRTUAL_MODEL), the PDB member ?Cleanup@CAIStateGroup_MazeShieldedChase@@UAEXXZ
//   (Ego_r.pdb + FableWin.pdb vftable twins name it at slot 9); NF563-2: retail slots 8 / 10 agree_pdb (evidence/identity/slots_pool.txt).
//   Was the row-local model's stand-in self ?Cleanup@CAIStateGroup_MazeShieldedChase@@QAEXXZ.
//   The creature is the header's GetCreature() (PBrain +0x04, CAIBrain Creature +0x18); the temporary's copy is FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
//   (GetPItem then SetPItem, not the implicit member-wise copy). The interface-8 component keeps HEAD's descriptive CTCTargeting model.
#define FABLE_RETAIL_TARGET_CREATURE_POINTER_OWNER_PASS32
#define FABLE_RETAIL_CAISTATEGROUP_MAZESHIELDEDCHASE_VIRTUAL_MODEL
#define FABLE_RETAIL_CAISTATEGROUP_MAZEBASE_VIRTUAL_MODEL
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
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
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/C3DVector.h"
#include "engine/CDefPointer.h"
#include "engine/CSubDefClassBase.h"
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
#include "engine/CAIStateGroup_MazeShieldedChase.h"

struct CTCTargeting {                           // interface type 8 (descriptive)
    unsigned char _pad[0x40];
    CIntelligentPointer<CThingCreatureBase> m_target;   // +0x40 (descriptive)
};

void CAIStateGroup_MazeShieldedChase::Cleanup()
{
    CTCTargeting* targeting;
    GetCreature().GetTC(TCI_TARGETING, &targeting);
    targeting->m_target = CIntelligentPointer<CThingCreatureBase>(0);
}
