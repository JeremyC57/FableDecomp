# Agent NFB15 notes (2026-12-08)

## Count
- Run q592: 4 rows (0x00616580, 0x0075D8B0, 0x0075C4F0, 0x0085AFD0), all ACCEPT, tests PASS. See runs/q592/README.md.
  - reloc_bindings: 3 deletes, 2 adds (runs/q592/TABLE_CHANGES.tsv). One of the deletes is the `?find@CAnimSet@@` slip line.
  - Expected moves (runs/EXPECTED_MOVES_ALL.tsv): 00616580 split_unknown->agree_std; 0075c4f0 agree_descriptive->agree_pdb; 0075d8b0 split_unknown->agree_pdb.
  - 1 descriptive_names line removed (0x0075C4F0, now a PDB name).
  - 2 add-only header opt-ins (CTCCameraPointScriptedSpline.h, CTCCameraPointGeneralCase.h). No stlport change and no HEADER_REQUESTS line.
- Census of 0x00616580 stand-in binders (A rows, by call site): none besides 0x0075D8B0.
  - The 14 other long-key tree finds that still carry the made-up CRetailTree_longkey self: FLAGS F-NFB15-2.
- Do-while probe: 2 rows classified (probe/CLASSIFY.tsv). No row was edited.
  - 0x00EB8900 reaches EQ only with a one-site set; whole-callee sets give 3060, so this is weak compile_order evidence (ruling: RULINGS_NEEDED R-NFB15-1; draft in probe/drafts/).
  - 0x00D75060 is source: no forced set reaches retail, so its per-site note stands.

## Landing order
1. q592, as one batch: 0x0075C4F0 and 0x0075D8B0 must land together (the const chain), and 0x0085AFD0 binds the new 0x0075D8B0 self.
   - The 0x00616580 delete and the 0x0075D8B0 respell go in the same commit.
   - B's find<long> line (witness 005fe840) already holds the 0x00616580 pair, so it needs no add.
2. Probe: coordinator ruling only (owner question with R-T1B13-1 / R-T1B14-2). Nothing lands from it.

## Probe facts worth keeping
- With binlf2.py, `"func"` must be "" (or a substring of the PREVIOUS pipe name). The pipe event for a function fires after its decisions, so
  `"func":"?Main@..."` forces nothing. T1B14 used "" plus TU-wide ordinals.
- rc.py writes o.bin / r.bin only on DIFF. The probe's ev.sh dumps retail itself (binl/rdump.py), so cs is valid on EQ runs too.
- The c2 budget share is per function and shrinks as it accepts: FinalRound has 589 left at its post-spawn site, while CMI_InfoKeeper::Main
  has 4700 or more at every site. So the same force can be site-limited in one row and site-blind in another.
