# BEH66 run uPS -- HELD (see HELD.tsv): 0x0073FCB0 ??_GCModeCarryingPlateStand@NCreatureMode@@UAEPAXI@Z as a thin row including the ctor 0x0073FC10
- Built and graded: RELOCATION_MATCH + PASS strict (logs/vland_s1.log; the RELOC_NAME WARN on ??1CAnimFilterOfGroup -> 0x00739DB0 goes once uAF's relabel lands), pk NEQ 0 main / post
  (EQ 8), tracker 0x0073FCB0 agree_unverified -> agree_pdb, witness 1 / 1 with no missing leaf pair.
- Held: vtgate2 BAD on ??_7CModeCarryingPlateStand@NCreatureMode@@6B@ (slot 2), inherited from 0x0073FC10's flat-view object (HEAD's object has the same 5 BAD lines). Port
  0x0073FC10 to the typed view first (HELD.tsv), then this run lands unchanged (after uAF).
