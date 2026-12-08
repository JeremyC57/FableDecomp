// NScript::CGlobal_DebugCycleThroughSpeechScript::Main() -- debug speech cycle (see a0 line 1)
// Grade: DIFFER(605v613) -- retail opens the set ctor but calls the tree ctor 0x00A394D0 (ours opens it), and destroys the set at three depths (exit1 `call 0x004D0740` with its own epilogue; loop-exit pad clear 0x004CFF70 + 0x004CFFB0; normal end `call 0x004D0E20`) where ours calls ~set at every site; a MIXED heuristic/budget inline split, see NOTES.md
// Leaf: ?Main@CGlobal_DebugCycleThroughSpeechScript@NScript@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00EE91E0, 613 bytes, thiscall, plain `ret`.
// Identity (proven): slot 2 (Main) of the script vtable 0x012F54B4 (slot 1 = the landed RegisterMain 0x00EE9120, whose
//   "Main" thread calls slot 2 through the vcall thunk); Ego_r.pdb and FableWin.pdb ?Main@CGlobal_DebugCycleThroughSpeechScript@NScript@@UAEXXZ.
//   Catalog label Script_MakeThingsSpeakNumbered (invented).
// Callees: CScriptBase::IsActiveThreadTerminating 0x00CB7940; Game (+0x40) slots 70 GetHero, 596 DebugGetAllTextEntriesForTargetedThing,
//   371 FixMovieSequenceCamera, 8 StartScriptingEntity, 113 AddScreenTitleMessage, 7 NewScriptFrame, 655 GetActiveQuestName,
//   281 DeactivateQuestLater; CScriptThing slot 75 IsAlive (inline wrapper), ~CScriptThing 0x004AA840, ~CBaseClass 0x0099A2E0,
//   operator delete 0x00BFE9BC; std::_Rb_tree<unsigned long,...>::_Rb_tree(const less&, const allocator&) 0x00A394D0,
//   _Rb_global<bool>::_M_increment 0x004292C0; GFIntToCharString 0x0099F830 (__fastcall), ~CCharString 0x0099EAE0; CBaseObject()
//   0x0099A380; CScriptGameResourceObjectScriptedThingBase::Speak(const CScriptThing&, unsigned long, ETextGroupSelectionMethod,
//   bool, bool, bool) 0x007E7380, ::IsPerformingScriptTask 0x007E7450, ~ 0x007E74D0; vtables CScriptThing 0x01238C8C,
//   CScriptGameResourceObjectScriptedThingBase 0x0127094C.
// Layout: retail CScriptBase (0x40) then the interface Game +0x40 (Ego_r.pdb 0x58 = 0x54 + 4). The set's tree is {header node,
//   node count, compare} (STLport 4.6 text of the landed 0x00A394D0 model).
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_LEVEL_NOMASTER_ORIGINAL_REFERENCE_PASS29
#define FABLE_RETAIL_PHASE1_ARCHER_PASS26
#define FABLE_RETAIL_STLP_SET
#define FABLE_RETAIL_STLP_SET_EMPTY
#include "fable_compiler.h"
#include "engine/EScriptAIPriority.h"
#include "engine/ETextGroupSelectionMethod.h"
#include "engine/TRetVoid.h"
#include "engine/fable_script_text.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "stlport/fable_map.h"
#include "engine/CGlobal_DebugCycleThroughSpeechScript.h"
#include "engine/CScriptGameResourceObjectScriptedThingBase.h"
#include "engine/CGameScriptInterfaceBase.h"
inline CScriptThing::CScriptThing(const CScriptThing& other) : CBaseClass(other), PImp(other.PImp) { }
inline CScriptThing::~CScriptThing() { }
inline bool CScriptThing::IsAlive() const { return !PImp.IsNull() && PImp->IsAlive(); }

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
                return _Fail_Val.Return();
            Game.FixMovieSequenceCamera(true);
            CScriptGameResourceObjectScriptedThingBase seh_target;
            Game.StartScriptingEntity(targeted_thing, seh_target, SCRIPT_AI_PRIORITY_HIGHEST);
            for (std::set<unsigned long>::iterator it = entries.begin(); it != entries.end(); ++it) {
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
    }
    Game.DeactivateQuestLater(Game.GetActiveQuestName(), 0);
}
