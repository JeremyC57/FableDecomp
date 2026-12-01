# wfr1 landing, part 1 (2026-12-01): wfh4 header round, 26 rows in 8 units

Workflow wfr1 ran a header round (wfh4: the `F-WB1-*` HEADER_QUEUE items the wfb1 landing left) and a naming round (wfn3, part 2:
`batches/2026-12-01_landing_wfn3_n1/README.md`). Each unit had a porter and an adversarial verifier; the coordinator landed only rows
a verifier cleared.

| Batch | Rows | Header change | What |
|---|---|---|---|
| defs | 004dfe94 004e0b7d 004e2b2c 004e3e0b 004e13df | new `engine/CCarryingDef.h`, `CCreatureModeDef.h`, `CParticleAttacherDef.h`, `CSkeletalMorphDef.h`; `CKrakenDef.h` opt-in `FABLE_RETAIL_CKRAKENDEF_IMPLICIT_DTOR` | five implicit Def destructors replace the shared stand-in with the typed vftable address |
| heap1 | 00b495a0 0122ad00 0122ad20 0122ac70 0122ad40 0122ac90 0122acb0 00af89a0 00b49640 00af89f0 | `engine/CDynamicObjectHeap.h` opt-ins `_DTOR_INLINE`, `_CTOR_INLINE` | `~CDynamicObjectHeap<12,16>`, six atexit rows on the inline destructor, three rows moved off their row-defined body (closes the RN-B3-4 debt) |
| af1 | 00739dd0 | new `engine/CAnimFilterOf2Groups.h` | `~CAnimFilterOf2Groups` |
| cv1 | 00413480 00413780 00413700 | `engine/CConsoleCommandBase.h` opt-in, new `engine/CConsoleVariable.h` | `CConsoleInputBase` / `CConsoleVariable` deleting destructors, `GetTypeAsString` |
| cs1 | 00c0c930 00c0c950 | `engine/CString.h` opt-in `FABLE_RETAIL_CSTRING_MAKELOWER` | `CString::MakeLower` / `MakeReverse` (best-guess names, registered with 0x00C0BE20 `CopyBeforeWrite`) |
| wm1 | 0088e340 | none | `CGameScriptInterface::GetRegionName` on `engine/CWorldMap.h` |
| water1 | 00bfd420 | `engine/CEngineWaterBackgroundSubPatch.h` opt-ins | the constructor, with the inline class delete on the header |
| mt1 | 00788198 0121f074 007883c3 | `engine/CTCMeleeTrap.h` opt-in | `InitialiseContinuousPlay` with the STrapCycle initializer thin row; binder 0x007883C3 respelled |

- Purity: all 26 rows grade `genuine`; 18 of them were `baked_address` (39 of the 48 baked rows are now fixed).
- Gates: land_all pre / land / relabel / tracker (exactly the 17 expected moves; agree_pdb 32,809 -> 32,816, agree_descriptive
  2,088 -> 2,091, agree_std 5,346), re-witness OK on all eight runs, pk OK on six.
  - pk af1: three findings on the gained `??_GCAnimFilterBase` copy, all expected before the run: EQ at the table address 0x0041CCE4
    and at 0x00429A45, and the known catalog-self conflict at 0x00834CD0 (29 v 31, leafref n / reach n; HOLDS lines 247 / 254 / 263).
  - pk water1: four `EQ_AMBIG` lines for `??_GCMovableResource`, every one EQ 31 / 31 (R-WFB1-AMBIG).
  - witness mt1: one missing pair is the `_$E2` thunk symbol, untabled by design (F-WH4B-MT-2).
- Coordinator changes to the hand-backs: MT1 landed without 0x00788555 (verifier hold: leaf-referenced NEQ copies), using the
  verifier's reduced TABLE_CHANGES and EXPECTED_MOVES; T3 line 294 added to CV1's pull.
- Not landed: F-WB1-THINGMGR (0x0051DF80 keeps row-local classes the headers can serve; 0x004C7AC0 waits with it), SDM1 /
  0x00CD3F40 (RN-WH4B-1 open), 0x00414F30 (RN-WH4A-CV-1 / -2 open), 0x00788555. Routes: HOLDS.tsv, HEADER_QUEUE.
- Debt (not holds): strict flips PASS -> HEADER_POLICY on landed rows with a row-local class of a new header's name (9 Def rows,
  0x0073EA70, 0x009EA490, 0x009EA3C0; HEADER_QUEUE F-WH4-DEFS-1..4, F-WH4B-AF-1, F-WH4A-CV-1); laymove sizeof DIFF by design where
  HEAD modelled a stub (NF531-2); edited tests of 0x00C0C930 / 0x00C0C950 and most HEAD tests do not link the row (R-WFB1-TEST);
  source file names of re-identified rows keep the old stand-in stem; 0x0122AC70 / 0x0122ACB0 bind the landed heap datum spellings,
  not the Ego_d `LOCAL_HEAP_*` names (NAME_FIXES, PRIORITY); `CKrakenDef.h` wraps an existing declaration in `#ifndef` (body change
  with includers proven, RHP14-1).
- T3: `naming/T3_CLOSED_WFR1.tsv` (5 lines closed; nf415 3156 annotated, 3316 restored narrower). Rulings: BRIEF_NF_BATCH.md, top
  entry. Hand-back: `pending/2026-12-01_wfr1_handback/wfh4/`.
