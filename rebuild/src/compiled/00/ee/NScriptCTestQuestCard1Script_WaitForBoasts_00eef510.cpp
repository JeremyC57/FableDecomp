// NScript::CTestQuestCard1Script::WaitForBoasts() -- the test quest card's spawned "WaitForBoasts" function: empty in retail
// Leaf: ?WaitForBoasts@CTestQuestCard1Script@NScript@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00EEF510, 1 byte: ret
// Identity: FableWin.pdb ?WaitForBoasts@CTestQuestCard1Script@NScript@@QAEXXZ (one PDB: Ego_r.pdb and Ego_d have no member of that name; used as
//   proven, owner 2026-11-30). The landed Main 0x00EEEF70 spawns it by name ("WaitForBoasts") through CSpawnedFunc<CTestQuestCard1Script> with
//   &CTestQuestCard1Script::WaitForBoasts.
// Model (coordinator ruling, 2026-12-06: the in-class form; FableWin puts level-script members in the class .hpp, SCRIPT_ALLOC_FORM evidence):
//   engine/CTestQuestCard1Script.h with the add-only opt-in FABLE_RETAIL_CTESTQUESTCARD1SCRIPT_WAITFORBOASTS_INCLASS, which defines the member in the
//   class; preamble of the landed Main row.
// Fidelity: scaffolding, not retail. Main takes the member's address; the helper below does the same, so this TU emits the in-class
//   WaitForBoasts (a pick-any COMDAT, GOTCHAS nf88 / nf387).
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_SUSPENDABLE_PROCESS
#define FABLE_RETAIL_CTESTQUESTCARD1SCRIPT_WAITFORBOASTS_INCLASS
#include "engine/CTestQuestCard1Script.h"
namespace {
typedef void (NScript::CTestQuestCard1Script::*SpawnedFn)();
SpawnedFn GetWaitForBoasts() { return &NScript::CTestQuestCard1Script::WaitForBoasts; }
}