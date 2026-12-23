// `anonymous namespace'::DEAD_ANIM_NAME -- `dynamic atexit destructor for '`anonymous namespace'::DEAD_ANIM_NAME'': the inline destructor call on the static CCharString 0x013BAF40
// Leaf: _$E2
// Retail: Fable.exe (TLC, VC7.1) function @ 0x01229FB0, 10 bytes: `mov ecx,offset 0x013BAF40 ; jmp 0x0099EAE0` (CCharString::~CCharString).
// Identity: the initializer 0x0121F570 constructs this static and registers 0x01229FB0 with atexit (0x004012BC). It carries the PDB name of the static.
// TU: the unit of 0x0121F570 (thin row). VC7.1 emits the atexit destructor only where the static is defined.
#include "../src/compiled/01/21/staticinit_DEADANIMNAME_0121f570.cpp"
