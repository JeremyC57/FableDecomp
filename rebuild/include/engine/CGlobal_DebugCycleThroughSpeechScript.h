#ifndef FABLE_ENGINE_CGLOBAL_DEBUGCYCLETHROUGHSPEECHSCRIPT_H
#define FABLE_ENGINE_CGLOBAL_DEBUGCYCLETHROUGHSPEECHSCRIPT_H
#include "engine/CLevelScriptNoMasterBase.h"
#ifdef FABLE_RETAIL_CGLOBAL_DEBUGCYCLETHROUGHSPEECHSCRIPT_ALLOC
class CScriptDataBase;
#endif
namespace NScript {
class CGlobal_DebugCycleThroughSpeechScript : public CLevelScriptNoMasterBase {
public:
#ifdef FABLE_RETAIL_SPEECH_ORIGINAL_CTOR_PASS31
    explicit CGlobal_DebugCycleThroughSpeechScript(CGameScriptInterfaceBase& game);
#endif
#ifdef FABLE_RETAIL_CGLOBAL_DEBUGCYCLETHROUGHSPEECHSCRIPT_ALLOC
    // Add-only opt-in (agent BEH57, 2026-12-07, row 0x00EE9450 Alloc): the constructor in the class, as retail inlines it in Alloc
    // (needs FABLE_RETAIL_CLEVELSCRIPTNOMASTERBASE_CTOR_INLINE), and the factory. Ego_r + FableWin
    // ?Alloc@CGlobal_DebugCycleThroughSpeechScript@NScript@@SIPAVCScriptBase@@PAVCScriptDataBase@@AAVCGameScriptInterfaceBase@@@Z;
    // ctor ??0CGlobal_DebugCycleThroughSpeechScript@NScript@@QAE@AAVCGameScriptInterfaceBase@@@Z (FableWin; out-of-line copy 0x00EE90F0).
    CGlobal_DebugCycleThroughSpeechScript(CGameScriptInterfaceBase& game) : CLevelScriptNoMasterBase(game) {}
#ifdef FABLE_RETAIL_SPEECH_CLASS_PASS33
    static CScriptBase* FABLE_FASTCALL Alloc(CScriptDataBase*, CGameScriptInterfaceBase& game)
    {
        return new CGlobal_DebugCycleThroughSpeechScript(game);
    }
#else
    static CScriptBase* FABLE_FASTCALL Alloc(CScriptDataBase*, CGameScriptInterfaceBase&);
#endif
#endif
    virtual void RegisterMain();
    virtual void Init();
#ifdef FABLE_RETAIL_SPEECH_CLASS_PASS33
    // Inferred from FableWin's inline flag for Main in register_scripts.
    // The first cancellation expands ~set only. The normal exit calls ~set.
    virtual void Main()
    {
        CScriptThing targeted_thing = Game.GetHero();
        if (targeted_thing.IsAlive()) {
            if (IsActiveThreadTerminating())
                return;
            std::set<unsigned long> entries;
            Game.DebugGetAllTextEntriesForTargetedThing(entries);
            if (!entries.empty()) {
                if (IsActiveThreadTerminating())
#ifdef _MSC_VER
#pragma inline_depth(1)
#endif
                    return;
#ifdef _MSC_VER
#pragma inline_depth()
#endif
                Game.FixMovieSequenceCamera(true);
                CScriptGameResourceObjectScriptedThingBase seh_target;
                Game.StartScriptingEntity(targeted_thing, seh_target, SCRIPT_AI_PRIORITY_HIGHEST);
                for (std::set<unsigned long>::iterator it = entries.begin(); it != entries.end(); ++it) {
                    if (IsActiveThreadTerminating())
                        return;
                    Game.AddScreenTitleMessage(GFIntToCharString(*it), 0.0f, true);
                    seh_target.Speak(Game.GetHero(), *it, GROUP_SELECT_NONE, false, true, false);
                    while (seh_target.IsPerformingScriptTask()) {
                        Game.NewScriptFrame();
                        if (IsActiveThreadTerminating())
                            return;
                    }
                    if (IsActiveThreadTerminating())
                        return;
                }
                if (IsActiveThreadTerminating())
                    return;
                Game.FixMovieSequenceCamera(false);
            }
#ifdef _MSC_VER
#pragma inline_depth(0)
#endif
        }
#ifdef _MSC_VER
#pragma inline_depth()
#endif
        Game.DeactivateQuestLater(Game.GetActiveQuestName(), 0);
    }
#elif defined(FABLE_TEST_TROPHY_PAIR_PASS33)
    static CScriptBase* FABLE_FASTCALL Alloc(CScriptDataBase*, CGameScriptInterfaceBase&);
    virtual void Main();
#else
        // Inferred from FableWin's inline flag for Main in register_scripts.
        // The first cancellation expands ~set only. The normal exit calls ~set.
        virtual void Main();
#endif
};
}
#endif
