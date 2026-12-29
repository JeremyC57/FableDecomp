// _$E22() -- `dynamic atexit destructor for 'CEnginePrimitiveRenderer2D::CEnginePrimitiveRenderer2D::empty_scene'': the function-local static's inlined STLport ~vector (trivially destroyed elements: just free the storage)
// Leaf: _$E22
// Retail: Fable.exe (TLC, VC7.1) @ 0x0122AD60, 17 bytes, in `.text$yd`: `mov eax,[0x014377F0] ; test ; je ; push eax ; call free ; pop ecx ; ret`.
// Identity (proven): the static at 0x014377F0 is initialised and registers this thunk (0x00B4AC6C) inside the CEnginePrimitiveRenderer2D constructor
//   0x00B4AC10. Ego_r.pdb: `CEnginePrimitiveRenderer2D::CEnginePrimitiveRenderer2D'::`2'::`dynamic atexit destructor for 'empty_scene''.
// Name: the compiler numbers these functions per file. In the file of the constructor, whose constants the compiler numbers first, it is `_$E22`;
//   Fable.exe holds no name for it.
// Callees: free 0x00BFEA14 (STLport allocator<T>::deallocate behind the _Vector_base null test).
// Unit: the compiler generates this function with the static, in the file of the constructor 0x00B4AC10, taken in below.
#include "../src/compiled/00/b4/CEnginePrimitiveRenderer2D_CEnginePrimitiveRenderer2D_00b4ac10.cpp"
