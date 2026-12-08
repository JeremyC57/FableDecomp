# Agent NFB3 (2026-12-08): B's queued name fixes acctB_b12b6 / acctB_b12a4 (FABLE_ROOT wt_T1B2 at 5cc83c9a5f, read-only)

## Count: 2 hand-backs = 10 rows (getdef: 1 self respell + 1 caller port; trade: 1 self respell + 7 caller ports, + 2 manifest relabels
## (0x0059D9AD, 0x00EE8390)); 0 rows held; debt item 3: 3b tried (2 attempts, NEQ unchanged, recorded D-NFB3-2), 3a not started (D-NFB3-3)

| run | rows | B row served | table lines | moves |
|---|---|---|---|---|
| getdef | 006b9d90 (self -> FableWin `??$GetDef@VCFactionDef@@@CDefinitionManager@@QBE_NJPAV?$CDefPointer@$$CBVCFactionDef@@@@@Z`), 007713c0 (call respelt) | 0x006B97E0 draft (CFactionManager ctor; not landed): its GetDef<CFactionDef> calls bind through the new self | 1 delete | 006b9d90 split_unknown -> agree_pdb |
| trade | 0059d9ad (self -> `?ResetInventoryTradeItems@CTCInventoryTrade@@QAEXXZ`), 005a3436, 005a3581, 005a4cdd, 005a5b31, 005a8c66, 0059e2c7, 0059f304 (calls respelt); relabel 0059d9ad + 00ee8390 (OakVale) | 0x005A94BD / 0x005AC10E drafts (call 0x0059D9AD) | 1 delete | 0059d9ad split_fixable -> agree_pdb |

## Landing order
getdef and trade are independent (no shared file, header or table line); either order.
1. **trade** first: land_check rest PASS; no ruling needed (R-NFB3-3 is a follow-up only).
2. **getdef**: needs R-NFB3-1 (0x007713C0 keeps its pre-existing local-model header debt, +1 local class CDefinitionManager) and R-NFB3-2
   (land_check holds 0x007713C0 on T3 nf289 entry 60, which is binder 0x00771510's stand-in port, not this run's; no T3_PULL).
   0x006B9D90 alone cannot land without 0x007713C0: its self flip would leave 0x007713C0's table line naming a second spelling.

## reloc_bindings lines deleted or respelt (for account B)
- getdef: 1 delete -- `??$GetDef@$$CBVCFactionDef@@@CGameDefinitionManager@@QBE_NJAAV?$CDefPointer@$$CBVCFactionDef@@@@@Z 006b9d90 007713c0`. No add.
- trade: 1 delete -- `?ResetTradeLists@CTCInventoryTrade@@QAEXXZ 0059d9ad 005a3436`. No add (`?ResetInventoryTradeItems@... 0059d9ad 005aceda` stays).

## Header opt-ins
None added, no header changed (no HEADERS/, no ppid needed). Reused: engine/CDefinitionManager.h GETDEF_GLOBAL_BODY + CDEFPOINTER_SETDYNAMICCAST_REREAD
(0x006B9D90, as 0x006BD060), engine/CTCInventoryTrade.h FABLE_RETAIL_TRADE_RESET_ORIGINAL_PASS29 (the 7 trade rows, as 0x005ACEDA).

## Learned
- The queue lines understate the census: 0x0059D9AD had 7 landed callers (only 0x005A3436 had a table line; the other six resolve the old
  name through the self), and 0x006B9D90's old self was itself a made-up `?GetDef_006b9d90@...` stand-in. Always census callers by retail
  call sites (callers.py) + source text, not by reloc_bindings witnesses.
- A same-TU stand-in body of a callee must go when the call is respelt to the real link name: with the real spelling it becomes a second
  pick-any COMDAT of the owner row (0x007713C0's fake GetDef body; pk NEQ 2 -> 1).
- `using Base::GetDef;` lets a local derived model keep its own GetDef overload while the base member template carries the PDB class name.
- One row's observation, not a VC7.1 rule: in 0x00D3A050, optimize("y",off)/("s",on) placed around the row-local vector<STB> specialization or at
  the TU tail left its resize(n) copy at the same 44 bytes, NEQ (D-NFB3-2).
- trkrun2.sh takes `<label> <run>...`: `trkrun2.sh getdef` alone applies nothing (0 moves); use `trkrun2.sh getdef getdef`.
- Tracker before (`x/trk_before/rec.json`) reused across runs; the worktree carries T1B3's 30 uncommitted manifest lines on both sides.

## Name notes
- 0x006B9D90: one PDB set (FableWin 0x01F3D3A0); Ego_r / Ego_d lack it; form matches Ego_r's GetDef<T> instances. No descriptive line.
- 0x007713C0: its row comment's "PDB ?SetupFromDef@CTCOpinionSource@@AAE_NJ@Z" was wrong (both PDB sets: QAE); corrected in the row text only.
- 0x0059D9AD: `ResetTradeLists` is in no PDB set; NF89's row comment claiming Ego_r + FableWin was wrong (corrected).
- NAME_FIXES.tsv: 0x007719C0 GetDef<COpinionSourceDef> (FableWin 0x01F3D2F0), 0x0056D0C0 GetDef<CCameraModeDef> candidate (FableWin 0x0220B7B0),
  0x00771510 PopCurrentSourceDef (Ego_r 0x005A5F40 + FableWin 0x01F3B2D0; T3 nf289 entry 60).
