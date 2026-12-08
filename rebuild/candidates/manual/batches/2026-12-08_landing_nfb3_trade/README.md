# Landing NFB3 (2026-12-08): account B's queued name fixes acctB_b12a4 (trade) and acctB_b12b6 (getdef)

Two records, in this order. Agent brief: `pending/2026-12-06_alloc_factories/BRIEF_NFB3.md`; the agent's per-run READMEs are AGENT_README.md.

| record | rows | kind |
|---|---|---|
| this (trade) | 0x0059D9AD `?ResetTradeLists@CTCInventoryTrade@@QAEXXZ` → `?ResetInventoryTradeItems@CTCInventoryTrade@@QAEXXZ` (Ego_r 0x0060C1A9, 21 B as retail + FableWin 0x02314855), and its 7 landed callers 005a3436 / 005a3581 / 005a4cdd / 005a5b31 / 005a8c66 / 0059e2c7 / 0059f304 ported onto the existing opt-in FABLE_RETAIL_TRADE_RESET_ORIGINAL_PASS29 (engine/CTCInventoryTrade.h, as 0x005ACEDA). Relabels: 0x0059D9AD, and 0x00EE8390 (B's landed row; B asked) → NScript::CCS_OakValeRevisitedScript / OakVale. | 8 respells |
| `..._getdef` | 0x006B9D90's made-up `?GetDef_006b9d90@...` → `??$GetDef@VCFactionDef@@@CDefinitionManager@@QBE_NJPAV?$CDefPointer@$$CBVCFactionDef@@@@@Z` (FableWin 0x01F3D3A0, one PDB set: used as proven, noted); reuses FABLE_RETAIL_CDEFINITIONMANAGER_GETDEF_GLOBAL_BODY + FABLE_RETAIL_CDEFPOINTER_SETDYNAMICCAST_REREAD (as 0x006BD060). Binder 0x007713C0 re-landed calling it (its local model gains a CDefinitionManager base with `using CDefinitionManager::GetDef;`; its same-TU stand-in body is gone). B's 0x006B97E0 will need this spelling. | 2 respells |

## Rulings (coordinator)
1. **R-NFB3-1: accept.** 0x007713C0 grades strict HEADER_POLICY at HEAD and after; the respell adds one more SHARED_HEADER_AVAILABLE class
   (CDefinitionManager; 8 → 9) inside the same existing debt. The full shared-header port (H-NFB3-2) is queued.
2. **R-NFB3-2: accept by the RN68-1 practice.** T3 nf289's 0x007713C0 entry 60 is about binder 0x00771510 (untouched here). It was set aside
   for pre and land and restored byte-identically (`_getdef/coordinator/T3_aside.json`); the line stays open.
3. **R-NFB3-3: queued** (make `ResetInventoryTradeItems` the header's default declaration is a rename inside a shared header; B's 0x005A94BD /
   0x005AC10E drafts need the opt-in until then).
4. **R-NFB3-4: B's call.** Folding A's 0x00A15140 and B's 0x00A15890 into one Option S unit edits B's row; logged for B.
5. **Derived line (getdef):** one witness add re-binds the deleted pair under the target's new self (`_getdef/DERIVED_TABLE_CHANGES_applied.tsv`).
6. **FLAGS:** the agent ran two read-only git queries in the shared worktree and left `__pycache__` there; nothing committed from it.

## Table changes (for account B)
- deleted `?ResetTradeLists@CTCInventoryTrade@@QAEXXZ 0059d9ad 005a3436`
- deleted `??$GetDef@$$CBVCFactionDef@@@CGameDefinitionManager@@QBE_NJAAV?$CDefPointer@$$CBVCFactionDef@@@@@Z 006b9d90 007713c0`
- added `??$GetDef@VCFactionDef@@@CDefinitionManager@@QBE_NJPAV?$CDefPointer@$$CBVCFactionDef@@@@@Z 006b9d90 007713c0` (derived)

## Coordinator checks
- `session_kit/run_template.sh` (R="trade getdef", t3_restore hook): pre 2 / 2 PASS; lander 8 + 2 landed, 0 held, multi-target 21 → 21;
  tracker exactly the 2 expected moves (0x0059D9AD split_fixable → agree_pdb, 0x006B9D90 split_unknown → agree_pdb; agree_pdb 34,167);
  pk: 0 leaf-referenced NEQ, every NEQ debt line also NEQ in HEAD's object; witness PASS (`coordinator_run.log`).
- No address is in UNMATCHED_ROWS.tsv.

## Open (queued)
- H-NFB3-1 / D-NFB3-2 (CQ_FireHeartScript.h port for the 44-byte resize(n) copy), H-NFB3-2, R-NFB3-3, D-NFB3-3 / R-NFB3-4, and the name candidates
  in AGENT_NAME_FIXES.tsv (0x007719C0 GetDef<COpinionSourceDef> FableWin 0x01F3D2F0; 0x0056D0C0; 0x00771510).
