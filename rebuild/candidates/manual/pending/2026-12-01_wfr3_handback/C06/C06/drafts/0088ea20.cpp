// CGameScriptInterface::EntitySetCutsceneBehaviour(const CScriptThing& thing, long behaviour) const -- when the script thing is valid, set its thing's cutscene pause behaviour (CThing::SetCutscenePauseBehaviour @ 0x004C78A0)
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0088EA20, length 48 bytes.
// Callees: the script thing validated through its virtual slot 75 (+0x12c), the thing fetched through slot 11 (+0x2c), CThing::SetCutscenePauseBehaviour @ 0x004C78A0. Shape: `ret 8`.
// Leaf: ?EntitySetCutsceneBehaviour@CGameScriptInterface@@UBEXABVCScriptThing@@W4ECutsceneBehaviour@@@Z
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8).
struct CDisplayEngine_Retail;
struct CPlayerManager_Retail;
class CWorld;
// Naming (wfr3 C06 u4): the thing is the retail CThing of engine/CThing.h (FABLE_RETAIL_CTHING, as the landed CTCDoor::CTCDoor 0x00730630
//   includes it) and the call binds its opt-in declaration ?SetCutscenePauseBehaviour@CThing@@QAEXW4ECutsceneBehaviour@@@Z
//   (FABLE_RETAIL_CTHING_CUTSCENEPAUSE; Ego_r.pdb / FableWin.pdb; the target's own self), was the stand-in
//   ?SetCutscenePauseBehaviour@CThing_Retail@@QAEXJ@Z on the row-local CThing_Retail view. The enum passes as the same word.
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_CUTSCENEPAUSE
#define FABLE_RETAIL_CCHARSTRING
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CCountedPointer.h"
// CScriptThing: the retail model from engine/CScriptThing.h (: CBaseClass, vtable 0x01238C8C, 79 slots, 0xc).
#define FABLE_RETAIL_NSCRIPT
#include "engine/CScriptThing.h"
// CGameScriptInterface is the retail game-script interface from the shared headers (FABLE_RETAIL_NSCRIPT opt-in:
//   CGameScriptInterface : CGameScriptInterfaceBase : CBaseClassNonCopyable : CBaseClass, vtable 0x01260F0C, 918 slots).
#define FABLE_RETAIL_NSCRIPT
#include "engine/CGameScriptInterface.h"

void CGameScriptInterface::EntitySetCutsceneBehaviour(const CScriptThing& thing, ECutsceneBehaviour behaviour) const
{
    if (thing.IsAlive()) {
        CThing* t = thing.GetPThing();
        t->SetCutscenePauseBehaviour(behaviour);
    }
}