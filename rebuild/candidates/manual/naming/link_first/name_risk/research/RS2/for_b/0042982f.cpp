// [thunk] CMulti_0042992b::Override_0042992b `adjustor{4}' -- second-base override entry: this -= 4, jump to CMulti_0042992b::Override_0042992b @ 0x0042992B
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0042982F, oracle length 8 bytes.
// Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); generated for a repeated body shape, see the batch README.
//
// Retail bytes:  sub ecx,4 ; jmp CMulti_0042992b::Override_0042992b
// Compiler-generated adjustor thunk: CMulti_0042992b inherits two polymorphic bases that both declare the
// virtual; the override sits in the primary vtable and the SECOND base's vtable (at +4) gets this thunk; calls through that base's vtable arrive with `this` pointing at
// the base subobject, so the thunk rebases `this` and tail-jumps to the real override
// @ 0x0042992B (named from the manifest when its label is unique). The override itself is a
// separate catalog row; the empty body here only makes the thunk exist. One of 18 bodies.
// Both bases declare the virtual: the override lands directly in the primary (first-base) vtable
// and the second base's vtable gets this adjustor thunk.
// Leaf: ??_ECControllerDisconnect@NUISystem@@W3AEPAXI@Z
// Name: FableWin.pdb and the class table (was ?Override_0042992b@CMulti_0042992b@@W3AEXXZ).
// TU: written by the compiler with the class table; thin row of 0x0041CBE4 (Option S, the 0x004FB310 form).
#include "../src/compiled/00/41/NUISystemCControllerDisconnect_CControllerDisconnect_0041cbe4.cpp"
