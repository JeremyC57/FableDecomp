// CTCBuyableHouse::Evict() -- pay the money bags to the hero, then for every villager whose home or work is this house: clear that link (no longer game-state persisted), detach it from its shop and from the village
// Leaf: ?Evict@CTCBuyableHouse@@AAEXXZ
// Plan phase 5 (2026-11-05), CIntelligentPointer wave: the local CBaseIntelligentPointer / CIntelligentPointer stand-ins replaced by the shared engine/CIntelligentPointer.h, retail (byte-packed) branch FABLE_RETAIL_CINTELLIGENTPOINTER (Ego_r.pdb: vptr +0x0, PData +0x4; ctor 0x00A01B10, dtor 0x00A01C10, GetPItem 0x00A01B50, SetPItem 0x00A01B90).
// Retail 0x006C0FD0, 374 bytes, `ret`.
// Callees: CTCBuyableHouse::DestroyMoneyBags(bool) 0x006C0580, CVectorMap::LowerBound 0x0040F020 (interfaces 0x23, 0x90),
// the 0x23 component's village accessor 0x007EE540, malloc 0x00BFEA0E / free 0x00BFEA14 (the list sentinel),
// copy_if<list iterator, back_insert_iterator<list<CIntelligentPointer<CThingAICreature>>>, HasBuildingAsHomeOrWork>
// 0x006C1ED0 (`__fastcall`, hidden result in ecx), CBaseIntelligentPointer::GetPItem 0x00A01B50, CThingAICreature::SetHomeBuilding
// 0x00512210 / SetWorkBuilding 0x00512260 (CThingBuilding*), CThing::SetAsGameStatePersisted(bool) 0x004C7880,
// CTCShopKeeper::DetachFromShop 0x00799000, CTCVillage::DetachFromDummyVillager(CThing*) 0x0065B2C4, list::clear 0x00510D40.
// Layout: CTCBase ParentThing +4; the village's list VillagePeople +0x2C; CThingAICreature home pointer
// +0x168, work pointer +0x170, flag byte +0x92 (bit 4: LevelPersistent); CThing bitset +0x20, map +0x44.
// Shape: the residents are collected into a one-word STLport list local (sentinel malloc'd inline, cleared and freed
// inline at the end) through copy_if with the house predicate (back_insert_iterator has a user ctor, so copy_if returns it
// through a hidden pointer); the 0x23 component is a named local (an unnamed GetTC result moves its key to a second slot);
// the walk caches the end pointer in a frame local.
// Name fix (agentNF6 2026-11-10): CTCVillageMember::GetPVillage 0x007EE540 is ?GetPVillage@CTCVillageMember@@QBEPAVCTCVillage@@XZ (Ego_r.pdb / FableWin.pdb), was GetVillage.
// Name fix (agentNFB12 2026-12-08, D-NFB11-2 / T3 nf303): the callees 0x00512210 / 0x00512260 bind their selves ?SetHomeBuilding@ /
// ?SetWorkBuilding@CThingAICreature@@QAEXPAVCThingBuilding@@@Z (Ego_r.pdb + FableWin.pdb), were the stand-ins SetHome / SetWorkplace(CThing*);
// the members are the PDB's HomeBuilding / WorkBuilding.
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_ORIGINAL_CHAIN
#define FABLE_RETAIL_CTHING_LEVELPERSISTENCE
#define FABLE_RETAIL_CTCSHOPKEEPER_SHOP
#define FABLE_RETAIL_CTHING_STATEACCESS
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CTHINGAICREATURE_BUILDING_GETTERS_PASS26
#define FABLE_RETAIL_CTHINGAICREATURE_HOMEBUILDING
#define FABLE_RETAIL_CTHINGAICREATURE_SAVE
#define FABLE_RETAIL_CTHINGAICREATURE_WORKBUILDING
#define FABLE_RETAIL_CTHINGAICREATURE_RELATIONS
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COMPARE_NULL_INT
#define FABLE_RETAIL_HASBUILDINGASHOMEORWORK_PASS26
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_CTCVILLAGE
#define FABLE_RETAIL_CTCVILLAGE_PEEKVILLAGEPEOPLE
#define FABLE_RETAIL_CTCVILLAGE_DETACHFROMDUMMYVILLAGER
#define FABLE_RETAIL_STLP_LIST_CLEAR_OUTOFLINE
#define FABLE_RETAIL_STLP_BACK_INSERTER
#include "engine/CThingAICreature.h"
#include "engine/CThingBuilding.h"
#include "engine/CTCVillageMember.h"
#include "engine/CTCVillage.h"
#define FABLE_RETAIL_CTCBUYABLEHOUSE
#define FABLE_RETAIL_CTCBUYABLEHOUSE_EVICT
#include "engine/CTCBuyableHouse.h"
#define FABLE_RETAIL_CTCWIFE_MARRY            // CTCShopKeeper::DetachFromShop
#include "engine/CTCShopKeeper.h"
#define FABLE_RETAIL_UPDATE_CURFEW_PASS29     // the predicate's constructor
#include "engine/HasBuildingAsHomeOrWork.h"
#include "stlport/fable_containers.h"
namespace std {
template<class Input, class Output, class Predicate> Output FABLE_FASTCALL copy_if(Input first, Input last, Output result, Predicate pred);   // row 0x006C1ED0
}

void CTCBuyableHouse::Evict()
{
    DestroyMoneyBags(true);
    CThing& house = GetParentThing();
    CTCVillageMember* member;
    if (house.GetTC(&member)) {
        CTCVillage* village = member->GetPVillage();
        if (village) {
            std::list<CIntelligentPointer<CThingAICreature> > residents;
            std::copy_if(village->PeekVillagePeople().begin(), village->PeekVillagePeople().end(), std::back_inserter(residents), HasBuildingAsHomeOrWork(house));
            std::list<CIntelligentPointer<CThingAICreature> >::iterator end = residents.end();
            for (std::list<CIntelligentPointer<CThingAICreature> >::iterator it = residents.begin(); it != end; ++it) {
                CThingAICreature* creature = (*it).Get();
                if (creature) {
                    if (creature->GetHomeBuilding() == &house) {
                        creature->SetHomeBuilding(0);
                        creature->SetAsGameStatePersisted(false);
                        creature->SetAsLevelPersistent(false);
                    }
                    if (creature->GetWorkBuilding() == &house) {
                        creature->SetWorkBuilding(0);
                        creature->SetAsGameStatePersisted(false);
                        creature->SetAsLevelPersistent(false);
                    }
                    CTCShopKeeper* keeper;
                    if (creature->GetTC(&keeper))
                        keeper->DetachFromShop();
                    village->DetachFromDummyVillager(creature);
                }
            }
        }
    }
}
