// _$E2() -- `dynamic atexit destructor for 'CLocalDetailCacheMap::CQuadTreeElement::CalcBoundingSphereAndFadeDistanceFromChildren::sphere_list'': the function-local static's inlined STLport ~vector (trivially destroyed elements: just free the storage)
// Leaf: _$E2
// Retail: Fable.exe (TLC, VC7.1) @ 0x0122ADB0, 17 bytes, in `.text$yd`: `mov eax,[0x0143B978] ; test ; je ; push eax ; call free ; pop ecx ; ret`.
// Identity (proven): the static vector at 0x0143B978 is initialised and registers this thunk (0x00BDF120) inside CLocalDetailCacheMap::CQuadTreeElement::CalcBoundingSphereAndFadeDistanceFromChildren 0x00BDF100 (resize 0x00BE0140 and _M_insert_overflow 0x00BDFE70 are the landed vector<C3DBoundingSphere> members); Ego_r.pdb/FableWin.pdb: `...::CalcBoundingSphereAndFadeDistanceFromChildren'::`2'::`dynamic atexit destructor for 'sphere_list'' (top-level scope, ?1).
// Static: `static std::vector<C3DBoundingSphere> sphere_list;` in CLocalDetailCacheMap::CQuadTreeElement::CalcBoundingSphereAndFadeDistanceFromChildren (0x00BDF100).
// Callees: free 0x00BFEA14 (STLport allocator<T>::deallocate behind the _Vector_base null test).
// TU: one file with 0x00BDF100, whose local static it destroys (thin row).
#include "../src/compiled/00/bd/CLocalDetailCacheMapCQuadTreeElement_CalcBoundingSphereAndFadeDistanceFromChildren_00bdf100.cpp"
