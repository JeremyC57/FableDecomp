// `anonymous namespace'::`dynamic atexit destructor for 'GUI_FONT_NAME'' -- destroys the static GUI_FONT_NAME at exit (??1CCharString@@QAE@XZ)
// Leaf: _$E2
// Retail: Fable.exe @ 0x01228B20, 10 bytes: b9 88 87 3b 01 e9 b6 5f 77 ff (the `_$E2` the initializer row 0x0121A330 registers with _atexit).
// Name: Ego_r.pdb release\player_gui.obj proc 273 / FableWin.pdb debug\player_gui.obj proc 948: `anonymous namespace'::`dynamic atexit destructor for 'GUI_FONT_NAME'' (two PDBs; the objects agree).
//   The static: ?GUI_FONT_NAME@?A0xfcc559bc@@3VCCharString@@A (0x013B8788), defined by the initializer row's TU.
// Initializer / atexit pair unit (kit P4B_EP7; PLAN4 ruling R1; EXTRA_RULES "static initializer / atexit pairs"; the NF234 precedent
//   0x0121A2DC / 0x01228AF1): VC7.1 emits a static's atexit destructor only in the TU that defines the static, so this row is an Option S
//   thin row of the initializer 0x0121A330's unit: it includes that file below and has no code of its own. In a per-row link both objects
//   define the static (the static-pair rule's known LNK2005); in the one-object-per-unit link they are one object.
//   Was a stand-in (?GlobalMethodTailThunk_01228b20@@YIXXZ, ?Invoke@AutoTinyThunkTarget@@QAEXXZ, ?g_AutoTinyThunkObject_013b8788@@3UAutoTinyThunkTarget@@A).
#include "../src/compiled/01/21/staticinit_GUIFONTNAME_0121a330.cpp"
