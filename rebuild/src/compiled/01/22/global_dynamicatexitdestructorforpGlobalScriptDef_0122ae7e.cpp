// `dynamic atexit destructor for 'pGlobalScriptDef'' -- destroys the static pGlobalScriptDef at exit (inline destructor (no call))
// Leaf: _$E2
// Retail: Fable.exe @ 0x0122AE7E, 34 bytes: a1 0c e9 43 01 85 c0 74 18 8b c8 83 c0 04 ff 08 83 38 00 75 05 8b 01 ff 50 04 83 25 0c e9 43 01 00 c3 (the `_$E2` the initializer row 0x01224C99 registers with _atexit).
// Name: Ego_r.pdb .\Release\dene_scripting_tools.obj proc 160 / FableWin.pdb Debug\dene_scripting_tools.obj proc 529: `dynamic atexit destructor for 'pGlobalScriptDef'' (two PDBs; the objects agree).
//   The static: ?pGlobalScriptDef@@3V?$CDefPointer@$$CBVCScriptDef@@@@A (0x0143E90C), defined by the initializer row's TU.
// Initializer / atexit pair unit (kit P4B_EP6; PLAN4 ruling R1; EXTRA_RULES "static initializer / atexit pairs"; the NF234 precedent
//   0x0121A2DC / 0x01228AF1): VC7.1 emits a static's atexit destructor only in the TU that defines the static, so this row is an Option S
//   thin row of the initializer 0x01224C99's unit: it includes that file below and has no code of its own. In a per-row link both objects
//   define the static (the static-pair rule's known LNK2005); in the one-object-per-unit link they are one object.
//   Was a stand-in (_$E2, ?pGlobalScriptDef@@3V?$CDefPointer@$$CBVCScriptDef@@@@A).
#include "../src/compiled/01/22/global_dynamicinitializerforpGlobalScriptDef_01224c99.cpp"
