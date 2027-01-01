// NScript::CQ_MinionCampScript::CFadeinSummoner::PhaseMe() -- raises the alpha of the summoner to 0.85 and lowers it to 0 again, one step per frame, unless the script terminates
// Leaf: ?PhaseMe@CFadeinSummoner@CQ_MinionCampScript@NScript@@AAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00D9FD80, 180 bytes. Caller: CFadeinSummoner::Main 0x00D9F6C0.
// Name: Ego_r.pdb and FableWin.pdb, private.
// Callees: CEntityScriptBase::IsActiveThreadTerminating 0x00F35B30, GetAlphaChange 0x00D9FE40, slot 510 of the interface (EntitySetAlpha).
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CQ_MINIONCAMPSCRIPT_CFADEINSUMMONER
#include "engine/CQ_MinionCampScript.h"
#include "engine/CGameScriptInterfaceBase.h"

void NScript::CQ_MinionCampScript::CFadeinSummoner::PhaseMe()
{
    if (!AlphaMax) {
        if (!IsActiveThreadTerminating()) {
            MyAlpha += GetAlphaChange();
            Game->EntitySetAlpha(Me, MyAlpha, true);
            if (MyAlpha >= 0.85f) {
                AlphaMax = true;
                MyAlpha -= MyAlpha - 0.85f;
            }
        }
    } else {
        if (!IsActiveThreadTerminating()) {
            MyAlpha -= GetAlphaChange();
            Game->EntitySetAlpha(Me, MyAlpha, true);
            if (MyAlpha <= 0.0f) {
                AlphaMax = false;
                MyAlpha = -MyAlpha;
            }
        }
    }
}
