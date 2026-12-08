// CGameTimeManager::SetAsUsingVillageTime(bool value) -- clears UsingVillageTime (+0x18); retail ignores the argument
// Leaf: ?SetAsUsingVillageTime@CGameTimeManager@@QAEX_N@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006BB2F0, 7 bytes (`mov byte ptr [ecx+18h],0 ; ret 4`).
// Name (two sources): Ego_r.pdb 0x006F6A90 (size 7, release\game_time_manager.obj) / FableWin.pdb 0x024601F0
//   ?SetAsUsingVillageTime@CGameTimeManager@@QAEX_N@Z. Ego_r's game_time_manager.obj order IsDay 0x006F6A60 -> SetAsUsingVillageTime
//   0x006F6A90 -> GetTimeAs24HourClock 0x006F6AA0 runs as retail 0x006BB2C0 -> 0x006BB2F0 -> 0x006BB300; FableWin's
//   CWorldMap::LoadRegion calls it at 0x01C86E5F where retail 0x00500540 calls 0x006BB2F0 (0x00500876 / 0x005009C6, the only two
//   retail call sites). NFB8 (2026-12-08, acctB_b12a7): was the stand-in CXMVPlaybackInfo::CXMVPlaybackInfo on a local C006bb2f0
//   model (both CXMVPlaybackInfo ctors are in lib_xmv_player.obj, Ego_r 0x00B21AF0 / 0x00B21B00, not game_time_manager.obj).
// Body: the retail bytes store the constant 0 (no read of the bool argument), as the 7-byte Ego_r symbol does; the argument is
//   only popped (`ret 4`). Layout: UsingVillageTime +0x18 (Ego_r.pdb CGameTimeManager, struct_layouts_egor.tsv).
// Header: engine/CGameTimeManager.h, the complete PDB class (FABLE_RETAIL_CGAMETIMEMANAGER_FULL declares the member and the field).
#define FABLE_RETAIL_CGAMETIMEMANAGER_FULL
#include "engine/CGameTimeManager.h"

void CGameTimeManager::SetAsUsingVillageTime(bool value)
{
    UsingVillageTime = false;
}
