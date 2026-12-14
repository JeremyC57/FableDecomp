#ifndef FABLE_ENGINE_CV_TROPHYDEALERSCRIPT_H
#define FABLE_ENGINE_CV_TROPHYDEALERSCRIPT_H
// NScript::CV_TrophyDealerScript (NF434, new header; no includer before NF434). The quest-script default shape: CLevelScriptBase<NScript::CQ_SunnyvaleMasterData> with no
// members of its own.
// Layout: Ego_r.pdb CV_TrophyDealerScript (struct_layouts_egor.tsv, 92 bytes) at retail size = PDB - 0x14 = 0x48 (retail CScriptBase is
// 0x40); the landed Alloc 0x00EE80A0 news 0x48.
// Methods (FableWin.pdb LF_CLASS field list; the ctor is user-declared and Ego_r.pdb has no out-of-line copy, so it is inline; the
// destructor is compiler-generated): ctor (CScriptDataBase*, CGameScriptInterfaceBase&), static Alloc, and the public virtual overrides
// below, in the FableWin.pdb ??_7CV_TrophyDealerScript@NScript@@6B@ slot order (retail vftable 0x012F51F4).
// Includers define FABLE_RETAIL_CLEVELSCRIPTBASE as well: the implicit destructor then calls ~CScriptBase 0x00CBD510 directly, as retail.
#ifdef FABLE_RETAIL_NSCRIPT   // the retail NScript model only; no #error branch (VC7.1 under Wine spins on #error)
#include "rebuild_abi.h"
#include "engine/CLevelScriptBase.h"
class CScriptDataBase;
class CGameScriptInterfaceBase;
namespace NScript {
class CQ_SunnyvaleMasterData;
class CV_TrophyDealerScript : public CLevelScriptBase<CQ_SunnyvaleMasterData> {
public:
    CV_TrophyDealerScript(CScriptDataBase* data, CGameScriptInterfaceBase& game) : CLevelScriptBase<CQ_SunnyvaleMasterData>(data, game) { }
#ifdef FABLE_RETAIL_TROPHY_MAIN_PASS33
    static CScriptBase* FABLE_FASTCALL Alloc(CScriptDataBase* data, CGameScriptInterfaceBase& game)
    {
        return new CV_TrophyDealerScript(data,game);
    }
#else
    static CScriptBase* FABLE_FASTCALL Alloc(CScriptDataBase* data, CGameScriptInterfaceBase& game); // 0x00EE80A0
#endif
    virtual void RegisterMain();                            // slot 1  0x00EE6DF0
#ifdef FABLE_RETAIL_TROPHY_MAIN_PASS33
    // Inferred from module 23 in FableWin. Both Main and the spawned member have fInlSpec.
    class CTrophyDealerInCave {
    public:
        static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Alloc(CV_TrophyDealerScript&, CScriptDataBase*, const CScriptThing&);
    };
    class CDemonDoorFace {
    public:
        static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Alloc(CV_TrophyDealerScript&, CScriptDataBase*, const CScriptThing&);
    };
    virtual void Main()
    {
        Game.SetCreatureGeneratorsEnabled("Witchwood2", false);
        AddEntityScriptBinding(new CEntityScriptBinding<CV_TrophyDealerScript>("TrophyDealerInCave", this, &CTrophyDealerInCave::Alloc, 0));
        AddEntityScriptBinding(new CEntityScriptBinding<CV_TrophyDealerScript>("DemonDoorFace", this, &CDemonDoorFace::Alloc, 0));
        PostAddScriptedEntities();
        Game.PostAddScriptedEntities();
        Game.ActivateQuestWithoutLoadingResources("V_SingingStones");
        SpawnFunction(*this, new CSpawnedFunc<CV_TrophyDealerScript>("HilightGuildTeleporter", 0, this, &CV_TrophyDealerScript::HilightGuildTeleporter));
        while (!Game.IsRegionLoaded("Witchwood1")) {
            Game.NewScriptFrame();
            if (IsActiveThreadTerminating())
                return;
        }
        if (IsActiveThreadTerminating())
            return;
        Game.SetQuestCardObjective(Game.GetActiveQuestName(), "TEXT_QUEST_FIND_TROPHY_DEALER_OBJECTIVE_02", "Witchwood2", "");
        Game.KickOffQuestStartScreen("V_TrophyDealer", true, false);
    }
    void HilightGuildTeleporter()
    {
        while (!Game.IsRegionLoaded("HeroGuildComplexInside")) {
            Game.NewScriptFrame();
            if (IsActiveThreadTerminating())
                return;
        }
        if (IsActiveThreadTerminating())
            return;
        CScriptThing marker = Game.GetThingWithScriptName("HERO_GUILD_TELEPORT_MARKER");
        Game.MiniMapAddMarker(marker, "HUD_ORB_QUEST_CORE");
        while (!Game.IsRegionLoaded("Witchwood1")) {
            Game.NewScriptFrame();
            if (IsActiveThreadTerminating())
                goto done;
        }
        if (IsActiveThreadTerminating())
            goto done;
        Game.MiniMapRemoveMarker(marker);
    done:
    #ifdef _MSC_VER
    #pragma inline_depth(0)
    #endif
        return;
    #ifdef _MSC_VER
    #pragma inline_depth()
    #endif
    }
#elif defined(FABLE_TEST_TROPHY_PAIR_PASS33)
    // Inferred from module 23 in FableWin. Both Main and the spawned member have fInlSpec.
    class CTrophyDealerInCave {
    public:
        static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Alloc(CV_TrophyDealerScript&, CScriptDataBase*, const CScriptThing&);
    };
    class CDemonDoorFace {
    public:
        static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Alloc(CV_TrophyDealerScript&, CScriptDataBase*, const CScriptThing&);
    };
    void HilightGuildTeleporter();
    virtual void Main();                                    // slot 2  0x00EE6E90
#else
    virtual void Main();                                    // slot 2  0x00EE6E90
#endif
    virtual void Init();                                    // slot 3  0x00EE6D60
};
}
FABLE_STATIC_ASSERT_AT(27, sizeof(NScript::CV_TrophyDealerScript) == 0x48);

#endif // FABLE_RETAIL_NSCRIPT
#endif // FABLE_ENGINE_CV_TROPHYDEALERSCRIPT_H
