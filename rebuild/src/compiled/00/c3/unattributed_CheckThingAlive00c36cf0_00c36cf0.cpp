// CGridCursor::CountCells(float radius) -- the number of regions within a radius: a CRegionMap built on the stack from the radius and the cell size (+0x04) (@ 0x00C467D0), its count (@ 0x00C465D0), and its destructor (@ 0x00C46860)
// Leaf: ?CountCells@CGridCursor@@QAEJM@Z
// Flags: /O2 /Oy /W3 /EHsc
// Naming (kit C_PKLISTS_3, 2026-12-25): the self was ?CheckThingAlive@CScriptContext_00c36cf0@@QAEJPAX@Z. Descriptive: libpk has no PDB or RTTI. Its only caller 0x00C44EB0 passes the range
//   of the resource world (+0x164) and makes the cell array of an emitter with the answer; the constructor is that of CRegionMap, as in 0x00C37050.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C36CF0, oracle length 99 bytes. Built under /EHsc.
// Retail bytes:  push -1 ; push offset __ehhandler ; mov eax,fs:[0] ; push eax ; mov fs:[0],esp ; sub esp,3Ch ; mov eax,[ecx+4] ; mov ecx,[thing] ; push esi ; push eax ; push ecx ; lea ecx,[esp+0Ch] ; call CHelper::CHelper ; lea ecx,[esp+4] ; mov dword ptr [esp+48h],0 ; call CHelper::Check ; lea ecx,[esp+4] ; mov esi,eax ; mov dword ptr [esp+48h],-1 ; call ~CHelper ; mov ecx,[esp+40h] ; mov eax,esi ; pop esi ; mov fs:[0],ecx ; add esp,48h ; ret 4
#define FABLE_RETAIL_C3DVECTOR_LIBPK_IMPLICIT_COPY_PASS23
#define FABLE_RETAIL_AUDIO_GRID_CURSOR_PASS32
#define FABLE_RETAIL_CREGIONMAP_NODES
#include "libpk/CGridCursorOwners.h"

long CGridCursor::CountCells(float radius)
{
    CRegionMap map(radius, CellSize);
    return map.GetCount();
}
