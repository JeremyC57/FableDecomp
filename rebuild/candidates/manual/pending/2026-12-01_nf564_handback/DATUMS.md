# NF564 datums

- HEAD: FullDecomp b235edf632 (NF562 landed). The coordinator's "HEAD moved" gave agree_pdb 32,587 / agree_std 5,340.
- Tracker base1 (work/trk/base1) was taken after "HEAD moved". The landing marker was absent at the time (checked right before;
  work/base1.start). Its totals reproduce the coordinator's: agree_pdb 32,587, agree_std 5,340.
- t_B1 (base1 + run B1's rows and table lines, catalog lines first): agree_pdb 32,592 (+5: 0067cdb0, 008a9020, 00960760, 00472123,
  007ca160), agree_std 5,340, 0 NEW_SPLIT. There are 5 narrowings: 004720c3 3->2, 0048d400 3->2, 004e24ba 3->2, 006c5630 3->2,
  006feae0 3->2. 004720f1 goes from split_unknown to split_fixable, and 0049c770 is unchanged (rewitness).
  Files: tracker/out/trkdiff_B1.tsv and tracker/out/trkdiff_B1.txt.
- Marker events: NF563's landing marker ("landing NF563 (runs: S1 F8) started 2026-12-01T02:00:08Z") appeared after the B1 gates
  and tracker had finished, and before any lock was taken. B1's gates first ran on b235edf632.
- The marker then changed to "landing HP33 (runs: hp33_r1) started 2026-12-01T02:06:43Z" and cleared at 02:09:03Z (waitgone562).
  The coordinator's message: HEAD moved to 0ad48190b1 (NF563 946f38c774, then HP33 0ad48190b1), agree_pdb 32,611.
- Locks: taken at 02:09:25Z with no marker present (LOCKS.txt).
- Tracker base3 (work/trk/base3, started 2026-12-01T02:11:13Z, marker absent, REPO_STABLE): agree_pdb 32,611 / agree_std 5,340. This matches
  the coordinator. base1 and base3 give the same status and spellings for every address B1 touches and for all 16 pool rows.
- t2_B1 (base3 + B1): agree_pdb 32,616 (+5), agree_std 5,340, 0 NEW_SPLIT. Its moves are identical to t_B1's
  (tracker/out/trkdiff_B1r2.*). EXPECTED_MOVES.tsv is unchanged.
