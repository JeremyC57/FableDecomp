// `dynamic atexit destructor for 'CCRCSymbolMap::CurrentFilename'' -- destroys the static CCRCSymbolMap::CurrentFilename at exit (??1CWideString@@QAE@XZ)
// Leaf: _$E2
// Retail: Fable.exe @ 0x0122AA70, 10 bytes: b9 e8 27 3d 01 e9 96 0a 77 ff (the `_$E2` the initializer row 0x012242F0 registers with _atexit).
// Name: Ego_r.pdb .\Release\lib_crc_symbol_map.obj proc 35 / FableWin.pdb .\Debug\lib_crc_symbol_map.obj proc 75: `dynamic atexit destructor for 'CCRCSymbolMap::CurrentFilename'' (two PDBs; the objects agree).
//   The static: ?CurrentFilename@CCRCSymbolMap@@1VCWideString@@A (0x013D27E8), defined by the initializer row's TU.
// Initializer / atexit pair unit (kit P4B_EP5; PLAN4 ruling R1; EXTRA_RULES "static initializer / atexit pairs"; the NF234 precedent
//   0x0121A2DC / 0x01228AF1): VC7.1 emits a static's atexit destructor only in the TU that defines the static, so this row is an Option S
//   thin row of the initializer 0x012242F0's unit: it includes that file below and has no code of its own. In a per-row link both objects
//   define the static (the static-pair rule's known LNK2005); in the one-object-per-unit link they are one object.
//   Was a stand-in (?GlobalMethodTailThunk_0122aa70@@YIXXZ, ?Invoke_0099b510@AutoTinyThunkTarget@@QAEXXZ, ?g_AutoTinyThunkObject_013d27e8@@3UAutoTinyThunkTarget@@A).
#include "../src/compiled/01/22/staticinit_CCRCSymbolMapCurrentFilename_012242f0.cpp"
