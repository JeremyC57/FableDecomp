// _$E2() -- `dynamic atexit destructor for 'CAnimateThing::CalcInterpolatedMeshAnim::sorted_combination_anims'': the function-local static's inlined STLport ~vector (trivially destroyed elements: just free the storage)
// Leaf: _$E2
// Unit: Option S thin row of 0x0070D940, whose file defines the variable and holds this function; it has no code of its own (RS5, 2026-12-23).
// Retail: Fable.exe (TLC, VC7.1) @ 0x01229630, 17 bytes, in `.text$yd`: `mov eax,[0x013BAC20] ; test ; je ; push eax ; call free ; pop ecx ; ret`.
// Identity (proven): the static vector at 0x013BAC20 is initialised and registers this thunk (0x0070DEB4) inside CAnimateThing::CalcInterpolatedMeshAnim 0x0070D940, which fills it through vector<list<CAnimSet>::const_iterator>::_M_insert_overflow 0x00711080 (landed, agent953 J004); Ego_r.pdb: `CAnimateThing::CalcInterpolatedMeshAnim'::`23'::`dynamic atexit destructor for 'sorted_combination_anims''; the static sits in a nested block in retail (debug scope 23), declared at the top level here (?1).
// Static: `static std::vector<std::_List_iterator<CAnimSet, std::_Const_traits<CAnimSet> > > sorted_combination_anims;` in CAnimateThing::CalcInterpolatedMeshAnim (0x0070D940).
// Callees: free 0x00BFEA14 (STLport allocator<T>::deallocate behind the _Vector_base null test).
// Shape (family M004, representative 0x01229370): VC7.1 emits a function-local static's atexit destructor as the TU's `_$E2`
//   in .text$yd; ~vector's _Destroy loop over elements with trivial destructors vanishes, leaving ~_Vector_base's
//   `if (_M_start) free(_M_start)`.
#include "../src/compiled/00/70/CAnimateThing_CalcInterpolatedMeshAnim_0070d940.cpp"
