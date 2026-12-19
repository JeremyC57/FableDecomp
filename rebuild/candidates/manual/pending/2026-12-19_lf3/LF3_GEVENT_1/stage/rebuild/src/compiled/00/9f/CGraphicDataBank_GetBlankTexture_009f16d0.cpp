// CGameEventPackage::GetEvent(unsigned long index) const -- the address of event `index` (CGameEvent Events[40] at +8, 40 bytes each)
// Leaf: ?GetEvent@CGameEventPackage@@QBEPBVCGameEvent@@K@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009F16D0, 14 bytes: mov eax,[esp+4] ; lea eax,[eax+eax*4] ; lea eax,[ecx+eax*8+8] ; ret 4
// Name (LF3 link-first, 2026-12-19): Ego_r.pdb + FableWin.pdb ?GetEvent@CGameEventPackage@@QBEPBVCGameEvent@@K@Z (public const), MAP P1; the shared header already
//   declares it at this address (NF52) and the landed caller 0x00434A60 binds this spelling here.
//   Was the shared stand-in ?GetBlankTexture@CGraphicDataBank@@QAEPAVCTexture@@W4ETextureType@@@Z (also defined by 0x00A0D3C0, a strong duplicate).
#define FABLE_RETAIL_CGAMEEVENTPACKAGE
#define FABLE_RETAIL_CGAMEEVENTPACKAGE_GETEVENTS
#include "engine/CGameEventPackage.h"

const CGameEvent* CGameEventPackage::GetEvent(unsigned long index) const
{
    return &Events[index];
}
