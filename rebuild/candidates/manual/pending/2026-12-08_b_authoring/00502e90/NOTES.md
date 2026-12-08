# 0x00502E90 CWorldMap::PopulateRegionWithVillagers (13622 bytes) -- B12A run 10 notes

## Lessons that apply
1. The acctC wfE10-15 draft (60 KB source) needs five opt-ins today's repo lacks (GETPDEF, GAYVILLAGERS, AICREATURE_RELATIONS,
   BUILDING_RESIDENCY, CREATUREDEF_SEX_TYPED; every other wfE10 opt-in is in the repo now). Ported add-only into hdr/ (README.md).
   With them the draft reproduces DIFFER(13587v13622) (fg 641 hunks; acctC metric 107 masked / 172 unmasked).
2. NOT LANDABLE as is: the draft's fitted `bool listCreatures = true` (and the helper's parameter) is contradicted by Ego_d's locals
   (p25S: Ego_d records only find_house / dont_populate_next_loaded_region / evil_apprentice / assigned_to_work_home as bools).
3. p25S plan still open: rename to Ego_d / FableWin locals (num_*_places_left, homes_to_villagers_map, men_shuffled, ...) and decode
   the line table against the depth-0 regions BEFORE device work. FableWin.pdb IS on the lane now (`$S/w22/b24b/00dc93f0/b9/FableWin.4k.pdb`,
   module world_map) -- p25S could not use it.
4. Retail TU layout is not compile order (p25S measured): do not fit devices to COMDAT placement.

## Run 10
- a0 (draft as is + overlay): DIFFER(13587v13622), 641 fg hunks (a0.diff). 1 grade.
- Parked without device work: a 60 KB source / 641-hunk row cannot be re-authored from FableWin text inside the remainder of this run's
  context. It needs a dedicated fresh-context run that starts from FableWin.pdb locals + statement order (the method that matched
  0x00DC93F0 / 0x00F0A960 / 0x00500540 in runs 7-9) and drops the contradicted listCreatures device.
