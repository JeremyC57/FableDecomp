// NHeroStatModifierEvent::CBase::~CBase() -- the empty destructor of the hero-stat event base: stores the class table 0x0127232C.
// Leaf: ??1CBase@NHeroStatModifierEvent@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x0083AD90, 7 bytes, thiscall. Name: FableWin.pdb (public, not virtual); RTTI .?AVCBase@NHeroStatModifierEvent@@.
// The destructor is written in the class (engine/NHeroStatModifierEvent_CHitThing.h); CThingGameObject::OnHit 0x00839940 expands it at 0x0083A7BB. The class
// table has one slot, ModifyHeroStats, pure in the base (_purecall).
#include "rebuild_abi.h"
#include "engine/NHeroStatModifierEvent_CHitThing.h"

namespace {
#pragma inline_depth(0)
void DestroyBase(NHeroStatModifierEvent::CBase* event) { event->~CBase(); }   // Fidelity: scaffolding, not retail; makes the compiler write the copy
void (*g_destroy_base)(NHeroStatModifierEvent::CBase*) = &DestroyBase;        // Fidelity: scaffolding, not retail; keeps the helper
#pragma inline_depth()
}
