#ifndef FABLE_ENGINE_CQ_OAKVALEBANDITRAIDSCRIPT_H
#define FABLE_ENGINE_CQ_OAKVALEBANDITRAIDSCRIPT_H
// Original Ego_r1064e/FableWin10808. Native factory00dc24e0 allocates78; vector is12 bytes.
// Original nested types1065e/1066d: ParentClass protected reference14, PMasterData pointer18, sizeof1c.
#include "engine/CCountedPointer.h"
#include "stlport/fable_containers.h"
#include "engine/CLevelScriptBase.h"
#include "engine/CEntityScriptBase.h"
namespace NScript {
class CQ_SunnyvaleMasterData;
class CQ_OakValeBanditRaidScript : public CLevelScriptBase<CQ_SunnyvaleMasterData> {
#ifdef FABLE_RETAIL_CQ_OAKVALEBANDITRAIDSCRIPT_CTOR
    // Opt-in (rows 0x00DBF190 and 0x00DC24E0): the constructor and Alloc, which expands it; names in FableWin.pdb, Ego_d.pdb / Ego_r.pdb, FableWin.pdb, Ego_d.pdb.
public:
    CQ_OakValeBanditRaidScript(CScriptDataBase* data, CGameScriptInterfaceBase& game);
    static CScriptBase* FABLE_FASTCALL Alloc(CScriptDataBase* data, CGameScriptInterfaceBase& game);
#endif
#ifdef FABLE_RETAIL_CQ_OAKVALEBANDITRAIDSCRIPT_EMIT_VFTABLE
public:
    // Opt-in (row 0x00DC2540, the deleting destructor). Fidelity: scaffolding, not retail -- a constructor without a retail counterpart, so that
    // the unit emits the vftable and with it ??_G, and no copy of the real constructor, whose home is its own row.
    struct EmitVftable;
    CQ_OakValeBanditRaidScript(CScriptDataBase* data, CGameScriptInterfaceBase& game, EmitVftable*) : CLevelScriptBase<CQ_SunnyvaleMasterData>(data, game) { }
#endif
public:
    virtual void RegisterMain();
    virtual void Init();
    virtual void Main();
    bool HeroUnseenByBandits();
    void WatchForWhistling();
    void WatchForLevelChanges();
    void WatchForGateTimer();
    void DepopulateLevel();
    bool PopulateLevel();
    // Both original TPI records make the first reference non-const, unlike the older neighbor stand-in.
    long CanThingSeeAnythingInVector(CScriptThing&,std::vector<CScriptThing>&);
    bool BanditsAwareOfPlayer;
    bool BanditsAwareOfPlayerAgain;
    bool GateClosed;
    std::vector<CScriptThing> HerosFollowers;
    bool OpenGates;
    bool FirstSetup;
    long SoundPlayed;
    bool StopWhistling;
    bool BanditsKilled;
    bool IsBanditInRange;
    CScriptThing BanditInRange;
    long BanditsStopChasing;
    bool NoPersistence;
    class COakValeBanditRaidBandit : public CEntityScriptBase {
#ifdef FABLE_RETAIL_CQ_OAKVALEBANDITRAIDSCRIPT_COAKVALEBANDITRAIDBANDIT_CTOR
    // Opt-in (row 0x00DBFDD0): the constructor that Alloc has in line; Ego_r.pdb and FableWin.pdb ??0COakValeBanditRaidBandit@CQ_OakValeBanditRaidScript@NScript@@.
public:
    COakValeBanditRaidBandit(CQ_OakValeBanditRaidScript& parent, CScriptDataBase* data, const CScriptThing& me)
        : CEntityScriptBase(*parent.Game, me), ParentClass(parent) { PMasterData = (CQ_SunnyvaleMasterData*)data; }
#endif
    public:
        static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Alloc(CQ_OakValeBanditRaidScript&,CScriptDataBase*,const CScriptThing&);
        virtual CScriptBase* GetParentScript() const;
        CQ_SunnyvaleMasterData* GetMasterData();
    private:
        virtual void Init();
        virtual void OnPredicateFail();
        virtual void Main();
    protected:
        CQ_OakValeBanditRaidScript& ParentClass;
        CQ_SunnyvaleMasterData* PMasterData;
    };
    class CM_RestartMarker : public CEntityScriptBase {
    public:
#ifdef FABLE_RETAIL_RESTART_MARKER_PASS33
        // Inferred from FableWin module 23 fInlSpec on the constructor and factory.
        CM_RestartMarker(CQ_OakValeBanditRaidScript& parent, CScriptDataBase* data, const CScriptThing& me)
            : CEntityScriptBase(parent.Game, me), ParentClass(parent),
              PMasterData(static_cast<CQ_SunnyvaleMasterData*>(data)) {}
        static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Alloc(CQ_OakValeBanditRaidScript& parent, CScriptDataBase* data, const CScriptThing& me)
        {
            return CCountedPointer<CEntityScriptBase>(new CM_RestartMarker(parent, data, me));
        }
#else
        static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Alloc(CQ_OakValeBanditRaidScript&,CScriptDataBase*,const CScriptThing&);
#endif
        virtual CScriptBase* GetParentScript() const;
        CQ_SunnyvaleMasterData* GetMasterData();
    private:
        virtual void Init();
#ifdef FABLE_RETAIL_RESTART_MARKER_PASS33
        // Inferred from FableWin module 23. Keep ordinary release outside the pause scope.
        virtual void Main()
        {
            if (IsActiveThreadTerminating())
                return;
            for (;;) {
                {
                    std::vector<CScriptThing> thing_vec;
                    while (!ParentClass.OpenGates) {
                        Game.NewScriptFrame();
                        if (IsActiveThreadTerminating())
                            return;
                    }
                    if (IsActiveThreadTerminating())
                        return;
                    ParentClass.GateClosed = false;
                    {
                        CScriptGameResourceObjectScriptedThingBase seh_hero;
                        if (seh_hero.IsValid())
                            seh_hero.Release();
                        while (!Game.StartScriptingEntity(Game.GetHero(), seh_hero, SCRIPT_AI_PRIORITY_HIGHEST)) {
                            Game.NewScriptFrame();
                            if (IsActiveThreadTerminating())
#pragma inline_depth(0)
                                return;
#pragma inline_depth()
                        }
                        if (IsActiveThreadTerminating())
#pragma inline_depth(0)
                            return;
#pragma inline_depth()
                        std::map<CCharString, CScriptGameResourceObjectScriptedThingBase> mymap;
                        mymap["HERO"] = seh_hero;
                        {
                            CScriptGameResourceObjectMovieBase speech_movie;
                            Game.StartMovieSequence("", speech_movie);
                            {
                                CWideScreenMagicPauseEntities PauseMyEntitiesPlease(Game);
                                Game.FadeScreenOut(1.0f, 1.0f, CRGBColour(0,0,0,255));
                                Game.Pause(1.0f);
                                Game.FadeScreenIn();
                                if (ParentClass.PopulateLevel()) {
                                    if (IsActiveThreadTerminating()) {
                                        goto cancelled;
                                    }
                                    RunCutsceneMacro("CS_BANDITRAID_GATEOPEN",mymap,0,0,false,false);
                                } else {
                                    if (IsActiveThreadTerminating()) {
                                        goto cancelled;
                                    }
                                    RunCutsceneMacro("CS_BANDITRAID_GATEOPEN_NONE",mymap,0,0,false,false);
                                }
                            }
                            goto completed;
        cancelled:
#pragma inline_depth(0)
                            return;
#pragma inline_depth()
        completed:
                            ;
                        }
#pragma inline_depth(0)
                    }
                    ParentClass.OpenGates = false;
                    ParentClass.StopWhistling = false;
                }
#pragma inline_depth()
                Game.NewScriptFrame();
                if (IsActiveThreadTerminating())
                    return;
            }
        }
#else
        virtual void Main();
#endif
    protected:
        CQ_OakValeBanditRaidScript& ParentClass;
        CQ_SunnyvaleMasterData* PMasterData;
    };
};
}
FABLE_STATIC_ASSERT_AT(64, sizeof(NScript::CQ_OakValeBanditRaidScript)==0x78);
FABLE_STATIC_ASSERT_AT(65, sizeof(NScript::CQ_OakValeBanditRaidScript::COakValeBanditRaidBandit)==0x1c);
#endif
