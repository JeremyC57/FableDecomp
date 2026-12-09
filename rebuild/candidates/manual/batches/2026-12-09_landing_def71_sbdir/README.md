# Landing def71_sbdir (2026-12-09, account A, agent DEF71)

Two rows, selves unchanged: 0x0055EA80 (`CTCHeroOnlineScoreboard::GetCachedMemberLogosAsString`) now calls
`NResourceDirectoryNames::GetScoreboardImageCacheDir` (Ego_r 0x0042BE10 + FableWin 0x01913780) instead of the made-up free `GetSaveDir`, and
0x0055FC90 takes that declaration from the shared header instead of declaring it itself.

- Header: fable_resource_directories.h, add-only opt-in `FABLE_RETAIL_NRESOURCEDIRECTORYNAMES_SCOREBOARDIMAGECACHEDIR` (PPID.txt: the one
  DIFF is HEAD's 0x0055FC90 source, a row of this run, which declared the function itself).
- Table: the stand-in line `?GetSaveDir@@YI?AVCWideString@@XZ` -> 0x0041A5B0 cannot be deleted: the census found two more landed binders,
  0x00561980 and 0x005621B0, both under T3 nf373 (open owner question on unit 0x0055FB80). The witness moves from 0055ea80 to 00561980
  (TABLE_CHANGES delete + HAND_TABLE_CHANGES add). T3 nf303 0x0041A5B0 stays open. No tracker move.
