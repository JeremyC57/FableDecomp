# NF504 i1 landing (2026-11-29): CheckForRod / CheckForFish, an identity fix (R504-2)

0x00E81A60 was a second definer of `?CheckForFish@CFishCompOrganiser@@QAE_NXZ`, with the same name as 0x00E81AD0 (one LNK4006 at
HEAD). Its own PDB name is `?CheckForRod@CFishCompOrganiser@CV_FishingCompetitionScript@NScript@@AAE_NXZ`.

**Identity, two sources (R504-2):**
- **Object order:** Ego_r register_scripts.obj has CheckForRod (4517) before CheckForFish (4519), and FableWin has 4843 before 4846.
  Retail has 0x00E81A60 before 0x00E81AD0; the sizes tie.
- **Content:** 0x00E81A60's body loops over `FishingRodsInGame` (rod defs) and 0x00E81AD0's over `FishTypesInGame` (fish defs). The
  coordinator read this in both row texts.

The two agree. Both rows move into NScript::CV_FishingCompetitionScript, and 0x00E81A60 is renamed CheckForRod (private). Each is its
own unit; duplicates go 1 -> 0. Catalog: both relabelled. Tracker against the hs landing: exactly 2 split_fixable -> agree_pdb.
