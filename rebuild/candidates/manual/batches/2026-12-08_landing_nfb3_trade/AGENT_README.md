# trade (NFB3, acctB_b12a4) -- 0x0059D9AD is CTCInventoryTrade::ResetInventoryTradeItems; 0x00EE8390's manifest label

Two queue lines of B's (`acctB_b12a4`). No B row is held on them today; B's open 0x005A94BD (OpenInventory) and 0x005AC10E
(ConstructActualBuyInventoryPC) both call 0x0059D9AD (CALLERS.txt) and will bind the PDB spelling through 0x0059D9AD's self with no table line.
No B address is touched.

| address | old | new |
|---|---|---|
| 0059d9ad (self) | `?ResetTradeLists@CTCInventoryTrade@@QAEXXZ` | `?ResetInventoryTradeItems@CTCInventoryTrade@@QAEXXZ` |
| 005a3436, 005a3581, 005a4cdd, 005a5b31, 005a8c66, 0059e2c7, 0059f304 (callers; selves unchanged) | call `?ResetTradeLists@...` | call `?ResetInventoryTradeItems@...` |
| 0059d9ad (manifest label) | `ResetTradeLists` / CTCInventoryTrade | `ResetInventoryTradeItems` / CTCInventoryTrade (catalog `CTCInventoryTrade::ResetInventoryTradeItems`) |
| 00ee8390 (manifest label only; B's landed row) | `DoMission_OakValeRevisited` / `_global` | `OakVale` / `NScript::CCS_OakValeRevisitedScript` (the catalog already has `NScript::CCS_OakValeRevisitedScript::OakVale`) |

## Name evidence
- 0x0059D9AD: Ego_r.pdb 0x0060C1A9 `?ResetInventoryTradeItems@CTCInventoryTrade@@QAEXXZ` (egor_obj_functions: S_GPROC32 in
  release\tc_inventory_trade.obj, **21 bytes** = retail's 21) + FableWin.pdb 0x02314855 (called by FableWin OpenInventory 0x023111D3, B's
  evidence). `ResetTradeLists` is in **no** PDB set (FableWin, Ego_r, Ego_d pdb / carved): NF89's comment "Ego_r.pdb + FableWin.pdb
  ?ResetTradeLists" in the row was wrong (corrected in the row text). The landed 0x005ACEDA already binds the PDB spelling
  (`reloc_bindings` line 36628, witness 005aceda).
- 0x00EE8390: Ego_r.pdb 0x00F61460 + FableWin.pdb 0x03AD51D0 `?OakVale@CCS_OakValeRevisitedScript@NScript@@QAEXXZ` (checked).

## Port
- Every landed caller (census below) already models `this` with engine/CTCInventoryTrade.h; each row adds the header's **existing** opt-in
  `#define FABLE_RETAIL_TRADE_RESET_ORIGINAL_PASS29` (declares `ResetInventoryTradeItems()` in place of `ResetTradeLists()`; already used by
  0x005ACEDA) right before that include, and the call / definition is respelt. No other text changes (plus a 3-line NFB3 note and the
  respelt comment mentions). No header in rebuild/include includes CTCInventoryTrade.h, so the define is always ahead of it.
- Tests: 0x0059D9AD, 0x005A3436, 0x005A3581 tests carry their own models of the method: respelt (pass patterns unchanged). The other five
  tests do not name it (unchanged, not in tests/).
- Flags unchanged. No header change, no HEADERS/.

## Census (who emits the old spelling)
- Retail callers of 0x0059D9AD (CALLERS.txt): 10 sites in 10 functions: the 7 rows above + 0x005ACEDA (landed, already the PDB spelling) +
  B's 0x005A94BD / 0x005AC10E (UNMATCHED_ROWS, reserved acctB B12A; not touched).
- Text census of rebuild/src + rebuild/tests: the only sources naming either spelling are these 8 rows + 0x005ACEDA; tests: the 3 above +
  0x005ACEDA's. The function is a plain out-of-line member, so no other TU can reference it. No `#include "../src/compiled/..."` includer of
  any of the 8 sources. SYMS_Reset.txt: every HEAD object names `?ResetTradeLists@`, every new object `?ResetInventoryTradeItems@` (T in
  0x0059D9AD, U in the 7 callers); nothing else changes.

## Gates (evidence/)
- GRADE_head_* / GRADE_new_* (worktree tables) / GRADE_after_* (sandbox: this run's self, table delete and relabel): all 8 RELOCATION_MATCH PASS
  non-strict; strict as HEAD (0x005A5B31 / 0x005A8C66 HEADER_POLICY on a pre-existing local CThingPlayerCreature, the other 6 PASS).
  - Warnings after = HEAD exactly (pre-existing RELOC_NAME on 0x005A3436 `?BuyItem@CTCShop@@QAEXJ@Z -> 00774d20` and on 0x005A4CDD /
    0x005A5B31 `~_Rb_tree<CComponent*...> -> 004dd1c4`, both catalog labels), plus 0x0059D9AD's STANDIN_LEAF, which names the payload's
    old catalog label `CTCInventoryTrade::ResetTradeLists` (recheck.py reads it from auto-re-candidates.tsv) and goes away with the relabel:
    relabel_tab.py rewrites that line (dry run on copies) and standin_leaf.standin(new leaf, new label) returns None. The worktree-table grade's 7 RELOC_NAME
    lines for the new spelling (label `ResetTradeLists`) are gone in the after-state grade.
- GATES.txt: pk new = HEAD per row (same EQ / NEQ / NOADDR counts, no new NEQ, nothing gained); relsym 7 problems at HEAD and new alike (the
  anonymous-namespace subtitle strings of 0x005A4CDD / 0x005A5B31). PK_MAIN: main's tables give the same counts.
- PURITY genuine / genuine (8). PPCHECK 11 same / 0 DIFF. VTGATE2 / vtmi OK (16). orig/ = main's current files (16 / 16).
- TRACKER_trade.txt: exactly 1 move, 0x0059D9AD split_fixable -> agree_pdb. 0x00EE8390 stays agree_pdb (catalog OakVale already).
- land_check pre: stops at the claim (coordinator's). lcrest: **PASS** (no T3 line, lock or open claim; results; stale; HEAD graded + pk_head).

- Regrade after the 0x0059D9AD comment fix (GRADE_new_*, worktree tables): unchanged, 8 RELOCATION_MATCH PASS non-strict; strict as above.
- Census of main's rebuild/src + rebuild/tests (ResetTradeLists, ResetInventoryTradeItems, GetDef_006b9d90, CFactionDef): same file lists as the worktree.

## Tables
- TABLE_CHANGES.tsv: 1 delete -- `?ResetTradeLists@CTCInventoryTrade@@QAEXXZ 0059d9ad 005a3436`. No add.
  `?ResetInventoryTradeItems@CTCInventoryTrade@@QAEXXZ 0059d9ad 005aceda` stays (now equal to the self; harmless).
- SELF_SYMBOLS.tsv: 0059d9ad (self_symbols has no line for it today: an insert). relabel.tsv: 0059d9ad, 00ee8390. No descriptive line (two PDBs).

## Follow-up (not done here)
After this run no landed row uses engine/CTCInventoryTrade.h's default `void ResetTradeLists();` branch. Making the PDB name the header default
is a rename in a shared header: RULINGS_NEEDED R-NFB3-3.
