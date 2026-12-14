#ifndef FABLE_ENGINE_CQ_BOWERSTONETOWNLIFEINTROSCRIPT_H
#define FABLE_ENGINE_CQ_BOWERSTONETOWNLIFEINTROSCRIPT_H
// Retail opt-in (chunk 837): NScript::CQ_BowerstoneTownLifeIntroScript, new header (no includer before chunk 837).
// Layout: Ego_r.pdb CQ_BowerstoneTownLifeIntroScript (struct_layouts_egor.tsv, 96 bytes) at retail offsets = PDB - 0x14 (retail
// CLevelScriptBase is 0x48): ArenaFinished +0x48, DoneGuardSpeech +0x49, PoshGuardComplete +0x4a; retail sizeof 0x4C (the landed
// Alloc 0x00D253B0 `push 4Ch`; the landed Guard Main 0x00D246C0 / GuardToPosh Init 0x00D243E0 read the same offsets, and the Main
// 0x00D23DC0 waits on +0x49 / +0x48 / +0x4a). Script vtable 0x012CB52C (RegisterMain 0x00D23D20, Main 0x00D23DC0, Init
// 0x00D23D10, OnPersist 0x00D24660; ctor 0x00D23CE0, Alloc 0x00D253B0 -- all landed but Main).
// Nested entity scripts (Ego_r.pdb ?Alloc@<Class>@CQ_BowerstoneTownLifeIntroScript@NScript@@SI...; the binding-name literal is the
// class name less its `C`): CBowerstoneIntroGuard (Alloc 0x00D24210, Main 0x00D246C0) and CBowerstoneIntroGuardToPosh (Alloc
// 0x00D24330, Main 0x00D24A40), forward-declared only.
// Base: CLevelScriptBase<CQ_SunnyvaleMasterData> as the other Sunnyvale quest scripts (engine/CQ_PrisonRaceScript.h).
#ifndef FABLE_RETAIL_NSCRIPT
#error engine/CQ_BowerstoneTownLifeIntroScript.h is the retail NScript model: define FABLE_RETAIL_NSCRIPT before including it
#else
#include "rebuild_abi.h"
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/CLevelScriptBase.h"
#include "engine/CEntityScriptBase.h"
namespace NScript {
class CQ_SunnyvaleMasterData;
class CQ_BowerstoneTownLifeIntroScript : public CLevelScriptBase<CQ_SunnyvaleMasterData> {
public:
    virtual void RegisterMain();                                         // 0x00D23D20
    virtual void Main();                                                 // 0x00D23DC0
    virtual void Init();                                                 // 0x00D23D10
    virtual void OnPersist(CPersistContext&);                            // 0x00D24660
    bool ArenaFinished;                                                  // +0x48
    bool DoneGuardSpeech;                                                // +0x49
    bool PoshGuardComplete;                                              // +0x4a
#ifdef FABLE_RETAIL_BOWERSTONE_GUARD_MAIN_PASS33
    // Inferred: FableWin and Ego_r mark Main, Alloc, Init and GetParentScript inline.
    class CBowerstoneIntroGuard : public CEntityScriptBase {
    public:
        CBowerstoneIntroGuard(CQ_BowerstoneTownLifeIntroScript& parent, CScriptDataBase* data, const CScriptThing& me)

#ifdef FABLE_TEST_LINK_SUBJECT
        ;
#else
        : CEntityScriptBase(parent.Game, me), ParentClass(parent)
        {
            PMasterData = static_cast<CQ_SunnyvaleMasterData*>(data);
        }
#endif

        static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Alloc(
            CQ_BowerstoneTownLifeIntroScript& parent, CScriptDataBase* data, const CScriptThing& me)

#ifdef FABLE_TEST_LINK_SUBJECT
        ;
#else
        {
            return CCountedPointer<CEntityScriptBase>(new CBowerstoneIntroGuard(parent, data, me));
        }
#endif

        virtual CScriptBase* GetParentScript() const
#ifdef FABLE_TEST_LINK_SUBJECT
        ;
#else
        { return &ParentClass; }
#endif

    protected:
        CQ_BowerstoneTownLifeIntroScript& ParentClass;
        CQ_SunnyvaleMasterData* PMasterData;
    private:
        virtual void Init()

#ifdef FABLE_TEST_LINK_SUBJECT
        ;
#else
        {
            Game.SetThingHasInformation(Me, false, true, false);
            Game.EntitySetAsKillable(Me, false, true);
        }
#endif

        virtual void OnPersist(CPersistContext&)
#ifdef FABLE_TEST_LINK_SUBJECT
        ;
#else
        {}
#endif

        virtual void OnPredicateFail()
#ifdef FABLE_TEST_LINK_SUBJECT
        ;
#else
        {}
#endif

        virtual void Main()

#ifdef FABLE_TEST_LINK_SUBJECT
        ;
#else
        {
            TRetVoid _Fail_Val;
            SetPredicate(CIsThingAlive(Me));
            CScriptGameResourceObjectScriptedThingBase seh_me;
            if (seh_me.IsValid()) seh_me.Release();
            while (!Game.StartScriptingEntity(Me, seh_me, SCRIPT_AI_PRIORITY_HIGHEST)) {
                Game.NewScriptFrame();
                if (IsActiveThreadTerminating()) return _Fail_Val.Return();
            }
            if (IsActiveThreadTerminating()) {
                _Fail_Val.Return();
#ifdef _MSC_VER
#pragma inline_depth(0)
#endif
                return;
#ifdef _MSC_VER
#pragma inline_depth()
#endif
            }

            if (!ParentClass.DoneGuardSpeech) {
                if (IsActiveThreadTerminating()) {
                    _Fail_Val.Return();
#ifdef _MSC_VER
#pragma inline_depth(0)
#endif
                    return;
#ifdef _MSC_VER
#pragma inline_depth()
#endif
                }

                std::map<CCharString, CScriptGameResourceObjectScriptedThingBase> mymap;
                CScriptGameResourceObjectScriptedThingBase seh_Hero;
                while (!Game.StartScriptingEntity(Game.GetHero(), seh_Hero, SCRIPT_AI_PRIORITY_HIGHEST)) {
                    Game.NewScriptFrame();
                    if (IsActiveThreadTerminating()) {
                        _Fail_Val.Return();
#ifdef _MSC_VER
#pragma inline_depth(0)
#endif
                        return;
#ifdef _MSC_VER
#pragma inline_depth()
#endif
                    }

                }
                if (IsActiveThreadTerminating()) {
                    _Fail_Val.Return();
#ifdef _MSC_VER
#pragma inline_depth(0)
#endif
                    return;
#ifdef _MSC_VER
#pragma inline_depth()
#endif
                }

                mymap["HERO"] = seh_Hero;
                mymap["Guard"] = seh_me;
                {
                    // Inferred: the editor has just a movie local. This scope
                    // owns that handle until after the pause guard exits.
                    // Without it VC7.1 expands the counted release at +333.
                    struct SpeechMovie {
                        CScriptGameResourceObjectMovieBase movie;
                    } speech;
                    Game.StartMovieSequence("", speech.movie);
                    CWideScreenMagicPauseEntities PauseMyEntitiesPlease(Game);
                    Game.FixMovieSequenceCamera(true);
                    RunCutsceneMacro("CS_BOWERSTONE_INTRO_TOWN", mymap, 0, 0, false, true);
                    Game.FixMovieSequenceCamera(false);
                    AddLogbookTutorialEntry("TEXT_QST_LOG_TOWNS_LAWANDORDER");
                    AddLogbookTutorialEntry("TEXT_QST_LOG_TOWNS_PUBS");
                    ParentClass.DoneGuardSpeech = true;
                }
#ifdef _MSC_VER
#pragma inline_depth(0)
#endif
            }
#ifdef _MSC_VER
#pragma inline_depth()
#endif

            if (seh_me.IsValid()) seh_me.Release();

#ifdef _MSC_VER
#pragma inline_depth(0)
#endif
            return;
#ifdef _MSC_VER
#pragma inline_depth()
#endif
        }
#endif

    };
#else
    class CBowerstoneIntroGuard;                                         // Alloc 0x00D24210
#endif
    class CBowerstoneIntroGuardToPosh;                                   // Alloc 0x00D24330
#ifdef FABLE_RETAIL_CQ_BOWERSTONETOWNLIFEINTROSCRIPT_ALLOC
    // Retail opt-in (NF436, row 0x00D253B0 Alloc): FableWin.pdb ??_7CQ_BowerstoneTownLifeIntroScript@NScript@@6B@ / LF_CLASS (all public: the user ctor, static
    //   Alloc, the virtual overrides) for what this header does not declare yet: CQ_BowerstoneTownLifeIntroScript, Alloc. Declarations only, no layout
    //   change; existing includers do not define the macro.
public:
    CQ_BowerstoneTownLifeIntroScript(CScriptDataBase* data, CGameScriptInterfaceBase& game); // FableWin.pdb ??0CQ_BowerstoneTownLifeIntroScript@NScript@@QAE@PAVCScriptDataBase@@AAVCGameScriptInterfaceBase@@@Z
    static CScriptBase* FABLE_FASTCALL Alloc(CScriptDataBase*, CGameScriptInterfaceBase&);   // 0x00D253B0
#endif
};
}
FABLE_STATIC_ASSERT_AT(37, sizeof(NScript::CQ_BowerstoneTownLifeIntroScript) == 0x4c);
#ifdef FABLE_RETAIL_CQ_BOWERSTONETOWNLIFEINTROSCRIPT_GUARDTOPOSH
// Retail opt-in (B12A 2026-12-08, row 0x00D24A40 Main): the nested entity script CBowerstoneIntroGuardToPosh (Ego_r.pdb, 28 bytes:
// CEntityScriptBase 0x14, ParentClass +0x14, PMasterData +0x18; the landed Alloc 0x00D24330 news 0x1c). FableWin.pdb LF_CLASS 0x11E5D:
// ParentClass is `CQ_BowerstoneTownLifeIntroScript&` (LF_POINTER mode ref) and both members are protected; Main and Init are private
// virtuals, GetParentScript public virtual, Alloc public static (no inline attribute on Main: an out-of-line member). Main 0x00D24A40 is
// slot 1 of the entity vtable 0x012CB5E0 (Init 0x00D243E0, GetParentScript 0x00D243D0 landed). Declarations only.
namespace NScript {
class CQ_BowerstoneTownLifeIntroScript::CBowerstoneIntroGuardToPosh : public CEntityScriptBase {
public:
    static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Alloc(CQ_BowerstoneTownLifeIntroScript&, CScriptDataBase*, const CScriptThing&); // 0x00D24330
    virtual CScriptBase* GetParentScript() const;                        // 0x00D243D0
private:
    virtual void Init();                                                 // 0x00D243E0
    virtual void Main();                                                 // 0x00D24A40
protected:
    CQ_BowerstoneTownLifeIntroScript& ParentClass;                       // +0x14
    CQ_SunnyvaleMasterData* PMasterData;                                 // +0x18
};
}
FABLE_STATIC_ASSERT_AT(65, sizeof(NScript::CQ_BowerstoneTownLifeIntroScript::CBowerstoneIntroGuardToPosh)==0x1c);
#endif

#endif // FABLE_RETAIL_NSCRIPT
#endif // FABLE_ENGINE_CQ_BOWERSTONETOWNLIFEINTROSCRIPT_H
