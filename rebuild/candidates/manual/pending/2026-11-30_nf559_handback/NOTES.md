# NF559 notes (2026-11-30)

Folder: /tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w22/agentNF559. Lock owner NF559. Pool: POOL.tsv (22 rows).
Verdicts (VERDICTS.tsv): 15 ported (B1 12, B2 2, B3 1), 6 held (0x00BD27F0 / 0x00BA6EF0 / 0x0071DE20 on RN559-1; 0x0057AE53, 0x00724240,
0x009A6610 on probe evidence), 1 header_lane (0x00A6AAA0, F559-6).

## Tools
NF557's tools/, hptools/, hp18tools/, input/, tracker/ copied (agentNF557 -> agentNF559, W501_OWNER NF559); every `.git` line removed before any
run (base553.sh, chainB2.sh, job_trk*.sh, setup555.sh). From NF558: job_bat559.sh, job_ng559.sh (B1-B3, laymove run on its own), job_trk559.sh
(mkspec559.py; trk559.done), mkspec559.py (a TABLE_CHANGES `replace` enters the sandbox as an add of its new spelling), warncmp559s.py,
sgrade559.sh. New: callseq559.py (NF542-2 call sequences), vtref559.py (vftable slots holding an address), slots559.py (vftable dump with
ret N), rcmp559.py (instruction compare of one object function v retail; counts only), probe559.sh (probe557 with an absolute list path),
regrade559.sh (one row's strict and non-strict regrade), lk559.sh (lk552 without the extra grades), chain559.sh (census544 + lk559 B1-B3).
No .git read, no git, no rm, nothing written outside this folder.

## HEAD
- After "HEAD moved" (4b916d0039): marker absent; base1 at agree_pdb 32,545 (DATUMS.md). Locks taken one by one with the marker checked
  before each (LOCKS.txt); orig/ copies right after. orig/ re-compared with the tree at hand-back: 15 / 15 sources and tests identical.
- The coordinator's spelling files (r29/nf556_spellings.tsv, nf558_spellings.tsv): no row of mine is hit.

## Run dirs
| run | rows | route |
|---|---|---|
| B1 | 12 slot-named rows (MinionFollowThing, BanditPlayDice, TavernKeeper, CreatureUseCoverBase, Guildmaster, CCombatActionBase) | onto the class's engine header (FABLE_RETAIL_* opt-ins, the `_VIRTUAL_MODEL` branches where the retail branch lacks the virtuals); PDB self; own `ret N` = slot label (NF554-1); NF542-2 ties in evidence/identity |
| B2 | 0x00958C00, 0x0055AC90 | 0x00958C00 onto CAISTATEGROUP_MINIONREACTTOCRIME (narrowing 3 -> 2); 0x0055AC90 onto NUISystem_CClickable.h, base call respelled to CHoverable::Initialise (TABLE_CHANGES replace) |
| B3 | 0x0084D8B0 | onto NCAMERAMODES_CBASE_CYLINDER (+ GETOBSERVEDTHING, MESHSIZE; borrowed PASS26 opt-in, F559-11); callee respelled to CThingCreatureBase::GetCurrentMeshHeight (TABLE_CHANGES replace at 0x00661AA0) |

B2's evidence (vland, drectve, objcmp, pk, link, rederive) was produced while 0x0084D8B0 was still in B2: its lines there are B3's, and B3's
evidence/ holds the same files. B3's grades were B2's (linked with `ln -sfn` in the cleared work dir).

## Gates (batches/*/evidence)
- Leaf raw-equal 15 / 15 (objcmp; 0x00977A30 read at each side's own leaf with rcmp559 / leafeq548: 88 / 88). `.drectve` EQUAL 15 / 15.
- vland non-strict PASS HEAD and new 15 / 15. Strict (warncmp): FEWER on 14 rows; 0x009212C0 / 0x00928E20 stay HEADER_POLICY (HEAD's row-local
  CThingPhysicsSub / CTCFollowerState and helper models kept, NF557-3) with fewer warns; 0x0084D8B0 reads WORSE in the strict warncmp only because HEAD's strict grade is HEADER_POLICY and stops before
  the reloc warns: HEAD's non-strict grade carries the same RELOC_NAME at 0x00661AA0 (old spelling), non-strict warns 3 -> 1, strict status
  HEADER_POLICY -> RELOCATION_MATCH PASS (batches/B3/evidence/vland/warncmp_nonstrict.txt). The label is wrong at 0x00661AA0 (F559-7).
  0x0055AC90 needs an edited test (batches/B2/tests/0055ac90_test.cpp): HEAD's test LINK_FAILs once the base call is CHoverable::Initialise.
- pk_all --leaf --addrs on every new object: no NEQ, no reach=y NOADDR. Gained pick-any copies: 0x00928E20 / 0x009212C0 gain
  CIntelligentPointer<CThing> members and the row-local GetBrainCreature helper (NOADDR, leafref n / reach n; F559-12). 0x00928E20's object
  defines ??_7 / ??_G CIntelligentPointer<CThing> in HEAD and new alike; no other new object defines a ??_7 or ??_G (evidence/vftable_defs.txt).
- Definer link (RHP8-6), expected count stated first: unit added 0 duplicates in B1, B2 and B3; planted control +1 each (as stated).
- Callee spellings (reloc_identity.check): differential B1 00921270 / 009705d0 base Initialise -> the tabled UAE..W4EScriptAIPriority spelling,
  009681e0 GetPItem -> the tabled QBE..CBaseObject spelling; absolute all TABLE / SELF except the two replace pairs (bound once applied).
- Table lines re-derived (rederive.txt): B1 all REPRODUCES; B2 0x0055AC90 GONE base_init / NEWPAIR CHoverable at 0x0055B880 -> replace; B3
  GONE GetCurrentMeshHeight@CThing / NEWPAIR @CThingCreatureBase at 0x00661AA0 -> replace. apply_table --dry: 1 replace, 0 misses,
  multi-target 21 -> 21 for each (evidence/apply_table_dry.txt). No HAND lines.
- Old-spelling census (93 compiled census objects, 0 FAILED; cen557.py; evidence/kept/cen_result.txt, cen_nm.tsv): every old self is emitted only by its own row's object and has
  no table line; base_init and GetCurrentMeshHeight@CThing are emitted only by 0x0055AC90 / 0x0084D8B0 (replace, not rewitness; pk on other
  emitters vacuous). The B1 old callee spellings stay emitted by others (QAE..JJ: 0x00902233 / 0x00953FE0; UAE..JJ: 0x00957BB0; GetPItem
  QAE..CThing: 0x00946F30 / 0x00962A90) and their table lines are witnessed by rows outside this run: unchanged. New-spelling census
  (sources only, R508-2; evidence/newspell_src_census.txt): no other definer, the other hits are qualified base calls.
- Clang layout (R484-1, laymove548 on 40 member lines; evidence/layout): SAME_OFFSET 38; the 2 CHECK lines are the Dead / m_lifeFlags bitfield
  at byte 145 bit 0 on both sides, read by hand (CHECK_MANUAL.tsv).
- name_gate (evidence/name_gate/SUMMARY.txt): new fewer than HEAD on every row and no new failure (0x0084D8B0's RELOC_NAME at 0x00661AA0 is HEAD's line respelled).
  HEAD's 0x0055AC90 run reads a usage error (its stand-in self @FableClickableInit_0055ac90@4 is not a ?-mangled leaf); the new run PASSes.
- Vftables: no new object emits a vftable the HEAD object did not; slot rows' slots read in evidence/identity (slots559 / vtref559).
- Includers: no header was edited; no shared definition changes (evidence/includers.txt).
- T3: 20 T3_PORT_QUEUE lines name a relocation target of the units (T3_PULL.tsv, pull_and_restore, all restored unchanged; evidence/kept/t3_hits.txt); none is answered.
- Tracker (expected moves stated first, evidence/kept/EXPECTED_MOVES_stated.tsv; diffs tracker/out/trkdiff_*.tsv; stamps evidence/kept/*.stable): t_ALL (B1+B2+B3) agree_pdb 32,545 -> 32,559, rtti_identified -12,
  split_unknown -2, 0 new splits (t_B1 + t_B2 alone: agree_pdb 32,558). Moves as stated, except 0x0055B880 and 0x00661AA0 move split_unknown -> split_fixable (1 -> 1 table
  spelling; now a PDB spelling binds them) where I stated "unchanged". 0x00958C00 stays split_fixable (narrowing 3 -> 2; F559-9).

## Held rows (probe evidence in VERDICTS.tsv, evidence/probes, drafts/)
- Push_back reissues (0x00BD27F0, 0x00BA6EF0, 0x0071DE20): VC7.1 compiles every template instance of a TU with the end-of-TU pragma state, so
  no single-TU form makes push_back EQ at its table address without breaking the leaf or a reach=y copy. RN559-1 asks whether NF558-5 lets
  the original drafts land.
- 0x0057AE53 (F559-3), 0x00724240 (F559-4), 0x009A6610 (F559-5): as VERDICTS.
