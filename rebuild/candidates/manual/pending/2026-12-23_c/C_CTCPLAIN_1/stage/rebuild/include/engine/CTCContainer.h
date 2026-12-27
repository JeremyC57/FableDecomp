#ifndef FABLE_ENGINE_CTCCONTAINER_H
#define FABLE_ENGINE_CTCCONTAINER_H
#include "engine/CTCBase.h"
#include "fable_string.h"
#include "stlport/fable_containers.h"
// Layout: native RTTI1269424 places CTCContainer between RewardHero and CTCBase.
// Ego_r ContainerItems+12; native STLport vector is12 bytes rather than donor16.
class CTCContainer : public CTCBase {
#ifdef FABLE_RETAIL_VT_CTCCONTAINER
    // Opt-in (kit C_CTCPLAIN_1): the constructor and every virtual function of the class records of Ego_r.pdb and FableWin.pdb; class table 0x012693AC. Declarations only.
public:
    CTCContainer(CThing&);                                               // expanded in 0x0074E6B0, whose file defines it; Fable.exe has no copy
    virtual ETCInterfaceType GetInterfaceType() const;                   // 21 0x004E48C3
    virtual bool IsComponentSerialisable() const;                        // 23 0x0074FCA0
protected:
    virtual void OnSerialise(CPersistContext&, bool);                    //  1 0x008ED2B0
    // Both PDBs mark the destructor as the compiler's; 0x0074FDE0 is slot 0.
#endif
#ifdef FABLE_RETAIL_CTCCONTAINER_ITEMS
    // Retail opt-in (chunk 2039, row 0x006ACA30 CThingPlayerCreature::OnCollisionWithObject): FableWin.pdb
    // ?StatGetInterfaceType@CTCContainer@@SI?AW4ETCInterfaceType@@XZ (TCI_CONTAINER = 60, the row's PeekTC key 3Ch) and the inline
    // ?GetContainerItems@CTCContainer@@QBEABV?$vector@U?$pair@JVCCharString@@@std@@V?$allocator@U?$pair@JVCCharString@@@std@@@2@@std@@XZ
    // (0x01DF3910, first COMDAT copy after OnCollisionWithObject; no Ego_r.pdb or Fable.exe copy: the row reads _M_start / _M_finish
    // at +0x0C / +0x10 off the component in place). No layout change.
public:
    static ETCInterfaceType __fastcall StatGetInterfaceType() { return TCI_CONTAINER; }
    const std::vector<std::pair<long,CCharString> >& GetContainerItems() const { return ContainerItems; }
#endif
#ifdef FABLE_RETAIL_CTCCONTAINER_ADDITEMS
    // Retail opt-in (agentNF55, row 0x008ED170 CTCContainer::AddItemsToInventory): Ego_r.pdb ?AddItemsToInventory@CTCContainer@@QAE_NXZ
    // (0x00912EE0) and the protected ?AddItemToInventory@CTCContainer@@IAEXAAVCThing@@@Z (0x00912DB0; retail 0x008ED090) it calls.
    // Declarations only; no layout change.
public:
    bool AddItemsToInventory();                                          // 0x008ED170
protected:
    void AddItemToInventory(CThing& item);                               // 0x008ED090
#endif
protected:
#ifdef FABLE_RETAIL_REWARD_PICKUP_PASS27
public:
    void InsertItem(long,const CCharString&);
protected:
#endif
    std::vector<std::pair<long,CCharString> > ContainerItems;
#if defined(FABLE_RETAIL_CTCCONTAINER_ONSERIALISE) && !defined(FABLE_RETAIL_VT_CTCCONTAINER)
    // PLAN5 agent A (2026-12-17, F1-H1; coordinator ruling for 0x008ED2B0, option a): Ego_r.pdb / FableWin.pdb
    // ?OnSerialise@CTCContainer@@MAEXAAVCPersistContext@@_N@Z, the override of CTCBase slot 1 (0x008ED2B0 sits in slot 1 of CTCContainer
    // 0x012693AC). Declaration only: no new slot, no layout change. The binder 0x0074E240 (CTCContainerRewardHero) calls it.
protected:
    virtual void OnSerialise(CPersistContext&, bool);                    // slot 1, 0x008ED2B0
#endif // FABLE_RETAIL_CTCCONTAINER_ONSERIALISE
#if defined(FABLE_RETAIL_CTCCONTAINER_VSLOTS) && !defined(FABLE_RETAIL_VT_CTCCONTAINER)
    // agentFAM03 (2026-11-11): retail virtuals missing from this declaration, declaration only (no layout change).
    // Slots: the TLC vtable aligned with the Xbox 360 Test PDB order on TLC-named slots; spellings: Ego_r / FableWin name sets.
public:
    virtual bool IsComponentSerialisable() const;  // slot 23, 0x0074FCA0
public:
#endif
};
#endif
