// GNullName -- `dynamic atexit destructor for 'GNullName'': the inline destructor call on the static CCharString 0x013D27E4
// Leaf: _$E2
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0122AA60, 10 bytes: `mov ecx,offset 0x013D27E4 ; jmp 0x0099EAE0` (CCharString::~CCharString).
// Identity: the initializer 0x012242D0 constructs this static and registers 0x0122AA60 with atexit (0x004012BC). It carries the PDB name of the static.
// TU: the unit of 0x012242D0 (thin row). VC7.1 emits the atexit destructor only where the static is defined.
#include "../src/compiled/01/22/staticinit_GNullName_012242d0.cpp"
