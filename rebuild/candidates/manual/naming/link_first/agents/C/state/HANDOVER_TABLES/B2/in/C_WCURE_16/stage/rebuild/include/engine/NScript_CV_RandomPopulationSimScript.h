#ifndef FABLE_ENGINE_NSCRIPT_CV_RANDOMPOPULATIONSIMSCRIPT_H
#define FABLE_ENGINE_NSCRIPT_CV_RANDOMPOPULATIONSIMSCRIPT_H
// Retail opt-in (Codex pass 17): both PDBs prove names and nested types.
// Layout: Ego_r base 0x5c becomes retail 0x48; fields retain their relative offsets.
#include "engine/CLevelScriptBase.h"
namespace NScript {
class CQ_SunnyvaleMasterData;
class CV_RandomPopulationSimScript : public CLevelScriptBase<CQ_SunnyvaleMasterData> {
public:
    enum POPULATION_TYPES { PT_VILLAGERS, PT_GUARDS, PT_BANDITS, PT_MAX };
    class CPopulationSim { public: long MaxPopulation; };
    float CurrentPopulationScale[4];
    bool HighDetailSimulationActive;
    long CurrentPopulationRegion;
    long CreaturesAlive[3];
    unsigned long BanditCreatureGeneratorIndex;
    unsigned long VillagerCreatureGeneratorIndex;
    unsigned long GuardCreatureGeneratorIndex;
    CPopulationSim PopulationSim[3];
    long GetCurrentPopulationLevel(POPULATION_TYPES population);
#ifdef FABLE_RETAIL_RANDOMPOPULATIONSIMSCRIPT_BANDITDEFS
    // Pass 28 0x00EC32F0, original Ego_r and FableWin spellings; no layout change.
    CCharString ChooseRandomBanditGruntString(long level);
    CCharString ChooseRandomBanditFromDefs();
#endif
#ifdef FABLE_RETAIL_RANDOMPOPULATIONSIMSCRIPT_HIGHDETAIL
    // Agent T1B5 (2026-12-08, row 0x00EC29F0): Ego_r + FableWin spellings, declarations only (no layout change).
    void HighDetailPopulationSim();                                      // 0x00EC29F0
    CCharString ChooseRandomVillagerFromDefs();                          // 0x00EC3130
    CCharString ChooseRandomGuardFromDefs();                             // 0x00EC3230
#endif
#ifdef FABLE_RETAIL_RANDOMPOPULATIONSIMSCRIPT_REGIONSIM
    // Ego_r.pdb and FableWin.pdb spellings; declarations only, no layout change.
    void SetCurrentPopulationRegionFromRegionName(CCharString& region);   // 0x00EC2520
    void ProcessAlbionPopulationSim();                                    // 0x00EC2240
#endif
#ifdef FABLE_RETAIL_RANDOMPOPULATIONSIMSCRIPT_CREATURE
    class CRandomPopulationCreature;   // opt-in, body at the end of this header
#endif
};
}
#ifdef FABLE_RETAIL_RANDOMPOPULATIONSIMSCRIPT_CREATURE
// Opt-in (row 0x00EC1EF0): the nested entity script CRandomPopulationCreature. Ego_r.pdb layout, 0x30 bytes; names in Ego_r.pdb and
// FableWin.pdb; the overrides are those of the class table 0x012F1390.
#include "engine/CCountedPointer.h"
#include "engine/CEntityScriptBase.h"
class CScriptDataBase;
namespace NScript {
class CV_RandomPopulationSimScript::CRandomPopulationCreature : public CEntityScriptBase {
public:
    CRandomPopulationCreature(CV_RandomPopulationSimScript&, CScriptDataBase*, const CScriptThing&);
    static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Alloc(CV_RandomPopulationSimScript&, CScriptDataBase*, const CScriptThing&);   // 0x00EC1B70
    virtual CScriptBase* GetParentScript() const;   // 0x00EC1C10
protected:
    CV_RandomPopulationSimScript& ParentClass;      // +0x14
    CQ_SunnyvaleMasterData* PMasterData;            // +0x18
private:
    CScriptThing Exit;                              // +0x1c
    long MyType;                                    // +0x28
    bool AttachedToVillage;                         // +0x2c
    virtual void Main();                            // 0x00EC1EF0
    virtual void Init();                            // 0x00EC1CD0
    virtual void OnPredicateFail();                 // 0x00EC1C20
};
}
FABLE_STATIC_ASSERT(sizeof(NScript::CV_RandomPopulationSimScript::CRandomPopulationCreature) == 0x30);
#endif // FABLE_RETAIL_RANDOMPOPULATIONSIMSCRIPT_CREATURE
#endif
