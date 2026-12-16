# PLAN4 kit P4A_R11B4: CTCBase slot-2 OnRemove rows, first part (10 selves, 9 tracker moves, 5 name corrections), plus the CDrawAbilityButtonsPC relabel

Staged and gated; nothing is landed. This is PLAN4 agent A, round 13, and the third kit of the R11b family.
- It closes the CTCBase slot-2 disagreement that R11d item (a) found (OnRemove v FinalCleanup), with the check R11d item (e) asked for. Both PDBs
  declare a public virtual OnRemove override in every class of the family, and no row has a direct (non-vtable) caller, so each one is a respell, not a fold.
- It carries the NAME-R1 relabel of the two PC rows that P4A_R11B3 swapped (0x006579E0 / 0x00657AC0).

Rulings: R11b, R11c, R11d (items c, e), NAME-R1, F1-H1.

- Gated on origin tip @@TIP@@ (`logs/GATED_AT.txt`, `logs/land_check.log`), which has P4A_R11B3 landed (d1eabe81db). The last line is `KIT_P4A_R11B4_GATES_PASS`.
- **Queue subject:** `land: CTCBase slot-2 OnRemove rows: 10 selves take their two-PDB OnRemove override spelling (4 forwarders ported onto the OnKill pattern, 5 FinalCleanup name corrections, 1 descriptive), 4 FinalCleanup splits cleared, PC Button / Position relabel, 9 tracker moves (PLAN4 kit P4A_R11B4)`
- **Body:** `10 CTCBase slot-2 rows respelt in place to ?OnRemove@<Class>@@UAEXXZ (Ego_r + FableWin, public virtual; R11b base anchor CTCBase 0x006867F0 at slot 2, proof R11B_PROOF.tsv; no direct callers). 4 extern "C" forwarders (0x0078FD50, 0x007952F0, 0x0079EC80, 0x007CCE10) become OnRemove() { FinalCleanup(); } on their class headers (opt-ins as the OnKill siblings), and their 4 _ForwardTarget_ table lines go, which clears the split at each FinalCleanup target. 5 empty bodies (0x0079A600, 0x007A4300, 0x007A5450, 0x007C3030, 0x007C5470) were agree_pdb under the inlined callee's name FinalCleanup: name corrections. 0x007E5CC0 leaves its descriptive line. Manifest / oracle / catalog-module relabel (MANIFEST_RELABEL) for the 10 rows and for 0x006579E0 / 0x00657AC0 (P4A_R11B3's swap), plus label lines. 9 tracker moves: 5 rows agree_unverified / agree_descriptive -> agree_pdb, 4 targets split_fixable -> agree_pdb; 5 name corrections agree_pdb -> agree_pdb.`
