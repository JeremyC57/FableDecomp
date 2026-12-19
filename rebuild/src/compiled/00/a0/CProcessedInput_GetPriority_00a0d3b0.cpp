// CProcessedInput::GetPriority() -- the input priority (+0xAC)
// Leaf: ?GetPriority@CProcessedInput@@QAE?AW4EGameEventPriority@@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A0D3B0, 7 bytes: mov eax,[ecx+0ACh] ; ret
// Name (LF3 link-first, 2026-12-19): Ego_r.pdb + FableWin.pdb ?GetPriority@CProcessedInput@@QAE?AW4EGameEventPriority@@XZ (public, non-const), declared by the shared
//   header; the landed caller 0x00446330 binds this spelling here.
//   Was the shared stand-in ?DrawGetEnvironment@@YIHPBE@Z (11 rows, a strong duplicate).
#define FABLE_RETAIL_EXPRESSION_FRAME
#define FABLE_RETAIL_PROCESS_ROLLING_PASS30
#include "engine/CProcessedInput.h"

EGameEventPriority CProcessedInput::GetPriority()
{
    return Priority;
}
