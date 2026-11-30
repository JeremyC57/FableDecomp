// CPlayer::GetCurrentMode() const -- the player's current mode: the last entry of the PlayerModes list
// Leaf: ?GetCurrentMode@CPlayer@@QBE?AW4EPlayerMode@@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00633BE0: mov eax,[ecx+210h] ; mov ecx,[eax+4] ; mov eax,[ecx+8] ; ret.
// Name (agentNF22, Codex pass 21 queue): Ego_r.pdb + FableWin.pdb ?GetCurrentMode@CPlayer@@QBE?AW4EPlayerMode@@XZ (engine/CPlayer.h
//   declares it so); body PlayerModes.back() -- the STLport list head node's _M_prev, then its data. Was the stand-in
//   `int __fastcall GetCurrentMode(A1*)` over three placeholder structs.
// Layout: the shared engine/CPlayer.h (FABLE_RETAIL_PLAYER) with PlayerModes +0x210 typed as std::list<EPlayerMode> under
//   FABLE_RETAIL_PLAYER_MODES_LIST; STLport list::back() from stlport/fable_containers.h (FABLE_RETAIL_STLP_LIST).
// NF535 (2026-11-30; RHP5-9 EQ branch, F533-1): retail inlines GetCurrentMode in place (InitActiveMode 0x00633CB0 / UnInitActiveMode
//   0x00633BF0 read PlayerModes' last entry directly) and keeps this out-of-line copy, so it is an inline member whose COMDAT the linker
//   kept. The rows that inline it emit a pick-any copy (pk EQ at this address); this row defines it `inline` (row-carried, the NF532-1
//   ~CShape form) and emits it as a pick-any COMDAT too, not a strong copy: the copies are one symbol at link (0 duplicates added).
#define FABLE_RETAIL_PLAYER
#define FABLE_RETAIL_PLAYER_MODES_LIST
#define FABLE_RETAIL_STLP_LIST
#include "engine/CPlayer.h"

inline EPlayerMode CPlayer::GetCurrentMode() const
{
    return PlayerModes.back();
}

namespace {
// Fidelity: scaffolding, not retail: the smallest out-of-line use of the inline GetCurrentMode, compiled with inline expansion off, so
//   this object emits ?GetCurrentMode@CPlayer@@QBE?AW4EPlayerMode@@XZ as a pick-any COMDAT (an anonymous-namespace function; the HP1 0x00430370 inline_depth form without a local class). Internal to this TU.
#pragma inline_depth(0)
EPlayerMode UseGetCurrentMode(const CPlayer& player)
{
    return player.GetCurrentMode();
}
#pragma inline_depth()
}
