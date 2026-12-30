#ifndef FABLE_ENGINE_CQ_HEROSOULSNOSTROSCRIPT_H
#define FABLE_ENGINE_CQ_HEROSOULSNOSTROSCRIPT_H
#include "engine/CLevelScriptBase.h"
#include "engine/CTimer.h"
#ifdef FABLE_RETAIL_CQ_HEROSOULSNOSTROSCRIPT_GUARDNEARGRAVEYARDPATH
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/CEntityScriptBase.h"
#endif
namespace NScript {
class CQ_SunnyvaleMasterData;
class CQ_HeroSoulsNostroScript : public CLevelScriptBase<CQ_SunnyvaleMasterData> {
public:
    CQ_HeroSoulsNostroScript(CScriptDataBase*, CGameScriptInterfaceBase&);
    virtual ~CQ_HeroSoulsNostroScript();
    static CScriptBase* FABLE_FASTCALL Alloc(CScriptDataBase*, CGameScriptInterfaceBase&);
    virtual void Init();
    virtual void RegisterMain();
    virtual void OnPersist(CPersistContext&);
    virtual void Main();
    void WatchForNostroHit();
    void DealWithCreatureGeneration();
    void PlayCutscene(CCharString);
    long SummonerCount;
    bool PlayedNostroCS;
    bool KickedOffQuestStartScreen;
    long UndeadAlive;
    CTimer NostroVulnerableTimer;
#ifdef FABLE_RETAIL_CQ_HEROSOULSNOSTROSCRIPT_GUARDNEARGRAVEYARDPATH
    // Retail opt-in (B13A 2026-12-09, row 0x00D886B0): nested entity CGuardNearGraveyardPath, declarations only (the landed
    //   CBriarRose form of engine/CQ_HeroSoulsBriarScript.h). Ego_r.pdb CGuardNearGraveyardPath (28 bytes: CEntityScriptBase 0x14,
    //   ParentClass +0x14, PMasterData +0x18; the landed Alloc 0x00D885E0 news 0x1c). Ego_r.pdb / FableWin.pdb names
    //   ?<Name>@CGuardNearGraveyardPath@CQ_HeroSoulsNostroScript@NScript@@: Alloc 0x00D885E0, GetParentScript 0x00D88680 (slot 3),
    //   Main 0x00D886B0 (slot 1, private: EAEXXZ).
    class CGuardNearGraveyardPath : public CEntityScriptBase {
    public:
        static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Alloc(CQ_HeroSoulsNostroScript&, CScriptDataBase*, const CScriptThing&); // 0x00D885E0
        virtual CScriptBase* GetParentScript() const;                    // 0x00D88680
    protected:
        CQ_HeroSoulsNostroScript& ParentClass;                           // +0x14
        CQ_SunnyvaleMasterData* PMasterData;                             // +0x18
    private:
        virtual void Main();                                             // 0x00D886B0
    };
#endif
#ifdef FABLE_RETAIL_CQ_HEROSOULSNOSTROSCRIPT_ENTITIES_ONE
    // Opt-in (row 0x00D87CB0): the five entity classes that Main binds, declared only; the row defines them. Names from Ego_r.pdb and FableWin.pdb.
    class CSummonerToKill;                                               // Alloc 0x00D88420
    class CGuardNearGraveyardPath;                                       // Alloc 0x00D885E0
    class CUndeadSoldier;                                                // Alloc 0x00D88EC0
    class CNostro;                                                       // Alloc 0x00D892A0
    class CSUMMONED_CREATURE;                                            // Alloc 0x00D890A0
#endif
#ifdef FABLE_RETAIL_CQ_HEROSOULSNOSTROSCRIPT_SUMMONERTOKILL
    // Opt-in (row 0x00D88540): the nested entity class, declared only; the row defines it. FableWin.pdb and Ego_r.pdb:
    // ?Main@CSummonerToKill@CQ_HeroSoulsNostroScript@NScript@@EAEXXZ.
    class CSummonerToKill;
#endif
};
}
FABLE_STATIC_ASSERT_AT(26, sizeof(NScript::CQ_HeroSoulsNostroScript) == 0x58);
FABLE_STATIC_ASSERT_AT(27, offsetof(NScript::CQ_HeroSoulsNostroScript,KickedOffQuestStartScreen)==0x4d);
FABLE_STATIC_ASSERT_AT(28, offsetof(NScript::CQ_HeroSoulsNostroScript,UndeadAlive)==0x50);
#ifdef FABLE_RETAIL_CQ_HEROSOULSNOSTROSCRIPT_GUARDNEARGRAVEYARDPATH
FABLE_STATIC_ASSERT_AT(52, sizeof(NScript::CQ_HeroSoulsNostroScript::CGuardNearGraveyardPath) == 0x1c);
#endif
#endif
