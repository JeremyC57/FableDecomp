# BEH57 run rM3 (land_scripted): respell 3 NCreatureMode constructors CThing* -> the PDB CThing& (R56-3), signature only
| address | old self (made-up) | new self (Ego_r + FableWin) | only retail caller |
|---|---|---|---|
| 0x0073FDB0 | ??0CModeCrouch@NCreatureMode@@QAE@PAVCThing@@@Z (row had no `// Leaf:` line) | ??0CModeCrouch@NCreatureMode@@QAE@AAVCThing@@@Z | 0x00742744 (Alloc 0x00742730) |
| 0x00740340 | ??0CModeJackOfBladesFloat@NCreatureMode@@QAE@PAVCThing@@@Z | ..@QAE@AAVCThing@@@Z | 0x00742867 (Alloc 0x00742850) |
| 0x00741DB0 | ??0CModeIntangible@NCreatureMode@@QAE@PAVCThing@@PAVCCreatureActionBase@@@Z | ..@QAE@AAVCThing@@PAVCCreatureActionBase@@@Z | 0x007430B6 (Alloc 0x007430A0) |
- Change: the class ctor's first parameter CThing* -> CThing& (declaration + definition), the base given `&thing` (the same pointer), the full
  PDB `// Leaf:`, a respell note. The local base stand-ins keep their CThing* ctors (their landed selves are unchanged). Narrow port on R37-2 /
  R51-C terms (RULINGS_NEEDED line 3). Census (logs/retail_callers.txt): one retail caller each, the unlanded Alloc; no binding line names an old
  spelling. Tests unchanged (self-contained, registered PassPattern kept). No table change (the PDB bindings come with nM3, witness = the Alloc).
## Gates
- vland --recheck-landed strict leaf, non-strict headers: RELOCATION_MATCH + PASS 3 / 3 (logs/vland_new.log: SHARED_HEADER_AVAILABLE warnings only, on
  the local models the respell does not touch; HEAD under strict headers: HEADER_POLICY x3, logs/vland_head_strict.txt; not regraded strict). pk_all: identical to HEAD (PK_post.tsv = logs/PK_head.tsv, 0 NEQ).
  vtgate2: output identical to HEAD's objects (GATE2 BAD on the rows' local v00 vftable models, HEAD debt; logs/vtgate2_diff.txt empty).
- Tracker: 3 moves agree_unverified -> agree_pdb; multi-target 22 -> 22. Witness (with nM3, ../nM3/logs/sim_rM3_nM3): 6 / 6 RELOCATION_MATCH,
  control 9 / 9 reproduced, 0 NOT_REPRODUCED; 8 derived slot lines are the local `?v00@..` stand-ins: not applied (made-up spellings).
- land_check pre: stock stops at the claim line; the no-claim copy stops only at holds: T3 line 383 (nf298, keyed 0x0073eac0) names 0x0073FDB0 in
  0x form for exactly this CThing* -> CThing& respell. Re-key (R55-1): T3_REKEY_old.tsv -> T3_REKEY_new.tsv (the address replaced by the class
  name; the line stays for the CModeBase nesting port it describes). The no-claim pre on a copy without 0x0073FDB0 PASSES every stage
  (logs/land_check_pre_noclaim_without_0073fdb0.log). T3 line 3018 (nf455) names 0x0073FDB0 only in column 4 (not held on).
