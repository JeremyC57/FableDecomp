#ifndef FABLE_ENGINE_NCREATUREMODE_CMODEBRIARROSECONCENTRATE_H
#define FABLE_ENGINE_NCREATUREMODE_CMODEBRIARROSECONCENTRATE_H
#include "engine/CTCCreatureModeManager.h"
#include "engine/CModeStandBase.h"
#include "engine/CAnimFilterOfGroup.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CDefPointer.h"
class CThingCreatureBase;
class CBriarRoseDef;
namespace NCreatureMode {
class CModeBriarRoseConcentrate:public CModeStandBase {
#ifdef FABLE_RETAIL_AI_CREATURE_ONHIT_PASS29
public: bool IsImposter()const{return Imposter;}
long IsAllowedToHitBriarRose()const;
#endif

public:
#ifdef FABLE_RETAIL_NCREATUREMODE_CMODEBRIARROSECONCENTRATE_CTOR
    // NF147 opt-in (row 0x008C1C30 CCreatureAction_BriarRoseConcentrateInto::Initialise): Ego_r.pdb 0x00830DF0 / FableWin.pdb 0x0280A420
    // ??0CModeBriarRoseConcentrate@NCreatureMode@@QAE@AAVCThing@@AAVCThingCreatureBase@@_N@Z, out of line in retail at 0x008E78C0.
    // Declaration only; no layout change.
    CModeBriarRoseConcentrate(CThing& thing, CThingCreatureBase& target, bool imposter);   // 0x008E78C0
#endif
#ifdef FABLE_RETAIL_NCREATUREMODE_ALLOC
    // Opt-in (row 0x0073B130 CTCCreatureModeManager::RegisterModes): FableWin.pdb ?Alloc@CModeBriarRoseConcentrate@NCreatureMode@@SIPAVCModeBase@CTCCreatureModeManager@@AAVCThing@@@Z.
    static CTCCreatureModeManager::CModeBase* __fastcall Alloc(CThing& owner);
#endif
 virtual unsigned long GetType()const;
 virtual const CAnimFilterBase& GetAnimFilter()const;
 virtual void OnActivate();
 virtual void FrameUpdate();
 virtual void OnDeactivate();
 virtual bool IsRemoveOnDeactivate()const;
 virtual ~CModeBriarRoseConcentrate();
 CThing* GetRandomImposter()const;
private:
#ifdef FABLE_RETAIL_CMODEBRIARROSECONCENTRATE_FINDHITEVENT
    // Opt-in (row 0x008E8760 FrameUpdate), off by default: Ego_r.pdb + FableWin.pdb ?FindHitEvent@CModeBriarRoseConcentrate@NCreatureMode@@AAE_NXZ.
    bool FindHitEvent();                                                 // 0x008E79A0
#endif
 CAnimFilterOfGroup Filter;
 long Timer;
 CIntelligentPointer<CThingCreatureBase> PTarget;
 std::vector<CIntelligentPointer<CThing> > Imposters;
 bool Imposter;
 CDefPointer<const CBriarRoseDef> PDef;
 CIntelligentPointer<CThing> PBodyEffect,PSwordEffect;
#ifdef FABLE_RETAIL_CMODEBRIARROSECONCENTRATE_ALLOC_DECLS
    // Opt-in (agent BEH, 2026-12-06, row 0x007430D0 NCreatureMode::CModeBriarRoseConcentrate::Alloc): the constructor 0x00741EE0
    // ??0CModeBriarRoseConcentrate@NCreatureMode@@QAE@AAVCThing@@@Z (Ego_r.pdb + FableWin.pdb; public, user-declared in both PDBs' type
    // records). Alloc itself comes from FABLE_RETAIL_NCREATUREMODE_ALLOC. Declarations only, no layout change.
public:
    CModeBriarRoseConcentrate(CThing& thing);                            // 0x00741EE0
#endif
};
}
FABLE_STATIC_ASSERT_AT(35, sizeof(NCreatureMode::CModeBriarRoseConcentrate)==164);
#endif
