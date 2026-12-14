# Pass 33 rows kit g44: 0x00446EF0 CGamePlayerInterface::SetControlScheme landed, with the 0x00447D90 Reset owner port and 0x00447A40 respelt (2026-12-14)

Staged and gated; nothing landed. Base: HEAD ec8a1a620f. Gated by `land_check.sh` (g43's script; one change: an owner listed in `VT_ACCEPT.tsv`
takes the recorded-verdict path) on a clean worktree at that HEAD (log `logs/land_check.log`). No script from the Codex package was run.

## Why
Pass 33 RECONCILE held 0x00446EF0 on two counts:
- LNK2005 on `?Reset@?$CCountedPointer@$$CBVCInputTypeBase@@@@QAEXPBVCInputTypeBase@@@Z` (strong owner 0x00447D90).
- A tracker split at 0x00447A40. The row calls the PDB constructor `??0CInputTypeMouseButtonEvent@@QAE@W4EMouseButtonControl@@ABVC2DVector@@@Z`
  (FableWin 0x01A98580). The landed self is the stand-in free function `?OnEngineSurveyLMBHeld@@YI...` (catalog
  CEditControlCentre::OnEngineSurveyLMBHeld, a propagated label).
The Codex respell unit for 0x00447A40 had failed earlier with "9 gained non-EQ copies". Re-measured at this HEAD, its object has 1 EQ
and 4 NOADDR copies and no NEQ, and its bytes are SAME.

## What this kit does
- 0x00446EF0 (new row, `/Gr`): the Codex source and test, unchanged. Oracle extent 1174 B: the retail 1184 ends with 10 bytes of 0xCC padding.
- 0x00447D90 (owner port, R-LNK2005-HEADER): the strong explicit specialization is replaced by an explicit instantiation of
  engine/CCountedPointer.h's in-class body, under the row's class configuration (`FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA`,
  `..._DELETEDATA_DECL_ONLY`). VC7.1 emits it as a selection-2 COMDAT, 103 B, `e34dd84e24c8`: the same bytes as HEAD's strong copy and the
  row's. Without RELEASEDATA the object's ReleaseData copy (0x00447760) was NEQ (measured), so the opt-in is required. Test unchanged.
- 0x00447A40 (in place): the Codex respell text on engine/CInputTypeMouseButtonEvent.h with a full comment header, plus Codex's test.
  - Bookkeeping: `SELF_REPLACE.tsv` (self_symbols line), CATALOG_EDITS (Module; PassPattern `OK_0x00447a40` -> `00447a40_TEST PASS`),
    ORACLE_EDITS, MANIFEST_RELABEL, labels.
  - Table: replace `?g_OnEngineSurveyLMBHeld_vtbl@@3HA -> ??_7CInputTypeMouseButtonEvent@@6B@` at 0x012318C8. Residual-binder census 0;
    only the kit's own files spelt the stand-in.
  - vtgate2 reports RETAIL_LONGER on ??_7CInputTypeMouseButtonEvent: all 8 slots compare OK, but the gate cannot prove the dword after slot
    8 is not a slot. That dword is the start of the UTF-16 string "Assigned to Xbox pad..." (0x012318E8: 41 00 73 00 73 00 ...), so the
    retail table has 8 slots. The verdict is recorded in `VT_ACCEPT.tsv` / `logs/vt_00447a40.expected`.
- Tables: 13 reloc_bindings adds (witness 0x00446EF0: 8 CInputType* vftables, the Reset / ctor / push_back / GetDef / __copy pairs) and the
  replace above; self_symbols add (row) and replace (0x00447A40).

## Gates (`land_check.sh`; `logs/`)
| Gate | Result |
|---|---|
| Grade + test, strict headers + strict leaf | 3 / 3 MATCH / RELOCATION_MATCH, test PASS (row + 2 owners) |
| Byte purity | no `__asm` / `naked` / `_emit` |
| pk_all `--leaf` | EQ 30, NOADDR 85, NEQ 0 gained |
| vtgate2 | row: 9 vftables GATE2 OK; 0x00447A40: as recorded in VT_ACCEPT.tsv |
| Residual binders (3b) | 0 |
| Real VC7.1 link, row | 1 row object + 26 landed definers v the definers alone: 0 v 0 lines, 0 new LNK2005 |
| Real VC7.1 link, owners | 2 new owner objects + 10 definers v HEAD's objects + the same: 0 v 0, 0 gained |
| Tracker | 10 moves == `EXPECTED_MOVES.tsv`, all toward agreement: 0x00447A40 agree_unverified -> agree_pdb, 0x012318C8 standin -> agree_pdb, 8 CInputType* vftables - -> agree_pdb |
| Booking | UNMATCHED_ROWS -1, UNMATCHED_NOW -1, RESERVED marked 1 |

Last line of a passing run: `P33_G44_GATES_PASS`.
