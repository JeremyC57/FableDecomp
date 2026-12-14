# g01 (pilot): the held5 NAME_FIXES callers of 0x00700780 AttachOpinionSource, with the rows their units also rename

Five landed rows, replaced in place with Codex's respell units (`respell/006ca400`, `00784260`, `00890a20`, `00784690`, `00890a80`).

| Row | What changes (measured, HEAD object v new object; `RENAMES.tsv`) |
|---|---|
| 0x006CA400 CTCHero::SetTitle | callee 0x00700780: `AttachOpinionSource ... QAE_NPAVCThing` -> `QBE_NAAVCThing` (Ego_r + FableWin) |
| 0x00784260 CTCCreatureGroupBoastingCrowd::EnterCrowdState | self `QAEXJ` -> `AAEXW4EBoastingCrowdState@1@@Z` (Ego_r + FableWin); callees 0x00700780 (`AddOpinionSource` -> `AttachOpinionSource`), 0x007008C0 ClearOpinionSource (`PAVCThing` -> `AAVCThing`), 0x006C5920 (`RemoveDeed` -> `RemoveDeedStillSearchingForWitnesses`: `RemoveDeed` is 0x006C59E0, HEAD's RELOC_CONFLICT) |
| 0x00890A20 EntitySetAsOpinionSource | callee 0x00700780: the `_Retail` stand-in -> the PDB spelling |
| 0x00784690 OnHeroEnterBoastingArea | callee 0x00784260: `...W4EBoastingCrowdState@@@Z` (global enum) -> `@1@@Z` (the nested enum, both PDBs) |
| 0x00890A80 EntityUnsetAsOpinionSource | callee 0x007008C0: the `_Retail` stand-in -> `ClearOpinionSource ... AAVCThing` (Ego_r + FableWin) |

0x00784690 and 0x00890A80 are in the group because they bind addresses the first three rename (0x00784260 self, 0x007008C0).

## Names
Every new spelling is in Ego_r and FableWin (`RENAMES.tsv` column `new_pdb` = EF). No descriptive name, no relabel (catalog names already right).
`SELF_DIFFERS` on the two 0x007008C0 lines: that row's own leaf is still `PAVCThing` at HEAD (Codex's `respell/007008c0` moves it; it is
in a later group because it renames other addresses too).

## What does NOT close, and why (`CENSUS.tsv`)
- **0x00700780 stays split_fixable (4 spellings -> 3).** held5/NAME_FIXES.tsv listed three callers; the census found two more landed binders
  Codex has no unit for: 0x007846B0 OnHeroLeaveBoastingArea binds `AddOpinionSource(CThing*, const CCharString&, const COpinionSourceParams&)`
  and 0x007849C0 OnHeroAttackCrowdMember binds the `QAE_NPAVCThing` spelling. The two table lines are rewitnessed to them, not deleted.
- 0x00784260 moves split_unknown -> split_fixable: its self is now the PDB name; 0x00784920 (table witness), 0x00784BD0, 0x00784500,
  0x00784600 and the copy in 0x007846B0 still declare `EnterCrowdState(long)`. No Codex unit.
- 0x007008C0 stays split_fixable (3 -> 2): self and 0x00784BD0 still `PAVCThing`.
These are ordinary T1 binder respells (a local declaration each); not authored here.

## Gates (`GATES.tsv`)
- New grade, strict headers + strict leaf: 5 of 5 RELOCATION_MATCH, test PASS. HEAD baseline: 5 of 5 RELOCATION_MATCH PASS.
- objcmp HEAD v new: 5 of 5 SAME (only symbol names and compiler-local `$L` labels differ).
- pk_all --leaf (new object, group applied): 5 EQ, 38 NOADDR, 0 NEQ; HEAD objects 0 NEQ; gained holds 0. No vftable emitted. No includers.
- Tracker dry run: 1 status move (`EXPECTED_MOVES.tsv`), 2 spelling-count drops (`SPELLING_MOVES.tsv`), nothing worse, no new split.
- apply_table --dry: 2 rewitness, 3 delete, 1 add; misses 0; multi-target 20 -> 20.
- Real VC7.1 link, 5 new objects + 3 landed definers (0x00700780, 0x007008C0, 0x006C5920): rc 0, no LNK2005 / LNK1169 (HEAD link the same).

## To land
Copy the 10 files of `FILES.tsv` over the landed ones; `TABLE_CHANGES.tsv` through apply_table; append `SELF_SYMBOLS.tsv` (1 line);
`LABELS.tsv` (1 label). `RELABEL.tsv`, `DESCRIPTIVE.tsv`, `CATALOG.tsv` are empty (flags and pass patterns unchanged).

## Decision for the coordinator
Codex's unit text replaces the whole landed file, so the landed header commentary (retail address, callees, shape notes) is replaced by
Codex's shorter comments. Say if you want the old commentary merged back above Codex's text; the staged files are Codex's text verbatim.

Cost of the pilot: about 2 minutes of compile and gate time, 45 MB of scratch (removed after the hand-back, `stage/` kept).
