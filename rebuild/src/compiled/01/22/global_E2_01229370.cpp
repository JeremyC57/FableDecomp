// _$E2() -- `dynamic atexit destructor for 'CEnvironment::SetWeightedThemes::ThemeWeights'': the function-local static's inlined STLport ~vector (trivially destroyed elements: just free the storage)
// Leaf: _$E2
// Unit: Option S thin row (owner ruling 2026-11-24) of 0x006B3E60, whose file defines the variable and holds this function; it has no code of its own.
// Retail: Fable.exe (TLC, VC7.1) @ 0x01229370, 17 bytes, in `.text$yd`: `mov eax,[0x013BA8EC] ; test ; je ; push eax ; call free ; pop ecx ; ret`.
// Identity (proven): the static vector at 0x013BA8EC is initialised (guard bit 1 of 0x013BA8F8, zero stores, atexit of this thunk at 0x006B3EC2) inside 0x006B3E60, a `ret 14h` CEnvironment member that grows it through vector<pair<long,float> >::insert 0x006B5ED0 / lower_bound 0x006B5A50; Ego_r.pdb/FableWin.pdb: `CEnvironment::SetWeightedThemes'::`17'::`dynamic atexit destructor for 'ThemeWeights'' (?SetWeightedThemes@CEnvironment@@QAEXJJPAJPAMJ@Z, five arguments as retail's ret 14h); the debug scope numbers differ (Ego_r 17, FableWin 29), so the static is declared at the function's top level here (?1).
// Static: `static std::vector<std::pair<long, float> > ThemeWeights;` in CEnvironment::SetWeightedThemes (0x006B3E60).
// Callees: free 0x00BFEA14 (STLport allocator<T>::deallocate behind the _Vector_base null test).
// Shape (family M004, representative 0x01229370): VC7.1 emits a function-local static's atexit destructor as the TU's `_$E2`
//   in .text$yd; ~vector's _Destroy loop over elements with trivial destructors vanishes, leaving ~_Vector_base's
//   `if (_M_start) free(_M_start)`.
#include "../src/compiled/00/6b/CEnvironment_SetWeightedThemes_006b3e60.cpp"
