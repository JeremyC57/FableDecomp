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
