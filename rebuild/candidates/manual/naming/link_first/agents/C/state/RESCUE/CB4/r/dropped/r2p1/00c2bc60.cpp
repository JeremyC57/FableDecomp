// CVtable_012b44b8::CVtable_012b44b8(void*) -- root polymorphic class: vtable, first argument kept at +0x4
// Leaf: ??0CVtable_012b44b8@@QAE@PAX@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C2BC60, oracle length 18 bytes.
// Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); generated for a repeated body shape, see the batch README.
//
// Retail bytes:  mov eax,ecx ; mov ecx,[esp+4] ; mov dword ptr [eax],offset CVtable_012b44b8::`vftable' ; mov [eax+0x4],ecx ; ret 4
// One-argument constructor of a root polymorphic class (no base constructor call): installs the
// vtable (0x0X12B44B8, rtti-vtables.tsv), stores the first argument at +0x4.
// Argument types are not recoverable; `void*` models them. One of 19 bodies.
// Unit (2026-12-24): one unit with 0x00C2BCF0; that file holds the class and this constructor's body, which the compiler has to see there; no code of its own.
#include "../src/compiled/00/c2/CDispatcherB00c2c7e0_Register_00c2bcf0.cpp"
