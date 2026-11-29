// `anonymous namespace'::`dynamic atexit destructor for 'SDoorCloseAnim'' -- run the owner TU's datum destructor at exit (`mov ecx,offset SDoorCloseAnim ; jmp` the class destructor)
// Leaf: _$E2
// Retail: Fable.exe (TLC, VC7.1) @ 0x012299F0; registered with atexit by the dynamic initializer 0x0121ED20 (its compiled `_$E1` relocates
//   `push offset _$E2` to this address: NF505 einitev505, the retail push operand).
// Identity (NF505 item 3, R502-7 / F504-5): Ego_r.pdb release\tc_door.obj and FableWin.pdb debug\tc_door.obj list this proc string; the owner is anchored
//   (rebuild/oracles/einit_anchors.tsv, X = SDoorCloseAnim). Was the stand-in ?GlobalMethodTailThunk_012299f0@@YIXXZ.
// TU (Option S, owner 0x0121ED20): the compiler emits this function as _$E2 from the datum's definition in its initializer's
//   translation unit, included below with no code of its own.
#include "../src/compiled/01/21/staticinit_SDoorCloseAnim_0121ed20.cpp"
