# CX1_GDEL_1: four unreferenced libpk scalar deleting destructors (CDriver, CPooledResource, CRegionSnapshot, CPKDecompressedStream) define their class's ??_G name instead of a shared free stand-in

CX1 link-first hand kit (group 1, collisions (the free stand-in ?CLandscapeBackgroundPatch_vector_deleting_destructor); coordinator ruling for unreferenced deleting destructors (the `delete p` form)). Built with `respell_batch.py prep / build --headers` (hand row edits; `logs/CX1_GDEL_1.tsv`, `logs/edits.patch`). Built at 13e83c78b1. Gated at 13e83c78b1: `KIT_CX1_GDEL_1_GATES_PASS` (`logs/land_check.log`).

**Rows (4).** 0x00C0EEF0 `??_GCDriver@@QAEPAXI@Z` (was `?CLandscapeBackgroundPatch_dtor_00c1e260@@YIXPAVCLandscapeBackgroundPatch@@@Z`), 0x00C13600 `??_GCPooledResource@@QAEPAXI@Z` (was `?CLandscapeBackgroundPatch_dtor_00c26550@@YIXPAVCLandscapeBackgroundPatch@@@Z`), 0x00C36B70 `??_GCRegionSnapshot@@QAEPAXI@Z` (was `?CLandscapeBackgroundPatch_dtor_00c463a0@@YIXPAVCLandscapeBackgroundPatch@@@Z`), 0x00C48750 `??_GCPKDecompressedStream@@QAEPAXI@Z` (was `?CLandscapeBackgroundPatch_dtor_00c62750@@YIXPAVCLandscapeBackgroundPatch@@@Z`).

**Headers.** No header change. Each row includes the shared header its landed destructor uses (libpk/CScriptHost.h, libpk/CPooledResource.h, libpk/CGridCursor.h); CPKDecompressedStream has no shared header, so that row declares only the class's destructor.

**Form (coordinator ruling: unreferenced deleting destructors may take the `delete p` form only with no slot / data reference and a class proven from the destructor they call, each with a descriptive_names line).** None of the four sits in a vftable slot, and a scan of Fable.exe finds no call, jump or absolute reference to any of them. Each row is the class's ??_G COMDAT, emitted by an anonymous-namespace `delete p` scaffolding helper (never called; the r16 helper style); RELOCATION_MATCH, the call relocation naming the landed destructor's spelling.
**Names.** Descriptive (libpk is in no PDB name set): DESCRIPTIVE.tsv lines with the destructor each one calls as the basis.
**Not in this kit.** The other 29 unreferenced deleting destructors of the survey (kitwork/gdel_noslot_todo.tsv): their destructors have no landed spelling, or one with a placeholder class name, or (CAmbientEmitter) a shared header without the destructor's declaration, or (CSalSw3DVoice) a virtual destructor.

**Oracle names (4).** ORACLE_EDITS.tsv sets the auto-re-candidates name of 0x00C0EEF0 (`_global::ScalarDeletingDtor_00c0eef0` -> `CDriver::`scalar deleting destructor'`), 0x00C13600 (`_global::ScalarDeletingDtor_00c13600` -> `CPooledResource::`scalar deleting destructor'`), 0x00C36B70 (`_global::ScalarDeletingDtor_00c36b70` -> `CRegionSnapshot::`scalar deleting destructor'`), 0x00C48750 (`_global::ScalarDeletingDtor_00c48750` -> `CPKDecompressedStream::`scalar deleting destructor'`).

**Link items cleared (4).** 0x00C0EEF0, 0x00C13600, 0x00C36B70 and 0x00C48750 leave the shared ?CLandscapeBackgroundPatch_vector_deleting_destructor stand-in and each defines its own class's spelling.

**Reservation check.** `reserved.py --kit` (stock): RESERVED_OK.

**Moves (7).** 00c0eef0 standin -> agree_descriptive; 00c13600 standin -> agree_descriptive; 00c36b70 standin -> agree_descriptive; 00c48750 standin -> agree_descriptive; 00c1e260 split_unknown -> agree_descriptive; 00c26550 split_unknown -> agree_descriptive; 00c62750 split_unknown -> agree_descriptive.

**Left.** 0 lines (LEFT.tsv).

## Landing
- Queue subject: `land: four unreferenced libpk scalar deleting destructors (CDriver, CPooledResource, CRegionSnapshot, CPKDecompressedStream) define their class's ??_G name instead of a shared free stand-in, 4 rows, 7 tracker moves (CX1 kit CX1_GDEL_1)`
- Body: `Four unreferenced libpk deleting destructors (0x00C0EEF0, 0x00C13600, 0x00C36B70, 0x00C48750) shared one free stand-in spelling; each now defines its class's compiler-generated ??_G name, emitted by a `delete p` scaffolding helper on the class header its landed destructor uses (coordinator ruling for unreferenced deleting destructors), with descriptive_names lines. Built at 13e83c78b1: 7 moves expected (split_unknown -> agree_descriptive, standin -> agree_descriptive).`
