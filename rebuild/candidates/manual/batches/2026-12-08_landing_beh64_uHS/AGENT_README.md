# BEH64 run uHS (land_scripted): 4 hover vftable-slot selves respelt to their PDB protected const virtuals (unblocks vtgate2 for uHN 0x00744040 and nWA 0x00744160)
| row | old self | new self (PDB) | sets |
|---|---|---|---|
| 0x00743E30 | ?GetName_STWALK@global_Methods@@QAE?AVCCharString@@XZ (made-up) | ?GetAnimPrefix@CModeWalkInAllDirections@NCreatureMode@@MBE?AVCCharString@@XZ | Ego_r + FableWin |
| 0x007440E0 | ?GetName_STHOVER@global_Methods@@QAE?AVCCharString@@XZ (made-up) | ?GetAnimPrefix@CModeHoverNormal@NCreatureMode@@MBE?AVCCharString@@XZ | Ego_r + FableWin |
| 0x00744110 | ?GetEffectName@CModeHoverNormal@NCreatureMode@@QAE?AVCCharString@@XZ | ?GetEffectName@CModeHoverNormal@NCreatureMode@@MBE?AVCCharString@@XZ | Ego_r + FableWin |
| 0x00743DD0 | ?GetEffectName@CModeBase@NCreatureMode@@QAE?AVCCharString@@XZ (made-up class; descriptive line) | ?GetEffectName@CModeHoverBase@NCreatureMode@@MBE?AVCCharString@@XZ | FableWin (one PDB) |
- Each: 25 bytes, the class declared in the row with its one protected const virtual over fable_string.h; slot evidence: retail vftables 0x012687AC / 0x012687FC /
  0x01287D14 (rdata dwords). No binding line names an old spelling (only selves). Two linked tests re-declared for the new spellings.
- descriptive_names.tsv: delete the 0x00743DD0 line (DESCRIPTIVE_REMOVE.tsv). Catalog relabels (relabel.tsv) for all 4.
- DERIVED_TABLE_CHANGES_proposed.tsv: 2 slot lines (witness 00744040) that conflict at HEAD only with the selves this run replaces.
## Gates
- vland --recheck-landed strict headers + strict leaf (relabel oracle; logs/vland_s3.log): RELOCATION_MATCH + PASS 4 / 4, no WARN.
- pk_all (worktree and main HEAD bindings): EQ 0 / NEQ 0 / NOADDR 0 each. vtgate2 GATE2 OK 4 / 4. xcheck OK 4 / 4.
- Tracker: 0x00743DD0 agree_descriptive -> agree_pdb, 0x00743E30 / 0x007440E0 standin -> agree_pdb, 0x00744110 agree_unverified -> agree_pdb.
- land_check pre (no-claim copy): PASS.
- Not run: wsweep / evidence/LINK_R52.txt (context). The new-row witness sims printed NOPRECHECK for the new rows (no precheck entry in the shadow): the new rows were not witnessed.
