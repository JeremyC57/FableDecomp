// _$E2() -- `dynamic atexit destructor for 'CLocalDetailCacheMap::CQuadTreeElement::CalcBoundingSphereAndFadeDistanceFromChildren::sphere_list'': the function-local static's inlined STLport ~vector (trivially destroyed elements: just free the storage)
// Leaf: _$E2
// Unit: Option S thin row of 0x00BDF100, whose file defines the variable and holds this function; it has no code of its own (RS5, 2026-12-23).
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) @ 0x0122ADB0, 17 bytes, in `.text$yd`: `mov eax,[0x0143B978] ; test ; je ; push eax ; call free ; pop ecx ; ret`.
// Identity (proven): the static vector at 0x0143B978 is initialised and registers this thunk (0x00BDF120) inside CLocalDetailCacheMap::CQuadTreeElement::CalcBoundingSphereAndFadeDistanceFromChildren 0x00BDF100 (resize 0x00BE0140 and _M_insert_overflow 0x00BDFE70 are the landed vector<C3DBoundingSphere> members); Ego_r.pdb/FableWin.pdb: `...::CalcBoundingSphereAndFadeDistanceFromChildren'::`2'::`dynamic atexit destructor for 'sphere_list'' (top-level scope, ?1).
// Static: `static std::vector<C3DBoundingSphere> sphere_list;` in CLocalDetailCacheMap::CQuadTreeElement::CalcBoundingSphereAndFadeDistanceFromChildren (0x00BDF100).
// Callees: free 0x00BFEA14 (STLport allocator<T>::deallocate behind the _Vector_base null test).
// Shape (family M004, representative 0x01229370): VC7.1 emits a function-local static's atexit destructor as the TU's `_$E2`
//   in .text$yd; ~vector's _Destroy loop over elements with trivial destructors vanishes, leaving ~_Vector_base's
//   `if (_M_start) free(_M_start)`.
#include "../src/compiled/00/bd/CLocalDetailCacheMapCQuadTreeElement_CalcBoundingSphereAndFadeDistanceFromChildren_00bdf100.cpp"
