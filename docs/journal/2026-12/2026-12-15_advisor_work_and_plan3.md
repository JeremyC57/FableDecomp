# 2026-12-15 (Account A): advisor rulings carried out, naming census refreshed, PLAN3 started

Owner goals for this stretch:
- "a byte matching clean portable c++ recreation of the code";
- names "as accurate and consistent as possible";
- the naming queue continued "to make sure all landed rows and functions are as consistent and accurate as we can make them".

Owner instructions:
- From 2026-12-15 afternoon, decisions go to the advisor (Fable).
- Agents: at most 3, normally 2.

## What landed (coordinator landing queue, `land_followon.sh`)

**Advisor work.** Kits in `pending/2026-12-15_advisor_work/`; rulings in `RULINGS.md` there.

| group | kits |
|---|---|
| Rows | r01–r07, r10–r16 (r08 / r09 not built), r20–r25 (the Codex answer candidates, Q1 / Q2 / Q3 / Q6 / Q7) |
| Table and truth | t01, t02, t04–t11 |
| Naming | n01–n12 |
| Tools | tools01 (`8d318b333e`): the lander records every missing pair, the vtgate2 stop rule, and shared_gates / objeq_rename / linkorder |

Not landed:
- n13: superseded by K02 (`n13/SUPERSEDED.md`).
- n14: findings only.

**PLAN3.** Kits in `pending/2026-12-15_plan3/`:
- Landed: o01–o07, S2_01–S2_04, K02.
- Queued: S2_05.
- tools02 (`6908de24e9`): the shared kit gate `coordinator/kit/land_check.sh` and stub, respell_batch.py, identity_screen.py, and the tracker classing `??_7` by its class.

**Census.** Refreshed at ec2e9c7464 (`pending/2026-12-15_naming_census/`, `a4c8e036e2`). 58,523 of 58,625 rows were truly landed. The one DIFFER is 0x007E2A60, which is on owner hold.

**PLAN3** (`rebuild/candidates/manual/naming/plan3/`, `76cfa61eb8`, written by the advisor):
- 19,100 addresses in 45 families;
- split_fixable batched by owner-row range: N1 below 0x00840000, N2 at or above;
- landing time fitted at about 6.1 min plus 4.3 s per owner row.

## Owner and advisor decisions (all in `tools/.../chunk_pool/EXTRA_RULES.md`, 2026-12-15 entries)

**Owner:**
- A friend with no PDB support is allowed with proof.
- A respell that moves an existing LNK2005 is accepted when mapped.
- rtti_identified is in scope.
- `??_7` is classed by class.
- The 0x00A7A0A0 / 0x00A78680 hold is lifted (r25).

**Advisor:**
- rtti_conflict goes by Option S thin row or shared-header subclass, never a row-local subclass.
- A constructor in pick-any form uses r25's placement-new helper. A thin row beats any new helper (o03, o04).
- 0x00EF7AB0 gets the interim rule for unreferenced, non-identical pick-any destructor copies (`ec1b6f79e0`, amended `f67c691851`). VC7.1 emits an out-of-line copy of an inline virtual destructor in every unit that destroys the object by value.

## Lane notes (also GOTCHAS)

- The landing queue is `$S/landq2.sh` (scratch): `kit<TAB>subject<TAB>body[<TAB>kit_dir<TAB>tag<TAB>title]`, with done kits listed in `$S/landq.done`.
- Landing-record files over 400 KB are refused, so keep only the LNK2005 lines of link logs.
- `source $S/wine/env.sh` resets FABLE_ROOT, so export FABLE_ROOT after sourcing it.
- tools02's `test_tools02.sh` run after the patches are applied gives 3 artifact FAILs (`tools02/logs/APPLIED_TEST.md`).

## Still held or open

**Owner holds:**
- the 13 compile-order rows (object mode);
- 0x007E2A60;
- the 101 library stubs, which need the Windows lane.

**Booked debt** (`rebuild/candidates/manual/naming/T3_PORT_QUEUE.tsv`):
- the ConstructQuestListPC clash;
- the CTimer clash;
- the 0x00CDDB10 kept `??_G`;
- 10 non-virtual CIsThingConscious models;
- the CTools, CEnvironmentSpellEffectInterface, CThingSearchTools and AssignCreatureToTask header ports.

**Rates.** The S2 respell rate fell from 62% to 25% kit by kit, because the remaining lines are mostly header_test_first. The advisor reordered: header-port families go before S2_07, ranked by how many addresses each unblocks, and S2 ranges are merged two or three to a kit.

## Next

1. K01: the table-truth kit, from the census delta at HEAD (running now).
2. tools02b: the respell_batch self-respell fix and the test fixes.
3. N1: the S1 pilots and K02b.
4. N2: the header-port family ranking, then the header-port kits.

## Evening: PLAN3 kits, census refresh, tools02f and tools02g

**Landed** (queue `$S/landq2.sh`):
- K07, o08, o09;
- G01-G08 (N1);
- S2_SPS, S2_ENV, S2_RBP, S2_CTOOLS, S2_QM, S2_SQC, S2_SUBDEF (N2);
- S2_SELFIX (91e8ee42be), S2_SELFIX2 (6a004195df), S2_SELFIX3 (83d96bfb2e), S2_SILENT7 (c573bae809), S2_SNOW (923a4bc697);
- K01, K01b (coordinator);
- S2_SIZE1 (07bcd40d36).

**Census at 3d3ab88ad4** (1b4593eee4):
- 690 rows recompiled.
- +245 agree_pdb records, −99 split_fixable, 75 rtti_identified to agree_pdb.
- The tools01 `??_7`-by-class change re-sorted about 185 vftables. 62 of them are now rtti_conflict, a new family given to N1.
- K01b took the census's own table fixes: 1 vftable add and 3 rewitnesses, with 8 lines held.

**Rulings (advisor; EXTRA_RULES):**
- S2_SUBDEF-2: gates compare `?A0x` leaves up to the hash; committed text is normalised; such kits are gated from two root paths.
- S2_SUBDEF-4: a caller copy identical to a NODUPLICATES home may land only if the home's selection fix is the agent's next kit.
- S2_SELFIX-5: the S2_SELFIX landing commit's "LNK2005 47 -> 6" includes 7 lines that were silenced, not fixed. Its homes went pick-any over 7 referenced pick-any DIFFERENT caller copies.
  - They were booked as fix-at-once T3 lines.
  - S2_SILENT7 made all 7 IDENTICAL, and the lines are struck.
  - New rule: no COMDAT selection fix while any pick-any DIFFERENT caller copy exists. FINDINGS_LOG has the correction.

**Tools:**
- tools02f (9a484ad0df):
  - lmap keyed by section leaf;
  - the respell agree_std prediction;
  - `?A0x` normalisation in LEAFEQ, apply_table and steps 3/3b;
  - steps 7/7b count definers gained on an existing clash (`kit/lnk_gained.py`);
  - 6b treats a NODUPLICATES home as strong, with a HOME_FIX_NEXT booking.
- tools02g (bd5a1182d9): 6b compares caller copies whenever a home's selection goes NODUPLICATES -> pick-any. On S2_SELFIX it names exactly the 7 silenced callers.

**GetSubDef copy families** (N2, `S2_SELFIX2/logs/DIFF_CAUSES.tsv`). 191 DIFFERENT (home, caller) pairs, of which three causes explain 149:
- (a) a size-mode home against /O2 caller copies: 44 pairs. CCarryableDef's 24 were fixed by S2_SIZE1.
- (b) StatGetTypeName declared without an inline body: 29.
- (c) row-local stand-in bodies: 76.

**Full-link census** (N1, in progress at 69940c3a88):
- 55,898 objects.
- 43,092 symbols have 2+ pick-any definers. 8,456 of them have copies that are not all identical.
- For 1,417 of those, an address-ordered link keeps a copy different from the home's.
- 3,603 symbols have a NODUPLICATES or strong definer plus another definer.

**Process notes:**
- The N2 round 6 agent handed back with low context, and round 7 started. It commits from its own worktree only: a pull in the shared checkout during a landing made the queue log S2_SELFIX2 under S2_SNOW's hash.
- Two coordinator slips, both harmless: a fast-forward during K01b's landing, and a dirty EXTRA_RULES edit set aside until the queue was idle.

**Correction, 2026-12-15 late evening.** The full-link figure "1,417 symbols keep a non-home copy" is from an address-ordered link. In catalog order, the order the gate uses, it is 452. The 653 `??_G` copies are distinct retail bodies, not a respell family (FINDINGS_LOG). Two families have the naming yield:
- 382 names that sit at several landed addresses;
- 810 no-home copies that match a landed leaf under another name, which are leads only.

The advisor's order for N1 is: census delta, E2 pilot, triage of the 382, S1_01, E1/E3, K02b, the 810 leads, then the K04-K06 evidence sheet.

## Night (to 00:12, 2026-12-16): identity kits, forwarder rows, family (c) pairs, E2 batches

Landed after d7a0bc1bca, in order: S2_SPLIT26 / 26S / 26E, K01c, N1_INV1, N1_IDA, N1_IDB, S2_SPLIT26M, N1_IDC, S2_SPLIT26D, S2_SPLIT26H,
N1_IDD (the first forwarder rows, 0x00A696B0 / 0x00A696C0), S2_FC2S, S2_FC1, S2_FC1S, S2_FC5, S2_FC6, S2_FC7, N1_TCP0, N1_TCP (forwarder
pilot: 0x0069EEB0 / 0x0069EEC0 ~CTCParamsBase / ~CTCParamsPhysicsBase), S2_FC9, S2_FC2, S2_FC2T, S2_FC3, S2_FC3S, S2_E2T / E2U / E2V
(62 RTTI virtual selves), S2_PMC, S2_STX, S2_FC4, S2_FC4S, S2_FC8, S2_FC8S, S2_MBC (last: 6940f91ec8). Headline 58,677 known functions.

- Census delta at 0892fbdc83 (210481bd40): the 20 kits' 53 EXPECTED_MOVES add up exactly to the tracker change (agree_pdb +52).
- Rules added (EXTRA_RULES): forwarder rows; forwarder placement (three witnesses); homeless destructor copies booked, never placed by
  guess; thin-row parent ported first in an object-unchanged kit; S2_SUBDEF-4 amendment (identical-copy kit may land alone when a row
  port blocks the home fix); 0x00995DF0 / 0x00993B10 scoping.
- Tools: N1_TOOLS1 / N1_TOOLS2 (respell_batch), fin.sh multi-target now "not above HEAD".
- Family (c): every stand-in pair is home-first in catalog order (N2 correction); NODUPLICATES homes get their S kit directly behind.
- Gate hole found by N1 (N1_DIS-1): step 5 ignores `NEQ_AMBIG`. Audit of all landed batches: only g12 had such lines, identical to HEAD,
  so no landing gained one. N1_TOOLS3 (in progress) counts NEQ_AMBIG, checks debt copies byte for byte, stops on a reached no-home copy
  (unreached helpers listed), and censuses all landed objects for a removed spelling (advisor rulings).
- N1_DIS (0x00993B50 unit) is held until N1_TOOLS3; ruled option A (0x00993B10 joins the unit, 0x00996ED0 respell rides), one build round.
- The container restarted at ~22:37 during S2_FC3; its four staged paths were restored and it re-landed cleanly.
- ROADMAP books the ~1,060 unlisted 5-byte jmp bodies as an unverified estimate (false positives found).
