// NBankFileManager::`dynamic initializer for 'GBankFileManager'' -- constructs the bank file manager out of line, then registers its destructor with atexit
// Leaf: _$E1
// Retail: Fable.exe (TLC, VC7.1) function @ 0x01224010, oracle length 22 bytes: `mov ecx,13CA79Ch ; call 0x009A7AC0 ; push 122A6A0h ; call 0x004012BC ; pop ecx ; ret`.
// Identity: Ego_r.pdb and FableWin.pdb ?GBankFileManager@NBankFileManager@@3VCBankFileManager@@A with its `dynamic initializer`; the constructor 0x009A7AC0 and the
//   destructor 0x009A7B70 are landed as CBankFileManager's. Was the 1-byte stand-in g_CStatic_009a7ac0_013ca79c (NE3, 2026-12-22, LINK_ROWS_TO_REPAIR.tsv).
// Shape: the definition of the variable; VC7.1 emits this initializer and the atexit destructor thunk (_$E2, 0x0122A6A0) for it.
#define FABLE_RETAIL_CBANKFILEMANAGER_LIFETIME
#include "engine/CBankFileManager.h"

namespace NBankFileManager {
CBankFileManager GBankFileManager;                                      // 0x013CA79C
}
