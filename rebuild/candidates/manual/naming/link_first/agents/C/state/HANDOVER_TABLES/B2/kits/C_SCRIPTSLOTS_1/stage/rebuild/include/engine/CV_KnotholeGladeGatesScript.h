#ifndef FABLE_ENGINE_CV_KNOTHOLEGLADEGATESSCRIPT_H
#define FABLE_ENGINE_CV_KNOTHOLEGLADEGATESSCRIPT_H
#include "engine/CQ_SunnyvaleMasterData.h"
#include "engine/CLevelScriptBase.h"
#include "engine/CScriptThing.h"
namespace NScript {
class CV_KnotholeGladeGatesScript : public CLevelScriptBase<CQ_SunnyvaleMasterData> {
public:
    bool MissionSucceeded;                                  // +0x48
    bool MissionFailed;                                     // +0x49
    bool MissionOver;                                       // +0x4a
    bool Cutscene1Start;                                    // +0x4b
    bool HeroAlertedToProblem;                              // +0x4c
    bool GatesOpened;                                       // +0x4d
    bool SaidBefore;                                        // +0x4e
    bool HeroKilledAVillager;                               // +0x4f
    bool IntroductionFinished;                              // +0x50
    bool BalvsKilled;                                       // +0x51
    bool CutsceneStarting;                                  // +0x52
    bool Mentioned;                                         // +0x53
    bool ToldSuccess;                                       // +0x54
    int BalvKillCount;                                     // +0x58
    CScriptThing TheGate;                                   // +0x5c
    bool FirstBalvDead;
    void ControlMainBalverines();
#ifdef FABLE_RETAIL_CV_KNOTHOLEGLADEGATESSCRIPT_CKGG_SURPRISEBALVERINE
    class CKGG_SurpriseBalverine;   // opt-in, body at the end of this header
#endif
};
}
#ifdef FABLE_RETAIL_CV_KNOTHOLEGLADEGATESSCRIPT_CKGG_SURPRISEBALVERINE
// Opt-in (C_SCRIPTNAMES_1): the nested entity script CKGG_SurpriseBalverine, from the PDBs (Ego_r.pdb and FableWin.pdb name sets,
// ?<Name>@CKGG_SurpriseBalverine@CV_KnotholeGladeGatesScript@NScript@@; Ego_r.pdb layout, sizeof 0x1c: ParentClass +0x14 (a reference, as in the sibling entities),
// PMasterData +0x18). Main / Init / OnPredicateFail are private virtual (EAE), GetParentScript public (UBE).
#include "engine/CEntityScriptBase.h"
class CScriptDataBase;
namespace NScript {
class CV_KnotholeGladeGatesScript::CKGG_SurpriseBalverine : public CEntityScriptBase {
#ifdef FABLE_RETAIL_CV_KNOTHOLEGLADEGATESSCRIPT_CKGG_SURPRISEBALVERINE_CTOR
    // Opt-in (row 0x00EA09F0): the constructor that Alloc has in line; Ego_r.pdb and FableWin.pdb ??0CKGG_SurpriseBalverine@CV_KnotholeGladeGatesScript@NScript@@.
public:
    CKGG_SurpriseBalverine(CV_KnotholeGladeGatesScript& parent, CScriptDataBase* data, const CScriptThing& me)
        : CEntityScriptBase(*parent.Game, me), ParentClass(parent) { PMasterData = (CQ_SunnyvaleMasterData*)data; }
#endif
public:
    static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Alloc(CV_KnotholeGladeGatesScript&, CScriptDataBase*, const CScriptThing&);
    virtual CScriptBase* GetParentScript() const;
protected:
    CV_KnotholeGladeGatesScript& ParentClass;
    CQ_SunnyvaleMasterData* PMasterData;
private:
    virtual void Main();
    virtual void Init();
    virtual void OnPredicateFail();
};
}
FABLE_STATIC_ASSERT_AT(51, sizeof(NScript::CV_KnotholeGladeGatesScript::CKGG_SurpriseBalverine) == 0x1c);
#endif // FABLE_RETAIL_CV_KNOTHOLEGLADEGATESSCRIPT_CKGG_SURPRISEBALVERINE
#endif
