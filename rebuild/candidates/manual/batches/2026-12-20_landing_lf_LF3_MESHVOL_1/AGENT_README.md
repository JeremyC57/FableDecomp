# LF3_MESHVOL_1: C3DMeshVolume and CContainmentVolume PeekRoughProportionOfSphereContained / IsContainingPartOfSphere define their PDB names

LF3 link-first hand kit (group 1, collisions). Built with `respell_batch.py prep / build --headers` (hand row edits; `logs/LF3_MESHVOL_1.tsv`, `logs/edits.patch`). Built at 2e153af82a. Gated at 2e153af82a: `KIT_LF3_MESHVOL_1_GATES_PASS` (`logs/land_check.log`).

**Rows (4).** 0x00A2E700 `?PeekRoughProportionOfSphereContained@C3DMeshVolume@@QBEMABVC3DVector@@M@Z` (was `?Run_00a75340@Sub@@QAEXXZ`), 0x00A2E730 `?IsContainingPartOfSphere@C3DMeshVolume@@QBE_NABVC3DVector@@M@Z` (was `?Run_00a754a0@Sub@@QAEXXZ`), 0x00A75340 `?PeekRoughProportionOfSphereContained@CContainmentVolume@@QBEMABVC3DVector@@M@Z` (was `?PeekRoughProportionOfSphereContained@CContainmentVolume_Methods@@QBEMABVC3DVector@@M@Z`), 0x00A754A0 `?IsContainingPartOfSphere@CContainmentVolume@@QBE_NABVC3DVector@@M@Z` (was `?IsContainingPartOfSphere@CContainmentVolume_Methods@@QBE_NABVC3DVector@@M@Z`).

**Headers.** engine/C3DMeshVolume.h and engine/CContainmentVolume.h: guarded opt-ins FABLE_RETAIL_C3DMESHVOLUME_SPHERETESTS / FABLE_RETAIL_CCONTAINMENTVOLUME_SPHERETESTS (declarations, both branches of CContainmentVolume.h).

**Callees.** 0x00A75340 / 0x00A754A0 change from CContainmentVolume_Methods stand-ins to the PDB CContainmentVolume spellings; 0x00A754A0 keeps calling the IsContaining template through its local _Methods view (binding unchanged). All four RELOCATION_MATCH. Pinned asserts kept.
Ownership (main ruling 1): link_first ownership; only codex and in-flight addresses are refused. Resumed by LF5 after the 2026-12-19 stop (kit sources from rebuild/candidates/manual/wip/2026-12-19).

**Link items cleared (4).** 0x00A2E700 and 0x00A2E730 (both C_strong) stop defining shared stand-in spellings; 0x00A75340 / 0x00A754A0 (U_split_alias_fixes) define the spellings their callers use.

**Reservation check.** `reserved.py --kit` (stock): RESERVED_OK.

**Moves (4).** 00a2e700 split_fixable -> agree_pdb; 00a2e730 split_fixable -> agree_pdb; 00a75340 split_unknown -> agree_pdb; 00a754a0 split_unknown -> agree_pdb.

**Left.** 0 lines (LEFT.tsv).

## Landing
- Queue subject: `land: C3DMeshVolume and CContainmentVolume PeekRoughProportionOfSphereContained / IsContainingPartOfSphere define their PDB names, 4 rows, 4 tracker moves (LF3 kit LF3_MESHVOL_1)`
- Body: `The C3DMeshVolume / CContainmentVolume sphere tests 0x00A2E700 / 0x00A2E730 / 0x00A75340 / 0x00A754A0 take their PDB names. Built at 2e153af82a: 4 tracker moves expected (EXPECTED_MOVES.tsv).`
