# BEH58 run rG1 (land_scripted): respell vftable slot 5 0x0090CB80 to its PDB form (unblocks the MinionGossip / BanditGossip Allocs, run nG1)
| address | old self (made-up) | new self (Ego_r 0x00931F00 + FableWin 0x02B62330) | retail references |
|---|---|---|---|
| 0x0090CB80 | ?IsStillValid@CAIStateGroup_MinionGossip@@UAE_NXZ | ?IsStillValid@CAIStateGroup_MinionGossip@@MBE_NXZ (protected const; base ?IsStillValid@CAIStateGroupBase@@UBE_NXZ, Ego_r) | 2 vftable dwords (0x01288E48 MinionGossip slot 5, 0x01288EA8 BanditGossip slot 5); no call site (logs/retail_callers.txt) |
- Change (R522-7 / R57-3, access + qualifiers only): the row-local base slot 5 and the class's override become `const`, the override `protected`, and the two
  GetTC out-pointers PTCGossip / PTCGossipOther `mutable` (the const body writes them, as retail does). Full PDB `// Leaf:` and a naming note. Test unchanged.
- Census: no binding line, self_symbols line or other source names the old spelling (grep of rebuild/oracles, src, tests).
- TABLE_CHANGES: 1 delete. `?GetPItem@CBaseIntelligentPointer@@QBEPAVCThing@@XZ -> 0x00A01B50`, witness 0x0090CB80, is a made-up spelling (the PDB self of
  0x00A01B50 is `...QBEPAVCBaseObject@@XZ`) that the row does not emit (it emits its row-local `CBaseIntelligentPointerCtor` spelling, at HEAD as here):
  the witness stage reports it NOT_REPRODUCED, so it goes (brief: fix or delete).
- T3: access4 (the self respell) is done here: retire it (T3_PULL.tsv). nf317 / nf321 ask for the shared-header port (`mutable` in
  engine/CAIStateGroup_MinionGossip.h); rG1 answers row-locally (R57-3), so they stay open: set them aside for pre and land and restore them
  (landing beh30 uGW form; T3_SETASIDE.tsv).
## Gates
- vland --recheck-landed strict leaf: RELOCATION_MATCH + PASS (logs/vland_new.log). Strict headers: HEADER_POLICY, exactly as HEAD (logs/vland_new_strict.log vs
  logs/vland_head_strict.log; R57-3).
- pk_all: EQ 3 / NEQ 0 (PK_post.tsv). vtgate2: GATE2 OK. Tracker: 1 move rtti_identified -> agree_pdb.
- Witness (with nG1, logs/sim_G1): 3 / 3 RELOCATION_MATCH, 0 rows miss a pair, control 0 NOT_REPRODUCED after the delete.
- land_check pre: stock stops at the claim line (logs/land_check_pre.log); the no-claim copy with T3PORT = the three T3 lines (access4 retired,
  nf317 / nf321 set aside) PASSES every stage (logs/land_check_pre_noclaim.log).
- Ports are R57-3 narrow: strict headers fail (HEADER_POLICY) exactly as at HEAD; not strict-header clean.
