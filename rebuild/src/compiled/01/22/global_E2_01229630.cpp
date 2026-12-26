// _$E2() -- `dynamic atexit destructor for 'CAnimateThing::CalcInterpolatedMeshAnim::sorted_combination_anims'': the function-local static's inlined STLport ~vector
// Leaf: _$E2
// Retail: Fable.exe (TLC, VC7.1) @ 0x01229630, 17 bytes, in `.text$yd`: `mov eax,[0x013BAC20] ; test ; je ; push eax ; call free ; pop ecx ; ret`.
// Identity (proven): the static vector at 0x013BAC20 is initialised and registers this thunk (0x0070DEB4) inside CAnimateThing::CalcInterpolatedMeshAnim 0x0070D940.
// Callees: free 0x00BFEA14 (STLport allocator<T>::deallocate behind the _Vector_base null test).
// Unit (account C, 2026-12-26): thin row of 0x0070D940, whose object writes this thunk for its static. The row had a small copy of that function before, a second strong definition of it.
#include "../src/compiled/00/70/CAnimateThing_CalcInterpolatedMeshAnim_0070d940.cpp"
