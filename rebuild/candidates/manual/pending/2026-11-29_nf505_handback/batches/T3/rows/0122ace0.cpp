// `dynamic atexit destructor for 'WaterStaticMapBankFileName'' -- run the owner TU's datum destructor at exit (`mov ecx,offset WaterStaticMapBankFileName ; jmp` the class destructor)
// Leaf: _$E2
// Retail: Fable.exe (TLC, VC7.1) @ 0x0122ACE0; registered with atexit by the dynamic initializer 0x012246A0 (its compiled `_$E1` relocates
//   `push offset _$E2` to this address: NF505 einitev505, the retail push operand).
// Identity (NF505 item 3, R502-7 / F504-5): Ego_r.pdb Release\Engine_World_Map.obj and FableWin.pdb Debug\Engine_World_Map.obj list this proc string; the owner is anchored
//   (rebuild/oracles/einit_anchors.tsv, X = WaterStaticMapBankFileName). Was the stand-in ?GlobalMethodTailThunk_0122ace0@@YIXXZ.
// TU (Option S, owner 0x012246A0): the compiler emits this function as _$E2 from the datum's definition in its initializer's
//   translation unit, included below with no code of its own.
#include "../src/compiled/01/22/staticinit_WaterStaticMapBankFileName_012246a0.cpp"
