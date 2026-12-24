// CParticleSimulation::CParticleSimulation() -- construct an empty cloth/particle simulation: no render data, no movable-resource memory (handle -1), then Clear() the simulation parameters
// Leaf: ??0CParticleSimulation@@QAE@XZ
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8).
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) @ 0x00AE0600, 0x24 bytes (+ int3 padding), thiscall, returns this.
// Identity: stores vtable 0x0129F0C4 (RTTI .?AVCParticleSimulation@@ over CMovableResource; slot 1 the landed
// RelocateData 0x00ADFC60); Ego_r.pdb ??0CParticleSimulation@@QAE@XZ with CParticleSimulation (128 bytes):
// RenderData CCountedPointer<CParticleSimulationRenderData> +4, MemoryHandle +0x74, MemoryPool +0x78. Callers
// 0x00B82033 / 0x00B82243. Catalog "GetDefaultVal<CPhysicalPrimitiveInit>" is propagated.
// Callee: CParticleSimulation::Clear() @ 0x00ADF1E0 (landed as "CLandscapeBackgroundPatch_ClearTextures", a
// propagated label: its stores are Clear's -- TimestepChanged +0x10, CurrentTime +0x50, the arrays, Timestep 1/15,
// TimestepMultiplier 1, GlobalDamping 0.25, and the MemoryHandle release through MemoryPool).
// Shape: the derived vtable store (the empty inline CMovableResource constructor's store is dead), the counted pointer's
// two zero words, `MemoryHandle(-1), MemoryPool(0)` from one zero register, then `Clear();` in the body.
// Option S thin row: the unit 0x00AE3670 (~CParticleProgram) defines this constructor as an ordinary function (the PDBs have both in lib_particle_simulation.obj);
//   it is included below with no code of its own.
#include "../src/compiled/00/ae/CParticleProgram_CParticleProgram_00ae3670.cpp"
