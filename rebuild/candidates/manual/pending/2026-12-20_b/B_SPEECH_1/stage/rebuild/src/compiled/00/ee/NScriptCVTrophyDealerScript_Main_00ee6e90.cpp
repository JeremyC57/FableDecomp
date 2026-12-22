// NScript::CV_TrophyDealerScript::Main() -- the Trophy Dealer quest main: switch off Witchwood2's creature generators, bind the TrophyDealerInCave and DemonDoorFace entity scripts, activate V_SingingStones without loading resources, spawn HilightGuildTeleporter, wait for Witchwood1 to load, then set the quest card objective (FIND_TROPHY_DEALER_OBJECTIVE_02, Witchwood2) and kick off the V_TrophyDealer quest start screen
// Leaf: ?Main@CV_TrophyDealerScript@NScript@@UAEXXZ
// Flags: /O2 /Oy /W3
// Retail: Fable.exe (TLC, VC7.1) @ 0x00EE6E90, 767 bytes, thiscall, plain `ret`.
// Identity (proven): slot 2 (Main) of the quest-script vtable 0x012F51F4 [dtor 0x00EE80E0, RegisterMain 0x00EE6DF0 (landed as
//   NScript::CV_TrophyDealerScript::RegisterMain), Main 0x00EE6E90, Init 0x00EE6D60 (landed ...::Init), OnPersist 0x00CBD4E0];
//   Ego_r.pdb 0x00F5FA70 ?Main@CV_TrophyDealerScript@NScript@@UAEXXZ. The two binding factories are the class's landed Alloc
//   statics (CTrophyDealerInCave 0x00EE7340, CDemonDoorFace 0x00EE7430; Ego_r donor order 0x00F5F6D0 / 0x00F5F7D0) and the
//   spawned thread is the PDB member HilightGuildTeleporter 0x00EE71A0 (landed; spawn string "HilightGuildTeleporter").
//   Catalog label: sub_00ee6e90 (gap scan).
// Callees: operator new 0x00BFEA1A, CCharString(const char*, long) 0x0099EBF0 / copy 0x0099EC30 / ~ 0x0099EAE0,
//   CScriptBase::IsActiveThreadTerminating 0x00CB7940 / AddSpawnedFunction 0x00CB7E50 / AddEntityScriptBinding 0x00CB8230 /
//   PostAddScriptedEntities 0x00CB8930, CSpawnedFuncBase ctor 0x00CDD450; vtables CEntityScriptBinding<T> 0x012F52A4,
//   CSpawnedFunc<T> 0x012F5234; CGameScriptInterface slots 7 NewScriptFrame, 12 IsRegionLoaded, 64 PostAddScriptedEntities,
//   278 ActivateQuestWithoutLoadingResources, 296 SetQuestCardObjective, 309 KickOffQuestStartScreen,
//   558 SetCreatureGeneratorsEnabled, 655 GetActiveQuestName (ghidra_out/cgsi_slots_aligned.tsv).
// Literals: "Witchwood2" 0x012DCEF8, "TrophyDealerInCave" 0x012F52AC, "DemonDoorFace" 0x012F5294, "V_SingingStones"
//   0x012F2DDC, "HilightGuildTeleporter" 0x012F527C, "" 0x0122D70E, "Witchwood1" 0x012CC268,
//   "TEXT_QUEST_FIND_TROPHY_DEALER_OBJECTIVE_02" 0x012F5250, "V_TrophyDealer" 0x012C5200.
// Layout (retail = Ego_r.pdb - 0x14): Game +0x40, PMasterData +0x44; Main reads no member of its own.
// Model: engine/CV_TrophyDealerScript.h with the in-class Alloc, Main and HilightGuildTeleporter (FABLE_RETAIL_TROPHY_MAIN_PASS33), the shared text of the
//   0x00EE91E0 row, so every copy the header emits is one pick-any body. It replaces the row's own class model (speech kit respell, 2026-12-21).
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
