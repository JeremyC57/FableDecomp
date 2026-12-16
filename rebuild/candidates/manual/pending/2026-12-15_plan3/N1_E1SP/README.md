# Plan 3 kit N1_E1SP: ~CAIScratchpadDef and its deleting destructor become Option S thin rows of the CAIScratchpadDef constructor unit

Staged and gated; nothing is landed. PLAN3 E1, N1 round 11, item 3 E (coordinator ruling E: one PDB plus RTTI; copy census first). Gated on
origin tip 4a2e1c5317 (after N4_TOOLS2; `logs/GATED_AT.txt`, `logs/land_check.log`). The last line is `KIT_N1_E1SP_GATES_PASS`.
Item 3 C was planned for this kit. It is left out and moves to the engine parent-first kit pair: see FINDINGS N1_E1SP-2 below.

**Tracker moves: 2** (EXPECTED_MOVES.tsv == tracker):
| address | from | to |
|---|---|---|
| 0x007ACAA0 | rtti_identified | agree_pdb |
| 0x007ACAC0 | split_unknown | agree_pdb |

| tracker moves | count |
|---|---:|
| per kit (N1_E1SP) | 2 |

**Result: 2 picked, 2 passed, 0 failed, 0 unopened.** The probes for item 3 A and C were also run in this round (FINDINGS below).

## Rows (2 owners, landed rows rewritten in place; parent 0x007ABB30 unchanged)
| address | was (old self) | now | evidence |
|---|---|---|---|
| 0x007ACAC0 | `??1CDefPointeeBase_Derived_007acac0@@UAE@XZ` (a placeholder class named by address) | `??1CAIScratchpadDef@@UAE@XZ` | **One PDB public:** FableWin Debug tc_ai_scratchpad.obj proc 53 `??1CAIScratchpadDef@@UAE@XZ` (Ego_r inlines it into its 76 B ??_G). Both PDBs' type records list `~CAIScratchpadDef` as `public virtual compiler-generated`. Retail RTTI: its only caller is 0x007ACAA0, slot 0 of CAIScratchpadDef's vftable 0x0126D014. Body: four CCharString members (+0x90, +0x8C, +0x6C, +0x64), then the inline CDefPointeeBase dtor (vftable 0x01230BA0) and a tail jump to 0x009FC550. |
| 0x007ACAA0 | `?CAIScratchpadDef_scalar_deleting_destructor@@YIPAXPAVCAIScratchpadDef@@HI@Z` | `??_GCAIScratchpadDef@@UAEPAXI@Z` | RTTI slot 0 of 0x0126D014; scalar body, so `??_G` (NF424); Ego_r and FableWin `??_GCAIScratchpadDef@@UAEPAXI@Z`. Both list the deleting destructor in tc_ai_scratchpad.obj with 0x007ABB30's `??0CAIScratchpadDef@@AAE@XZ`. |

- **The unit.** The destructor is compiler-generated, so VC7.1 emits it as a pick-any COMDAT in the unit that stores the vftable.
  - The landed constructor 0x007ABB30 already emits `??1CAIScratchpadDef` EQ at 0x007ACAC0 (55 B, reached from the ??_G leaf) and
    `??_GCAIScratchpadDef` EQ at 0x007ACAA0 (pk_all, `--reach-vtables`).
  - Both rows become Option S thin rows of it (sources replaced in place, `#include` in exact case, no code of their own).
- **LEAFEQ.** 0x007ACAA0: 30 B, map `?CAIScratchpadDef_dtor@@YIXPAVCAIScratchpadDef@@@Z` -> `??1CAIScratchpadDef@@UAE@XZ` (both 0x007ACAC0).
  0x007ACAC0: 55 B, identical relocation names (4 x `??1CCharString`, `??_7CDefPointeeBase`, `??1CResource`).
- **Copy census on the placeholder class.** Only 0x007ACAC0's own source defines or references `CDefPointeeBase_Derived_007acac0`
  (tree grep and the orphan cache). Its only table binder was 0x007ACAA0 (`?CAIScratchpadDef_dtor` line, deleted here).
- **Catalog:** 0x007ACAC0 Module `CDefPointeeBase_Derived_007acac0` -> `CAIScratchpadDef`; oracle names and manifest labels for both rows.
- **Tests:** unchanged (self-contained), both PASS.
- **Includers:** none of the 3 files (the two rows and the parent) is included anywhere (case-insensitive grep); include_gate 0 lines.

## Tables
- reloc_bindings: 1 delete (`?CAIScratchpadDef_dtor@@YIXPAVCAIScratchpadDef@@@Z 007acac0`, bound only by 0x007ACAA0), 1 add
  (`??_GCAIScratchpadDef@@UAEPAXI@Z 007acaa0`, witness 0x007ABB30). Multi-target: 44 -> 44.
- self_symbols: 2 lines replaced. **Step 3c: 1,027 -> 1,027.** 3d: 3 symbols lose their last address, 0 objects.
- No descriptive line: the name is a one-PDB name (CLAUDE.md 2026-11-30), noted in the source.

## Gates (`logs/land_check.log`)
- 1e: 0 gained warnings. 3: 2 lines, misses 0. 3b: residual binders 0.
- 4: 2 / 2 RELOCATION_MATCH with PASS.
- 5: pk_all EQ 16, NOADDR 6, NEQ 0; 5 no-home copies listed (unreached: `??1CDefClassBase`, `??1CDefPointeeBase`, `??1CSubDefClassBase`).
- 6: vtgate2 2 / 2 OK.
- 6b: 0 clashes; 2 HEAD debt (the parent unit's existing pick-any `??0CSubDefClassBase@@QAE@XZ` against its strong home 0x0044C0C0).
- 7d: LEAFEQ PASS 2 / 2. 7b: **LNK2005 0, LNK1169 0**; gained 0.
- 8: moves 2 == 2.
- **N1_TOOLS3:** NEQ 0, debt changed 0, 0 stopping; 3d 0 uncleared.
- **Rows at or above 0x00840000:** 0 / 2.
- **T3 added (1):** n1_e1sp `0x00855D90 0x00855DB0 0x008BDFA0 0x008C3B50 0x008CED70 0x00953980 0x0096C760` "thin-row parent identity:
  class port" (FINDINGS N1_E1SP-1). It is the measured follow-up of the N1_E1A line 3191 on the same 7 addresses, so 3191 can be struck in
  favour of it.
- **T3 fixed:** line 3192 (N1_E1A "thin-row callee self first: stand-in self") loses 0x007ACAA0. After N1_E1M it keeps 0x00456CFF and
  0x00456D43 (STLport step) and 0x00A87120 (held on nf293).

## FINDINGS (`FINDINGS.tsv`)
- **N1_E1SP-1, item 3 A, action family: the probe fails.** Both PDBs' type records mark the derived destructors and ~CCombatActionBase
  compiler-generated.
  - Moving 0x00855B90's local BlockBase model onto engine/CCombatActionBase.h binds `??1CCombatActionBase` correctly (??_G bytes EQ).
  - But vtgate2 goes from 2 BAD to 36 BAD (`logs/probes/vt_head_855b90.txt`, `vt_new_855b90.txt`), and the unit gains a homeless
    `??1CCreatureAction_BlockBase`.
  - Result: one T3 line, as ruled.
- **N1_E1SP-2, item 3 C: the parent edit works but cannot share a kit with its thin rows.**
  - The probe (and the first N1_CE gate) passes regrade 4 / 4 for 0x00BC7B00 / 0x00BC7B20 on the edited 0x00BC6B50.
  - Gate 6b then stops on the parent's existing pick-any `??4CPixelShader@@QAEXABV0@@Z` (strong home 0x00987E50). It is HEAD debt only
    while the parent is not a kit row (EXTRA_RULES N1_TCP-2).
  - C therefore joins the engine family as a parent-first kit, followed by the thin-row kit.

## Landing block
Queue subject: `land: ~CAIScratchpadDef and its deleting destructor become Option S thin rows of the CAIScratchpadDef constructor unit, retiring the placeholder CDefPointeeBase_Derived_007acac0 (PLAN3 kit N1_E1SP)`

Body:
> 0x007ACAC0 takes ??1CAIScratchpadDef@@UAE@XZ (FableWin proc 53, one PDB; both type records mark it compiler-generated) and 0x007ACAA0 takes
> ??_GCAIScratchpadDef@@UAEPAXI@Z (RTTI slot 0; Ego_r + FableWin). Both are thin rows of the unchanged constructor unit 0x007ABB30, which
> emits both EQ. The stand-in line CAIScratchpadDef_dtor is deleted. Tracker: 0x007ACAA0 rtti_identified -> agree_pdb, 0x007ACAC0
> split_unknown -> agree_pdb. One T3 line books the E1 action family as a class port.
