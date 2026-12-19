// CProcessedInput::GetGameEvent(unsigned long index) const -- game event `index` (CGameEvent GameEvents[4] at +8, 40 bytes each)
// Leaf: ?GetGameEvent@CProcessedInput@@QBEABVCGameEvent@@K@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A0D3C0, 14 bytes: mov eax,[esp+4] ; lea eax,[eax+eax*4] ; lea eax,[ecx+eax*8+8] ; ret 4
// Name (LF3 link-first, 2026-12-19): Ego_r.pdb + FableWin.pdb ?GetGameEvent@CProcessedInput@@QBEABVCGameEvent@@K@Z (public const), MAP P1, declared by the shared
//   header; the landed caller 0x00446A30 binds this spelling here.
//   Was the shared stand-in ?GetBlankTexture@CGraphicDataBank@@QAEPAVCTexture@@W4ETextureType@@@Z (also defined by 0x009F16D0, a strong duplicate).
#define FABLE_RETAIL_EXPRESSION_FRAME
#define FABLE_RETAIL_PROCESS_ROLLING_PASS30
#include "engine/CProcessedInput.h"

const CGameEvent& CProcessedInput::GetGameEvent(unsigned long index) const
{
    return GameEvents[index];
}
