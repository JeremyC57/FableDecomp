# Pass 33 rows kit g43: 0x00605CE0 CTCInventoryMap::UpdateVisitedRegions landed, with 0x006178F0 respelt to its PDB name and the list copies fixed (2026-12-14)

Staged and gated; nothing landed. Base: HEAD b13444109d. Gated by `land_check.sh` (g41's script plus step 3a, `SELF_REPLACE.tsv`: an
in-place respell replaces the address's self_symbols line, and the HEAD line must carry the old symbol) on a clean worktree at that HEAD
(log `logs/land_check.log`). No script from the Codex package was run; its files were read as evidence only.

## Why
Pass 33 RECONCILE held 0x00605CE0 on two counts:
- pk_all NEQ at its three pick-any copies of list<const CMessageEvent*> members, which it reaches through CMessageEventManager::FindAllMessages:
  `_M_create_node` (0x00493A40), `insert` (0x00493C7D) and `push_back` (0x00493D16). The row's copies are /O2 (28 / 53 / 45 B); retail's
  are /Os (26 / 37 / 26 B).
- Tracker at 0x006178F0. The row calls FindAllMessages by its PDB spelling
  `??$FindAllMessages@V?$CFilter_Bind2@VCMessageEventFilter_IsOfType@@VCMessageEventFilter_OccuredBetween@@@@@CMessageEventManager@@QBE?BJ...`
  (Ego_r 0x00667A50 / FableWin 0x020BEBC0). The landed self is the stand-in `...QAEJ...AAUCMessagePtrList@@@Z` over row-local models.
  The Codex respell unit for it (g09) failed on the same three NEQ copies.

## What this kit does
- New add-only header `stlport/fable_message_event_list_size.h`: the three member specialisations under `#pragma optimize("s", on)` ...
  `optimize("", on)`. This is size-pragma scaffolding for pick-any copies (EXTRA_RULES 2026-11-20), and the header comment states the rule's
  three conditions:
  - Only these three COMDATs change. Measured on 0x00605CE0's object with and without the header by section hashes; every other section
    and the row's own bytes are unchanged.
  - The owner rows 0x00493A40 / 0x00493C7D / 0x00493D16 compile the same statements after `optimize("s", on)`.
  - The block ends with the reset. Neither including row sets an optimize pragma.
  The header lives apart from fable_containers.h, so no landed includer changes.
- 0x00605CE0 (new row, base flags): the Codex source plus the include. Oracle extent 1226 B: retail's 1232 includes 6 bytes of 0xCC
  padding before 0x006061B0. Test: Codex's.
- 0x006178F0 (in place, OWNERS): the Codex g09 text (explicit instantiation of engine/CMessageEventManager.h's template body) plus the
  include. Its `// Leaf:` and self_symbols line are respelt to the PDB symbol (`SELF_REPLACE.tsv`); test: Codex's. All 7 of its pick-any
  copies are EQ (the three list members included).
- Tables: 1 reloc_bindings add (row 0x00605CE0 -> the PDB spelling at 0x006178F0), self_symbols add (row) + replace (0x006178F0), catalog /
  oracle via NEW_ROWS.tsv, labels file.

Left open (naming lane): 0x006178F0 keeps three stand-in binders, `?FindAllMessages@CMessageEventManager@@QAEJ...` witnessed by 0x005FC0C0
and 0x0089AC80, and `?FindAllMessages@CMessageEventManager_Retail@@...` witnessed by 0x008A9AE0. That is why the address moves to
split_fixable rather than agree_pdb. Codex has compatibility units for those three in `respell/{005fc0c0,0089ac80,008a9ae0}/`.

## Gates (`land_check.sh`; `logs/`)
| Gate | Result |
|---|---|
| Grade + test, strict headers + strict leaf | 2 / 2 RELOCATION_MATCH, test PASS (row + respelt owner) |
| Byte purity | no `__asm` / `naked` / `_emit` |
| pk_all `--leaf` | EQ 27, NOADDR 68, NEQ 0 gained |
| vtgate2 | no vftable |
| Real VC7.1 link, row | 1 row object + 19 landed definers v the definers alone: 2 v 2 lines, 0 new LNK2005 |
| Real VC7.1 link, owner | the new 0x006178F0 object + 7 definers v HEAD's object + the same: 0 v 0, 0 gained |
| Tracker | 1 move == `EXPECTED_MOVES.tsv`: 0x006178F0 split_unknown -> split_fixable. Still 4 spellings, none gained; the self is now the PDB spelling, so the tracker's target is known. |
| Table | 1 add, 0 misses |
| Booking | UNMATCHED_ROWS -1, UNMATCHED_NOW -1, RESERVED marked 1 |

Last line of a passing run: `P33_G43_GATES_PASS`.
