#pragma optimize("s", on)
// Naming (PLAN5 agent A, P4A_B2A): the callee 0x0076D1B0 binds its self spelling ?AddEnemyThing@CTCEnemy@@QAEXPBVCThing@@@Z (the callee row's own leaf; was ?AddEnemyThing@CTCEnemy@@QAEXPAVCThing@@@Z).
// CTCVillage::SetEnemyToHeroStatus() -- through the village thing's enemy component (interface 73): add the hero as an enemy while the village stance is hostile (1) and the hero is alive, else remove the hero from its enemies
// Leaf: ?SetEnemyToHeroStatus@CTCVillage@@AAEXXZ
// Plan phase 3 (2026-11-04), CVectorMap wave: the local CVectorMap / CKeyPairCompareLess / CArray / STLport stand-ins replaced by the shared engine/CVectorMap.h (Ego_r: CVectorMap<K,V,CompareType> derives CArray<pair<K,V> >, Compare +0x0C, Dirty +0x0D); map ends read through the inherited end(). Also: the empty local std::bitset stand-in is the STLport bitset<274> (36 bytes) of stlport/fable_containers.h, test() declared only under FABLE_RETAIL_STLP_BITSET_TEST_DECL (retail calls 0x00410DE0); bitset pad _pad24[0x20] removed.
// Naming wave 18: the interface-presence stand-in CBitset is std::bitset<274> (STLport 4.6); its test is ?test@?$bitset@$0BBC@@std@@QBE_NI@Z (name-only).
// Retail: Fable.exe @ 0x0065A852, 156 bytes; size TU (unaligned entry): `optimize("s",on)`.
// Callees: std::bitset<>::test(size_t) const 0x00410DE0 (interface 73); CVectorMap<ETCInterfaceType,CTCBase*>::LowerBound
//          0x0040F020 (inlined GetInterface); CTCBase::GetPlayerManager() 0x00686D40 (x2); CPlayerManager::GetMainPlayer()
//          0x00449970 (x2); CPlayer::GetPControlledCreature() 0x00487DC0 (x2); IS_THING_ALIVE<CThing*>(CThing* const&) 0x00436380
//          (__fastcall); CTCEnemy::AddEnemyThing(CThing*) 0x0076D1B0 (manifest "CCreature_AddEnemyToList" is a gap-scan
//          name), CTCEnemy::RemoveEnemyThing(CThing*) 0x0076CC00.
// Layout: retail CTCVillage StanceToHero +0x98 (PDB +0x124, minus 0x8c); CTCBase::ParentThing +0x04.
// Shape: the out-pointer GetInterface with its result ignored: the component local is UNinitialised and shares the
//        [ebp-4] slot with the lookup key (the false arm loads it as is) and later with the hero pointer whose address
//        IS_THING_ALIVE takes.
// NF196 (2026-11-20, q6447): 0x00436380 is the IS_THING_ALIVE<const CThing*> instance (FableWin.pdb 0x01AE3C10
//   ??$IS_THING_ALIVE@PBVCThing@@@@YI_NABQBVCThing@@@Z; the PAV instance is 0x0040DCE0, and 0x007BDAC7 calls both from one function, so
//   they are two COMDATs); five landed rows already bind it. The call names that instance through the declared template with the
//   explicit argument (Inferred: the hero is a CThing* local, so the const instance is reached through a converted temporary; RELOCATION_MATCH
//   in one grade); was the stand-in ?IS_THING_ALIVE_00436380@@YI_NABQAVCThing@@@Z.
class CTCBase;
class CThing;

#define FABLE_RETAIL_STLP_BITSET_TEST_DECL
#include "engine/CVectorMap.h"
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#include "engine/CThing.h"
typedef CVectorMap<ETCInterfaceType, CTCBase*, CKeyPairCompareLess<ETCInterfaceType, CTCBase*> > CInterfaceMap;

class CThingPlayerCreature : public CThing { };
template <class T> bool FABLE_FASTCALL IS_THING_ALIVE(const T& thing);   // IS_THING_ALIVE<const CThing*> 0x00436380

class CPlayer { public:
    CThingPlayerCreature* GetPControlledCreature() const;                // 0x00487DC0
};
// CPlayerManager: the shared model engine/CPlayerManager.h (Ego_r.pdb CPlayerManager; the five accessors declared
//   there with their retail addresses: GetPlayer 0x004498C0 / 0x00449910, GetMainPlayer 0x00449970 / 0x00449960,
//   GetMainPlayerNumber 0x00449700).
#include "engine/CPlayerManager.h"
class CTCEnemy { public:
    void AddEnemyThing(const CThing* enemy);    // 0x0076D1B0
    void RemoveEnemyThing(CThing const*);       // 0x0076CC00
};

class CTCBase
{
public:
    virtual void v00();
protected:
    CPlayerManager& GetPlayerManager();   // 0x00686D40
};

class CTCVillage : public CTCBase { public:
    CThing*       ParentThing;                  // +0x04
    unsigned char _pad_0x08[0x90];
    long          StanceToHero;                 // +0x98 EVillageStanceToHero
    private:
    void SetEnemyToHeroStatus();
    public:
};

void CTCVillage::SetEnemyToHeroStatus()
{
    CTCEnemy* enemy;
    ParentThing->GetTC(TCI_ENEMY, &enemy);
    if (StanceToHero == 1) {
        CThing* hero = GetPlayerManager().GetMainPlayer().GetPControlledCreature();
        if (IS_THING_ALIVE<const CThing*>(hero))
            enemy->AddEnemyThing(hero);
    } else {
        enemy->RemoveEnemyThing(GetPlayerManager().GetMainPlayer().GetPControlledCreature());
    }
}