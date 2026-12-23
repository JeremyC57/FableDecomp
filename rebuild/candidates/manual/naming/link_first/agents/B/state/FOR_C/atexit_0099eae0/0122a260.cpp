// `anonymous namespace'::GET_UP_FROM_FLOOR_ANIM_NAME -- `dynamic atexit destructor for '`anonymous namespace'::GET_UP_FROM_FLOOR_ANIM_NAME'': the inline destructor call on the static CCharString 0x013BB670
// Leaf: _$E2
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0122A260, 10 bytes: `mov ecx,offset 0x013BB670 ; jmp 0x0099EAE0` (CCharString::~CCharString).
// Identity: the initializer 0x012218A0 constructs this static and registers 0x0122A260 with atexit (0x004012BC). It carries the PDB name of the static.
// TU: the unit of 0x012218A0 (thin row). VC7.1 emits the atexit destructor only where the static is defined.
#include "../src/compiled/01/22/staticinit_GETUPFROMFLOORANIMNAME_012218a0.cpp"
