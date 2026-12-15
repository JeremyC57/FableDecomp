# PLAN3 kit K01: table truth, 32 never-recorded bindings and 1 re-witnessed line (table only)

Built by the coordinator from the census delta at b5290f8cb1, which ran with object truth after the tools02 tracker change.
`TABLE_CHANGES.tsv` adds the (symbol, target) pairs that landed objects bind but `rebuild/oracles/reloc_bindings.tsv` lacks. It also re-points
one line whose witness no longer binds it (0x0069F4F0 PerformAction: the witness moves from 0x0069EF80 to 0x0069F740, which binds it).
No source, header, test or catalog changes.

## How the lines were chosen
- The census's `fix4/_nev_changes.tsv` and `fix4/TABLE_CHANGES.tsv` give 39 candidate adds and 1 rewitness. Each was checked against the
  table at HEAD (c355879327):
  - a pair already in the table is dropped;
  - a symbol already bound at another target is held (none);
  - a spelling with an anonymous-namespace `?A0x` hash is held, because the census hash comes from the build path (GOTCHAS 501 / 756).
  Seven lines are held in `HELD.tsv`: two `?A0x` spellings, and five lines that would add a spelling to an already-split address without a status move (0x00431061, 0x0099EC30, 0x00A4EF90, 0x00C21E20). The shared gate refuses those; they go with the family kit for each address.
- Stale-witness check: none of the 19 witness rows, and none of their includes, catalog entries or oracle lines, changed between the
  census commit and HEAD. `inv.py`'s rule, plus the rows whose own source changed, gives 130 such rows, none of them a witness.

## Tracker (`EXPECTED_MOVES.tsv`, measured on HEAD's tables with and without the lines)
These are measurement corrections, not regressions (EXTRA_RULES 2026-12-15, never-recorded spellings):
- **0x00744830** goes agree_pdb -> split_pdb_multi. A landed object binds a second PDB spelling there. This is an identity question for the
  split_pdb_multi families.
- **0x009AD2E0** goes agree_pdb -> split_fixable. 0x009B0AC0 AddDefClass still binds the made-up `GetClassInfo` there; this is n05's T3 line,
  and now the tracker sees it.
- No other address gains a spelling.

## Gates
The shared kit gate (stub `land_check.sh`) checks:
- the table applies with no misses and no new multi-target symbol (45 before and after);
- the residual-binder census passes;
- the tracker moves equal `EXPECTED_MOVES.tsv`.
No row is compiled.

## Landing
Independent of the other kits.
