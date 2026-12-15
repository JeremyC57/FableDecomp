# Plan 3 kit S2_SELFIX4: two held GetSubDef homes emit their template instance pick-any, as their callers do

Staged and gated; nothing landed. Work item 4 of the N2 round 7 brief: the selection fix for the held homes (S2_SELFIX2-5) whose pick-any caller copies
S2_SIZE2 (landed 77b410130d) made IDENTICAL.
- 2 landed rows change, sources only:
  - 0x006C7720 GetSubDef<CEnemyDef>;
  - 0x007550F0 GetSubDef<CLookDef>.
- Selves, bytes and relocations are unchanged (LEAFEQ 2 / 2). Tests are untouched.
- 0x005B1EFC (CTattooDef) and 0x007BE7EA (Shot def) were in the first draft, but tools02g's 6b stops them: a landed object defines each
  symbol strongly (7 and 1 strong DIFFERENT copies). They wait for those caller ports (FINDINGS -3; the first run's CLASH lines are in
  `logs/STRONGDEF_first_run.txt`, and the census of all four homes is in `logs/CALLER_COPIES_ALL4.tsv`).
- No shared header, table, catalog or tracker change (0 moves). No row is in `excl9.txt`.
- Gated on origin/FullDecomp (`logs/GATED_AT.txt`). The run ends with `KIT_S2_SELFIX4_GATES_PASS`.

## The change
- Each home's out-of-line `template <>` explicit specialization (NODUPLICATES) becomes `template <> inline`, with r16's address-taking helper (anonymous namespace, `Fidelity: scaffolding, not retail`, never called). The object then emits it pick-any.
- The text is the same as the landed S2_SELFIX2 homes. Bodies are token for token, and the size-mode homes keep their optimize pragmas.

## Copy census (`logs/CALLER_COPIES.tsv`, the S2_SELFIX-5 rule)
- **Scope:** every census binder of the four selves, compiled at HEAD (after S2_SIZE2) and compared with comdat_cmp against the new home object.
- **Result:** 4 IDENTICAL (2/2), 0 DIFFERENT.
- **Completeness:** 13 further CLookDef rows that name the class were compiled; none defines a copy.
- tools02g's 6b checks the same thing from the kit.

## Gates (`logs/land_check.log`)
- regrade 2 / 2 RELOCATION_MATCH with test PASS (strict headers + strict leaf);
- LEAFEQ 2 / 2;
- 6b: 0 clashes, 2 selection changes (tools02g), and every landed copy IDENTICAL;
- owner link 7b (2 homes + 4 binders): LNK2005 lines 7 -> 0, 0 symbols gained;
- tracker 0 moves.
- Gated on 7ac7017d69 (tools02h applied).

## Landing
Lands after S2_SIZE2 (landed).

    KIT_DIR=rebuild/candidates/manual/pending/2026-12-15_plan3 TAG=adv \
      bash tools/decomp_pipeline/linux_lane/lane_tools/coordinator/c32/land_followon.sh S2_SELFIX4 \
      "fix: two GetSubDef homes emit their template instance pick-any as their callers do, now that S2_SIZE2 made every pick-any copy equal (PLAN3 kit S2_SELFIX4)" \
      "PLAN3 N2 S2_SELFIX4: 2 homes NODUPLICATES -> pick-any (LEAFEQ 2 / 2), LNK2005 7 -> 0, 0 pick-any DIFFERENT caller copies, 0 moves."
