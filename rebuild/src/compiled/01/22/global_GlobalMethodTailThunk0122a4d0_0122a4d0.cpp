// `dynamic atexit destructor for 'CThreadedFile::Manager'' -- destroys the static CThreadedFile::Manager at exit (through ~CThreadedFileManager 0x0098E690)
// Leaf: _$E2
// Retail: Fable.exe @ 0x0122A4D0, 10 bytes: the `_$E2` that the initializer row 0x01223D20 registers with _atexit.
// Name: Ego_r.pdb lib_threaded_file.obj and FableWin.pdb have `dynamic atexit destructor for 'CThreadedFile::Manager''.
// Initializer / atexit pair unit (the form of 0x0122A9E0, kit P4B_EP9): VC7.1 emits a static's atexit destructor only in the TU that defines the static, so this row is an
//   Option S thin row of the initializer's unit: it includes that file and has no code of its own. Was a stand-in (?GlobalMethodTailThunk_0122a4d0@@YIXXZ).
#include "../src/compiled/01/22/staticinit_gCThreadedFileManager013bc870_01223d20.cpp"
