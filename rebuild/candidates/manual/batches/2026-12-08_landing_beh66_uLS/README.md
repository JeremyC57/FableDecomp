# Landing BEH66 (2026-12-08): the last tier-1 row, 0x00EE9450, with its R57-2 precondition, and three BEH naming runs

Five runs land (6 rows), with 3 tracker moves. **Tier 1 is finished: 0 rows left** (1 at the start of BEH66).

| record | rows | kind |
|---|---|---|
| this (uLS) | 0x00CDD2F0 `??0CLevelScriptNoMasterBase@@QAE@AAVCGameScriptInterfaceBase@@@Z` (FableWin), self unchanged. The strong definition becomes the pick-any copy of the header's in-class ctor: a new add-only opt-in `FABLE_RETAIL_CLEVELSCRIPTNOMASTERBASE_CTOR_INLINE` in engine/CLevelScriptNoMasterBase.h, plus the NF542 `inline_depth(0)` helper. R57-2's evidence: FableWin's register_scripts.obj marks this ctor `marked inline` in its S_FRAMEPROC, while register_scripts.cpp's own functions are not marked (the control), and FableWin emits it right after its first user (`evidence/`) | port |
| `..._nDC` | New 0x00EE9450 `?Alloc@CGlobal_DebugCycleThroughSpeechScript@NScript@@SIPAVCScriptBase@@PAVCScriptDataBase@@AAVCGameScriptInterfaceBase@@@Z` (Ego_r + FableWin), BEH57's draft on a new add-only opt-in `FABLE_RETAIL_CGLOBAL_DEBUGCYCLETHROUGHSPEECHSCRIPT_ALLOC` | new |
| `..._uJB` | 0x008E3700: made-up free stand-in → `??_GCModeJackOfBladesFlash@NCreatureMode@@UAEPAXI@Z` (Ego_d, one PDB). 0x008E3720 (`??1`, FableWin, one PDB) loses its made-up strong ctor body. Both become thin rows that include the ctor row 0x008D7E60. One table line binds `??1CModeJackOfBladesFlash` at 0x008E3720 | respell + port |
| `..._uMG` | 0x00900DC2: made-up free stand-in → `??_GCAIStateGroup_MinionLeaveRegion@@UAEPAXI@Z` (FableWin, one PDB), a thin row on the 0x00900D9E Alloc | respell |
| `..._uAF` | 0x00739DB0: made-up `??1CAnimFilterNamed_00739db0@@QAE@XZ` → `??1CAnimFilterOfGroup@@UAE@XZ` (FableWin, one PDB), on engine/CAnimFilterOfGroup.h with the NF542 helper; catalog relabelled | respell |

## Rulings (coordinator, after the advisor's review)
1. **RN66-1: yes, Option S (R57-1).** nDC's in-class ctor is emitted as a pick-any COMDAT. It meets the landed strong ctor row 0x00EE90F0 of
   the same retail compiland (FableWin register_scripts.obj), the same symbol that HEAD's 0x00EE9480 already duplicates. Census of the 15
   landed sources that name the class: 5 LNK2005 at HEAD, 2 after uLS + nDC, both DebugCycle ctor pairs (`logs/LINK_R52.txt`).
2. **RN66-2: yes, existing debt made visible (NF419 r2).** nDC's `??_7CGlobal_DebugCycleThroughSpeechScript@NScript@@6B@` is retail's
   (vtnortti 5 / 5, no BAD). The coordinator compiled every landed source that names the class (0x00EE90F0, 0x00EE9480, 0x00EE9110,
   0x00EE9120, 0x00EE91B0, 0x00EE91C0 and RegisterScripts 0x00CD52D0): only 0x00EE90F0 and 0x00EE9480 emit the vftable. Their copies name
   CScriptBase stand-ins at slots 1 / 3, as at HEAD. Both rows are unchanged by this landing (they model the class row-locally and include
   neither header), and their re-port is queued (`PRIORITY beh67`).
3. **RN66-3: yes, as RN65-1.** T3 nf303's 0x00739DB0 line was set aside for pre / land and restored byte-identical by
   `session_kit/t3_restore.py`; the queue's diff is empty.
4. **RN66-4: yes, the landed thin-row form (0x0073FD80).** The census rises JackOfBladesFlash 3 → 4 and MinionLeaveRegion 1 → 3, all
   Option S pairs inside one FableWin compiland (creature_modes.obj: ctor 140, `??_E` 143, `??1` 144; ai_brain_tables.obj: Alloc 827, ctor
   829, `??_G` 830, `??1` 831); `s_unit_check` OK on both units. The uAF-form fallback for 0x008E3720 is queued as optional.
5. **RN66-5: no, held.** uPS (0x0073FCB0) is built and grades clean, but its object gains owner 0x0073FC10's flat-view `??_7` copy that
   vtgate2 reads BAD (beh8_b1 ruling 9), even though HEAD's own 0x0073FC10 object carries the same lines. It waits for the 0x0073FC10
   typed-view port and the 0x0073D9A0 respell. The built run is saved in `pending/2026-12-06_alloc_factories/held_beh66_uPS/`.
6. **NF532-4, waived (gate practice, 2026-12-06): uJB's and uAF's gained pick-any copies** (`..._uJB/coordinator/NF532_4_SYMEQ.txt`,
   recompiled by the coordinator):
   - `??_GCAnimFilterBase@@UAEPAXI@Z` is symeq 2bac4ed7ec7e, the same as landed 0x0073FC10 (BEH64 / BEH65).
   - `??_G?$CIntelligentPointer@VCThingCreatureBase@@@@UAEPAXI@Z` is symeq 03ac7e9d4ed9, the same as landed 0x008D73E0 (BEH65).
   - `??0?$CIntelligentPointer@VCThing@@@@QAE@XZ` is EQ at both of its bound addresses.
   - After the waiver, the rename and witness stages ran alone: uJB 2 / 2, control 1 / 1; uAF 1 / 1.

## Coordinator checks
- Headers: both opt-ins are add-only. `session_kit/ppid.py` with the agent's overlay: the 2 landed includers preprocess identically
  (`coordinator/hdr_*.diff`; differ 0, errors 0). No `// Flags:` line changes. Every row file equalled HEAD before the land.
- land_check (`session_kit/run_template.sh`, its first use):
  - pre PASS on all four; land 1 / 2 / 1 / 1, 0 held; multi-target 21 → 21.
  - pk OK on uLS and uMG; uJB and uAF per ruling 6.
  - Witness OK on all four.
- nDC (`session_kit/batch_template.sh`, the R56-2 recipe):
  - `vland --land` strict RELOCATION_MATCH PASS 1 / 1; objcheck9 0 bad.
  - pk_all: no NEQ copy (EQ at 0x00CDD2F0).
  - The landed source and test equal the agent's apart from the trailing newline.
- Derived lines (`DERIVED_TABLE_CHANGES_applied.tsv`): 7 of 8 applied, all PDB spellings with no conflict (`session_kit/slotscreen.py`).
  - uLS: the 4 `CScriptBase` slot lines of `??_7CLevelScriptNoMasterBase` (FableWin).
  - nDC: RegisterMain / Main / Init of the DebugCycle class (Ego_r + FableWin).
  - The `??_ECModeJackOfBladesFlash` line is not applied: it is the debug spelling of the `??_G` now bound there.
- Tracker, against the pre-land base after the derived lines: exactly 3 moves.
  - 0x00EE91E0 None → agree_pdb (nDC's Main slot line).
  - 0x008E3700 agree_unverified → agree_pdb.
  - 0x00900DC2 rtti_identified → agree_pdb.
  - The two-move check before the batch is `REPORT_post.md`.
- agree_pdb is now 34,130.

## Debt and open (`PRIORITY beh67`, in NAME_FIXES_QUEUE.tsv)
- DEBT: the 0x00EE90F0 / 0x00EE9480 re-port; the three HEAD Allocs' row-local CLevelScriptNoMasterBase (0x00EE9F00 / 0x00EEB730 /
  0x00EED060); the nB1 Allocs' CScriptBase base; 0x00CDD310's made-up helper `NewLevelScriptNoMasterBase` (`AGENT_DEBT.tsv`).
- Held: uPS (0x0073FCB0) behind 0x0073FC10's typed-view port and the 0x0073D9A0 respell; the Hover `??_G` chain (0x00743D40 on a UAE model
  first); 0x0091E660 with the 0x0091E4B0 ExitPoint debt; 0x00743DB0; the open `PRIORITY beh64` to `beh60` lines.
