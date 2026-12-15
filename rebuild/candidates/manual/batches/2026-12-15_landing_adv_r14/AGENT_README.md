# Advisor work kit r14: the row 0x00A7A8D0 CNavQuadTree::Initialise (nav family N3, 2026-12-15)

RULINGS Q5 0x00A7A8D0, kit N3: the family row itself, on the vftable slots r11 / r12 put on their PDB members and the two owners r13 put in
the pick-any form. Staged and gated, nothing landed. Gated on origin/FullDecomp with the files of r07, r11, r12 and r13 applied (local base)
by `land_check.sh` (`logs/land_check.log`); the last line of a passing run is `ADV_R14_GATES_PASS`. One new row, no table change, no rename.

## Row
- **0x00A7A8D0** `?Initialise@CNavQuadTree@@QAEXABVCNavigationAreaInit@@@Z` (Ego_r.pdb + FableWin.pdb), 1,665 bytes, `/Gr`.
  - Text: the Codex pass 33 unit `pending/2026-12-14_codex_pass33_return/rows/00a7a8d0/00a7a8d0.cpp` and its test, read as text (no Codex
    script run), with a header comment.
  - One change to the Codex text: `FABLE_RETAIL_NAV_AREA_PAIR_GROW_INLINE` is not defined (row and test).
    - The leaf is the same without it: 537 capstone lines against retail, identical with and without (`logs/PROBE_GROW_INLINE.txt`).
    - With it, the unit emitted a 194-byte pick-any copy of `vector<pair<unsigned __int64, list<C2DLineF> > >::push_back` (the forced
      overflow expanded inside it). Retail's copy, the landed row 0x00A84FB0, is 59 bytes and calls `_M_insert_overflow` 0x00A84C20.
    - Without it the copy is 59 bytes and pk_all reads EQ. So no PK_DEBT line is needed.
    - Codex's COPY_CHECK read that copy NOADDR, because 0x00A84FB0 still had its old `_global::PushBack` spelling then; the g10 respell
      made it NEQ.
  - Uses the private BlockedNode access of `engine/CNavQuadTree.h` that kit r07 brings, so r14 lands after r07.
- New row: catalog / oracle / CompilerFlags through `tools/apply_new_rows.py NEW_ROWS.tsv` (manifest line present). The self_symbols line is
  added. The label goes in `ghidra_out/labels_advisor_work_r14_<day>.tsv`. The booking drops the UNMATCHED_NOW line.

## Gates (logs/land_check.log)
| Gate | Result |
|---|---|
| strict headers + strict leaf | 1 / 1 RELOCATION_MATCH, test PASS (`00a7a8d0_TEST PASS`) |
| pk_all | EQ 37, NOADDR 166, 0 NEQ |
| vtgate2 | GATE2 OK |
| real VC7.1 link | the row + the 244 landed objects that define any symbol it defines (`DEFINERS.txt`; `logs/DEFINER_CENSUS.tsv`, from a compile of the 499 landed rows naming CNavQuadTree, CNavigationLayer, CNavigationAreaInit, C2DLineF, CNavigationPosition or the node classes). The two links show the same 18 LNK2005 symbols, so 0 are new |
| tracker | 0 moves: 0x00A7A8D0 is already agree_pdb. It goes landed n -> y with the self leaf. No address gains a spelling |

## The link gate reads the full link logs (change to this kit's land_check.sh)
`lane_tools/c32x/work/lnk.py` prints only its first 20 LNK2005 lines. The gate compared those stdout lists. With more than 20 duplicate lines,
the two lists differ by truncation alone. The first r14 run stopped on one "new" symbol, `??1CNavNavigableLeafNode@@UAE@XZ`. The full
`link.log` files hold the same 18 symbols on both sides. That clash is HEAD's: owner 0x00A76A80 v the pick-any copies in 0x00A79930 /
0x00A79A30. A three-object link (0x00A80340 + 0x00A76A80 + 0x00A79930) shows it without this row.

Steps 7 and 7b now take the symbol sets from `lnk_with/link.log` / `lnk_head/link.log` (and `lnk_on` / `lnk_oh`). The full logs are kept as
`LINK_with_full.log` / `LINK_head_full.log`. This makes the gate stricter, not looser. The shared gate (A4.0) needs the same fix: a
FINDINGS line.

## Order
After r07 (CNavQuadTree.h BlockedNode access), r11 and r12 (the slot members the vftable binds) and r13 (the pick-any owners). No table change.

## Landing
KIT_DIR=rebuild/candidates/manual/pending/2026-12-15_advisor_work TAG=adv, kit r14.

## Kit r13 re-checked on the full logs
r13's owner link (7b) had 25 / 26 LNK2005 lines, so it was compared on truncated lists too. Re-run on the full `link.log` files
(`logs/R13_OWNER_LINK_FULL.txt`): 12 v 12 LNK2005 symbols, 0 gained. r13's verdict stands. r10 to r12 had at most 5 lines.
