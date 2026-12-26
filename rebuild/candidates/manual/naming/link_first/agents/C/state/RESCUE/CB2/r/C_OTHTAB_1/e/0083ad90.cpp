// NHeroStatModifierEvent::CBase::~CBase() -- the empty destructor of the hero-stat event base: stores the class table 0x0127232C.
// Leaf: ??1CBase@NHeroStatModifierEvent@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x0083AD90, 7 bytes, thiscall. Name: FableWin.pdb (public, not virtual); RTTI .?AVCBase@NHeroStatModifierEvent@@.
// Thin row: the destructor is written in the class (engine/NHeroStatModifierEvent_CHitThing.h) and stands in the unit of CThingGameObject::OnHit 0x00839940,
// which expands it at 0x0083A7BB; the class table has one slot, ModifyHeroStats, pure in the base (_purecall). No code of its own here.
#include "../src/compiled/00/83/CThingGameObject_OnHit_00839940.cpp"
