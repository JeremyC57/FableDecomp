# Agent T1B1 notes (tier-1b rows, 2026-12-06 alloc_factories brief)

Count: 35 rows matched (b1 13, b2 11, b3 11: RELOCATION_MATCH, test PASS, strict headers + strict leaf); 3 held (HELD.tsv).
Rows from `$S/t1b_rows.tsv`, smallest first. Every grade is strict:
`LANDVERIFY_STRICT_HEADERS=1 LANDVERIFY_STRICT_LEAF=1`.

## Batches
| Batch | Matched | Held | Oracle |
|---|---:|---:|---|
| b1 | 13: 4 script members, 9 nested-entity Allocs | 2: 0x00D720E0 (needs the ctor respell), 0x0052AD00 (R1 vftable gate) | `$S/batch/T1B_b1_oracle.tsv` |
| b2 | 11 script members | 0 | `$S/batch/T1B_b2_oracle.tsv` |
| b3 | 11 script members | 1: 0x00E200B0 (the inline-dtor split; three attempts DIFFer) | `$S/batch/T1B_b3_oracle.tsv` |

Not attempted: the rows larger than 0x00E200B0. These are 0x009856C0 / 0x00985890 (CAIStateGroup_OpinionReactionRoot, 262 bytes),
0x00DDB2F0, 0x00EEA240, the CWorld EA* handlers and the larger rows. I stopped at about 40 graded rows, as the brief says.

## Header opt-ins added (all add-only; hdrcheck2: every pre-existing macro `=same`)
- engine/CV_SingingStonesScript.h: `FABLE_RETAIL_CV_SINGINGSTONESSCRIPT_WATCHFORSPOKENTODEMONDOORS` (declaration).
- engine/CEmptyScript.h: `FABLE_RETAIL_CEMPTYSCRIPT_BUM` (declaration; static assert pinned AT(26)).
- engine/NScript_CV_TalentlessBardScript.h: `FABLE_RETAIL_CV_TALENTLESSBARDSCRIPT_CTB_BARD_ALLOC_INCLASS`.
- engine/NScript_CQ_SecretPassageScript.h: `FABLE_RETAIL_CQ_SECRETPASSAGESCRIPT_UNDEADTRIGGER_ALLOC_INCLASS`.
- engine/CV_FisticuffsClubScript.h: `FABLE_RETAIL_CV_FISTICUFFSCLUBSCRIPT_CFISTICUFFSMEMBER_ALLOC_INCLASS` (asserts pinned 43/44).
- engine/CQ_EndGameFocalSitesScript.h: `FABLE_RETAIL_CQ_ENDGAMEFOCALSITESSCRIPT_CPERMANENTBARRIER_ALLOC_INCLASS`.
- engine/CV_BodyGuardScript.h: `FABLE_RETAIL_CV_BODYGUARDSCRIPT_HENCHMAN_ALLOC_INCLASS`.
- engine/CQ_HangingTreeGoodScript.h: `FABLE_RETAIL_CQ_HANGINGTREEGOODSCRIPT_EXECUTIONER_ALLOC_INCLASS`. The one-liner is wrapped
  `#ifdef .. class CHTG_Executioner; #else <original> #endif`.
- engine/NScript_CV_FishingCompetitionScript.h: `FABLE_RETAIL_CV_FISHINGCOMPETITIONSCRIPT_CFISHCOMPORGANISER_ALLOC_INCLASS` and
  `FABLE_RETAIL_CV_FISHINGCOMPETITIONSCRIPT_ENDCOMPETITION` (declaration).
- engine/CQ_TentacleKrakenBossFightScript.h: `FABLE_RETAIL_CQ_TENTACLEKRAKENBOSSFIGHTSCRIPT_WATCHFORTERMINATION` (assert pinned AT(121)).
- engine/CQ_AmbushTradersScript.h: `FABLE_RETAIL_CQ_AMBUSHTRADERSSCRIPT_T1B_MEMBERS`. It declares WatchForRegionLeaving, IntroPart2Checker
  and CheckForValidRegion. Unpinned asserts are pinned.
- engine/CQ_BountyHuntScript.h: `FABLE_RETAIL_CQ_BOUNTYHUNTSCRIPT_WATCHFORDECAPITATION` (declaration).
- engine/CQ_HangingTreeEvilScript.h: `FABLE_RETAIL_CQ_HANGINGTREEEVIL_WATCHFORMISSIONEND` (declaration).
- engine/CV_AssassinAttacksScript.h: `FABLE_RETAIL_CV_ASSASSINATTACKSSCRIPT_WATCHFORQUESTCOMPLETE` (declaration).

No edits to the CWorld / CThing headers or to the DEF lane's headers. No renames and no virtual-ness changes.

## reloc_bindings / table changes
- b1: one add, `?buttocks@?1??Bum@CEmptyScript@NScript@@QAEXXZ@4_NA` -> 0x0143E960. This is Bum's function-local static
  (S_LDATA32 in both PDBs).
- b2, b3: none needed. relsym (positive filter ` unbound `) finds three call targets missing from reloc_bindings. Each is a landed
  self symbol in rebuild/oracles/self_symbols.tsv, so no TABLE_CHANGES line is needed:
  - 0x00F0B810 -> 0x00F0B890 `?CheckForValidRegion@CQ_AmbushTradersScript@NScript@@QAE_NXZ`
  - 0x00D26BA0 -> 0x00D26CC0 `?SpawnMinions@CQ_DragonBossFightScript@NScript@@QAEXXZ`
  - 0x00D26BA0 -> 0x00D26E60 `?SpawnSummoners@CQ_DragonBossFightScript@NScript@@QAEXXZ`
  Globals are bound: `?pDSTGame@@3PAVCGameScriptInterfaceBase@@A` 0x0143E8F8 and
  `?pGlobalScriptDef@@3V?$CDefPointer@$$CBVCScriptDef@@@@A` 0x0143E90C.
  - b3 relsym ran on the cmp.sh objects of the graded sources (lvw_b3 had already been removed).
  - None of the 35 matched addresses is in UNMATCHED_ROWS.tsv.
- No reloc_bindings line was deleted or respelled.

## Recipes that worked (VC7.1 RTM)
- WAIT_UNTIL(c) is `while (!(c)) { Game->NewScriptFrame(); if (IsActiveThreadTerminating()) return; }
  if (IsActiveThreadTerminating()) return;`.
  - When retail has `test al,al / setne bl` on a negated test, write `while (!(!x))`.
  - When retail has `neg/sbb/inc` (bool kept across the string dtor), write plain `while (!x)`.
- String arguments use the implicit `"literal"` conversion. An explicit `CCharString(...)` temporary loads Game before the ctor (DIFF).
- By-value CScriptThing watchers (0x00E2E800, 0x00D16FD0, 0x00F0EE90) follow the 0x00ED9790 form: a plain-inline `~CScriptThing`
  after the header, plus the null-safe wrapper. VC7.1 expands the dtor at the in-loop return and calls 0x004AA840 at the late exit.
  The 0x00D16FD0 wrapper uses the self-row shape of 0x004AAB70.
- A dead entry flag store (`push ecx` / `mov [esp+4],0`) is the 0x00DA0230 `if (false)` conditional-temporary idiom (0x00F0B810,
  Inferred scaffolding).
- Store order matters. 0x00D26BA0 matches only when the two flag clears come before the fly-by count store.

## Inferred / fidelity notes
- 0x00F0B810: the `if (false)` statement is scaffolding. The statement it stands for is not recoverable.
- 0x00D6C3A0: the `if (CurrentBandits == 0)` arm keeps only its terminate check.
- 0x00DF4490: both arms of `if (MissionFailed)` keep only their terminate checks.
- 0x00E39650: `while (!(QuestComplete = <5 region checks>))`. Retail stores the flag before the test, and tests the regions in the order
  KnotholeGlade, PrisonPath, DesertedFarm, Witchwood, HookCoast.
- 0x00EDC5A0: identity is FableWin.pdb only (one PDB, used as proven). Its bytes equal 0x00E6A940.
- EClothingCoversArea enumerators are defined in the rows (the fable_nscript_forward.h contract), in the PDB spelling.
  NAME_FIXES.tsv records the descriptive spellings in the landed 0x00893C00.

## Gaps (loop prevention)
- 0x00E200B0: attempt 1 (plain inline, 185 bytes), attempt 2 (FABLE_FORCEINLINE, 320 bytes) and attempt 3 (with an inline_depth(0)
  region, 350 bytes) all DIFFer from retail's 339 bytes. Held, with the sources and diff in `held/`.
