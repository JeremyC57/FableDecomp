// NScript::CQ_AmbushTradersScript::WatchForRegionChange() -- script thread: wait for each region load; on Gibbet Woods, the Deserted Farm or Bowerstone Jail refresh the spies' allegiances
// Leaf: ?WatchForRegionChange@CQ_AmbushTradersScript@NScript@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00F058D0, 308 bytes. Identity: the catalog label CV_ChapelOfEvilScript::WatchForLeaving
//   is wrong -- the thread registration at 0x00F02CEE stores this address under the name "WatchForRegionChange" (0x012F7C48)
//   and the body calls ?RefreshSpyAllegiences@CQ_AmbushTradersScript@NScript@@ (0x00F05A10).
// Callees: CCharString() 0x0099E4B0, ~CCharString 0x0099EAE0, CScriptBase::IsActiveThreadTerminating 0x00CB7940, CBasicString<char>::Compare
//   0x00411570, RefreshSpyAllegiences 0x00F05A10, game script interface slots 7 / 22.
// Layout: engine/CQ_AmbushTradersScript.h; Game +0x40.
// Shape: the natural `region == "GibbetWoods" || ... ` with the inline CCharString ==: its null-data arm is
//   `if (strcmp(text, "") == 0) return true; return false;` (VC7.1 branches off the repe cmpsb flags, and the non-null
//   arms' block compares are homed in a frame byte as retail).
#include <string.h>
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
#define FABLE_RETAIL_CQ_AMBUSHTRADERSSCRIPT_MAIN
#define FABLE_RETAIL_CQ_AMBUSHTRADERSSCRIPT_CONVOYSPY
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_CLEVELSCRIPTBASE_ORIGINAL_MEMBERS
#include "engine/CQ_AmbushTradersScript.h"
void NScript::CQ_AmbushTradersScript::WatchForRegionChange()
{
    CCharString region;
    while (!IsActiveThreadTerminating()) {
        while (!Game.MsgOnRegionLoaded(region)) {
            Game.NewScriptFrame();
            if (IsActiveThreadTerminating())
                return;
        }
        if (IsActiveThreadTerminating())
            return;
        if (region == "GibbetWoods" || region == "DesertedFarm" || region == "BowerstoneJail") {
            if (IsActiveThreadTerminating())
                return;
            RefreshSpyAllegiences();
        }
        Game.NewScriptFrame();
    }
}
