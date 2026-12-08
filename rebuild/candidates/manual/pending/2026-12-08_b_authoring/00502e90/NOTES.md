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

## Run 11 (B12A) -- FableWin re-author
Tools: an/an.py <tag> (reads the obj fg left; esp-masked residue + per-segment counts; run after a ONE-variant fg call),
an/slots.py <tag> (retail->ours frame-slot map), fw/fw_cond.txt (FableWin listing, asserts collapsed, slots named), fw/rng.py <lo> <hi>
(FableWin range by function offset), fw/scopes.txt (FableWin locals + scopes with block offsets).
Baseline a0: unmasked 641 hunks; esp-masked 175 hunks / 448 instr; frame 0x194 both; 45 of 1004 aligned slot refs equal.
Anchor table (retail push of "PopulateRegionWithVillagers N" / FableWin push / draft line):
 1 0x503096/+0x47b/l405  2 0x503362/+0xb72/l464  3 0x503714/+0x12ec/l550  4 0x5039a2/+0x148e/l567  5 0x503cb5/+0x1a0f/l601
 6 0x503f42/+0x1c7c/l617  7 0x504144/+0x1e08/l632  8 0x504352/+0x1f91/l647  9 0x504542/+0x2138/l667  10 0x5046a7/+0x22d0/l683
 11 0x504952/+0x264b/l722  12 0x505004/+0x36c7/l818  13 0x5051e2/+0x3a91/l851  14 0x505472/+0x40f6/l895  15 0x505768/+0x440e/l947
 16 0x505842/+0x45b9/l957  17 0x505a32/+0x4945/l1018  17.5 0x505b72/+0x4b91/l1036  18 0x505cf4/+0x4de1/l1057  19 0x506122/+0x5aeb/l1129
a0 per-segment masked hunks/instr: 1:3/5 2:29/62 3:6/23 4:6/27 5:1/3 6:6/15 7:6/15 8:8/19 9:11/26 10:10/16 12:3/4 13:29/85 14:19/88 15:12/19 17:1/1 17.5:3/5 18:9/11 19:9/16
g1 (listCreatures local -> literal true, FableWin pushes 1 at sites 9/10): DIFFER(14051v13622), masked 240/1141: all 8 helper sites
  expand (retail calls 0x004FF750 only at servants 0x504643 / apprentices 0x5047F2). Inline trace (inl/tr.sh, inl/g.py; c2 hook,
  not a grade): with a literal bool the site gets constant-arg savings sav[1]=102 -> sc 29 < T 74; the local removed them (sc 214).
  So listCreatures was an inline device. Sites 3-5 and 9-10 have identical sav/f, so no /d2inlT value can split them.
  The split is the regime-0 caller-size penalty (MATCHING_PLAYBOOK: pen = sz*(a+g)/18000 when a+g > 9000, cmp 2328h, no flag):
  g1 site 9 at a+g = 99+8247, site 10 at 99+8818; retail needs site 9 > 9000 and site 8 (g 7702) < 9000 -> retail's caller IL is
  ~+655..+1200 tuples larger than ours. Candidate evidenced source: FableWin's 27 DoErrorMessage asserts (fw/asserts.txt), whose release
  form is the fable_assert.h dead arm (FABLE_RETAIL_ASSERT_DEAD_ARM: IL the front end emits and c2 deletes, counted in g).
  Evidence the arms are dead in retail: BuildingHasVolume (FableWin +0x1576, assert line 4759) is never called in retail.
g2 (trace only so far): first loop in FableWin form (find_house / sim_building_def / const_iterator via PeekVillagePeople opt-in,
  for-scope macro): +73 initial g; site 10 at a+g 8993.
g3..g6 (traces, then g6 graded): FableWin's 22 non-success asserts as dead arms (+444 initial g), buildings loop in FableWin form
  (for-scope macros, ptc_buyable_house = NULL in the if, two scoped empty_places, ptc_thing_owner, games_it const_iterators; new
  overlay opt-in FABLE_RETAIL_CTCVILLAGE_PEEKVILLAGEBUILDINGS), fill loop as FableWin's `while (num_home_places_left)` with
  total_people / males_left / ret / num_warehouse_workers_left_last, sexuality + work-home loops as FableWin's
  `pvillager_vector = &men; do { ... pvillager_vector = (== &men) ? &women : &children; } while (!= &children)` with
  assigned_to_work_home / pwork_building / homes_it / next_it.
  Trace: site 9 a+g = 8901 (g6), still < 9000 -> sites 9/10 still expand. ~+100 more caller IL needed; the unconverted FableWin
  blocks (men_shuffled/ptc_talk, seg 14 i/spaces, seg 15 n, seg 16 president/it2 x2, guards new_guard (no `n` loop), ghosts
  `long ghost`, seg 18 num_people_in_house / ptc_owned_entity / ptc_dummy_villager / work_building x2, seg 19 creature/ret)
  are where it should come from. Do NOT exceed: site 8 must stay < 9000 (g6 site 8 at 8257+99: margin ~640).
  g6 graded DIFFER(13891v13622): masked 234/1100; pre 13/80 + seg1 17/29 (esi/edi swap of the def pointer in the prologue).
g7 = g6 with the draft's constant-folded first loop: DIFFER(13779v13622), masked 201/982, pre 2/2, seg1 3/5. So the FableWin
  find_house / sim_building_def first loop swaps the prologue registers under today's (wrong) 9/10 split. Not decided: re-test
  once the split is right (the split adds/removes two big expansions and their temporaries, frame 0x19c v retail 0x194).
State: best on record stays a0 DIFFER(13587v13622) (not landable: listCreatures). Landable direction = g7 (no fitted local; dead-arm
  asserts per fable_assert.h). Next run: convert the remaining blocks above from fw/fw_cond.txt + fw/scopes.txt, trace each with
  inl/tr.sh until site 9 a+g > 9000 and site 8 < 9000, then grade; only then work the RA/frame residue segment by segment.
Inferred forms to report if they survive: FABLE_RETAIL_ASSERT(!"<message>") for FableWin's message-only DoErrorMessage arms
  (lines 4608/4613/4620/4898: no condition string; modelled as a constant-false dead arm).
g8 (trace only) = g7 + FableWin guards / ghosts (`if (Guard) while (num_guards_left > 0) {..; --}`, `long ghost = ternary`):
  initial g 3348, site 9 a+g 8817 (g7 has the draft first loop: the FableWin first loop is worth ~+75 g, its guard-branch message
  arms a few more). Per-change g deltas measured: first loop +73, 22 dead arms +444, buildings loop +44, fill loop -6, do/while
  loops +16. Run ended here (context); 4 grades on the row (a0, g1, g6, g7).
