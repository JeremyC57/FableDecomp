# CAMFOCAL
## Name
- 004c12d0 ?GetCameraFocalPos@CTCGraphicAppearance@NGraphicAppearance@@QBE?AVC3DVector@@M@Z: Ego_r.pdb 0x004C2980, FableWin.pdb 0x01D0F690 (read). Self right, stays strong, home not edited.
## Row to edit
- 00853ba0 with sr/SR11/recipes/00853ba0.cpp (RELOCATION_MATCH on the merged headers): the local NCameraModes::CTCGraphicAppearance goes, the shared headers come in; own self QAE -> UAE (?Update@CScriptModuleUseLamp@NCameraModes@@UAEXXZ, both PDBs).
## Settled
- 00854540 already refers to 00853ba0 by the UAE name (vftable slot). 20 rows bind the home right; none defines a copy.
- 00853ba0 is claimed by B (2026-12-22). No other sheet touches it.
## Tables and tests
tables.tsv holds the lines; respell_batch writes self_symbols, a reloc_bindings line leaves when its last binder is respelt (note column says KEEP where another row still needs it). Each row's test (rebuild/tests/<same path>_test.cpp) holds a copy of the row text: respell it with the row.

STATUS: READY
