// `anonymous namespace'::BOASTING_DRUM_DEF_NAME -- `dynamic atexit destructor for '`anonymous namespace'::BOASTING_DRUM_DEF_NAME'': the inline destructor call on the static CCharString 0x013BAF28
// Leaf: _$E2
// Retail: Fable.exe (TLC, VC7.1) function @ 0x01229F20, 10 bytes: `mov ecx,offset 0x013BAF28 ; jmp 0x0099EAE0` (CCharString::~CCharString).
// Identity: the initializer 0x0121F4D0 constructs this static and registers 0x01229F20 with atexit (0x004012BC). It carries the PDB name of the static.
// TU: the unit of 0x0121F4D0 (thin row). VC7.1 emits the atexit destructor only where the static is defined.
#include "../src/compiled/01/21/staticinit_BOASTINGDRUMDEFNAME_0121f4d0.cpp"
