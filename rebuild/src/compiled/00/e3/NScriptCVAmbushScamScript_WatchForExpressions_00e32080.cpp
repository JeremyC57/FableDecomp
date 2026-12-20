// CV_AmbushScamScript::WatchForExpressions(CScriptThing buddy) -- every script frame until the thread ends: when the hero performs EXPRESSION_FOLLOW at the buddy flag ExpressionDetectedFollow and BuddyHelped, else when he performs EXPRESSION_WAIT flag ExpressionDetectedWait
// Revisit: inline-depth -- byte-exact, but reached with #pragma inline_depth regions retail most likely never wrote; redo pragma-free once the retail mechanism is found (owner 2026-11-02; docs/pipeline/INLINE_DEPTH_REVISIT.md).
// Levers: ~CScriptThing __forceinline; in-body `#pragma inline_depth(0)` around both in-loop terminating returns; inline MsgExpressionPerformedTo in `if (!PImp.Data) return false; return PImp.Data->...;` form (the `&&` form tipped VC7.1 into caching constants, mov bl,1)
// Leaf: ?WatchForExpressions@CV_AmbushScamScript@NScript@@QAEXVCScriptThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00E32080, 384 bytes, `ret 0Ch` (the 12-byte CScriptThing by value).
// Callees: CCharString() @ 0x0099E4B0 / ~ @ 0x0099EAE0, CScriptBase::IsActiveThreadTerminating @ 0x00CB7940, the inlined
//          CBasicString<char>::operator== calling Compare @ 0x00411570 (`__fastcall`; same-TU stand-in as the landed
//          CV_ChapelOfEvilScript::WatchForExpressions 0x00E6A000), CScriptThing::MsgExpressionPerformedTo (inline; the
//          game-side thing's slot 29, +0x74), ~CScriptThing @ 0x004AA840 / inline (counted release, operator delete
//          @ 0x00BFE9BC, ~CBaseClass @ 0x0099A2E0), CGameScriptInterface slot 7 NewScriptFrame (+0x1c).
// Layout: Ego_r.pdb CV_AmbushScamScript - 0x14: ExpressionDetectedFollow +0x62, ExpressionDetectedWait +0x63,
//          BuddyHelped +0x6a. CScriptThing model as the landed CQ_HangingTreeGoodScript (0x00D74F80).
// Shape: one CCharString local for the loop; `while (!terminating)` with an if / else-if over two `Msg && ==` tests;
//          the terminating returns inside the loop call the out-of-line ~CScriptThing, the loop end expands it.
// NScript (sweep 3): the script classes live in namespace NScript (Ego_r/FableWin name sets, e.g.
//   ?IsHeroDressedAsLady@CV_BordelloScript@NScript@@QAE_NXZ; every CV_/CQ_ script class is spelled ...@NScript@@ and
//   class-keyed); this row's class is now declared there (wrapped, struct->class). Same bytes.
#include "fable_compiler.h"
#include <string.h>
// LF8 (link-first, Compare_00411570 family D): the local CBasicString / CCharStringData / CCharString model and the made-up same-TU strong stand-in
//   `long __fastcall Compare_00411570(const char*, const char*)` are replaced by the shared fable_string.h; the comparison calls
//   ?Compare@?$CBasicString@D@@KIJPBD0@Z, the PDB name of 0x00411570 (the landed home), whose body stays visible through FABLE_RETAIL_CBASICSTRING_COMPARE_BODY (the 0x00D21B40 form) as a pick-any copy identical to the home.
//   The text equality uses the existing forced-inline CBasicString<char>::operator==(const char*) (FABLE_RETAIL_CBASICSTRING_TEXT_EQ_COMPARE_ZERO
//   with FABLE_RETAIL_BEARDY_ORIGINAL_TEXT_COMPARISON_PASS27, the 0x00E4FB8F form): the plain inline body is called out of line here, where
//   retail expands it (`call Compare ; neg ; sbb ; inc`). The object's pick-any copies of Compare and of ??8?$CBasicString@D@@QBE_NPBD@Z
//   (0x004115A0) are comdat_cmp IDENTICAL to their homes.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CBASICSTRING_COMPARE_BODY
#define FABLE_RETAIL_CBASICSTRING_TEXT_EQ_COMPARE_ZERO
#define FABLE_RETAIL_BEARDY_ORIGINAL_TEXT_COMPARISON_PASS27
#include "fable_string.h"

void operator delete(void* p);                           // 0x00BFE9BC (MSVCR71)

#include "engine/CCountedPointer.h"


#include "engine/CBaseClass.h"                         // CBaseClass() 0x0099A2D0, ~CBaseClass 0x0099A2E0
// CScriptThing: the retail model from engine/CScriptThing.h (: CBaseClass, vtable 0x01238C8C, 79 slots, 0xc).
#define FABLE_RETAIL_NSCRIPT
#include "engine/CScriptThing.h"
// Retail expands these at this row's sites (the local model had them in class): defined inline after the header.
FABLE_FORCEINLINE CScriptThing::~CScriptThing() {}
inline bool CScriptThing::MsgExpressionPerformedTo(CCharString& expression) const { if (!PImp.Data) return false; return PImp->MsgExpressionPerformedTo(expression); }
// CGameScriptInterface is the retail game-script interface from the shared headers (FABLE_RETAIL_NSCRIPT opt-in:
//   CGameScriptInterface : CGameScriptInterfaceBase : CBaseClassNonCopyable : CBaseClass, vtable 0x01260F0C, 918 slots).
#define FABLE_RETAIL_NSCRIPT
#include "engine/CGameScriptInterface.h"
// CScriptBase: the retail NScript model from the shared headers (FABLE_RETAIL_NSCRIPT: CScriptBase :
//   CBaseClassNonCopyable : CBaseClass, vtable 0x012C1648, 5 slots, 0x40).
#include "engine/CScriptBase.h"

struct CQuestScriptBase : CScriptBase {                  // retail 0x48 bytes
    CGameScriptInterface* GSI;                           // +0x40
    void*                 Owner;                         // +0x44
};

namespace NScript {
class CV_AmbushScamScript : public CQuestScriptBase {
public:
    unsigned char _pad48[0x62 - 0x48];                   // +0x48 QuestFinished .. +0x61 AllAmbushersDead
    bool ExpressionDetectedFollow;                       // +0x62
    bool ExpressionDetectedWait;                         // +0x63
    bool HeroAttackOnBuddy;                              // +0x64
    bool HeroAttackOnTricksterBeforeAmbush;              // +0x65
    bool HeroAttackOnTricksterAfterAmbush;               // +0x66
    bool HeroAttackOnTricksterKillingBlow;               // +0x67
    bool HeroTalkToTrickster;                            // +0x68
    bool HeroAttachOnTricksterWarning;                   // +0x69
    bool BuddyHelped;                                    // +0x6a
    void WatchForExpressions(CScriptThing buddy);
};
} // namespace NScript
using NScript::CV_AmbushScamScript;

void NScript::CV_AmbushScamScript::WatchForExpressions(CScriptThing buddy)
{
    CCharString expression;
    while (!IsActiveThreadTerminating()) {
        if (buddy.MsgExpressionPerformedTo(expression) && expression == "EXPRESSION_FOLLOW") {
#pragma inline_depth(0)
            if (IsActiveThreadTerminating())
                return;
#pragma inline_depth()
            ExpressionDetectedFollow = true;
            BuddyHelped = true;
        } else if (buddy.MsgExpressionPerformedTo(expression) && expression == "EXPRESSION_WAIT") {
#pragma inline_depth(0)
            if (IsActiveThreadTerminating())
                return;
#pragma inline_depth()
            ExpressionDetectedWait = true;
        }
        GSI->NewScriptFrame();
    }
}