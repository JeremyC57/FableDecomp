// NUISystem::CParticleEffect::`scalar deleting destructor'(unsigned int) -- destructor body inlined: the three vtables, the owned particle emitter killed and the pointer cleared, then the CChangingStateComponent base destructor; frees `this` when bit 0 of the flags is set
// Leaf: ??_GCParticleEffect@NUISystem@@UAEPAXI@Z
// Naming wave 31 (family pek): the held emitter is NParticleEngine::CParticleEmitter: ?Kill@CParticleEmitter@NParticleEngine@@QAEXXZ 0x00AEE8C0
//   (Ego_r.pdb / FableWin.pdb; was the global ?Kill@CParticleEmitter@@QAEXXZ)
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005440B0, length 77 bytes.
// Callees: CParticleEmitter::Kill() @ 0x00AEE8C0 (on the held emitter),
//          NUISystem::CChangingStateComponent::~CChangingStateComponent() @ 0x0052CCF0,
//          operator delete @ 0x00BFE9BC.
// Vtables 0x0124735C / 0x01247338 / 0x01247330 = NUISystem::CParticleEffect (rtti-vtables.tsv; this
// body is slot 0 of the primary one). PHandle is at +0x15c.
// Shape: `??_G` with the destructor inlined: the member
// load is hoisted above the three vtable stores, the kill + null store sit under one null test,
// the base destructor is out of line.
// TU: VC7.1 emits the deleting destructor beside the class's tables, in a TU whose code stores them. The constructor 0x00544010 ??0CParticleEffect@NUISystem@@QAE@J@Z
//   stores them, so this function comes from that translation unit, included below with no code of its own (an Option S thin row).
#include "../src/compiled/00/54/NUISystemCParticleEffect_CParticleEffect_00544010.cpp"
