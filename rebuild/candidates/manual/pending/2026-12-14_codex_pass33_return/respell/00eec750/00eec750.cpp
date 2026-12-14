#define FABLE_RETAIL_CLEVELSCRIPTNOMASTERBASE_CTOR_INLINE
#define FABLE_RETAIL_REWARD_CHEST_FACTORY_PASS33
#define FABLE_RETAIL_CPREDICATEBASE_ORIGINAL_MEMBERS
#define FABLE_RETAIL_CISTHINGCONSCIOUS_ORIGINAL_ACCESS
#define FABLE_RETAIL_CSCRIPTTHING_ORIGINAL_ACCESS
#define FABLE_RETAIL_LEVEL_NOMASTER_ORIGINAL_REFERENCE_PASS29
#define FABLE_RETAIL_CSCRIPTTHING_PROTECTED_NULLSTRING_PASS32
// Leaf: ?Alloc@CGlobal_GiveHeroItemsFromRewardChestScript@NScript@@SIPAVCScriptBase@@PAVCScriptDataBase@@AAVCGameScriptInterfaceBase@@@Z
// Flags: /O2 /Oy /W3
// Inline-budget: the IsAlive null return inlines in Main at +0x97.
// The compound && expression left a direct call, reducing Main to 613 bytes.
// The chest script's Alloc installs its table at 012f5730, with Main in slot 2.
// FableWin 03ade690 checks IsAlive and GetDefName on the used target.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_SCRIPT_LITERAL_EQUALITY_PASS33
#define FABLE_RETAIL_CBASICSTRING_TEXT_EQ_COMPARE_ZERO
#define FABLE_RETAIL_CBASICSTRING_COMPARE_BODY
#define FABLE_RETAIL_BEARDY_ORIGINAL_TEXT_COMPARISON_PASS27
#include "fable_compiler.h"
#include <string.h>
#include "engine/TRetVoid.h"
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/CIsThingConscious.h"
inline bool CScriptThing::IsAlive() const
{
    if (PImp.IsNull()) return false;
    return PImp->IsAlive();
}
inline CCharString CScriptThing::GetDefName() const
{
    const CScriptThing* imp = PImp.Data;
    if (imp == 0)
        return NullString;
    return imp->GetDefName();
}
inline NScript::CIsThingConscious::CIsThingConscious(const CScriptThing& thing) : Thing(thing) { }
inline NScript::CIsThingConscious::~CIsThingConscious() { }

#include "engine/CGlobal_GiveHeroItemsFromRewardChestScript.h"

// Fidelity: scaffolding, not retail. R2 takes the original factory's address.
namespace {
typedef CScriptBase* (FABLE_FASTCALL *Factory)(CScriptDataBase*, CGameScriptInterfaceBase&);
Factory FactoryAddress() { return &NScript::CGlobal_GiveHeroItemsFromRewardChestScript::Alloc; }
}
