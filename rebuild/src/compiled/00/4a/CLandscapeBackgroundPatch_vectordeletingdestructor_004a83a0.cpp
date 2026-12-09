// CScriptInfoManager::`scalar deleting destructor'(unsigned int) -- the pick-any copy that `delete` of the non-virtual-dtor CScriptInfoManager emits: ~CScriptInfoManager (0x00CB5B90), then operator delete when bit 0 is set
// Leaf: ??_GCScriptInfoManager@@QAEPAXI@Z
// Name (agent DEF73 run gdtor, 2026-12-09, F-DEF72-7; was the stand-in ?VecDel@T@@QAEPAXI@Z calling ?Dtor_00cb5b90@T@@QAEXXZ): FableWin.pdb
//   S_PUB32 ??_GCScriptInfoManager@@QAEPAXI@Z (ONE PDB: Ego_r.pdb and Ego_d's carved set do not hold it). Unreferenced in retail (no E8/E9 or
//   absolute reference); its only callee is ~CScriptInfoManager 0x00CB5B90 (landed self ??1CScriptInfoManager@@QAE@XZ, both PDBs). The deleting
//   destructor VC7.1 emits for `delete` through a non-virtual destructor (0x00C135B0 ??_GCAudioResources precedent); the landed
//   CCountedPointer<CScriptInfoManager>::DeleteData 0x004A9B70 emits the same COMDAT (symeq: evidence/SYMEQ.txt). It lies next to 0x004A8380
//   (??_GCAtmosProcess), in FableWin's order too (0002:3978832 / 0002:3978896).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004A83A0, 30 bytes (`ret 4`).
#define FABLE_RETAIL_CCHARSTRING
#include "engine/CScriptInfoManager.h"

void Kill_004a83a0(CScriptInfoManager* manager)   // forces the scalar deleting destructor into the object; not part of the retail body
{
    delete manager;
}
