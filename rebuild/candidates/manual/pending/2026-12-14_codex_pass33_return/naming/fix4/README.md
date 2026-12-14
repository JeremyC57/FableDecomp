# fix4: full residual-binder census, measured on be6e914ffa (table-only)

The pass 33 naming groups deleted table lines after a census that compiled only the rows that also named the target address
(SUMMARY.md, "What the gates do not prove"). This kit compiles **every** landed row instead: all 58,584 catalog rows, 0 without an
object (full inventory in `../../../2026-12-14_full_census/`). It reads each row's graded-function relocations as
(symbol, retail target) pairs, with `reloc_identity.check` and the built bytes, as the lander does. Anonymous-namespace hashes are
compared without their digits.

Scope (coordinator, 2026-12-14):
- (a) `add` back every line deleted by a `delete` in the pass 33 naming kits that a landed row still binds. The kits searched were
  `naming/g*/`, `naming/fix*/` and `2026-12-14_naming_followon/g*/`, 523 delete lines in all.
- (b) `rewitness` table lines whose witness no longer binds them.
- Never-recorded spellings are listed, not added.

## TABLE_CHANGES.tsv (apply_table format), 38 lines
- **2 add** (scope a):
  - `?dtor@Str@@QAEXXZ` at 0x0099EAE0, deleted by g08; 0x00891490 still binds it.
  - `?g_EmptyCharString_0129AAF4@@3PADA` at 0x0129AAF4, deleted by g26; 0x004B64E0 and 0x00995AE0 still bind it.
  - Every other deleted line is either bound by no landed row, back already (fix1), or still in the table.
- **36 rewitness** (scope b): the witness row no longer binds the line, and another landed row does (DETAILS has all binders). Each
  new witness is a non-funclet row that grades MATCH or RELOCATION_MATCH with no HARD reloc note.
- apply_table `--dry` on a copy of be6e914ffa: `{'add': 2, 'rewitness': 36} misses 0`. **Multi-target 20 before, 20 after.**

## Expected tracker effect
- `EXPECTED_MOVES.tsv`: **0 status moves**.
- `SPELLING_MOVES.tsv`: 2 addresses gain a spelling inside an existing split. 0x0099EAE0 split_fixable goes 50 -> 51, and
  0x0129AAF4 split_fixable goes 14 -> 15.
- The lander regrades the witness rows. There is no FILES.tsv, so this is table-only.

## DETAILS.tsv (4,064 lines)
Categories: `add`, `rewitness`, and the following, which are listed but not changed:
- `unbound` (688): a table line whose witness was read and that no read row's function relocations bind. 518 of them are virtual
  members, probably vftable-slot lines whose witness does not relocate the vftable itself. 170 are plain functions and data:
  stale spellings left behind by respells. The coordinator decides what to do with them; nothing is deleted.
- `unbound_vtable_slot` (2,874): a virtual member whose witness relocates a vftable. The line was most likely recorded from a slot
  identity, which a relocation census does not read. This split is a heuristic.
- `witness_unread` (5): the witness is a DIFFER row (0x007E2A60 for 4 lines, 0x00BDC510 for 1). Not judged.
- `funclet_only_bound` (2) and `funclet_only_absent` (457): spellings that only EH funclet slices bind. The grader reads no pairs
  there, so they are never added and never used as witnesses.

## NEVER_RECORDED.tsv: not added (owner's call)
3,938 (symbol, target) pairs that landed non-funclet rows bind, and the table never had:
- 3,747 `never_in_table`: in no version of the table.
- 191 `removed_earlier`: removed by an earlier pass, between 2026-11-17 and 2026-12-12. The removing commit is in the `removed_in`
  column, and none is from 2026-12-14.

Each line names a witness and all binders. Predicted effect, if added on top of this kit:
- 629 lines hold a symbol the table already has at another target. These are cross-row RELOC_CONFLICTs: one spelling, two retail
  targets.
- The other 3,309 would move **2,193 addresses** (`NEVER_RECORDED_MOVES.tsv`), and 486 more change only their spelling count:

| from -> to | addresses |
|---|---:|
| agree_pdb -> split_fixable | 605 |
| new address -> agree_pdb | 598 |
| standin -> split_unknown | 364 |
| agree_std -> split_unknown | 161 |
| agree_descriptive -> split_unknown | 143 |
| agree_unverified -> split_unknown | 133 |
| agree_std -> standin | 88 |
| other | 101 |

Most of the effect is splits the tracker cannot see today: code that binds a second spelling the table never recorded.
