// Leaf: ?Main@CGlobal_DebugCycleThroughSpeechScript@NScript@@UAEXXZ
// Flags: /O2 /Oy /W3
// Inline-budget: Preserve the two out-of-line set cleanups and the expanded terminating loop cleanup.
// The two out-of-line sites bind distinct native helpers. Their set/tree identities remain open.
#define FABLE_RETAIL_SPEECH_SET_CLEANUP_PASS31
#define FABLE_RETAIL_SPEECH_SET_DTOR26
#define FABLE_RETAIL_SPEECH_CTOR_DECL26

#define FABLE_RETAIL_SPEECH_EXPAND_INCREMENT26
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA
#define FABLE_RETAIL_STLP_RB_INCREMENT_SIZE_OWNER_PASS27
#include "fable_compiler.h"
#define FABLE_RETAIL_LEVEL_NOMASTER_ORIGINAL_REFERENCE_PASS29
#define FABLE_RETAIL_PHASE1_ARCHER_PASS26
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CSCRIPTGAMERESOURCEOBJECTSCRIPTEDTHINGBASE_OUTOFLINE_DTOR
#define FABLE_RETAIL_STLP_SET
#define FABLE_RETAIL_STLP_SET_EMPTY
#include "engine/EScriptAIPriority.h"
#include "engine/ETextGroupSelectionMethod.h"
#include "engine/TRetVoid.h"
#include "engine/fable_script_text.h"
#include "engine/CCountedPointer.h"
#define FABLE_RETAIL_SPEECH_THING_FUNCTIONS_PASS31
#include "engine/CScriptThing.h"
#include "stlport/fable_map.h"
#include "engine/CGlobal_DebugCycleThroughSpeechScript.h"
#include "engine/CScriptGameResourceObjectScriptedThingBase.h"
#include "engine/CGameScriptInterfaceBase.h"
// Inline-budget: the out-of-line iterator increment expands the tree walk.
// The speech loop calls the same tree walk out of line.
#pragma inline_depth(1)
namespace std {
template<> inline _Rb_tree_iterator<unsigned long, _Const_traits<unsigned long> >&
_Rb_tree_iterator<unsigned long, _Const_traits<unsigned long> >::operator++()
{
    _M_node = _Rb_global<bool>::_M_increment(_M_node);
    return *this;
}
}
#pragma inline_depth()
void NScript::CGlobal_DebugCycleThroughSpeechScript::Main()
{
    TRetVoid _Fail_Val;
    CScriptThing targeted_thing = Game.GetHero();
    if (targeted_thing.IsAlive()) {
        if (IsActiveThreadTerminating())
            return _Fail_Val.Return();
        std::set<unsigned long> entries;
        Game.DebugGetAllTextEntriesForTargetedThing(entries);
        if (!entries.empty()) {
            if (IsActiveThreadTerminating())
#pragma inline_depth(0)
                return _Fail_Val.Return();
#pragma inline_depth()
            Game.FixMovieSequenceCamera(true);
            CScriptGameResourceObjectScriptedThingBase seh_target;
            Game.StartScriptingEntity(targeted_thing, seh_target, SCRIPT_AI_PRIORITY_HIGHEST);
            bool stop = false;
            if (false) { } else for (std::set<unsigned long>::iterator it = entries.begin(); it != entries.end(); ++it) {
                if (IsActiveThreadTerminating())
                    return _Fail_Val.Return();
                Game.AddScreenTitleMessage(GFIntToCharString(*it), 0.0f, true);
                seh_target.Speak(Game.GetHero(), *it, GROUP_SELECT_NONE, false, true, false);
                while (seh_target.IsPerformingScriptTask()) {
                    Game.NewScriptFrame();
                    if (IsActiveThreadTerminating())
                        return _Fail_Val.Return();
                }
                if (IsActiveThreadTerminating())
                    return _Fail_Val.Return();
            }
            if (IsActiveThreadTerminating())
                return _Fail_Val.Return();
            Game.FixMovieSequenceCamera(false);
        }
#pragma inline_depth(0)
    }
#pragma inline_depth()
    Game.DeactivateQuestLater(Game.GetActiveQuestName(), 0);
}
