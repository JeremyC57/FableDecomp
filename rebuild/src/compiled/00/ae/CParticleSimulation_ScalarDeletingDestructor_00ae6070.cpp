// Leaf: ??_GCParticleSimulation@@UAEPAXI@Z
// CParticleSimulation::`scalar deleting destructor'(unsigned int flags) -- the inlined destructor: resets the simulation (@ 0x00ADF1E0), releases the counted resource pointer at +4/+8 (object, count block), then the inlined empty CMovableResource destructor leaves its vtable
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00AE6070, length 89 bytes (96 with padding): the plain destructor @ 0x00AE0630 inlined, then `test byte ptr [esp+8],1` frees the object (operator delete @ 0x00BFE9BC) and `this` is returned.
// Callees: CParticleSimulation::Clear @ 0x00ADF1E0 (on `this`, right after the vtable store), the count block's destroy function at +4 (`__fastcall` with the
// object at +8) when the count at +0 reaches zero, operator delete @ 0x00BFE9BC for the block. Vtables: 0x0129F0C4 = CParticleSimulation, 0x0129B860 =
// CMovableResource (rtti-vtables.tsv): the chunk label (~CEngineLandscapePatch) is propagated from the byte-identical shape @ 0x00BF3A40 (whose vtable is
// CEngineLandscapePatch's). Shape: the counted pointer's release re-reads the block pointer after the decrement (`dec [eax] ; mov eax,[esi+8] ; cmp [eax],0`:
// the decrement may alias the member) and again for the delete; the object and block words are zeroed after the test, before the base vtable store.
// Option S thin row: the unit 0x00AE3670 (~CParticleProgram) defines the class's destructor 0x00AE0630, stores the vftable 0x0129F0C4 and emits this function as a pick-any COMDAT with retail's bytes;
//   it is included below with no code of its own.
#include "../src/compiled/00/ae/CParticleProgram_CParticleProgram_00ae3670.cpp"
