// CInputProcessDebugControls::ProcessInput(const CInputEvent&, CProcessedInput&) -- empty in the retail build (the debug controls are compiled out)
// Leaf: ?ProcessInput@CInputProcessDebugControls@@UAEXABVCInputEvent@@AAVCProcessedInput@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00691FD0, 3 bytes `ret 8` (+ int3 padding), thiscall; no direct callers.
// Identity: slot 4 of CInputProcessDebugControls's vtable 0x01237F9C (engine/CInputProcessDebugControls.h FABLE_RETAIL_INPUTPROCESS_VTABLE
// already lists slot 4 = 0x00691FD0); the same slot of the class's FableWin.pdb vtable (neighbours 4/4) and Ego_r.pdb vtable is
// ?ProcessInput@CInputProcessDebugControls@@UAEXABVCInputEvent@@AAVCProcessedInput@@@Z (both PDBs).
#include "fable_compiler.h"
#include "engine/EGameAction.h"
#define FABLE_RETAIL_INPUTPROCESS
#define FABLE_RETAIL_CAINPUTPROCESS_ADDTOINTERFACE
#define FABLE_RETAIL_CAINPUTPROCESS_INIT
#define FABLE_RETAIL_INPUTPROCESS_VTABLE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#include "engine/CInputProcessGameBase.h"
#include "engine/CInputProcessDebugControls.h"
void CInputProcessDebugControls::ProcessInput(const CInputEvent&, CProcessedInput&)
{
}
