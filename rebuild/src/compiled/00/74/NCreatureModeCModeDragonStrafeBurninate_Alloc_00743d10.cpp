// NCreatureMode::CModeDragonStrafeBurninate::Alloc(CThing&) -- factory: operator new(0xc8), then the out-of-line constructor 0x00743990 with the incoming CThing&; null when the allocation fails
// Leaf: ?Alloc@CModeDragonStrafeBurninate@NCreatureMode@@SIPAVCModeBase@CTCCreatureModeManager@@AAVCThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00743D10, 34 bytes (static __fastcall, thing in ecx).
// Identity: Ego_r.pdb 0x00756B10 / FableWin.pdb ?Alloc@CModeDragonStrafeBurninate@NCreatureMode@@SIPAVCModeBase@CTCCreatureModeManager@@AAVCThing@@@Z; the callee 0x00743990 is the
//   landed ??0CModeDragonStrafeBurninate@NCreatureMode@@QAE@AAVCThing@@@Z. DEF67 (2026-12-09): was the made-up ?Alloc@CModeDragonStrafeBurninate@@QAEPAUundefined@@XZ
//   (a "virtual clone" stand-in calling a copy constructor ??0CModeDragonStrafeBurninate@@QAE@ABU0@@Z); now on the shared engine/NCreatureMode_CModeDragonStrafeBurninate.h.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CMODEBASE_VIRTUALS
#define FABLE_RETAIL_CTCCREATUREMODEMANAGER
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/CThing.h"
#include "engine/NCreatureMode_CModeDragonStrafeBurninate.h"
namespace NCreatureMode {
CTCCreatureModeManager::CModeBase* FABLE_FASTCALL CModeDragonStrafeBurninate::Alloc(CThing& thing)
{
    return new CModeDragonStrafeBurninate(thing);
}
}
