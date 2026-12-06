// NUISystem::CChangingStateComponent::OnActivate() -- empty protected activation hook (a bare `ret`)
// Leaf: ?OnActivate@CChangingStateComponent@NUISystem@@MAEXXZ
// Retail 0x0041C640, 1 byte. CChangingStateComponent vftable slot 140 (engine/NUISystem_CChangingStateComponent.h; FableWin.pdb, one
// PDB set: used as proven, 2026-11-30 rule). PRIORITY def20 (DEF19): was the free stand-in `void __fastcall sub_0041c640()`; now the
// shared header's protected virtual, so the 37 retail vftable slots that point here bind the PDB spelling.
#include "engine/NUISystem_CChangingStateComponent.h"
void NUISystem::CChangingStateComponent::OnActivate() {}
