// CEngineLandscapePatch::`scalar deleting destructor'(unsigned int flags) -- the inlined destructor (Clear, release of the counted resource pointer at +0x40/+0x44, CMovableResource vtable) then, for flag bit 0, frees the patch through the landscape memory manager
// Leaf: ??_GCEngineLandscapePatch@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00BF5D30, length 100 bytes; the manifest's "~CEngineLandscapePatch" label is the
// plain destructor's name propagated onto this deleting twin.
// Callees: CEngineLandscapePatch::Clear @ 0x00BF38F0 (right after the CEngineLandscapePatch vtable store 0x012A8200), the
// count block's `__fastcall` destroy function at +4 (object at +8) when the count reaches zero, operator delete @ 0x00BFE9BC
// for the block, CEngineLandscapeMemoryManager::FreeVirtual @ 0x00BD9B90 (engine 0x01436EA8 -> +0x6B0) for the patch.
// Shape: the body of the landed plain destructor @ 0x00BF3A40 inlined (the release re-reads the block pointer after the
// decrement), then VC's `test byte ptr [esp+8],1` is hoisted above the zero stores and the CMovableResource vtable store
// (0x0129B860); the class's own inline `operator delete` frees through the landscape manager. This TU's class has no
// operator delete[] (the vtable's own slot 0 is the `??_E` @ 0x00BDD3E0 from a TU that has one), so VC emits `??_G`.
// Option S thin row: the unit 0x00BF3A10 (the class's constructor) stores the vftable 0x012A8200 and defines ~CEngineLandscapePatch 0x00BF3A40 as an ordinary function; the
//   compiler expands it here without a flag or keyword, and emits this function as a pick-any COMDAT with retail's bytes. It is included below with no code of its own.
#include "../src/compiled/00/bf/CEngineLandscapePatch_CEngineLandscapePatch_00bf3a10.cpp"
