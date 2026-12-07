# runs/uAU (agent BEH43, 2026-12-07): CModeBase vftable slot 2 respelt (landing beh42 ruling 5) -- READY

| address | change | grade |
|---|---|---|
| 0x00739E40 | port + respell `?AnimUpdate@CModeBase@@QAEXH@Z` (global-namespace non-virtual stand-in, int argument, row-local struct) -> `?AnimUpdate@CModeBase@CTCCreatureModeManager@@UAEXAAVCAnimateThing@@@Z` (FableWin 0x01DD6620; **one PDB name set**: Ego_r and Ego_d have no CModeBase::AnimUpdate symbol, so it is used as proven with no descriptive line; identity vftable 0x012673CC slot 2, and CModeStandBase overrides the slot with the same signature in Ego_r + FableWin) on engine/CTCCreatureModeManager.h `FABLE_RETAIL_CMODEBASE_VIRTUALS` (the landed IsIdleMode 0x00739E80 form). No header edit. | MATCH PASS strict, first attempt |

- Why: every object that emits `??_7CModeBase@CTCCreatureModeManager@@6B@` from the header (the CModeSummonerSummon ??_G / ??1 rows of runs/uMS2) read
  vtgate2 BAD on slot 2 against the made-up self. After this run the slot reads OK.
- TABLE_CHANGES: none (no binder line names either spelling; grep of rebuild/src: no other row emits the old spelling). No relabel (manifest name
  already `CTCCreatureModeManager::CModeBase` / `AnimUpdate`).
- Test: HEAD's registered standalone test (`PASS_00739e40`), unchanged.
- Gates: strict headers + strict leaf MATCH PASS (logs/vland_s1.log); pk_all EQ=0 NEQ=0 NOADDR=0; vtgate2 GATE2 OK 1/1; relocation symbols OK
  (logs/relocs.txt); hdrcheck n/a (no header change); trksim2 0x00739E40 agree_unverified -> agree_pdb; land_check pre (no-claim) PASS; no T3 line
  names the row; ppcheck n/a.
- No HAND_TABLE_CHANGES, no DESCRIPTIVE_NAMES, no R522-7 rename (a port), no T3_PULL.
