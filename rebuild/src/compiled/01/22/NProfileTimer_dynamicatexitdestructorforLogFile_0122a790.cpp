// NProfileTimer::`dynamic atexit destructor for 'LogFile'' -- destroys the static NProfileTimer::LogFile at exit (??1CBaseClassNonCopyable@@MAE@XZ)
// Leaf: _$E2
// Retail: Fable.exe @ 0x0122A790, 40 bytes: b9 78 a8 3c 01 c7 05 78 a8 3c 01 6c d0 22 01 e8 7c 01 77 ff b9 90 a8 3c 01 e8 62 0d 77 ff b9 78 a8 3c 01 e9 48 fb 76 ff (the `_$E2` the initializer row 0x01224100 registers with _atexit).
// Name: Ego_r.pdb .\Release\lib_profile_timer.obj proc 22 / FableWin.pdb .\Debug\lib_profile_timer.obj proc 117: NProfileTimer::`dynamic atexit destructor for 'LogFile'' (two PDBs; the objects agree).
//   The static: ?LogFile@NProfileTimer@@3VCDiskFileWin32@@A (0x013CA878), defined by the initializer row's TU.
// Initializer / atexit pair unit (kit P4B_EP5; PLAN4 ruling R1; EXTRA_RULES "static initializer / atexit pairs"; the NF234 precedent
//   0x0121A2DC / 0x01228AF1): VC7.1 emits a static's atexit destructor only in the TU that defines the static, so this row is an Option S
//   thin row of the initializer 0x01224100's unit: it includes that file below and has no code of its own. In a per-row link both objects
//   define the static (the static-pair rule's known LNK2005); in the one-object-per-unit link they are one object.
//   Was a stand-in (_$E2, ??1CBaseClassNonCopyable@@MAE@XZ, ??1CWideString@@QAE@XZ, ??_7CDiskFileWin32@@6B@, ?Close@CDiskFileWin32@@UAEXXZ, ?LogFile@NProfileTimer@@3VCDiskFileWin32@@A).
#include "../src/compiled/01/22/NProfileTimer_ELogFile_01224100.cpp"
