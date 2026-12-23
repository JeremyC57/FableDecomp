// `anonymous namespace'::FAILURE_STRING -- `dynamic atexit destructor for '`anonymous namespace'::FAILURE_STRING'': the inline destructor call on the static CCharString 0x013BB688
// Leaf: _$E2
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0122A2C0, 10 bytes: `mov ecx,offset 0x013BB688 ; jmp 0x0099EAE0` (CCharString::~CCharString).
// Identity: the initializer 0x01221960 constructs this static and registers 0x0122A2C0 with atexit (0x004012BC). It carries the PDB name of the static.
// TU: the unit of 0x01221960 (thin row). VC7.1 emits the atexit destructor only where the static is defined.
#include "../src/compiled/01/22/staticinit_FAILURESTRING_01221960.cpp"
