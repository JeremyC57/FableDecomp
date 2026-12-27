// CAIStateGroup_BoastingCrowdMember::IsStillValid() -- still valid while the boaster is alive, its crowd component (interface 0x74) is in an active state (neither 0 nor 10) and that component's hero (PHero) is alive
// Leaf: ?IsStillValid@CAIStateGroup_BoastingCrowdMember@@MBE_NXZ
// Plan phase 3 (2026-11-04), CVectorMap wave: the local CVectorMap / CKeyPairCompareLess / CArray / STLport stand-ins replaced by the shared engine/CVectorMap.h (Ego_r: CVectorMap<K,V,CompareType> derives CArray<pair<K,V> >, Compare +0x0C, Dirty +0x0D); map ends read through the inherited end(). Also: map pointer made const (the row grades the const LowerBound) re-padded by-value maps +8.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0095E870, length 134 bytes (+ int3 padding).
// Callees: CBaseIntelligentPointer::GetPItem @ 0x00A01B50 (three times on the boaster pointer at +0x14, once on
// the component's pointer at +0x24), the interface-map lower bound @ 0x004365B0 (a second instantiation of the
// 0x0040F020 CVectorMap::LowerBound; interface 0x74 = bitset word 3 bit 20 -> `test dword ptr [eax+2Ch],100000h`).
// Shape: one `&&` chain returned through the full register (`mov eax,1`) with the shared
// `xor eax,eax` tail; the dead flag is bit 0 of the thing's byte at +0x91; the boaster pointer's address is
// formed once into esi and re-fetched for every use; the lookup is the out-parameter PeekTC
// of engine/CThing.h, whose bool is tested.
// Classes: engine/CAIStateGroup_BoastingCrowdMember.h (PCrowdThing +0x14, a CIntelligentPointer<CThing>) and engine/CTCCreatureGroupBoastingCrowd.h.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUPBASE_GETCREATURE
#define FABLE_RETAIL_CAIBRAIN_GETCREATURE
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_CQUESTMANAGER
#define FABLE_RETAIL_CTCBOASTINGCROWDCONTROL
#define FABLE_RETAIL_CROWD_STATE_PASS33
#include "fable_compiler.h"
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/fable_ai_action_enums.h"
#include "engine/C3DVector.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CThing.h"
#include "engine/CTCBase.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CThingAICreature.h"
#include "engine/CAIStateGroupBase.h"
#include "engine/CAIBrain.h"
#include "engine/ThingAlive.h"
#include "engine/CQuestManager.h"
#include "engine/CTCCreatureGroupBoastingCrowd.h"
#include "engine/CAIStateGroup_BoastingCrowdMember.h"

// ?IsActive@CTCCreatureGroupBoastingCrowd@@QBE_NXZ (both PDBs, public), expanded here.
inline bool CTCCreatureGroupBoastingCrowd::IsActive() const { return CrowdState != EBCS_OFFLINE && CrowdState != EBCS_HERO_ATTACKED_CROWD; }
// ?PeekPHero@CTCCreatureGroupBoastingCrowd@@QBEPAVCThing@@XZ (both PDBs, public), expanded here.
inline CThing* CTCCreatureGroupBoastingCrowd::PeekPHero() const { return PHero.Get(); }

bool CAIStateGroup_BoastingCrowdMember::IsStillValid() const
{
    const CTCCreatureGroupBoastingCrowd* crowd;
    return PCrowdThing.Get() && !PCrowdThing->IsDead() && PCrowdThing.Get()->PeekTC(TCI_CREATURE_GROUP_BOASTING_CROWD, &crowd)
        && crowd->IsActive() && IS_THING_ALIVE(crowd->PeekPHero());
}
