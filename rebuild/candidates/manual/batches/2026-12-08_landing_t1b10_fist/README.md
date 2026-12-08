# Landing t1b10_fist (2026-12-08): the Fisticuffs Club helper respells, before T1B10's b1

Agent T1B10 (brief `pending/2026-12-06_alloc_factories/BRIEF_T1B10.md`) handed back run fist so its batch b1 (0x00E83D50
CV_FisticuffsClubScript::ActivateFisticuffsAtNight) binds each callee under its own self.
- 0x00E848E0 GetFighterName and 0x00E84A20 IsKnotholeGladeNotAPunchClub: selves -> the NScript-namespace spellings (Ego_r + FableWin).
- 0x00E84980: the descriptive `GetChampionName` -> `?GetLeaderName@CV_FisticuffsClubScript@NScript@@QAE?AVCCharString@@XZ` (Ego_r + FableWin, in
  retail order); its descriptive_names.tsv line is removed (DESCRIPTIVE_REMOVES.tsv).
- All three moved off local class models onto engine/NScript_CV_FisticuffsClubScript.h (existing opt-ins; bytes unchanged; strict grade
  HEADER_POLICY -> RELOCATION_MATCH). No header changed, no table line.
- Tracker: exactly the 3 expected moves (agree_pdb 34,232). pk, witness PASS. Claim tag `T1B10fist` (T1B10 itself is still running).
