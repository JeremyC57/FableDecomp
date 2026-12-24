// dynamic initializer for CCharString `anonymous namespace'::CLOSED_STRING_NAME @ 0x013BAD8C -- constructs it from the literal, then registers its destructor with atexit
// Leaf: _$E1
// Unit: Option S thin row of 0x00761C00, whose file defines the variable and holds this function; it has no code of its own.
//   The definition: CCharString CLOSED_STRING_NAME("SHAPE_TYPE_CLOSED", -1);
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0121EE30, oracle length 29 bytes.
// Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); generated for a repeated body shape, see the batch README.
//
// Retail bytes:  push -1 ; push 0x126a358 ; mov ecx, 0x13bad8c ; call 0x99ebf0 ; push 0x1229a80 ; call 0x4012bc ; pop ecx ; ret 
// Compiler-generated `??__E` dynamic initializer for one static-storage object of type CCharString
// living at 0x013BAD8C: it constructs it from the literal and registers the
// destructor thunk @ 0x01229A80 (`mov ecx,offset object ; jmp CCharString::~CCharString`, already landed)
// with _atexit @ 0x004012BC. The definition in that file makes VC7.1 emit this
// exact function (and the thunk) from the .CRT$XCU table; the object is the PDB's file-static
// `anonymous namespace'::CLOSED_STRING_NAME (naming wave 15). One of 163 bodies of this shape.
// Names (agentFAM09): Ego_r.pdb `dynamic initializer for '`anonymous namespace'::CLOSED_STRING_NAME'' (0x010117F0) +
//   FableWin.pdb (0x03FF3F60); Ego_r runs CLOSED_STRING_NAME, LINE_STRING_NAME, LEGACY_SHAPE_TYPE = retail 0x0121EE30,
//   0x0121EE50, 0x0121EE70; the source already spelled it (naming wave 15), only the catalog name was the placeholder. Anniv360
//   Test PDB (third source): S_LDATA32 CCharString CLOSED_STRING_NAME (internal linkage). Was g_CCharString_013bad8c.
#include "../src/compiled/00/76/NShapeCShape_OnSerialise_00761c00.cpp"
