// CGameScriptInterface::IsThingTurncoated(const CScriptThing& thing) const -- whether the valid script thing's turncoat component (kind 0x9f: +0x30 bit 31, CTCTurncoat::IsTurncoated @ 0x007C7890) says it turned; false without the component
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008A19B0, length 96 bytes.
// Callees: the script thing's slots 75 (+0x12c) and 11 (+0x2c), the component map LowerBound @ 0x0040F020 (kind 0x9f by address), CTCTurncoat::IsTurncoated @ 0x007C7890 (a bool in al).
// Shape: the mask test `test ecx,ecx ; jns` on +0x30, the inlined `find` tail, the component loaded straight into ecx, `ret 4`.
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8).
//
// Landed inline notes (they annotated the code this port replaced; kept for the record):
//   CScriptThing: the retail model from engine/CScriptThing.h (: CBaseClass, vtable 0x01238C8C, 79 slots, 0xc).
//   CPlayerManager: the shared model engine/CPlayerManager.h (Ego_r.pdb CPlayerManager; the five accessors declared
//   there with their retail addresses: GetPlayer 0x004498C0 / 0x00449910, GetMainPlayer 0x00449970 / 0x00449960,
//   GetMainPlayerNumber 0x00449700).
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/008a19b0 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ?IsThingTurncoated@CGameScriptInterface@@UBE_NABVCScriptThing@@@Z
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_CTCTURNCOAT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTHING_STATEACCESS
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COMPARE_NULL_INT
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DVECTOR_PACKED
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/C3DVector.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CThing.h"
#include "engine/CTCBase.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CTCTurncoat.h"
#include "engine/CCountedPointer.h"
#define FABLE_RETAIL_NSCRIPT
#include "engine/CScriptThing.h"
#include "engine/CGameScriptInterface.h"

bool CGameScriptInterface::IsThingTurncoated(const CScriptThing& thing) const
{
    if (thing.IsAlive()) {
        CThing* target = thing.GetPThing();
        if (target->HasTC(TCI_TURNCOAT))
            return static_cast<CTCTurncoat&>(target->GetTC(TCI_TURNCOAT)).IsTurncoated();
    }
    return false;
}
