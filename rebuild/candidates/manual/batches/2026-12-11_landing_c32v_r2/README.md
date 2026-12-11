# Landing c32v_r2 (2026-12-11): nine new rows from the Codex pass 32 return (236 to 529 B)

Agent C32V verified bucket A of the Codex pass 32 return (`pending/2026-12-11_codex_pass32_return/verify/ROWS_C32.tsv`); coordinator account A
landed this run with `session_kit/batch_template.sh` (route R56-2) plus the C32 wrapper gates. Agent README: AGENT_README.md.

| address | row | grade |
|---|---|---|
| 0x00C69A70 | CFloatReverbDspEngine::CreateReverbBuffers (236 B) | MATCH |
| 0x00A77780 | CNavRegion::IsConnectedToRegion (298 B) | RELOCATION_MATCH |
| 0x00939670 | CAIStateGroup_SitRoundCampfire::IsRunnable (358 B, `/Os`) | RELOCATION_MATCH |
| 0x00C6E050 | CSalRenderPan::SetPosition (369 B) | RELOCATION_MATCH |
| 0x008818A0 | NScreenEffect::CScreenEffectPriorityStack::DeleteScreenFilterEntry (410 B) | RELOCATION_MATCH |
| 0x0088AC90 | GFSaveSkeletalMorphTargetToFile (417 B, `/Gr`) | RELOCATION_MATCH |
| 0x00A44420 | GFIsPointInTriangle (424 B) | RELOCATION_MATCH |
| 0x0062D190 | CWorld::EAUseProjectileWeaponThirdPerson (492 B, new start) | RELOCATION_MATCH |
| 0x006E3890 | CTCTalk::PlaySpeech (529 B) | RELOCATION_MATCH |

## Gates
- **Agent (evidence/GATES.txt):** own `// Flags:` only, strict headers + strict leaf and without strict; test PASS under the repo contract;
  purity genuine; pk_all 0 NEQ; no LNK2005 against the full landed definer set (22 definers, each compiled from HEAD); vtgate2 GATE2 OK
  for 0x00939670 (the only vftable); tracker dry run 0 new splits.
- **Coordinator landing (logs/):** vland --land strict 9 of 9 on base flags (no swept tag); catalog CompilerFlags equal each `// Flags:`
  (`/O2 /Oy /W3 /Os` 0x00939670, `/O2 /Oy /W3 /Gr` 0x0088AC90); multi-target 20 -> 20.
- **objcheck9:** 2 findings, both `leaf:` lines of the GameCODA SDK names (0x00C69A70, 0x00C6E050), each covered by a descriptive line
  (0x00C69A70's was already in descriptive_names.tsv; 0x00C6E050's is added here).
- **Tracker:** exactly the 7 expected moves, 0 new splits; re-run after the hash correction below (logs/tracker.txt).

## Table (8 adds, the rows' own relocation pairs; no binding at HEAD)
`?CurrentSearchID@CNavRegion@@0JA` 0x013D2D28; `?GetPNearCampfire@CAIStateGroup_SitRoundCampfire@@ABEPAVCThingObject@@XZ` 0x009395F0;
CScreenEffectPriorityStack's `_Rb_tree::erase` and `?LerpTo@CScreenFilterParams@CEnvironmentSpellEffectInterface@@...` 0x00882FE0;
`??0CCreatureAction_HeroRangedWeaponUseDummy@?A0x13af75c9@@QAE@AAVCThingCreatureBase@@@Z` 0x0062E9B0;
`?GUsePCProjectileWeaponThirdPersonAimingMode@NGlobalConsole@@3_NA` 0x01375751; `?ForceSynchronousTextLoading@NGlobalConsole@@3_NA`
0x013B86DA; `?DebugTalkUseEmoteIconText@NGlobalConsole@@3_NA` 0x013B86D9.
- **Hash correction (coordinator):** vland wrote the anonymous ctor's line from the compiled object with the build-path hash `?A0x86a5ef0b`.
  The line now carries the exe RTTI's hash `?A0x13af75c9` (GOTCHAS 501), the same hash as the landed `??_7` vftable line at 0x01259BD4.

## Names and the function list
- MANIFEST_RELABEL applied (stand-ins such as NScript::CQ_GuildTrainingSkillScript::AllocateMemory at 0x00C69A70,
  NavigationGraph_BreadthFirstSearch at 0x00A77780, CEnvironmentSpellEffectInterface_UpdateRadialBlurParams at 0x008818A0, sub_00c6e050).
- 0x0062D190 is a new start (T1B: function_partition REFERENCED_QUEUE code-pointer reference, Ego_r + FableWin name); its functions.tsv
  line is added (`discovered function_partition`, as for the earlier T1B rows).
- 0x00C6E050 `?SetPosition@CSalRenderPan@@UAEXMMMMPBM_N1@Z`: descriptive line, basis `one-source:gamecoda-sdk` (CODAApi.lib defines the symbol).

## Debt
- 0x0062D190: **test body-copy** (the test compiles the row's function text over stand-in types). Landed under R-HOSTMODEL
  (`docs/journal/2026-11/2026-11-20_ADVISOR_DECISIONS_B.md` item 5; real-object tests are backlog).

## Bookkeeping
The nine rows leave UNMATCHED_ROWS.tsv / UNMATCHED_NOW.tsv; their pass 32 RESERVED.tsv lines read `landed`.
