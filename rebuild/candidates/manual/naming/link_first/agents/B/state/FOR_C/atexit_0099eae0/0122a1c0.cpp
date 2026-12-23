// g_CCharString_013bafcc -- `dynamic atexit destructor for 'g_CCharString_013bafcc'': the inline destructor call on the static CCharString 0x013BAFCC
// Leaf: _$E2
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0122A1C0, 10 bytes: `mov ecx,offset 0x013BAFCC ; jmp 0x0099EAE0` (CCharString::~CCharString).
// Identity: the initializer 0x0121F740 constructs this static and registers 0x0122A1C0 with atexit (0x004012BC). The name of the static is descriptive there.
// TU: the unit of 0x0121F740 (thin row). VC7.1 emits the atexit destructor only where the static is defined.
#include "../src/compiled/01/21/staticinit_gCCharString013bafcc_0121f740.cpp"
