// CTCBuyableHouse::Evict() -- pay the money bags to the hero, then for every villager whose home or work is this house: clear that link (no longer game-state persisted), detach it from its shop and from the village
// Leaf: ?Evict@CTCBuyableHouse@@AAEXXZ
// Plan phase 5 (2026-11-05), CIntelligentPointer wave: the local CBaseIntelligentPointer / CIntelligentPointer stand-ins replaced by the shared engine/CIntelligentPointer.h, retail (byte-packed) branch FABLE_RETAIL_CINTELLIGENTPOINTER (Ego_r.pdb: vptr +0x0, PData +0x4; ctor 0x00A01B10, dtor 0x00A01C10, GetPItem 0x00A01B50, SetPItem 0x00A01B90).
// Retail 0x006C0FD0, 384 bytes, `ret`.
// Callees: CTCBuyableHouse::DestroyMoneyBags(bool) 0x006C0580, CVectorMap::LowerBound 0x0040F020 (interfaces 0x23, 0x90),
// the 0x23 component's village accessor 0x007EE540, malloc 0x00BFEA0E / free 0x00BFEA14 (the list sentinel),
// copy_if<list iterator, back_insert_iterator<list<CIntelligentPointer<CThingAICreature>>>, HasBuildingAsHomeOrWork>
// 0x006C1ED0 (`__fastcall`, hidden result in ecx), CBaseIntelligentPointer::GetPItem 0x00A01B50, CThingAICreature::SetHomeBuilding
// 0x00512210 / SetWorkBuilding 0x00512260 (CThingBuilding*), CThing::SetAsGameStatePersisted(bool) 0x004C7880,
// CTCShopKeeper::DetachFromShop 0x00799000, CTCVillage::DetachFromDummyVillager(CThing*) 0x0065B2C4, list::clear 0x00510D40.
// Layout: CTCBase ParentThing +4; the village's resident list (sentinel pointer) +0x2C; CThingAICreature home pointer
// +0x168, work pointer +0x170, flag byte +0x92 (bit 4: persisted-by-house); CThing bitset +0x20, map +0x44.
// Shape: the residents are collected into a one-word STLport list local (sentinel malloc'd inline, cleared and freed
// inline at the end) through copy_if with the house predicate (back_insert_iterator has a user ctor, so copy_if returns it
// through a hidden pointer); the 0x23 component is a named local (an unnamed GetTC result moves its key to a second slot);
// the walk caches the end pointer in a frame local.
// Name fix (agentNF6 2026-11-10): CTCVillageMember::GetPVillage 0x007EE540 is ?GetPVillage@CTCVillageMember@@QBEPAVCTCVillage@@XZ (Ego_r.pdb / FableWin.pdb), was GetVillage.
// Name fix (agentNFB12 2026-12-08, D-NFB11-2 / T3 nf303): the callees 0x00512210 / 0x00512260 bind their selves ?SetHomeBuilding@ /
// ?SetWorkBuilding@CThingAICreature@@QAEXPAVCThingBuilding@@@Z (Ego_r.pdb + FableWin.pdb), were the stand-ins SetHome / SetWorkplace(CThing*);
// the members are the PDB's HomeBuilding / WorkBuilding.
#include "fable_compiler.h"
class CTCBase;
class CBaseObject;
class CThing;
class CThingBuilding;
enum ETCInterfaceType { };                                   // CTCBase interface type (values unused here)
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_LIST_CLEAR_OUTOFLINE      // 0x00510D40
#define FABLE_RETAIL_STLP_BACK_INSERTER
#include "stlport/fable_containers.h"
template <class K, class V> class CKeyPairCompareLess;
template <class K, class V, class TCompare> class CVectorMap;
template <> class CVectorMap<ETCInterfaceType, CTCBase*, CKeyPairCompareLess<ETCInterfaceType, CTCBase*> > { public:
    typedef std::pair<ETCInterfaceType, CTCBase*> SEntry;
    SEntry* first;
    SEntry* last;
    SEntry* LowerBound(const ETCInterfaceType& type);               // 0x0040F020
};
typedef CVectorMap<ETCInterfaceType, CTCBase*, CKeyPairCompareLess<ETCInterfaceType, CTCBase*> > CInterfaceMap;
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#include "engine/CIntelligentPointer.h"
class CThing { public:
    unsigned char m_pad00[0x20];
    unsigned long m_presentBits[9];                     // +0x20
    CInterfaceMap m_interfaces;                         // +0x44
    void SetAsGameStatePersisted(bool persisted);       // 0x004C7880
    FABLE_FORCEINLINE unsigned long HasTC(long type) const { return m_presentBits[type >> 5] & (1UL << (type & 31)); }
    template <class T> FABLE_FORCEINLINE T* GetTC(long type)
    {
        ETCInterfaceType key = (ETCInterfaceType)(type);
        CInterfaceMap* map = &m_interfaces;
        CInterfaceMap::SEntry* it = map->LowerBound(key);
        return (T*)((it == map->last || type < it->first) ? map->last : it)->second;
    }
};
class CThingAICreature : public CThing { public:
    unsigned char           _pad4c[0x92 - 0x4c];
    unsigned char           m_flags92;                  // +0x92 (bit 4)
    unsigned char           _pad93[0x168 - 0x93];
    CBaseIntelligentPointer HomeBuilding;               // +0x168 (Ego_r.pdb: CIntelligentPointer<CThingBuilding>)
    CBaseIntelligentPointer WorkBuilding;               // +0x170 (Ego_r.pdb: CIntelligentPointer<CThingBuilding>)
    void SetHomeBuilding(CThingBuilding* building);     // 0x00512210 (out-of-line COMDAT)
    void SetWorkBuilding(CThingBuilding* building);     // 0x00512260 (out-of-line COMDAT)
};
typedef std::list<CIntelligentPointer<CThingAICreature> > CCreatureList;
namespace std {
template <class _InputIter, class _OutputIter, class _Predicate>
_OutputIter __fastcall copy_if(_InputIter first, _InputIter last, _OutputIter result, _Predicate pred);   // 0x006C1ED0 for the list below
}
class HasBuildingAsHomeOrWork { public:
    CThing* Building;
};
class CTCVillage { public:
    unsigned char _pad00[0x2c];
    const CCreatureList& PeekVillagePeople() const { return VillagePeople; }
    CCreatureList VillagePeople;                        // +0x2c (Ego_r.pdb)
    void DetachFromDummyVillager(CThing* villager);     // 0x0065B2C4
};
class CTCVillageMember { public:
    CTCVillage* GetPVillage() const;                           // 0x007EE540
};
class CTCShopKeeper { public:
    void DetachFromShop();                              // 0x00799000
};
class CTCBuyableHouse {
public:
    void*   __vftable;                                  // +0x00
    CThing* ParentThing;                                // +0x04
    private:
    void DestroyMoneyBags(bool giveToHero);
    public:
             // 0x006C0580
    private:
    void Evict();
    public:
};

void CTCBuyableHouse::Evict()
{
    DestroyMoneyBags(true);
    CThing* house = ParentThing;
    if (house->HasTC(0x23)) {
        CTCVillageMember* member = house->GetTC<CTCVillageMember>(0x23);
        CTCVillage* village = member->GetPVillage();
        if (village) {
            CCreatureList residents;
            HasBuildingAsHomeOrWork pred;
            pred.Building = house;
            std::copy_if(village->PeekVillagePeople().begin(), village->PeekVillagePeople().end(), std::back_inserter(residents), pred);
            CCreatureList::iterator end = residents.end();
            for (CCreatureList::iterator it = residents.begin(); it != end; ++it) {
                CThingAICreature* creature = (CThingAICreature*)(*it).GetPItem();
                if (creature) {
                    if (((CThing*)creature->HomeBuilding.GetPItem()) == house) {
                        creature->SetHomeBuilding(0);
                        creature->SetAsGameStatePersisted(false);
                        creature->m_flags92 &= ~0x10;
                    }
                    if (((CThing*)creature->WorkBuilding.GetPItem()) == house) {
                        creature->SetWorkBuilding(0);
                        creature->SetAsGameStatePersisted(false);
                        creature->m_flags92 &= ~0x10;
                    }
                    if (creature->HasTC(0x90))
                        creature->GetTC<CTCShopKeeper>(0x90)->DetachFromShop();
                    village->DetachFromDummyVillager(creature);
                }
            }
        }
    }
}