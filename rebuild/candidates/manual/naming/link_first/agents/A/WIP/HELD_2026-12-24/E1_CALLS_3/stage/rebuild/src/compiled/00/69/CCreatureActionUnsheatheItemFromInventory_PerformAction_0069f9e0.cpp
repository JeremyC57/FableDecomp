// CCreatureAction_UnsheatheItemFromInventory::PerformAction() -- unless the carrying component is busy: drop or remove whatever is in the primary slot (dropping weapons, letting a 0x1a component react when the item is not carried), and clear the slot; then, when the item to unsheathe is alive, prepare the weapon sheathes, put it into the carry slot its CCarryableDef names and refresh the sheathes; finally clear the melee flourish, restart the current mode and put the main player in aggressive mode
// Leaf: ?PerformAction@CCreatureAction_UnsheatheItemFromInventory@@UAEXXZ
// Plan phase 2 (2026-11-04), CVectorMap wave: the local CVectorMap / CKeyPairCompareLess / CArray / STLport stand-ins replaced by the shared engine/CVectorMap.h (Ego_r: CVectorMap<K,V,CompareType> derives CArray<pair<K,V> >, Compare +0x0C, Dirty +0x0D); map ends read through the inherited end(). By-value members re-padded to the header layout (re-padded by-value maps +8).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0069F9E0, length 596 bytes, plain `ret` (virtual).
// Callees: CBaseIntelligentPointer::GetPItem @ 0x00A01B50, CVectorMap::LowerBound @ 0x0040F020, CTCCarrying::
//          HasPendingActions @ 0x006A1270 / GetThingInPrimarySlot @ 0x006A1440 / RemoveThing @ 0x006A19B0 /
//          IsCarryingThing @ 0x006A1060 / RemoveThingFromPrimarySlot @ 0x006A1E00 / PutThingInCarrySlot @ 0x006A1F80,
//          DropWeapon(CThing*, CTCCarrying*, CThing*) @ 0x00845CE0 (__fastcall), the 0x1a component's reaction
//          @ 0x005D8E50, CTCInventoryWeapons::RemoveWeaponsFromSheathes @ 0x005C552C / RefreshSheathedWeapons @ 0x005C9962,
//          CDefClassBase::GetSubDef<CCarryableDef> @ 0x005CC10E, CTCCombat::SetMeleeFlourishValid @ 0x00733E10,
//          CTCCreatureModeManager::RestartCurrentMode @ 0x0073A840, CThing::GetPlayer @ 0x004C7A30, CPlayer::
//          IsMainPlayer @ 0x00487520 / SetAggressiveMode @ 0x00487EB0.
// Layout: retail CCreatureActionBase 0xa8 bytes (PCreature +8); this class's PItem intelligent pointer +0xa8; CThing def
//   +0x70, dead flag +0x91; CCarryableDef carry slot +0x28. Model: the landed CCreatureAction_SheatheItemToInventory::
//   PerformAction 0x0069F4F0 and CCreatureAction_GetPlateFromCupboard::PerformAction 0x00848500.
// Shape: inline GetCreature()/GetItem() accessors everywhere (retail spills &PCreature, keeps `this` in ebp); a same-TU
//   noinline GetSubDef<CCarryableDef> body (engine/CDefClassBase_GetSubDef.h, agentNF25b) keeps the carry def in edi; the def pointer is declared before the item
//   local (zero store before the GetPItem call) and its release has no null test (retail dereferences it unchecked).
#include "fable_compiler.h"
class CTCBase;
enum ETCInterfaceType { };                                   // CTCBase interface type (values unused here)
#include "engine/CVectorMap.h"
typedef CVectorMap<ETCInterfaceType, CTCBase*, CKeyPairCompareLess<ETCInterfaceType, CTCBase*> > CInterfaceMap;
class CPlayer { public:
    bool IsMainPlayer() const;                                     // 0x00487520
    void SetAggressiveMode(bool aggressive);                 // 0x00487EB0
};
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCARRYABLEDEF
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_NOINLINE   // agentNF25b: the GetSubDef<CCarryableDef> template body (0x005CC10E) kept out of line, visible to the TU
#include "fable_string.h"
#include "engine/CDefPointer.h"
#include "engine/CCarryableDef.h"
#define FABLE_RETAIL_CCARRYABLEDEF_OWNER_PASS33   // PLAN3 N2 size-mode opt-in: the GetSubDef<CCarryableDef> pick-any copy takes the home 0x005CC10E's size-mode body (162 B; was the /O2 182 B body)
#include "engine/CDefClassBase_GetSubDef.h"
class CThing { public:
    unsigned char  _pad0[0x20];
    unsigned long  m_presentBits[9];                         // +0x20
    CInterfaceMap  m_interfaces;                             // +0x44
    unsigned char  _pad54[0x1c];
    CDefClassBase* m_pDef;                                   // +0x70
    unsigned char  _pad74[0x91 - 0x74];
    unsigned char  m_flags91;                                // +0x91 bit 0: dead
    CPlayer& GetPlayer();                                    // 0x004C7A30
    template <class T> FABLE_FORCEINLINE T* GetTC(long interfaceType)
    {
        ETCInterfaceType type = (ETCInterfaceType)(interfaceType);
        CInterfaceMap* map = &m_interfaces;
        CInterfaceMap::value_type* it = map->LowerBound(type);
        return (T*)((it == map->end() || interfaceType < it->first) ? map->end() : it)->second;
    }
    template <class T> FABLE_FORCEINLINE bool GetInterface(T** ppOut, long interfaceType)
    {
        if (m_presentBits[interfaceType >> 5] & (1UL << (interfaceType & 31))) {
            ETCInterfaceType type = (ETCInterfaceType)(interfaceType);
            CInterfaceMap* map = &m_interfaces;
            CInterfaceMap::value_type* it = map->LowerBound(type);
            if (it == map->end() || interfaceType < it->first)
                it = map->end();
            *ppOut = (T*)it->second;
            return true;
        }
        return false;
    }
    FABLE_FORCEINLINE unsigned long HasTC(long interfaceType) const
    {
        return m_presentBits[interfaceType >> 5] & (1UL << (interfaceType & 31));
    }
};
class CBaseObject;
class CBaseObjectPointer;
class CBaseIntelligentPointer {                       // vtable 0x0129C95C (Ego_r: vptr + PData, 8 bytes)
public:
    CBaseIntelligentPointer();                           // 0x00A01B10
    virtual ~CBaseIntelligentPointer();                  // 0x00A01C10
    CBaseObject* GetPItem() const;                       // 0x00A01B50
    void SetPItem(CBaseObject* item);                    // 0x00A01B90
private:
    CBaseObjectPointer* PData;                           // +0x04
};
template <class T> class CIntelligentPointer : public CBaseIntelligentPointer {
public:
    T* GetPItem() const { return (T*)CBaseIntelligentPointer::GetPItem(); }
    void SetPItem(T* item) { CBaseIntelligentPointer::SetPItem((CBaseObject*)item); }
};
class CTCCarrying { public:
    CThing* GetThingInPrimarySlot() const;                         // 0x006A1440
    void RemoveThing(CThing& thing);                         // 0x006A19B0   // agentNF19: ?RemoveThing@CTCCarrying@@QAEXAAVCThing@@@Z (Ego_r/FableWin: by reference)
    bool IsCarryingThing(const CThing& thing) const;   // 0x006A1060 (Ego_r/FableWin ?IsCarryingThing@CTCCarrying@@QBE_NABVCThing@@@Z)
    CThing* RemoveThingFromPrimarySlot(bool drop);           // 0x006A1E00
    void PutThingInCarrySlot(CThing& thing, long slot, bool flag);   // 0x006A1F80 (Ego_r/FableWin ?PutThingInCarrySlot@CTCCarrying@@QAEXAAVCThing@@J_N@Z)
public:
    bool IsPrimarySlotFree() const;   // 0x006A1270
};
struct CTC1A {
};
class CTCInventoryWeapons { public:
    void RemoveWeaponsFromSheathes();                           // 0x005C552C
    void RefreshSheathedWeapons();                           // 0x005C9962
};
class CTCCombat { public:
    void SetMeleeFlourishValid(bool valid);                  // 0x00733E10
};
class CTCCreatureModeManager { public:
    void RefreshCurrentMode();                               // 0x0073A840
};
class CCreatureActionBase { public:                                 // retail sizeof 0xa8
    virtual void v00();
    unsigned char           _pad04[4];
    CIntelligentPointer<CThing> PCreature;                       // +0x08
    unsigned char           _pad10[0xa8 - 0x10];
    CThing* GetCreature() const { return PCreature.GetPItem(); }
};
class CCreatureAction_UnsheatheItemFromInventory : public CCreatureActionBase { public:
    CIntelligentPointer<CThing> PItem;                           // +0xa8
    CThing* GetItem() const { return PItem.GetPItem(); }
    virtual void PerformAction();   // NF268 (q12772): virtual, as both PDBs (UAE, Ego_r 0x006C4C10 / FableWin 0x02211A10) and the UnsheatheItemFromInventory vftable slot 3 (0x0069F0F0, 0x005CA68E bind UAE); was QAE
};

// Naming (NF438 gen, 2026-11-25): callee-only rebind of this row's calls to their PDB spellings (T1 tracker; the target
//   self rows' Leaf / PDB name sets), through a bodiless declaration (no layout; rulings r2/r3):
//   0x005D8E50 ?ReturnToInventory@CTCInventoryItem@@QAEXXZ (was ?OnNotCarried@CTC1A@@QAEXXZ)
class CTCInventoryItem { public: void ReturnToInventory(); };
// Naming (NF443 gen, 2026-11-25): callee-only rebind of this row's calls to their PDB spellings (T1 tracker; the target
//   self rows' Leaf / PDB name sets), through a bodiless declaration or the row's own model (no layout; rulings r2/r3, NF438 q1 friend):
//   0x00845CE0 ?DropWeapon@CCreatureAction_DropWeapon@@SIXAAVCThing@@AAVCTCCarrying@@0@Z (was ?DropWeapon@@YIXPAVCThing@@PAVCTCCarrying@@0@Z)
class CCreatureAction_DropWeapon { public: static void __fastcall DropWeapon(CThing&, CTCCarrying&, CThing&); };
void CCreatureAction_UnsheatheItemFromInventory::PerformAction()
{
    CTCCarrying* carrying = 0;
    {
        CThing* creature = GetCreature();
        if (creature->HasTC(0x46))
            carrying = creature->GetTC<CTCCarrying>(0x46);
    }
    if (!carrying->IsPrimarySlotFree()) {
        CThing* held = carrying->GetThingInPrimarySlot();
        if (held->HasTC(0x48))
            CCreatureAction_DropWeapon::DropWeapon(*(held), *(carrying), *(GetCreature()));
        else
            carrying->RemoveThing(*held);
        if (held->HasTC(0x1a)) {
            CTC1A* tc = held->GetTC<CTC1A>(0x1a);
            if (!carrying->IsCarryingThing(*held))
                reinterpret_cast<CTCInventoryItem*>(tc)->ReturnToInventory();
        }
        if (!carrying->IsPrimarySlotFree())
            carrying->RemoveThingFromPrimarySlot(false);
    }
    if (GetItem() && !(GetItem()->m_flags91 & 1)) {
        CTCInventoryWeapons* weapons = 0;
        {
            CThing* creature = GetCreature();
            if (creature->HasTC(0x13)) {
                weapons = creature->GetTC<CTCInventoryWeapons>(0x13);
                weapons->RemoveWeaponsFromSheathes();
            }
        }
        CDefPointer<const CCarryableDef> carryDef;
        CThing* item = GetItem();
        item->m_pDef->GetSubDef(&carryDef);
        carrying->PutThingInCarrySlot(*GetItem(), carryDef->ActiveCarrySlot, true);
        if (weapons)
            weapons->RefreshSheathedWeapons();
    }
    CTCCombat* combat;
    if (GetCreature()->GetInterface(&combat, 0x30))
        combat->SetMeleeFlourishValid(false);
    CTCCreatureModeManager* modeManager = 0;
    {
        CThing* creature = GetCreature();
        if (creature->HasTC(0x31))
            modeManager = creature->GetTC<CTCCreatureModeManager>(0x31);
    }
    modeManager->RefreshCurrentMode();
    if (GetCreature()->GetPlayer().IsMainPlayer())
        GetCreature()->GetPlayer().SetAggressiveMode(true);
}