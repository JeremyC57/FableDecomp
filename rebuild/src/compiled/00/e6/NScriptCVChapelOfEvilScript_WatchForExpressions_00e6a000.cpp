// Leaf: ?WatchForExpressions@CV_ChapelOfEvilScript@NScript@@QAEXXZ
// CV_ChapelOfEvilScript::WatchForExpressions() -- every script frame, while the hero is inside the chapel, poll for a performed expression (the retail branch body only re-checks thread termination)
// Inline CCharString ==(""): the null-data arm is `if (strcmp(text, "") == 0) return true; return false;`, so VC7.1 branches straight off the repe cmpsb flags (`return strcmp(text, "") == 0;` materialises a sete al).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00E6A000, length 168 bytes (176 with padding).
// Callees: CCharString::CCharString() @ 0x0099E4B0, ~CCharString @ 0x0099EAE0, CScriptBase::IsActiveThreadTerminating
// @ 0x00CB7940 (landed), Compare(const char*, const char*) @ 0x00411570 (landed, `__fastcall`, the inlined
// CBasicString<char>::operator==), and through the game script interface (+0x40): NewScriptFrame (slot 7, +0x1c),
// MsgOnExpressionPerformed(CCharString&) (slot 43, +0xac). Literal "" @ 0x0122D70E.
// Identity: the catalog label stands; InsideChapel is +0x59 (Ego_r.pdb CV_ChapelOfEvilScript +0x6d less 0x14).
// The real method name is from the manifest; what the original did with the expression is gone from the retail body:
// only `expression == ""` survives (null block: the strcmp intrinsic over the pooled empty literal; else the block's
// inlined operator== calling Compare and `? false : true`, whose result byte is homed in the frame).
// Shape: one CCharString local for the whole loop; `while (!terminating) { if (InsideChapel && Msg(expr)) {...}
// NewScriptFrame(); }`.
// NScript (sweep 3): the script classes live in namespace NScript (Ego_r/FableWin name sets, e.g.
//   ?IsHeroDressedAsLady@CV_BordelloScript@NScript@@QAE_NXZ; every CV_/CQ_ script class is spelled ...@NScript@@ and
//   class-keyed); this row's class is now declared there (wrapped, struct->class). Same bytes.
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

// CGameScriptInterface is the retail game-script interface from the shared headers (FABLE_RETAIL_NSCRIPT opt-in:
//   CGameScriptInterface : CGameScriptInterfaceBase : CBaseClassNonCopyable : CBaseClass, vtable 0x01260F0C, 918 slots).
#define FABLE_RETAIL_NSCRIPT
#include "engine/CGameScriptInterface.h"

// CScriptBase: the retail NScript model from the shared headers (FABLE_RETAIL_NSCRIPT: CScriptBase :
//   CBaseClassNonCopyable : CBaseClass, vtable 0x012C1648, 5 slots, 0x40).
#include "engine/CScriptBase.h"

struct CQuestScriptBase : CScriptBase {                     // retail 0x48 bytes
    CGameScriptInterface* GSI;                              // +0x40
    void*                 Owner;                            // +0x44
};

namespace NScript {
class CV_ChapelOfEvilScript : public CQuestScriptBase {
public:
    unsigned char _pad48[0x11];                             // +0x48 (donation members)
    bool InsideChapel;                                      // +0x59
    void WatchForExpressions();
};
} // namespace NScript
using NScript::CV_ChapelOfEvilScript;

void NScript::CV_ChapelOfEvilScript::WatchForExpressions()
{
    CCharString expression;
    while (!IsActiveThreadTerminating()) {
        if (InsideChapel && GSI->MsgOnExpressionPerformed(expression)) {
            if (IsActiveThreadTerminating())
                return;
            if (expression == "") {
                if (IsActiveThreadTerminating())
                    return;
            }
        }
        GSI->NewScriptFrame();
    }
}