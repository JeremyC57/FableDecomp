// `dynamic atexit destructor for 'NBankFileManager::GBankFileManager'' -- destroys the static NBankFileManager::GBankFileManager at exit
// Leaf: _$E2
// Retail: Fable.exe @ 0x0122A6A0, 10 bytes: the `_$E2` that the initializer row 0x01224010 registers with _atexit.
// Name: Ego_r.pdb lib_bank_file_manager.obj and FableWin.pdb have `dynamic atexit destructor for 'GBankFileManager''.
// Initializer / atexit pair unit (the form of 0x0122A9E0, kit P4B_EP9): VC7.1 emits a static's atexit destructor only in the TU that defines the static, so this row is an
//   Option S thin row of the initializer's unit: it includes that file and has no code of its own. Was a stand-in (?GlobalMethodTailThunk_0122a6a0@@YIXXZ).
#include "../src/compiled/01/22/staticinit_gCStatic009a7ac0013ca79c_01224010.cpp"
