// `anonymous namespace'::`dynamic atexit destructor for 'MAIN_OWNED_SIGN_POST_DEF_NAME'' -- run the owner TU's datum destructor at exit (`mov ecx,offset MAIN_OWNED_SIGN_POST_DEF_NAME ; jmp` the class destructor)
// Leaf: _$E2
// Retail: Fable.exe (TLC, VC7.1) @ 0x012293C0; registered with atexit by the dynamic initializer 0x0121E100 (its compiled `_$E1` relocates
//   `push offset _$E2` to this address: NF505 einitev505, the retail push operand).
// Identity (NF505 item 3, R502-7 / F504-5): Ego_r.pdb release\tc_buyable_house.obj and FableWin.pdb debug\tc_buyable_house.obj list this proc string; the owner is anchored
//   (rebuild/oracles/einit_anchors.tsv, X = MAIN_OWNED_SIGN_POST_DEF_NAME). Was the stand-in ?GlobalMethodTailThunk_012293c0@@YIXXZ.
// TU (Option S, owner 0x0121E100): the compiler emits this function as _$E2 from the datum's definition in its initializer's
//   translation unit, included below with no code of its own.
#include "../src/compiled/01/21/staticinit_MAINOWNEDSIGNPOSTDEFNAME_0121e100.cpp"
