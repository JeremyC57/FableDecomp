# run sbdir (agent DEF71, 2026-12-09): the made-up GetSaveDir binder at 0x0041A5B0 -- 0x0055EA80 respelt, 0x0055FC90 moved onto a shared declaration (F-DEF70-12, DEBT 0041a5b0)

**HAND_TABLE_CHANGES is NOT empty: 1 add with an out-of-run witness (the second half of a witness move). Apply it with the run.**
One header change (add-only opt-in). No self, relabel, catalog, test or descriptive change. No tracker move. No T3 pull. Base wt_T1B2 at e7eb469b38.
Rows (rowchk 2026-12-09: UNMATCHED 0, B pools 0, acctB rows.txt 0; no T3 line names either row; 0055fc90's only claim line is a `done` one of 2026-11-20): 0055ea80 0055fc90.

| row | self (old = new) | what |
|---|---|---|
| 0x0055EA80 | `?GetCachedMemberLogosAsString@CTCHeroOnlineScoreboard@@AAE?AVCCharString@@XZ` | the callee 0x0041A5B0 is declared `NResourceDirectoryNames::GetScoreboardImageCacheDir` (row-local declaration, the twin 0x0055E850's form: the row models CWideString locally); was a free made-up `GetSaveDir` |
| 0x0055FC90 | `?GetCachedImage@CTCHeroOnlineScoreboard@@AAE?AV?$CCountedPointer@VCTexture@@@@ABVCWideString@@J@Z` | its row-local declaration of the same function is replaced by `fable_resource_directories.h` + the new opt-in |

Header (HEADERS/fable_resource_directories.h, +6 lines, nothing moved): `FABLE_RETAIL_NRESOURCEDIRECTORYNAMES_SCOREBOARDIMAGECACHEDIR` declares
`CWideString FABLE_FASTCALL NResourceDirectoryNames::GetScoreboardImageCacheDir()` (0x0041A5B0). ppid (logs/ppid.txt = evidence/PPID_includers.txt): the 32 landed
sources / tests that include the header preprocess the same; positive control 0055fc90 DIFF (it defines the macro), 0055ea80 same (does not include it).

Table: the stand-in line `?GetSaveDir@@YI?AVCWideString@@XZ` -> 0041a5b0 is **not deleted**. Census (evidence/CENSUS_only_binder.txt): landed rows 0x00561980 and
0x005621B0 declare and bind the same free GetSaveDir. Both are named by T3 nf373 (unit 0x0055FB80, an open owner question), so I did not port them. Rule (a): the
witness moves -- TABLE_CHANGES deletes (witness 0055ea80), HAND_TABLE_CHANGES adds the same line with witness 00561980. T3 nf303 0x0041A5B0 stays open.

## Evidence / inference
- Name, two sources: Ego_r.pdb 0x0042BE10 + FableWin.pdb 0x01913780 `?GetScoreboardImageCacheDir@NResourceDirectoryNames@@YI?AVCWideString@@XZ`; the table already binds it
  at 0x0041A5B0 (witness 0055e850). The real NResourceDirectoryNames::GetSaveDir is the landed 0x0041A540.
- Nothing inferred.

## Gates (evidence/)
- Non-strict: 2 x RELOCATION_MATCH PASS at head, new and after. Strict: identical to head (0055ea80 HEADER_POLICY, row-local models; 0055fc90 RELOCATION_MATCH PASS).
- relsym 0 problems; pk (worktree and main + run) unchanged from head, 0 NEQ; postsim 0 holds; purity genuine x2; passchk 0 bad; ppcheck 2 same; vtgate2 / vtmi OK;
  witness 2 table lines + 2 leaves reproduced; land_check pre PASS, rest PASS (after the claim check). Tracker (main): no move.

## Not done
- 0x00561980 / 0x005621B0 (the last two stand-in binders; T3 nf373) and moving 0x0055E850 / 0x0055EA80 onto the header (they need a port off their row-local CWideString first).
