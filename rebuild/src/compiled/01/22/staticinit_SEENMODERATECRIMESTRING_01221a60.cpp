// dynamic initializer for CCharString `anonymous namespace'::SEEN_MODERATE_CRIME_STRING @ 0x013BB6D4 -- constructs it from the literal, then registers its destructor with atexit
// Leaf: _$E13
// Unit: Option S thin row (owner ruling 2026-11-24) of 0x00932B50, whose file defines the variable and holds this function; it has no code of its own.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x01221A60, oracle length 29 bytes.
// Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); generated for a repeated body shape, see the batch README.
//
// Retail bytes:  push -1 ; push 0x1291f24 ; mov ecx, 0x13bb6d4 ; call 0x99ebf0 ; push 0x122a350 ; call 0x4012bc ; pop ecx ; ret 
// Compiler-generated `??__E` dynamic initializer for one static-storage object of type CCharString
// living at 0x013BB6D4: it constructs it from the literal and registers the
// destructor thunk @ 0x0122A350 (`mov ecx,offset object ; jmp CCharString::~CCharString`, already landed)
// with _atexit @ 0x004012BC. Reconstructing the global definition below makes VC7.1 emit this
// exact function (and the thunk) from the .CRT$XCU table; the object's name is its PDB name
// (see Names below). One of 163 bodies of this shape.
#include "../src/compiled/00/93/CAIStateGroupMinionGuardReactToCriminal_Update_00932b50.cpp"
