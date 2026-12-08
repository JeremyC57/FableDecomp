# Landing T1B2 (2026-12-08): six more tier-1b rows

Agent T1B2 (brief `pending/2026-12-06_alloc_factories/BRIEF_T1B2.md`, rows `T1B2_ROWS.tsv`) graded 11 of the 36 remaining tier-1b rows: 6 matched,
5 held. Two records:

| record | rows | headers |
|---|---|---|
| this (b1) | 0x00EA85E0 CV_MazeResearchScript::UnLimboSword, 0x00DDB2F0 CQ_PrisonRaceScript::WatchForHeroWinOrLose, 0x0062AE50 CWorld::EAControlledCreatureZTarget, 0x0062BB70 CWorld::EAControlledCreatureUnsheatheRangedWeapon | new shared header engine/CV_MazeResearchScript.h (FABLE_RETAIL_NSCRIPT, size 0x64; no includer before) |
| `..._b1r` | 0x009856C0 CAIStateGroup_OpinionReactionRoot::HeroTitleAtHeroIsRunnable, 0x00985890 ...::HeroTitleToSelfIsRunnable | engine/CTCHero.h FABLE_RETAIL_CTCHERO_GETTITLE (nested in FABLE_RETAIL_GREETING_PASS23), engine/CHeroTitleDef.h FABLE_RETAIL_CHEROTITLEDEF_COMMENTTAGS |

Every row: strict vland RELOCATION_MATCH, test PASS, no RELOC_IDENTITY; one PDB name each (Ego_r + FableWin), bound by landed callers.

## Rulings (coordinator)
1. **HR-T1B2-1: CHeroTitleDef.h request granted.** The DEF lane has no agent running; the opt-in is add-only (Ego_r layout
   HeroTitleCommentAtHeroTag +0x34 / HeroTitleCommentToSelfTag +0x38, read at 0x00985712 / 0x009858E2). The coordinator's ppid over the 60
   includers of CTCHero.h + CHeroTitleDef.h: 0 differ ignoring blank lines (`_b1r/logs/ppid.txt`); hdrcheck2 `=same` for every existing macro.
2. **Held rows go to `PRIORITY t1b3`** (AGENT_HELD.tsv): 0x0052AD00 (full CThing virtual model), 0x00D720E0 (after the 0x00D72160 ctor respell),
   0x0062D190 (an anonymous-namespace callee of the CWorld TU; see GOTCHAS 501 / 527 for the `?A0x` practice), 0x0062B8E0 (after the
   0x004379A0 respell; the /GS cookie is retail's, so the row compiles with /GS), 0x00985A60 (three attempts in `held/`).
3. **Name fix** 0x004379A0: the landed made-up `?Run@T@@QAEXXZ` → `?OnEventUnsheatheWeapon@CPlayerGui@@QAEXXZ` (Ego_r.pdb 0x0044A680 +
   FableWin.pdb 0x01A80740), queued under `PRIORITY t1b3`.

## Table changes
- reloc_bindings: none deleted or respelt. vland --land added two witness lines for already-landed selves:
  `?PlaceHeroBackInCells@CQ_PrisonRaceScript@NScript@@QAEXXZ` 0x00DDB450 (witness 0x00DDB2F0) and
  `??0CCreatureAction_ActivateZTarget@@QAE@AAVCThingCreatureBase@@@Z` 0x00842460 (witness 0x0062AE50). self_symbols: the 6 new selves.

## Coordinator checks
- `session_kit/batch_template.sh` (P=T1B2_, b1 b1r): manifest lines appended; vland --land strict 4 / 2 landed (`logs/vland_land.log`, exe
  oracle cut by the agent, not committed); objcheck9 0 bad in each; multi-target 21 → 21.
- Tracker: base (HEAD) v after, 0 moves; the 6 rows read agree_pdb before and after (they were bound targets already).
- None of the 6 addresses (nor 0x004379A0 / 0x00D72160 / 0x0062E9B0) is in UNMATCHED_ROWS.tsv.
