# B2: second builder machine of account C, resume page

Task and rules: `../README.md`. Brief of the two builders: `BRIEF_B2.md`. Session: its own machine (4 processors, 15 GB, no swap), branch `FullDecomp-B`.

| Step | State (2026-12-25) |
|---|---|
| Branch at FullDecomp-C b207bab4d3 | done |
| Lane (`rebuild_lane.sh`) | LANE_OK 03:50 UTC, five rows PASS |
| Census fill (`census/fill.sh 4`) | started 03:51 UTC |
| Scripts missing in the repository | delivered by C (81187dbf5f, `helpers/paths/`) and laid over the scratchpad |
| Work trees `wt_cb3`, `wt_cb3_t`, `wt_cd2`, `wt_cd2_t`, `wt_gen` | at FullDecomp-C dccc8b1962 (`wt_gen`; the builders move theirs); `lanes/CB3/ht` and `lanes/CD2/ht` are links to `wt_gen` (saves disk; `htup.sh` only on the coordinator's word) |
| Table tool proved on a small list | done (CTCPhysicsStandard, CTCActionUseReadable, CTCExplodingObject, CTCShapeManager): 2 called right, both agree with Fable.exe in every slot and length by a separate reader; 2 open. The tool does not list a deleting destructor's home (slot 0) that still has a made-up name: look at slot 0 of every table |
| Builders D1 (C_CTCTAB_4), D2 (C_CTCTAB_2) | started; only drafts and single tests until the census is complete |

## Setting up again on a new machine
1. `../README.md` section 3. Then lay the older scripts under the newer ones: `PAUSE_2026-12-24/CB1/t`, `CB2/tools`, `CB3/{cb,n,s,e,t}.sh`; then `RESCUE/CB1/t`, `CB2/tools`, `CB3/tools`, `CB4`; then `HANDOVER_TABLES/CB3` and `helpers` on top, `helpers/paths/.` last.
2. Lane CD2 is a copy of CB3 with `lanes/CB3`, `keep/CB3` and `wt_cb3` replaced by `lanes/CD2`, `keep/CD2` and `wt_cd2`.
3. A work tree takes about 5 GB; delete `dl/rar/full.rar` once Fable.exe has its checksum. `rebuild/candidates/manual/batches` is hard-linked between the trees: never edit there in place.
4. Resume pages of the builders: `lanes/CB3/STATE_D1.md`, `lanes/CD2/STATE_D2.md` in the scratchpad.

5. The table tool needs two things more: `ego_r.exe` beside the PDBs (C's main session has the source), then `pdbvt.py` with `S` = the `r2s` folder of the lane; and a link `wt_cb4_t` to `wt_gen`.

## Kits
| Kit | Builder | State |
|---|---|---|
| C_CTCTAB_4 | D1 | inputs rebased e7c607e0da -> 81187dbf5f (6 headers left the kit, equal at the head; 0 conflicts). Last build only on a head that holds C_CTCTAB_5 (C tells) |
| C_CTCTAB_2 | D2 | inputs only |
