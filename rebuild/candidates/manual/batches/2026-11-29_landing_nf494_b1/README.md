# Landing nf494 b1 (2026-11-29): 10 rows in 5 units (agent NF494)

Hand-back: `pending/2026-11-29_nf494_handback/` (STATUS, NOTES, RULINGS_NEEDED, CATALOG, DESCRIPTIVE, HEADER_EDITS).

## Units
- **005826fa (R493-2):** 0x005836D2 becomes `?IsLoadMenuReceivingInput@CTCInventory@@QBE_NXZ`, a registered best guess. 0x005826FA
  becomes QBE, and the caller 0x00689DF0 ProcessInput, found by the compiled census, is respelled from the IsQuit name.
- **00a67420 (R493-6):** ReleaseVolume becomes IAE. 0x00A67770 gets the PDB self
  `?InitialiseFromVolumeTextureMipmap@CVolume@@QAEXPAUIDirect3DVolume9@@@Z`. `--release-t3 nf296` closed its one line.
- **00a63120 (vfptr, R488-2):** DoUnlock becomes EAE. It lands alone; its co-definers 0x009F2DC0 / 0x00A67410 are held under R493-1.
- **00a23c40:** HasPhysicsMesh becomes QBE. Its loser 0x0066C610 becomes `?IsValid@CRegionMinimap@@QBE_NXZ`, and the caller 0x00829D90 is
  respelled from the stand-in IsLoaded. One table replace line.
- **00ac7030:** `?IsDegenerate@COptimisedFace@QuadricOptimiserInternals@@QBE_NXZ` (both PDB sets, 26 = 26 bytes).

## Rulings (advisor, as the expert game reverse engineer; journal 2026-11-29)
- Q2: 0x00A63120 may land alone, on 0 new splits.
- Q4: IsValid is registered as best-evidence. No other address binds or claims it.
- Q5: the QBE remangle of the unreferenced accessor COMDAT is accepted, on 0 new splits.
- Q1 (libpk losers) and Q3 (0x00850A80) are held.

## Checks
- **land_scripted:** 10 accepted, 10 landed, 0 held, 0 recheck failures; table replace 1, misses 0.
- **Agent gates:** objgate ALL_EQ, strict check no worse, name_gate NO_WORSE, pk 0 NEQ, old-spelling census NONE outside the units.
- **Tracker:** agree_pdb 31,423 -> 31,428, agree_descriptive +2, 0 new splits (per address against p31d), 3 splits closed.
- **Records:** catalog relabels for 4 addresses (auto-re-candidates + manifest), self_symbols for 10 (0x00689DF0 is new), and
  descriptive_names for 0x005836D2 and 0x0066C610.
