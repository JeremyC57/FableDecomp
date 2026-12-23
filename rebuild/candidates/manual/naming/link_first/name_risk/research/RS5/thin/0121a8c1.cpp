// dynamic initializer for CCharString `anonymous namespace'::TITLE_NAME @ 0x013B8B4C -- constructs it from the literal, then registers its destructor with atexit
// Leaf: _$E1
// Unit: Option S thin row of 0x00590F0B, whose file defines the variable and holds this function; it has no code of its own (RS5, 2026-12-23).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0121A8C1, oracle length 29 bytes.
// Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); generated for a repeated body shape, see the batch README.
//
// Retail bytes:  push -1 ; push 0x1252120 ; mov ecx, 0x13b8b4c ; call 0x99ebf0 ; push 0x1228eec ; call 0x4012bc ; pop ecx ; ret 
// Compiler-generated `??__E` dynamic initializer for one static-storage object of type CCharString
// living at 0x013B8B4C: it constructs it from the literal and registers the
// destructor thunk @ 0x01228EEC (`mov ecx,offset object ; jmp CCharString::~CCharString`, already landed)
// with _atexit @ 0x004012BC. Reconstructing the global definition below makes VC7.1 emit this
// exact function (and the thunk) from the .CRT$XCU table; the object is the PDB's file-static
// `anonymous namespace'::TITLE_NAME (naming wave 15). One of 46 bodies of this shape.
#include "../src/compiled/00/59/CTCInventory_GetItemsListUIComponentPC_00590f0b.cpp"
