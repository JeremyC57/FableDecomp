// [thunk]: __thiscall 'vcall'{8,{flat}}' -- compiler-generated vcall thunk for a pointer to a virtual member at slot 2 (+8): load `this`'s vtable and jump through [vtbl+8]
// Leaf: ??_9@$B7AE
// Retail: Fable.exe (TLC, VC7.1) @ 0x00CDD440, 5 bytes: `mov eax,[ecx] ; jmp [eax+8]`. Referenced as data (the member-pointer value) by every
//   CSpawnedFunc<T> registration that passes &T::Main (slot 2 of the NScript script vtables); ICF folded every class's thunk into one body.
// Identity: compiler-generated (no PDB record); VC7.1 spelling ??_9@$B7AE (offset 8, A = near, E = __thiscall). reloc_bindings.tsv already
//   binds ??_9@$B7AE -> 0x00CDD440 for the RegisterMain rows.
// TU (Option S, the thin-row pattern of 0x0043E420): the thunk is a pick-any COMDAT of CQ_SunnyvaleMasterScript::RegisterMain's translation unit
//   (0x00CDD380, which takes &CQ_SunnyvaleMasterScript::Main); retail placed the kept copy right after that unit's
//   CSpawnedFunc<CQ_SunnyvaleMasterScript>::SuspendableProcess 0x00CDD430.
#include "../src/compiled/00/cd/NScriptCQSunnyvaleMasterScript_RegisterMain_00cdd380.cpp"
