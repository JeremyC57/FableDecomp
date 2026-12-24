// Leaf: ??1CParticleSimulation@@UAE@XZ
// CParticleSimulation::~CParticleSimulation() -- resets the simulation (@ 0x00ADF1E0), releases the counted resource pointer at +4/+8 (object, count block), then the inlined empty CMovableResource destructor leaves its vtable
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00AE0630, length 71 bytes (80 with padding); the scalar deleting destructor @ 0x00AE6070 inlines this body.
// Callees: CParticleSimulation::Clear @ 0x00ADF1E0 (on `this`, right after the vtable store), the count block's destroy function at +4 (`__fastcall` with the
// object at +8) when the count at +0 reaches zero, operator delete @ 0x00BFE9BC for the block. Vtables: 0x0129F0C4 = CParticleSimulation, 0x0129B860 =
// CMovableResource (rtti-vtables.tsv): the chunk label (~CEngineLandscapePatch) is propagated from the byte-identical shape @ 0x00BF3A40 (whose vtable is
// CEngineLandscapePatch's). Shape: the counted pointer's release re-reads the block pointer after the decrement (`dec [eax] ; mov eax,[esi+8] ; cmp [eax],0`:
// the decrement may alias the member) and again for the delete; the object and block words are zeroed after the test, before the base vtable store.
// Option S thin row: the unit 0x00AE3670 (~CParticleProgram) defines this destructor as an ordinary function (all three PDBs have both classes' destructors in lib_particle_simulation.obj);
//   it is included below with no code of its own.
#include "../src/compiled/00/ae/CParticleProgram_CParticleProgram_00ae3670.cpp"
