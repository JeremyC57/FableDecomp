# Landing T1B1 (2026-12-08): 35 tier-1b rows (quest / village script members and nested entity-script Allocs)

Agent T1B1 authored the last tier-1b rows (`pending/2026-12-06_alloc_factories/BRIEF_T1B1.md`, owner: "A takes tier 1b"). Three batches land
35 new rows, all RELOCATION_MATCH under strict headers + strict leaf with their behaviour tests PASS. Every row has a PDB name (both PDB sets,
except 0x00EDC5A0: FableWin.pdb only, used as proven under the one-PDB rule; its bytes equal 0x00E6A940's).

| record | rows |
|---|---|
| this (b1) | 13: 0x00ED13B0, 0x00E9C850, 0x00EEE8B0 `CEmptyScript::Bum`, 0x00F032C0, and nine nested entity-script Allocs in the in-class form (NESTED_ALLOC_FORM.md): 0x00D2D730, 0x00D731A0, 0x00DEF620, 0x00E5F1C0, 0x00E5F5C0, 0x00E5F800, 0x00E7EEF0, 0x00E838A0, 0x00ED7CD0 |
| `..._b2` | 11 script members: 0x00D0EBC0, 0x00D3C840, 0x00DF4490, 0x00E2B9D0, 0x00E2E800, 0x00E6A940, 0x00E7F140, 0x00EC4130, 0x00EDC5A0, 0x00F0B810, 0x00F0BA50 |
| `..._b3` | 11 script members: 0x00D013A0, 0x00D16FD0, 0x00D26BA0, 0x00D6C3A0, 0x00D74D30, 0x00E39650, 0x00E50150, 0x00E50210, 0x00E502E0, 0x00F03330, 0x00F0EE90 |

The agent's root hand-back files are here as `AGENT_*`; its three failed 0x00E200B0 attempts are in `held/`.

## Headers (14, add-only opt-ins; hdrcheck2 `=same` for every existing macro per batch, HEADERS_TOUCHED.txt)
CEmptyScript.h `FABLE_RETAIL_CEMPTYSCRIPT_BUM`; CQ_AmbushTradersScript.h `FABLE_RETAIL_CQ_AMBUSHTRADERSSCRIPT_T1B_MEMBERS`;
CQ_BountyHuntScript.h `..._WATCHFORDECAPITATION`; CQ_EndGameFocalSitesScript.h `..._CPERMANENTBARRIER_ALLOC_INCLASS`;
CQ_HangingTreeEvilScript.h `FABLE_RETAIL_CQ_HANGINGTREEEVIL_WATCHFORMISSIONEND`; CQ_HangingTreeGoodScript.h `..._EXECUTIONER_ALLOC_INCLASS`;
CQ_TentacleKrakenBossFightScript.h `..._WATCHFORTERMINATION`; CV_AssassinAttacksScript.h `..._WATCHFORQUESTCOMPLETE`; CV_BodyGuardScript.h
`..._HENCHMAN_ALLOC_INCLASS`; CV_FisticuffsClubScript.h `..._CFISTICUFFSMEMBER_ALLOC_INCLASS`; CV_SingingStonesScript.h
`..._WATCHFORSPOKENTODEMONDOORS`; NScript_CQ_SecretPassageScript.h `..._UNDEADTRIGGER_ALLOC_INCLASS`; NScript_CV_FishingCompetitionScript.h
`..._CFISHCOMPORGANISER_ALLOC_INCLASS` and `..._ENDCOMPETITION`; NScript_CV_TalentlessBardScript.h `..._CTB_BARD_ALLOC_INCLASS`.
Some existing static asserts move to `FABLE_STATIC_ASSERT_AT(<original line>, ...)` so the added lines do not change their expansion.
**Coordinator ppid:** all 95 landed includers preprocess identically with HEAD's headers as overlay (0 diff, 0 errors).

## Rulings (coordinator)
1. **RT1B-1 (script members out of class): keep the landed precedent.** Both PDBs mark the WatchFor* / Bum members inline (S_FRAMEPROC).
   The landed control 0x00D04770 defines them out of class in the row, and T1B1 follows it. That form byte-matches and has no pick-any
   copies to manage; the in-class form (as AUTH30 R1 did for Main) is a later, uniform re-port if a row ever needs the COMDAT. The same
   applies to Bum's static: out of class it is the internal `?buttocks@?1??Bum@CEmptyScript@NScript@@QAEXXZ@4_NA`, already bound at
   0x0143E960 (the agent's add was a duplicate of the existing line, so the table step wrote nothing; the line stands as before).
2. **Inferred code (DEBT_BY_CLASS.tsv, 3 lines):** 0x00F0B810's dead `if (false)` statement is scaffolding for retail's dead entry flag
   store (the 0x00DA0230 idiom); 0x00D6C3A0 and 0x00DF4490 keep `if` arms whose only surviving statement is the terminate check.
3. **Held (3, queued `PRIORITY t1b2`):** 0x00D720E0 waits for the 0x00D72160 ctor respell (`PRIORITY beh70`); 0x0052AD00
   CThingMarker::Alloc needs the full CThing virtual model; 0x00E200B0 differs only in where the inline ~CScriptThing is expanded.
4. **Name fixes (`PRIORITY beh70`):** 0x00D72160's ctor; 0x00893C00's row-local enumerators to the PDB spellings
   `COVERS_BODY_AREA_HEAD` / `COVERS_BODY_AREA_FACE` (no byte change).

## Table changes
None applied (the one add already existed). The agent lists three callees with no reloc_bindings line that are landed selves
(0x00F0B890, 0x00D26CC0, 0x00D26E60). Nothing deleted or respelt: nothing changes for account B.

## Coordinator checks
- `session_kit/batch_template.sh` (P=T1B_, b1 b2 b3): manifest lines appended; vland --land strict 13 / 11 / 11 landed (`logs/vland_land.log`,
  exe oracle cut by the agent, not committed); objcheck9 0 bad in each; multi-target 21 → 21.
- Tracker: the 35 rows read agree_pdb; one move, 0x0143E960 (Bum's static) None → agree_pdb.
- None of the 35 addresses is in UNMATCHED_ROWS.tsv.
