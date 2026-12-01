// CAIStateGroup_BanditPlot::GetDiceGame() -- the dice-game component (interface 0xf1) of the village this creature's villager component belongs to, or null
// Leaf: ?GetDiceGame@CAIStateGroup_BanditPlot@@MAEPAVCTCDiceGame@@XZ
// Plan phase 3 (2026-11-04), CVectorMap wave: the local CVectorMap / CKeyPairCompareLess / CArray / STLport stand-ins replaced by the shared engine/CVectorMap.h (Ego_r: CVectorMap<K,V,CompareType> derives CArray<pair<K,V> >, Compare +0x0C, Dirty +0x0D); map ends read through the inherited end().
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009292b0, length 135 bytes (+ int3 padding).
// Callees: CVectorMap<ETCInterfaceType, CTCBase*>::LowerBound @ 0x0040F020 (two inlined GetInterface lookups:
// the creature's villager component, interface 0x23 = bitset word 1 bit 3 -> `test byte ptr [eax+24h],8`, and the
// village thing's dice game, interface 0xf1 = word 7 -> `test dword ptr [eax+3Ch],20000h`),
// GFGetPVillageInterface @ 0x007EE540 (__fastcall on the villager component, twice; the manifest's IS_THING_ALIVE
// label is propagated -- see the landed 0x0093EDF0).
// Shape: the landed GetInterface out-parameter template (`__forceinline`: two uses) inside nested ifs with one shared `return 0` tail
// (`xor eax,eax`); the villager component stays in esi for the second village call; the village's owner thing
// (+4) is read from the second call's result; the final lookup returns the component straight from the entry.
// NF565 (2026-12-01, NF554 slot-named row, slot 14 of vftable 0x0128ADB4): onto engine/CAIStateGroup_BanditPlot.h (VIRTUAL_MODEL), the PDB member ?GetDiceGame@CAIStateGroup_BanditPlot@@MAEPAVCTCDiceGame@@XZ
//   (Ego_r.pdb + FableWin.pdb vftable twins name it at slot 14); NF563-2: retail slots 13 / 15 agree_pdb (evidence/identity/slots_pool.txt).
//   Was the row-local model's stand-in self ?GetDiceGame@CAIStateGroup_BanditPlot@@QAEPAVCTCDiceGame@@XZ.
#define FABLE_RETAIL_CAISTATEGROUP_BANDITPLOT_VIRTUAL_MODEL
#define FABLE_RETAIL_CAISTATEGROUP_BANDITPLAYDICE_VIRTUAL_MODEL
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
#include "engine/CAIStateGroup_BanditPlot.h"

class CTCVillage { public:
    void*   __vftable;                          // +0x00
    CThing* Owner;                              // +0x04 (CTCBase)
};
struct CTCVillager;
class CTCVillageMember { public: CTCVillage* GetPVillage() const; };   // 0x007EE540 (Ego_r.pdb CTCVillageMember::GetPVillage, const)

CTCDiceGame* CAIStateGroup_BanditPlot::GetDiceGame()
{
    CTCVillager* villager;
    if (GetCreature().GetTC(TCI_VILLAGE_MEMBER, &villager)) {
        if (((CTCVillageMember*)villager)->GetPVillage() != 0) {
            CThing* villageThing = ((CTCVillageMember*)villager)->GetPVillage()->Owner;
            CTCDiceGame* game;
            if (villageThing->GetTC(TCI_PLOT, &game))
                return game;
        }
    }
    return 0;
}
