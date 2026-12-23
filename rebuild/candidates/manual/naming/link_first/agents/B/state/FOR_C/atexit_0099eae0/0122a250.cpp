// `anonymous namespace'::SIT_ON_FLOOR_ANIM_NAME -- `dynamic atexit destructor for '`anonymous namespace'::SIT_ON_FLOOR_ANIM_NAME'': the inline destructor call on the static CCharString 0x013BB66C
// Leaf: _$E2
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0122A250, 10 bytes: `mov ecx,offset 0x013BB66C ; jmp 0x0099EAE0` (CCharString::~CCharString).
// Identity: the initializer 0x01221880 constructs this static and registers 0x0122A250 with atexit (0x004012BC). It carries the PDB name of the static.
// TU: the unit of 0x01221880 (thin row). VC7.1 emits the atexit destructor only where the static is defined.
#include "../src/compiled/01/22/staticinit_SITONFLOORANIMNAME_01221880.cpp"
