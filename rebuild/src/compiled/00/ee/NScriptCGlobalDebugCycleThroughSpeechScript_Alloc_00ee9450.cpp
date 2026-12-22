// NScript::CGlobal_DebugCycleThroughSpeechScript::Alloc(CScriptDataBase* data, CGameScriptInterfaceBase& game) -- the script-info factory: a new CGlobal_DebugCycleThroughSpeechScript(game) (operator new(0x44) 0x00BFEA1A, null-checked, the constructor inlined), returned as its CScriptBase
// Leaf: ?Alloc@CGlobal_DebugCycleThroughSpeechScript@NScript@@SIPAVCScriptBase@@PAVCScriptDataBase@@AAVCGameScriptInterfaceBase@@@Z
// Flags: /O2 /Oy /W3
// Retail: Fable.exe (TLC, VC7.1) @ 0x00EE9450, 46 bytes, static __fastcall (data in ecx, unused; the interface in edx): operator new,
//   then CScriptBase::CScriptBase 0x00CB8110, Game (+0x40) = &game, vftable 0x012F54B4 (no RTTI; bound ??_7CGlobal_DebugCycleThroughSpeechScript@NScript@@6B@).
// Identity: Ego_r.pdb + FableWin.pdb ?Alloc@CGlobal_DebugCycleThroughSpeechScript@NScript@@SIPAVCScriptBase@@PAVCScriptDataBase@@AAVCGameScriptInterfaceBase@@@Z
//   (bound, witness 0x00CD52D0 RegisterScripts, name "Global_DebugCycleThroughSpeech"). Out-of-line ctor copy 0x00EE90F0 (landed).
// Model: engine/CGlobal_DebugCycleThroughSpeechScript.h with the in-class Alloc and Main (FABLE_RETAIL_SPEECH_CLASS_PASS33), so this unit's copies are
//   the same pick-any bodies as the 0x00EE91E0 row's; it is that row's text with its own Leaf. The Trophy Dealer factory helper has to stay: without
//   it this unit's copy of Main is 565 bytes, not retail's 613 (speech kit respell, 2026-12-21).
#define FABLE_RETAIL_SPEECH_CLASS_PASS33
#define FABLE_RETAIL_SCRIPT_RESOURCE_BASE_EXPAND_PASS31
#define FABLE_RETAIL_ORCHARD_FARMER_INLINE_VIRTUAL
#define FABLE_RETAIL_CLEVELSCRIPTNOMASTERBASE_CTOR_INLINE
#define FABLE_RETAIL_CGLOBAL_DEBUGCYCLETHROUGHSPEECHSCRIPT_ALLOC
// Inline-budget: retain the final marker cleanup call and expand the speech actor query and release.
#define FABLE_RETAIL_SPEECH_EXIT_PASS33
#define FABLE_RETAIL_SPEECH_SET_CLEANUP_PASS31
#define FABLE_RETAIL_SPEECH_SET_DTOR26
#define FABLE_RETAIL_SPEECH_CTOR_DECL26

#define FABLE_RETAIL_SPEECH_EXPAND_INCREMENT26
#define FABLE_RETAIL_SPEECH_POINTER_COPY_PASS33
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA
#define FABLE_RETAIL_STLP_RB_INCREMENT_SIZE_OWNER_PASS27
#include "fable_compiler.h"
#define FABLE_RETAIL_LEVEL_NOMASTER_ORIGINAL_REFERENCE_PASS29
#define FABLE_RETAIL_PHASE1_ARCHER_PASS26
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_BASE_OBJECT

#define FABLE_RETAIL_STLP_SET
#define FABLE_RETAIL_STLP_SET_EMPTY
#include "engine/EScriptAIPriority.h"
#include "engine/ETextGroupSelectionMethod.h"
#include "engine/fable_script_text.h"
#include "engine/CCountedPointer.h"
#define FABLE_RETAIL_SPEECH_THING_FUNCTIONS_PASS31
#include "engine/CScriptThing.h"
#include "stlport/fable_map.h"
#include "engine/CScriptGameResourceObjectScriptedThingBase.h"
#include "engine/CGameScriptInterfaceBase.h"
// Inline-budget: the out-of-line iterator increment expands the tree walk.
// The speech loop calls the same tree walk out of line.
#ifdef _MSC_VER
#pragma inline_depth(1)
#endif
namespace std {
template<> inline _Rb_tree_iterator<unsigned long, _Const_traits<unsigned long> >&
_Rb_tree_iterator<unsigned long, _Const_traits<unsigned long> >::operator++()
{
    _M_node = _Rb_global<bool>::_M_increment(_M_node);
    return *this;
}
}
#ifdef _MSC_VER
#pragma inline_depth()
#endif
template void std::_Rb_tree<unsigned long,unsigned long,std::_Identity<unsigned long>,std::less<unsigned long>,std::allocator<unsigned long> >::clear();
#define FABLE_RETAIL_SUSPENDABLE_PROCESS
#define FABLE_RETAIL_CSPAWNEDFUNCBASE_DTOR_DECL_ONLY
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_CLEVELSCRIPTBASE_ORIGINAL_MEMBERS
#define FABLE_RETAIL_TROPHY_MAIN_PASS33
#include "engine/CSpawnedFunc.h"
#include "engine/CEntityScriptBinding.h"
// Reuse the landed spawn wrapper as a local free function. Its member owner is unproven.
#include "engine/CScriptBase.h"
namespace {
inline void SpawnFunction(CScriptBase& owner, CSpawnedFuncBase* function, const char* regionName = "")
{
    owner.AddSpawnedFunction(function, CCharString(regionName));
}
}
#include "engine/CV_TrophyDealerScript.h"
// Fidelity: scaffolding, not retail (owner approval 2026-12-21 for the 0x00EE91E0 group; findings in docs/journal/2026-12/2026-12-21_00ee91e0_unblock.md). R2 keeps the Trophy Dealer factory callable.
namespace {
typedef CScriptBase* (FABLE_FASTCALL *TrophyFactory)(CScriptDataBase*, CGameScriptInterfaceBase&);
TrophyFactory TrophyFactoryAddress()
{
    return &NScript::CV_TrophyDealerScript::Alloc;
}
}
#include "engine/CGlobal_DebugCycleThroughSpeechScript.h"

// Fidelity: scaffolding, not retail (owner approval 2026-12-21 for the 0x00EE91E0 group; findings in docs/journal/2026-12/2026-12-21_00ee91e0_unblock.md). R2 keeps the original script factory callable.
namespace {
typedef CScriptBase* (FABLE_FASTCALL *SpeechFactory)(CScriptDataBase*, CGameScriptInterfaceBase&);
SpeechFactory SpeechFactoryAddress()
{
    return &NScript::CGlobal_DebugCycleThroughSpeechScript::Alloc;
}
}
