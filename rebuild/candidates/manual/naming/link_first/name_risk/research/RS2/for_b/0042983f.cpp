// [thunk] CMulti_004298f3::Override_004298f3 `adjustor{4}' -- second-base override entry: this -= 4, jump to CMulti_004298f3::Override_004298f3 @ 0x004298F3
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0042983F, oracle length 8 bytes.
// Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); generated for a repeated body shape, see the batch README.
//
// Retail bytes:  sub ecx,4 ; jmp CMulti_004298f3::Override_004298f3
// Compiler-generated adjustor thunk: CMulti_004298f3 inherits two polymorphic bases that both declare the
// virtual; the override sits in the primary vtable and the SECOND base's vtable (at +4) gets this thunk; calls through that base's vtable arrive with `this` pointing at
// the base subobject, so the thunk rebases `this` and tail-jumps to the real override
// @ 0x004298F3 (named from the manifest when its label is unique). The override itself is a
// separate catalog row; the empty body here only makes the thunk exist. One of 18 bodies.
// Both bases declare the virtual: the override lands directly in the primary (first-base) vtable
// and the second base's vtable gets this adjustor thunk.
// Leaf: ??_ECYesNo@NUISystem@@W3AEPAXI@Z
// Name: FableWin.pdb and the class table (was ?Override_004298f3@CMulti_004298f3@@W3AEXXZ).
// TU: written by the compiler with the class table; thin row of 0x0041CADC (Option S, the 0x004FB310 form).
#include "../src/compiled/00/41/NUISystemCYesNo_CYesNo_0041cadc.cpp"
