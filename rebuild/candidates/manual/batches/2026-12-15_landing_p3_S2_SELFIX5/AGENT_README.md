# Plan 3 kit S2_SELFIX5: the GetSubDef<CCarriedReadableDef> home emits its template instance pick-any, as its one caller does

Staged and gated; nothing landed. Work item 1 of the N2 round 8 brief: the selection fix for the held home 0x005DA3C0 (S2_SELFIX2-5), whose only
pick-any caller copy S2_K002 (landed a5864f8e8f) made IDENTICAL.
- 1 landed row changes, source only: 0x005DA3C0 CDefClassBase::GetSubDef<CCarriedReadableDef>.
- Self, bytes and relocations are unchanged (LEAFEQ 1 / 1). The test is untouched.
- No shared header, table, catalog or tracker change (0 moves). The row is not in `excl9.txt`.

## The change
- The home's out-of-line `template <>` explicit specialization (NODUPLICATES) becomes `template <> inline`, with r16's address-taking helper
  (anonymous namespace, `Fidelity: scaffolding, not retail`, never called). The object then emits it pick-any.
- The text is the same as the landed S2_SELFIX2-4 homes (`sub/selfix.py`); the body is token for token.

## Copy census (`logs/CALLER_COPIES.tsv`, `logs/DEFINERS_CENSUS.tsv`; the S2_SELFIX-5 rule)
- **Definers:** the only other object that defines the symbol is CTCInventoryItem::IsBook 0x005D9970, pick-any, comdat_cmp IDENTICAL to the
  new home object (bytes and the 4 relocation names; both 182 B, hash f23d68b7fe05), compiled on the tip after S2_K002.
- **Completeness, two methods:** N1's full-link object census (every landed object) lists exactly two definers, 0x005D9970 pick-any and
  0x005DA3C0 NODUPLICATES; and the 15 other rows whose source names CCarriedReadableDef were compiled at the tip, none defining the symbol.
- No strong copy. tools02g's 6b checks the same thing from the kit.

## Gates (`logs/land_check.log`, FABLE_ROOT on the agent worktree in its first line)
- regrade 1 / 1 RELOCATION_MATCH with test PASS (strict headers + strict leaf);
- LEAFEQ 1 / 1 (182 bytes, 4 relocations);
- 6b: 0 clashes, 1 selection change (tools02g), every landed copy IDENTICAL;
- owner link 7b (home + 2 definers): LNK2005 lines 3 -> 0, 0 symbols gained;
- tracker 0 moves.
- Gated on origin/FullDecomp f63f684ce8 (`logs/GATED_AT.txt`). The run ends with `KIT_S2_SELFIX5_GATES_PASS`.

## Landing
Lands after S2_K002 (landed).

    KIT_DIR=rebuild/candidates/manual/pending/2026-12-15_plan3 TAG=adv \
      bash tools/decomp_pipeline/linux_lane/lane_tools/coordinator/c32/land_followon.sh S2_SELFIX5 \
      "fix: the GetSubDef<CCarriedReadableDef> home emits its template instance pick-any as its one caller does, now that S2_K002 made that copy equal (PLAN3 kit S2_SELFIX5)" \
      "PLAN3 N2 S2_SELFIX5: 1 home NODUPLICATES -> pick-any (LEAFEQ 1 / 1), 0 pick-any DIFFERENT caller copies, 0 moves."
