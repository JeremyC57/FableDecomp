# agent DEF72 hand-back (2026-12-09)

Work dir: this directory. Base: wt_T1B2 at 0f5fed3ff6. No git run, nothing written outside this dir.

## Runs (9), all RELOCATION_MATCH + test PASS, all gates run (allgates: after-grade, relsym, pk worktree + main, ppcheck, vtgate2, purity, passchk,
land_check pre + rest, postsim, tracker, witness; ppid where a header changes)

| run | rows | what | header (new macro) | state |
|---|---|---|---|---|
| sbclan | 0055e850 0055ea80 | model port | engine/CTCHeroOnlineScoreboard.h (FABLE_RETAIL_CTCHEROONLINESCOREBOARD_CACHEDLOGOS) | LANDED by the coordinator (2950a41108) |
| lhmod | 00840070 00563410 | model port + 3 table lines + 1 hand line | same header, stacked on sbclan (FABLE_RETAIL_CTCHEROONLINESCOREBOARD_ABORTWITHMESSAGE) | LANDED |
| ccatm | 004a9b50 004ab300 | @OnDie@4 -> CCountedPointer<CAtmosProcess>::DeleteData, Reset respell | - | LANDED |
| ccgst | 004bb990 004bb9d0 | same for CGameScriptThingManager | - | LANDED |
| ccsim | 004a9b70 004ab370 00cb5b90 | same for CScriptInfoManager + ??1CActiveEntity -> ??1CScriptInfoManager | engine/CCodeSectionManager.h (FABLE_RETAIL_CCODESECTIONMANAGER_REMOVESECTION) | LANDED (ccef948921) |
| chkdel | 00566150 009c1e70 | @OnDie@4 -> boost::checked_delete<T> (FableWin only = ONE PDB) | - | LANDED |
| eihp | 0091d930 | header port | engine/CAIStateGroup_EnemyCreatureBase.h (FABLE_RETAIL_CAISTATEGROUP_ENEMYCREATUREBASE_ISINRANGEOFHIDDENPOSITION) | LANDED |
| rqmny | 0093d580 | header port | - | in main tree under claim fdb7789153; land commit not yet seen |
| nymp2 | 0080f270 | full header port (331 -> 91 lines) | engine/CTCNymph.h (FABLE_RETAIL_CTCNYMPH_PICKNEWTARGETPOS) | in main tree under claim fdb7789153; land commit not yet seen |

Landing order: lhmod after sbclan (stacked header). Every other run is independent of the rest (no shared rows, headers or table lines).
Tracker moves: runs/EXPECTED_MOVES_ALL.tsv (10 lines: ccatm 2, ccgst 2, ccsim 4, chkdel 2). The header ports move nothing.
Queue: run ccatm resolves NAME_FIXES_QUEUE line 3805 (c704).

State check 2026-12-09 (read-only cmp against /home/user/FableDecomp at fdb7789153): every run's rows/ source and HEADERS file is byte-identical to main's
copy. sbclan, lhmod, ccatm, ccgst, ccsim, chkdel, eihp have land commits; rqmny and nymp2 are in main's tree under the claim commit fdb7789153 (their land
commit was not yet in the log when I looked).

## Not started
- 0x0070A570 full re-port (HELD.tsv: survey and plan).
- Scope 4 (next open NAME_FIXES_QUEUE lines after the PRIORITY blocks): none taken.

## Inferred, not proven
- chkdel: T of both checked_delete copies (unreferenced in retail; from the destructor each calls + FableWin naming one instance per T); 0x009F7330 has two
  spellings in the table (F-DEF72-3).
- lhmod: the scoped_ptr<LHHttp2>::get instance spelling (F-DEF72-4).
- sbclan: wchar_t file_name[262] (F-DEF72-2).
- NAME_FIXES lines for 004a83a0 / 004a8380 are from the call target only.

## Unchanged from DEF71
HELD.tsv first lines, RULINGS_NEEDED.tsv (RN71-1..3) and the first NAME_FIXES lines are carried over as they were; none was worked.

## Gotchas met
- FABLE_STATIC_ASSERT uses __LINE__: lines added above one change every includer's preprocessing; pin with FABLE_STATIC_ASSERT_AT(<old line>, ...) (ccsim).
- A CCountedPointer<T>::Reset instantiation needs FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA when the pick-any ReleaseData copy would otherwise differ from its owner (ccgst).
- land_check rejects a test file in rows/ (it reads tests/ only); an unchanged test is simply not shipped.
- allgates deletes the graded objects; a second allgates without a regrade prints empty relsym / pk for new and head.
