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
| C_CTCTAB_4 | D1 | inputs checked and read by B2. C agreed (claims written): 0071b800, 004c7820 with 004c8cf0 005d8d50 007e8590, slot 0 homes 004c7000 0079dc90 0071ee30, 007eddf0 join. 0071b800 is drafted as pick-any (C agreed); A put it on the MAY list (head 00fc698a43 or later); the strong form is kept as a second draft. NOT built: waits for C_CTCTAB_5 to land, then rebase 81187dbf5f -> new head, and for the full census |
| C_CTCTAB_2 | D2 | 23 tables. Cut, names, homes and callers agreed by C, claims at 474ecc3918. Inputs complete (60 rows, 17 headers) in `in/C_CTCTAB_2`, notes and README draft in `notes_C_CTCTAB_2`. C's rulings: unused copy ??0COpinionSet may stay in 00684420 only under all five conditions, never in 006866d0 (own file, or the row leaves); real tests where the body text changes; name the six functions without a row. Build as soon as the census is complete, no wait for C_CTCTAB_5. NOT built |
| C_CTCPHYS_1 | open, drafts in `drafts_later` | CTCPhysicsBase, CTCPhysicsStandard, CTCPhysicsLight; slot 91: 00880800 008803e0 00880510 00880730 (ED1's edits: agents/A/WIP/ED1/SIG_2); switch in CTCPhysicsBase.h off by default, compared for all its readers; 006b14f0 pick-any (on the MAY list). Claimed |
| C_CTCLIST_1 | open, drafts in `drafts_later` | home 004b8920 (C_CTCTAB_5 has it: read it at the head after that lands) and callers, with the tables CTCThingOwner (004ddaed 004e0122) and CTCParticleAttachmentTracker (004ded6f). Claimed |

## Facts from C's main session for later kits
- 0x004DF7FF gets its STLport name in C_DEFTAB_3G: `??0?$map@W4EClothingSuitPart@@JU?$less@W4EClothingSuitPart@@@std@@V?$allocator@U?$pair@$$CBW4EClothingSuitPart@@J@std@@@3@@std@@QAE@XZ`. Our row 0x004E7CC3 (CTCInventoryClothing) calls it `??0CSuitPartMap@@QAE@XZ` at the head: bind the new name when its class is built.
- These rows also stand in C's resting name kits. Our kits go first and take the name along where a table slot or a caller needs it; ask for the drafted name, never make up another: 0047df8a 004e0c61 0059eb0c 0047e07f 00728000 00cef950 00cfad30 0075cc60 007d5ad0 007d7520 004d545a 004d54b2 004d5500 004d5575 004db15e 004dc991 004dca3a 004dca91 004dcab9 004dcae9 007bbc65 007bcf67 007bf460.
