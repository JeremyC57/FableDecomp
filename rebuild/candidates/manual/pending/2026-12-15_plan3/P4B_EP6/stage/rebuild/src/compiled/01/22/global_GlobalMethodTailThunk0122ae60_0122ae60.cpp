// `dynamic atexit destructor for 'CScriptThing::NullString'' -- destroys the static CScriptThing::NullString at exit (??1CCharString@@QAE@XZ)
// Leaf: _$E2
// Retail: Fable.exe @ 0x0122AE60, 10 bytes: b9 ec e8 43 01 e9 76 3c 77 ff (the `_$E2` the initializer row 0x01224C50 registers with _atexit).
// Name: Ego_r.pdb .\Release\script_thing.obj proc 2 / FableWin.pdb Debug\script_thing.obj proc 4: `dynamic atexit destructor for 'CScriptThing::NullString'' (two PDBs; the objects agree).
//   The static: ?NullString@CScriptThing@@1VCCharString@@A (0x0143E8EC), defined by the initializer row's TU.
// Initializer / atexit pair unit (kit P4B_EP6; PLAN4 ruling R1; EXTRA_RULES "static initializer / atexit pairs"; the NF234 precedent
//   0x0121A2DC / 0x01228AF1): VC7.1 emits a static's atexit destructor only in the TU that defines the static, so this row is an Option S
//   thin row of the initializer 0x01224C50's unit: it includes that file below and has no code of its own. In a per-row link both objects
//   define the static (the static-pair rule's known LNK2005); in the one-object-per-unit link they are one object.
//   Was a stand-in (?GlobalMethodTailThunk_0122ae60@@YIXXZ, ?Invoke@AutoTinyThunkTarget@@QAEXXZ, ?g_AutoTinyThunkObject_0143e8ec@@3UAutoTinyThunkTarget@@A).
#include "../src/compiled/01/22/staticinit_CScriptThingNullString_01224c50.cpp"
