// CAtmosProcess::`scalar deleting destructor'(unsigned int) -- the pick-any copy that `delete` of the non-virtual-dtor CAtmosProcess emits: ~CAtmosProcess (0x006B1550), then operator delete when bit 0 is set
// Leaf: ??_GCAtmosProcess@@QAEPAXI@Z
// Name (agent DEF73 run gdtor, 2026-12-09, F-DEF72-7; was the __fastcall stand-in
//   ?CLandscapeBackgroundPatch_vector_deleting_destructor@@YIPAXPAVCLandscapeBackgroundPatch@@HI@Z calling CLandscapeBackgroundPatch_dtor_006b1550):
//   FableWin.pdb S_PUB32 ??_GCAtmosProcess@@QAEPAXI@Z (ONE PDB: Ego_r.pdb and Ego_d's carved set do not hold it). Unreferenced in retail (no
//   E8/E9 or absolute reference); its only callee is ~CAtmosProcess 0x006B1550 (landed self ??1CAtmosProcess@@QAE@XZ, both PDBs). The deleting
//   destructor VC7.1 emits for `delete` through a non-virtual destructor (0x00C135B0 ??_GCAudioResources precedent); the landed
//   CCountedPointer<CAtmosProcess>::DeleteData 0x004A9B50 emits the same COMDAT (symeq: evidence/SYMEQ.txt). It lies next to 0x004A83A0
//   (??_GCScriptInfoManager), in FableWin's order too (0002:3978832 / 0002:3978896).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004A8380, 30 bytes (`ret 4`).
#include "engine/CAtmosProcess.h"

void Kill_004a8380(CAtmosProcess* process)   // forces the scalar deleting destructor into the object; not part of the retail body
{
    delete process;
}
