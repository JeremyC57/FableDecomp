// CEngineLandscapePatch::~CEngineLandscapePatch() -- clears the patch (@ 0x00BF38F0), releases the counted resource pointer at +0x40/+0x44 (object, count block), then the inlined empty CMovableResource destructor leaves its vtable
// Leaf: ??1CEngineLandscapePatch@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00BF3A40, length 71 bytes (80 with padding).
// Callees: CEngineLandscapePatch::Clear @ 0x00BF38F0 (on `this`, right after the vtable store), the count block's destroy function at +4 (`__fastcall` with the
// object at +8) when the count at +0 reaches zero, operator delete @ 0x00BFE9BC for the block. Vtables: 0x012A8200 = CEngineLandscapePatch, 0x0129B860 =
// CMovableResource (rtti-vtables.tsv). Shape: as CParticleSimulation::~CParticleSimulation @ 0x00AE0630 with the pointer at +0x40: the release re-reads the
// block pointer after the decrement (`dec [eax] ; mov eax,[esi+44h] ; cmp [eax],0`) and again for the delete; both words are zeroed before the base vtable store.
// Option S thin row: the unit 0x00BF3A10, the class's constructor, defines this destructor as an ordinary function; it is included below with no code of its own.
#include "../src/compiled/00/bf/CEngineLandscapePatch_CEngineLandscapePatch_00bf3a10.cpp"
