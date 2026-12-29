// NScript::CQ_TraderEscortScript::CTraderComment::Main() -- trader-escort comment marker: with an is-alive filter on Me, each frame look for a live DarkwoodTrader within the script def's comment distance; the first one that makes Me's comment removes the marker
// Leaf: ?Main@CTraderComment@CQ_TraderEscortScript@NScript@@EAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00E05360, length 585 bytes, plain `ret`.
// Callees: CScriptThing(const CScriptThing&) 0x004ABE90 / ~CScriptThing 0x004AA840 (the CIsThingAlive filter, vtable
//   0x012C32F0, inline destructor) and SetPredicate 0x00F35B10; IsActiveThreadTerminating 0x00F35B30; CCharString(const char*,
//   long) 0x0099EBF0 / ~CCharString 0x0099EAE0; IsDistanceBetweenThingsUnder 0x00CBE2FF (__fastcall);
//   CQ_TraderEscortScript::MakeTraderComment 0x00E01900; ~vector<CScriptThing> 0x008AC970 (out of line at two returns;
//   inline elsewhere: virtual element destructor slot 0, free 0x00BFEA14); CScriptThing slots 3 GetDataString (+0x0c, by
//   value), 75 IsAlive (+0x12c); Game slots 7 NewScriptFrame, 75 GetAllThingsWithScriptName, 108 RemoveThing. The
//   script def 0x0143E90C (+0xE10 TE_TraderCommentDistance). String "DarkwoodTrader".
// Layout: Ego_r.pdb CTraderComment: CEntityScriptBase {vptr, Game +4, Me +8}, ParentClass +0x14 (as the landed
//   CDarkwoodTrader::OnPredicateFail 0x00E01760); CScriptDef TE_TraderCommentDistance PDB +0xEC0 = retail +0xE10.
// Shape: generated script code; the trader list is a function-scope vector whose destructor VC7.1 expands at three exits
//   and calls at two by its own choice: the main loop is `for (;; Game->NewScriptFrame())` under the `for` macro, with a second check behind it.
// Identity: slot 1 of the class table 0x012DF578, which the class's own Alloc 0x00E02C90 stores; virtual and private in Ego_r.pdb and FableWin.pdb.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/CIsThingAlive.h"
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/CQ_TraderEscortScript.h"
#include "engine/fable_script_def_global.h"          // pGlobalScriptDef 0x0143E90C (CDefPointer<const CScriptDef>)

bool FABLE_FASTCALL IsDistanceBetweenThingsUnder(const CScriptThing& a, const CScriptThing& b, float distance);   // 0x00CBE2FF

namespace NScript {
// Retail expands both at the predicate temporary.
inline CIsThingAlive::CIsThingAlive(const CScriptThing& thing) : Thing(thing) {}
inline CIsThingAlive::~CIsThingAlive() {}
}

#define for if (0) {} else for   // the script units of FableWin.exe are built with it
void NScript::CQ_TraderEscortScript::CTraderComment::Main()
{
    SetPredicate(CIsThingAlive(Me));
    Game->NewScriptFrame();
    if (IsActiveThreadTerminating())
        return;
    std::vector<CScriptThing> traders;
    Game->GetAllThingsWithScriptName("DarkwoodTrader", traders);
    long distance = pGlobalScriptDef->TE_TraderCommentDistance;
    for (;; Game->NewScriptFrame()) {
        if (IsActiveThreadTerminating())
            return;
        for (unsigned int i = 0; i < traders.size(); ++i) {
            if (IsActiveThreadTerminating())
                return;
            if (traders[i].IsAlive() && IsDistanceBetweenThingsUnder(Me, traders[i], (float)distance)) {
                if (IsActiveThreadTerminating())
                    return;
                if (ParentClass.MakeTraderComment(Me.GetDataString(), traders[i], TRADER_COMMENT_MULTIPLE)) {
                    if (IsActiveThreadTerminating())
                        return;
                    Game->RemoveThing(Me, false, true);
                    return;
                }
            }
        }
        if (IsActiveThreadTerminating())
            return;
    }
    if (IsActiveThreadTerminating())
        return;
}
#undef for
