// NScript::CPersonalScript_EmptyScript::CSwordChest::Main() -- sword-chest script: wait until the hero uses the chest, then, if "LovelyBigSword" is alive and not already carried by the hero, make the hero carry it in hand
// Leaf: ?Main@CSwordChest@CPersonalScript_EmptyScript@NScript@@EAEXXZ
// Identity (naming wave 11): ?Main@CSwordChest@CPersonalScript_EmptyScript@NScript@@EAEXXZ (Ego_r.pdb / FableWin.pdb name lists); retail vtable 0x012F61C0 slot 1 is stored by the factory 0x00EF21B0 registered as "SwordChest"
// Retail 0x00EF2290, 400 bytes, `ret`.
// Callees: CScriptThing::CScriptThing(const CScriptThing&) 0x004ABE90, the filter registration 0x00F35B10,
// ~CIsThingAlive 0x00E241B0 (out of line in this TU), IsDone 0x00F35B30, CCharString(const char*, long) 0x0099EBF0
// ("SCRIPT_NAME_HERO" 0x0125D1C8, "LovelyBigSword" 0x012F61DC), ~CCharString 0x0099EAE0, ~CScriptThing 0x004AA840;
// CScriptThing slot 20 MsgIsUsedBy (+0x50) on Me, and on the sword (inlined, devirtualised) slot 75 IsAlive (+0x12c) and
// slot 63 IsBeingCarriedBy (+0xfc) forwarded to PImp.Data; CGameScriptInterface slots 7 NewScriptFrame, 72
// GetThingWithScriptName (+0x120, by-value CScriptThing), 142 MakeHeroCarryItemInHand (+0x238).
// Layout = Ego_r.pdb CSwordChest (28 bytes): CEntityScriptBase {vptr, Game +4, CScriptThing Me +8}, ParentClass +0x14,
// PMasterData +0x18; CScriptThing per the landed script model (CBanditCronies::Main 0x00E03810: vptr, PImp +4/+8).
// Shape: `!Me.MsgIsUsedBy("...")` is a byte computed (`neg ; sbb ; inc`) before the string's dtor, the rotated wait loop
// repeats it; the sword test `IsAlive() && !IsBeingCarriedBy("...")` keeps a conditional-temporary flag zeroed at entry;
// the forwarding IsBeingCarriedBy needs `__forceinline virtual` (a plain inline virtual is called out of line).
// Naming wave 35: identity reg 00ef09eb "SwordChest" in 00ef0090; Alloc 00ef21b0; vtable 012f61c0 slot 1; PDB ?Main@CSwordChest@CPersonalScript_EmptyScript@NScript@@; refs=1; Anniversary RTTI agrees (confirmed); was under-qualified CSwordChest::Main (wave3/labels_alloc.tsv); PDB ?Main@CSwordChest@CPersonalScript_EmptyScript@NScript@@EAEXXZ in Ego_r.pdb / FableWin.pdb.
//   Was already this symbol, with a bare `// Leaf:` line and the old file name; this source now defines the PDB member (class model unchanged); same bytes.
// Inline-budget: inline_depth(0) where a thing is destroyed: Fable.exe calls ~CScriptThing 0x004AA840 there, which stood compiled in its object long before this Main; in this small file it does not.
#define FABLE_RETAIL_CLEVELSCRIPTBASE_ORIGINAL_MEMBERS
#define FABLE_RETAIL_CENTITYSCRIPTBASE_ORIGINAL_MEMBERS
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/C3DVector.h"
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/CEntityScriptBase.h"
#include "engine/CIsThingAlive.h"
#include "engine/CScriptGameResourceObjectScriptedThingBase.h"
#include "engine/EScriptAIPriority.h"
#include "engine/ETextGroupSelectionMethod.h"
#define FABLE_RETAIL_CPERSONALSCRIPT_EMPTYSCRIPT_ENTITIES
#include "engine/CEmptyData.h"
#if defined(_MSC_VER) && _MSC_VER < 1400
#define for if(0){}else for
#endif
#include "engine/CIsThingAlive.h"
#include "engine/CPersonalScript_EmptyScript.h"
#if defined(_MSC_VER) && _MSC_VER < 1400
#undef for
#endif
inline bool CScriptThing::IsAlive() const { return !PImp.IsNull() && PImp->IsAlive(); }   // 0x004AB130
// Inline-budget: forced, as in the landed row: Fable.exe has the test expanded here (0x00EF23BB); the body is the one of its home 0x004AAFE0.
FABLE_FORCEINLINE bool CScriptThing::IsBeingCarriedBy(const CCharString& name) const { const CScriptThing* imp = PImp.Data; if (!imp) return false; return imp->IsBeingCarriedBy(name); }
inline CScriptThing::~CScriptThing() { }   // 0x004AA840
inline NScript::CIsThingAlive::CIsThingAlive(const CScriptThing& thing) : Thing(thing) { }
inline NScript::CIsThingAlive::~CIsThingAlive() { }   // 0x00E241B0
// Fidelity: scaffolding, not retail. In Fable.exe's object other scripts made the predicate before this Main; here this helper does.
namespace {
void* MakePredicate(const CScriptThing& thing) { return new NScript::CIsThingAlive(thing); }
}
inline void NScript::CPersonalScript_EmptyScript::CSwordChest::Main()
{
    // Inline-budget: inline_depth(0) at the end of the predicate's block: Fable.exe calls ~CIsThingAlive there (0x00E241B0). In its object the destructor stood compiled since CTraderToEscort::Main 0x00E20600, too large to be expanded; in this small file it does not.
    {
        CIsThingAlive alive(Me);
        SetPredicate(alive);
#ifdef _MSC_VER
#pragma inline_depth(0)
#endif
    }
#ifdef _MSC_VER
#pragma inline_depth()
#endif
    Game.NewScriptFrame();
    if (IsActiveThreadTerminating())
        return;
    while (!Me.MsgIsUsedBy("SCRIPT_NAME_HERO")) {
        Game.NewScriptFrame();
        if (IsActiveThreadTerminating())
            return;
    }
    if (IsActiveThreadTerminating())
        return;
    CScriptThing sword = Game.GetThingWithScriptName("LovelyBigSword");
    if (sword.IsAlive() && !sword.IsBeingCarriedBy("SCRIPT_NAME_HERO"))
        Game.MakeHeroCarryItemInHand(sword, true, false);
#ifdef _MSC_VER
#pragma inline_depth(0)
#endif
}
#ifdef _MSC_VER
#pragma inline_depth()
#endif

inline NScript::CPersonalScript_EmptyScript::CSwordChest::CSwordChest(CPersonalScript_EmptyScript& parent, CScriptDataBase* data, const CScriptThing& me)
    : CEntityScriptBase(parent.Game, me), ParentClass(parent)
{
    PMasterData = static_cast<CEmptyData*>(data);
}
inline CCountedPointer<CEntityScriptBase> FABLE_FASTCALL NScript::CPersonalScript_EmptyScript::CSwordChest::Alloc(CPersonalScript_EmptyScript& parent, CScriptDataBase* data, const CScriptThing& me)
{
    return CCountedPointer<CEntityScriptBase>(new CSwordChest(parent, data, me));
}

// Fidelity: scaffolding, not retail. In retail CPersonalScript_EmptyScript::RegisterMain takes the address of Alloc; here this helper does.
namespace {
typedef CCountedPointer<CEntityScriptBase> (FABLE_FASTCALL *EntityFactory)(NScript::CPersonalScript_EmptyScript&, CScriptDataBase*, const CScriptThing&);
EntityFactory ReferenceEntity() { return &NScript::CPersonalScript_EmptyScript::CSwordChest::Alloc; }
}
