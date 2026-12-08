# Landing T1B4 (2026-12-08): two ports that free two held tier-1b rows, and those rows

Four records, in this order: p4379a0, b1, p0d72160, b2 (agent brief `pending/2026-12-06_alloc_factories/BRIEF_T1B4.md`; per-record agent
READMEs are AGENT_README.md; the agent's root files are here as AGENT_*).

| record | rows | change |
|---|---|---|
| this (p4379a0) | 0x004379A0 | made-up `?Run@T@@QAEXXZ` → `?OnEventUnsheatheWeapon@CPlayerGui@@QAEXXZ` (Ego_r 0x0044A680 + FableWin 0x01A80740); relabel CPlayerGui / OnEventUnsheatheWeapon; opt-ins engine/CPlayerGui.h FABLE_RETAIL_CPLAYERGUI_ONEVENTUNSHEATHEWEAPON_DECL and engine/NPlayerGui_CDrawTargetInfo.h FABLE_RETAIL_NPLAYERGUI_CDRAWTARGETINFO_UNSHEATHE_DECL (declarations only) |
| `_b1` | 0x0062B8E0 CWorld::EAControlledCreatureUnsheatheMeleeWeapon | new row, /GS (retail's cookie), RELOCATION_MATCH + test PASS strict; pick-any 0 NEQ |
| `_p0d72160` | 0x00D72160 (+ thin rows 0x00D728D0 ??_G, 0x00D728F0 ??1) | `??0CHTG_Audience` (made-up, style line) → `??0CHTG_Audience@CQ_HangingTreeGoodScript@NScript@@QAE@AAV12@PAVCScriptDataBase@@ABVCScriptThing@@@Z` (Ego_r + FableWin); opt-in engine/CQ_HangingTreeGoodScript.h FABLE_RETAIL_CQ_HANGINGTREEGOODSCRIPT_AUDIENCE_INCLASS; the two HEAD thin rows each emitted a ctor copy that differed from retail, now 0 |
| `_b2` | 0x00D720E0 CHTG_Audience::Alloc | new row, in-class form; pick-any 0 NEQ |

## Rulings (coordinator)
1. **HR-T1B4-1: engine/NPlayerGui_CDrawTargetInfo.h granted** (outside the agent's set; no agent holds it; a declaration-only opt-in). ppid over
   the 285 includers of the three changed headers: 0 differ (`ppid.txt`); hdrcheck2 `=same` for every existing macro.
2. **R-T1B4-1: accept Option S (R57-1).** The ctor stays strong and out of line in 0x00D72160 and the ??_G / ??1 rows are thin `#include`s of it;
   the three objects' ctor copies are byte-identical, which is the R57-1 / RN66-4 form already landed elsewhere.
3. **b3 held** (0x00D32630 JackOfBladesPhaseWatcher, 656 v 656 MATCH): its object emits 5 pick-any copies that differ from retail. Four are
   also emitted by the landed sibling 0x00D321C0, but `CCountedPointer<STB>::ReleaseData` (0x007E70E0, 53 v 53) is new, so condition 3 of the
   2026-11-24 rule fails, and condition 1 (object-level equality of the other four with a landed copy) is not yet shown. Kept at
   `pending/2026-12-08_t1b4_b3_held/`; queued.
4. **Descriptive names:** 0x00D72160's style line is deleted (the row now carries its PDB name).
5. **Derived slot lines:** p0d72160's 13 (CScriptThing virtuals) are none of them the target's own landed self; 3 CONFLICTs; all held
   (`_p0d72160/DERIVED_TABLE_CHANGES_held.tsv`).
6. Held without a match: 0x0062CBB0 and 0x0062D190 (one register each, two more spellings tried; AGENT_HELD.tsv).

## Table changes (for account B)
- p4379a0: added `?OnEventUnsheatheWeapon@CDrawTargetInfo@NPlayerGui@@QAEXXZ 00644526 004379a0`.
- p0d72160: `??_7CHTG_Audience@@6B@ 012d292c` respelt to `??_7CHTG_Audience@CQ_HangingTreeGoodScript@NScript@@6B@` (witness 00d72160).
- b1 / b2 (vland --land): `?OnEventUnsheatheWeapon@CPlayerGui@@QAEXXZ 004379a0 0062b8e0`, the PDB ctor spelling `00d72160 00d720e0`. The agents'
  identical TABLE_CHANGES adds were then refused as duplicates (no effect).

## Coordinator checks
- run_template (R="p4379a0 p0d72160", descriptive hook): pre 2 / 2 PASS; lander 1 + 3, 0 held; multi-target 21 → 21; tracker exactly the 3
  expected moves (0x004379A0 standin → agree_pdb, 0x00D72160 agree_descriptive → agree_pdb, 0x012D292C agree_std → agree_pdb; agree_pdb 34,173);
  pk 0 NEQ; witness PASS.
- batch_template (P=T1B4_, b1 b2): vland --land strict 1 / 1; objcheck9 0 bad; multi-target 21 → 21; tracker 0 further moves.
- None of the addresses is in UNMATCHED_ROWS.tsv.
