// CGameEventPackage::GetNoEvents() const -- the event count (+4)
// Leaf: ?GetNoEvents@CGameEventPackage@@QBEKXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009F16E0, 4 bytes: mov eax,[ecx+4] ; ret
// Name (LF3 link-first, 2026-12-19): Ego_r.pdb + FableWin.pdb ?GetNoEvents@CGameEventPackage@@QBEKXZ (public const), MAP P1; the shared header already declares it at
//   this address (NF52) and the landed caller 0x00434A60 binds this spelling here.
//   Was the shared stand-in ?DrawGetEnvironment@@YIHPBE@Z (11 rows, a strong duplicate).
#define FABLE_RETAIL_CGAMEEVENTPACKAGE
#define FABLE_RETAIL_CGAMEEVENTPACKAGE_GETEVENTS
#include "engine/CGameEventPackage.h"

unsigned long CGameEventPackage::GetNoEvents() const
{
    return NoEvents;
}
