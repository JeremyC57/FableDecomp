#ifndef FABLE_ENGINE_CVILLAGEPEOPLEDEF_H
#define FABLE_ENGINE_CVILLAGEPEOPLEDEF_H
#ifdef FABLE_RETAIL_CREATE_VILLAGER_PASS27
#include "engine/CSubDefClassBase.h"
#include "stlport/fable_containers.h"
class CVillagePeopleDef : public CSubDefClassBase {
public:
    static CCharString __fastcall StatGetTypeName(){return CCharString("CVillagePeopleDef",-1);}
    bool Enable;
    float DesiredMaleWeight;
    float DesiredFemaleWeight;
    float DesiredChildWeight;
    float ProbabilityOfHomsexualityPerDialogueEnabledMan;
    long MaleTeacher;
    long FemaleTeacher;
    long MaleShopKeeper;
    long FemaleShopKeeper;
    long MaleMarketTrader;
    long FemaleMarketTrader;
    long MaleBarman;
    long FemaleBarman;
    long MaleBarmaid;
    long FemaleBarmaid;
    long MaleWarehouseWorker;
    long FemaleWarehouseWorker;
    long MaleServant;
    long FemaleServant;
    long MaleGoodApprentice;
    long FemaleGoodApprentice;
    long MaleEvilApprentice;
    long FemaleEvilApprentice;
    long MaleUnemployed;
    long FemaleUnemployed;
    long MaleChild;
    long FemaleChild;
    long GamesMaster;
    long Guard;
    long MaleGhost;
    long FemaleGhost;
    long NumGuards;
    long NumGhosts;
    std::vector<long> GuardRespawnType;
    std::vector<long> GuardRespawnQuantity;
    long GuardRespawnMaxRenownBasedOffset;
#ifdef FABLE_RETAIL_CVILLAGEPEOPLEDEF_VIRTUAL_DECLS
    // Opt-in (wfh5 F-WN3A-1; unit 0x004525B3 the implicit constructor + 0x00453AF9 the scalar deleting destructor): declarations only, no
    // layout change. The overrides retail's vftable 0x01232C4C holds in slots 18 / 19 / 20 (rebuild/manifest/rtti-vtables-full.tsv:
    // Transfer 0x0046A80E, Copy 0x0045473A, GetSizeofClass 0x004525E3), in the
    // spellings of the pure virtuals of engine/CDefClassBase.h: each overrides a base virtual, no new slot. Without them the class is
    // abstract and VC7.1 cannot emit its vftable or its deleting destructor.
public:
    virtual void Transfer(CPersistContext&);
    virtual void Copy(const CDefClassBase*);
    virtual unsigned long GetSizeofClass();
#endif
#ifdef FABLE_RETAIL_CVILLAGEPEOPLEDEF_ASSIGN_DECL
    // Opt-in (row 0x0045473A): ??4CVillagePeopleDef@@QAEAAV0@ABV0@@Z (all three PDBs), called out of line by Copy. Declaration only.
public:
    CVillagePeopleDef& operator=(const CVillagePeopleDef& other);        // 0x0045473F
#endif
};
FABLE_STATIC_ASSERT_AT(46, offsetof(CVillagePeopleDef,ProbabilityOfHomsexualityPerDialogueEnabledMan)==0x34);
FABLE_STATIC_ASSERT_AT(47, sizeof(CVillagePeopleDef)==0xc4);
#endif
#endif
