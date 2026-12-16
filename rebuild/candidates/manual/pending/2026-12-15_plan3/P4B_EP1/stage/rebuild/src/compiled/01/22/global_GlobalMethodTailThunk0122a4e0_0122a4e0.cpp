// NFile::`dynamic atexit destructor for 'CurrentPath'' -- destroys the static NFile::CurrentPath at exit (??1CWideString@@QAE@XZ)
// Leaf: _$E2
// Retail: Fable.exe @ 0x0122A4E0, 10 bytes: b9 10 ca 3b 01 e9 26 10 77 ff (the `_$E2` the initializer row 0x01223D80 registers with _atexit).
// Name: Ego_r.pdb .\Release\lib_file_abstract.obj proc 67 / FableWin.pdb .\Debug\lib_file_abstract.obj proc 69: NFile::`dynamic atexit destructor for 'CurrentPath'' (two PDBs; the objects agree).
//   The static: ?CurrentPath@NFile@@3VCWideString@@A (0x013BCA10), defined by the initializer row's TU.
// Initializer / atexit pair unit (kit P4B_EP1; PLAN4 ruling R1; EXTRA_RULES "static initializer / atexit pairs"; the NF234 precedent
//   0x0121A2DC / 0x01228AF1): VC7.1 emits a static's atexit destructor only in the TU that defines the static, so this row is an Option S
//   thin row of the initializer 0x01223D80's unit: it includes that file below and has no code of its own. In a per-row link both objects
//   define the static (the static-pair rule's known LNK2005); in the one-object-per-unit link they are one object.
//   Was a stand-in (?GlobalMethodTailThunk_0122a4e0@@YIXXZ, ?Invoke_0099b510@AutoTinyThunkTarget@@QAEXXZ, ?g_AutoTinyThunkObject_013bca10@@3UAutoTinyThunkTarget@@A).
#include "../src/compiled/01/22/staticinit_NFileCurrentPath_01223d80.cpp"
