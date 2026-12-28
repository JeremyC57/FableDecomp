// NScript::CQ_HobbeCaveScript::CJamesCommentMarker::Main() -- Hobbe cave James comment marker: while James (the escorted
//   bandit) stays within HC_BanditCloseToMarkerDistance of the marker and the hobbes are not close by, waits until a counter
//   passes HC_BanditTimeBeforeComment seconds, then has James say the marker's data string (MakeBanditComment) and removes
//   the marker; the counter restarts when James is away and is pulled back one second when a comment is refused
// Leaf: ?Main@CJamesCommentMarker@CQ_HobbeCaveScript@NScript@@EAEXXZ
// Inline-budget: inline_depth(0) at the return of the else branch, where the counter starts again: Fable.exe calls ~CScriptThing 0x004AA840 there, in the exit it shares with the
//   nested returns; without the pragma the destructor is expanded there and the exit joins the loop's (655 bytes for 659). Where the pragma stands is inferred, no source shows it.
// Lines (q_hobbecave.hpp, FableWin.pdb and Ego_r.pdb): Alloc and the constructor 1693, Init 1696-1697, Main 1700-1740. So they are inline functions of the class, and Main is pick-any here.
// Retail: Fable.exe (TLC, VC7.1) @ 0x00D907B0, 659 bytes (+ int3 padding).
// Callees: the game interface (pDSTGame 0x0143E8F8) slots 7 NewScriptFrame, 72 GetThingWithScriptName, 108 RemoveThing,
//   653 GetWorldFrame (the inline CCounter ctor); CIsThingAlive predicate (vtable 0x012C32F0, CScriptThing copy 0x004ABE90 /
//   dtor 0x004AA840), SetPredicate 0x00F35B10, IsActiveThreadTerminating 0x00F35B30, IsDistanceBetweenThingsUnder 0x00CBE2FF
//   (__fastcall), CCounter::operator> 0x00D90670 / operator= 0x00D90550 (landed), CQ_HobbeCaveScript::MakeBanditComment
//   0x00D905C0 (landed), CScriptThing slot 3 GetDataString (+0x0c), CCharString 0x0099EBF0 / 0x0099EAE0. String "James"
//   0x012D57D8.
// Layout: the marker's class is in engine/CQ_HobbeCaveScript.h; CScriptDef HC_BanditTimeBeforeComment +0xCAC and HC_BanditCloseToMarkerDistance +0xCC4 (engine/CScriptDef.h).
// Shape: the distance is read once into a long local (fild each frame). The text of the comment is a temporary inside the && chain (flag word in the dead string slot). The counter, the distance
//   and the loop stand in a block of their own, so the temporary "James" shares the counter's frame word (without the block 3 bytes differ). Inferred, too.
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENTITYSCRIPTBASE_ORIGINAL_MEMBERS
#define FABLE_RETAIL_CLEVELSCRIPTBASE_ORIGINAL_MEMBERS
#define FABLE_RETAIL_CCOUNTER
#define FABLE_RETAIL_CQ_HOBBECAVESCRIPT_CJAMESCOMMENTMARKERS
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/CQ_HobbeCaveScript.h"
#include "engine/CIsThingAlive.h"
#include "engine/CCounter.h"
#include "engine/fable_script_def_global.h"
#include "engine/fable_script_distance.h"

extern CGameScriptInterfaceBase* pDSTGame;                                       // 0x0143E8F8 (Ego_r.pdb, FableWin.pdb)
// Fable.exe expands these in Main; the headers only declare them.
inline CCounter::CCounter() : RelevantWorldFrame(pDSTGame->GetWorldFrame()) { }
inline CScriptThing::~CScriptThing() { }
inline NScript::CIsThingAlive::CIsThingAlive(const CScriptThing& thing) : Thing(thing) { }
inline NScript::CIsThingAlive::~CIsThingAlive() { }

inline void NScript::CQ_HobbeCaveScript::CJamesCommentMarker::Main()
{
    CScriptThing James = Game.GetThingWithScriptName("James");
    SetPredicate(CIsThingAlive(James));
    Game.NewScriptFrame();
    if (IsActiveThreadTerminating())
        return;
    {
        CCounter HungAroundMarkerLongEnough;
        long BanditCloseDistance = pGlobalScriptDef->HC_BanditCloseToMarkerDistance;
        for (;; Game.NewScriptFrame()) {
            if (IsActiveThreadTerminating())
                return;
            if (!ParentClass->HobbesCloseby && IsDistanceBetweenThingsUnder(Me, James, (float)BanditCloseDistance)) {
                if (IsActiveThreadTerminating())
                    return;
                if (!ParentClass->HobbesCloseby && HungAroundMarkerLongEnough > (float)pGlobalScriptDef->HC_BanditTimeBeforeComment
                    && ParentClass->MakeBanditComment(Me.GetDataString(), James)) {
                    if (IsActiveThreadTerminating())
                        return;
                    Game.RemoveThing(Me, false, true);
                    return;
                } else if (HungAroundMarkerLongEnough > (float)pGlobalScriptDef->HC_BanditTimeBeforeComment) {
                    if (IsActiveThreadTerminating())
                        return;
                    HungAroundMarkerLongEnough = (float)(pGlobalScriptDef->HC_BanditTimeBeforeComment - 1);
                }
            } else {
                if (IsActiveThreadTerminating())
#ifdef _MSC_VER
#pragma inline_depth(0)
#endif
                    return;
#ifdef _MSC_VER
#pragma inline_depth()
#endif
                HungAroundMarkerLongEnough = 0.0f;
            }
        }
    }
}

inline NScript::CQ_HobbeCaveScript::CJamesCommentMarker::CJamesCommentMarker(CQ_HobbeCaveScript& parent, CScriptDataBase* data, const CScriptThing& me)
    : CEntityScriptBase(parent.Game, me), ParentClass(&parent), PMasterData((CQ_SunnyvaleMasterData*)data) { }
// Fidelity: scaffolding, not retail. Fable.exe's object builds the marker in CJamesCommentMarker::Alloc (0x00D906D0, a file of its own); here this function does, so that the compiler writes the class table and Main.
namespace {
CEntityScriptBase* CreateMarker(NScript::CQ_HobbeCaveScript& parent, CScriptDataBase* data, const CScriptThing& me)
{
    return new NScript::CQ_HobbeCaveScript::CJamesCommentMarker(parent, data, me);
}
}
