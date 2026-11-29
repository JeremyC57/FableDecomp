// `dynamic atexit destructor for 'CommonStaticMapHeaderEntryName'' -- run the owner TU's datum destructor at exit (`mov ecx,offset CommonStaticMapHeaderEntryName ; jmp` the class destructor)
// Leaf: _$E2
// Retail: Fable.exe (TLC, VC7.1) @ 0x0122ACF0; registered with atexit by the dynamic initializer 0x012246C0 (its compiled `_$E1` relocates
//   `push offset _$E2` to this address: NF505 einitev505, the retail push operand).
// Identity (NF505 item 3, R502-7 / F504-5): Ego_r.pdb Release\Engine_World_Map.obj and FableWin.pdb Debug\Engine_World_Map.obj list this proc string; the owner is anchored
//   (rebuild/oracles/einit_anchors.tsv, X = CommonStaticMapHeaderEntryName). Was the stand-in ?GlobalMethodTailThunk_0122acf0@@YIXXZ.
// TU (Option S, owner 0x012246C0): the compiler emits this function as _$E2 from the datum's definition in its initializer's
//   translation unit, included below with no code of its own.
#include "../src/compiled/01/22/staticinit_CommonStaticMapHeaderEntryName_012246c0.cpp"
