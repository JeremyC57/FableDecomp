// NStreamingFontBankGlobals::`dynamic atexit destructor for 'g_PendingLoadedGlyphs'' -- destroys the static NStreamingFontBankGlobals::g_PendingLoadedGlyphs at exit (??3@YAXPAX@Z)
// Leaf: _$E2
// Retail: Fable.exe @ 0x0122A610, 71 bytes: 53 56 be fc a2 3c 01 bb 00 02 00 00 8d 64 24 00 8b 46 f0 83 ee 10 85 c0 74 1a ff 08 8b 06 83 38 00 75 11 8b 48 08 ff 50 04 8b 06 50 e8 7b 43 9d ff 83 c4 04 4b c7 46 fc 00 00 00 00 c7 06 00 00 00 00 75 cc 5e 5b c3 (the `_$E2` the initializer row 0x01223FC0 registers with _atexit).
// Name: Ego_r.pdb .\Release\lib_streaming_font_bank.obj proc 97 / FableWin.pdb .\Debug\lib_streaming_font_bank.obj proc 523: NStreamingFontBankGlobals::`dynamic atexit destructor for 'g_PendingLoadedGlyphs'' (two PDBs; the objects agree).
//   The static: ?g_PendingLoadedGlyphs@NStreamingFontBankGlobals@@3PAUPendingLoadedGlyph@@A (0x013C82F8), defined by the initializer row's TU.
// Initializer / atexit pair unit (kit P4B_EP6; PLAN4 ruling R1; EXTRA_RULES "static initializer / atexit pairs"; the NF234 precedent
//   0x0121A2DC / 0x01228AF1): VC7.1 emits a static's atexit destructor only in the TU that defines the static, so this row is an Option S
//   thin row of the initializer 0x01223FC0's unit: it includes that file below and has no code of its own. In a per-row link both objects
//   define the static (the static-pair rule's known LNK2005); in the one-object-per-unit link they are one object.
//   Was a stand-in (_$E2, ??3@YAXPAX@Z, ?g_PendingLoadedGlyphs@NStreamingFontBankGlobals@@3PAUSPendingLoadedGlyph@1@A).
#include "../src/compiled/01/22/NStreamingFontBankGlobals_EgPendingLoadedGlyphs_01223fc0.cpp"
