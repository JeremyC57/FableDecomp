# Run 6 (B12A, 2026-12-08) -- best v/L1.cpp DIFFER(2445v2412) 106 hunks (5 grades total)
- Overlay CEnvironment.h still additive over today's repo header; baseline regrade L1 unchanged.
- New tools here: fas.py (<src> <outdir> <func>: /FAs listing with the overlay; prints nothing itself, read fa/<tag>/x.asm `_x$ =`
  lines; esp offset = 0x98 + 16 + off) and slotmap.py (<obj> 00500540 <sym>: our [esp+X] v retail [esp+Y] over aligned
  instructions). Frame size is the same (0x98); the residue is slot ORDER. Ours (depth 0): region_maps 0x20, pload_object 0x24,
  index*0x58 CSE temp 0x2c, level_files 0x30, section_names 0x4c, engine 0x58. Retail: pload_object 0x20, level_files 0x28,
  index*0x58 temp 0x40, section_names 0x50, engine 0x5c, pregion_def CDefPointer 0x14 (ours 0x10).
  By the packer rule (MATCHING_PLAYBOOK "Frame packer": density w*1000/size descending) retail's index*0x58 temp has a LOWER density
  than level_files, ours higher -> retail's IL references Regions[index] fewer times, or level_files more (e.g. a back()/reference
  form of the CLevelFiles fill reads level_files more often). Next: run the hand886 packer trace (pending/2026-11-08_linux_hand886_wip/
  tools8/phook.py + pack.py; paths inside need re-pointing) on L1 to get every node's weight, then pick the source form that flips
  the temp below level_files.
- FableWin.pdb (fw_mod.txt line 19151) frame for the record: function scope region_maps -72, visible_maps -68, level_files -64,
  pload_object -44, engine -36, section_names -32 (/Od VC10 layout, not VC7.1's).
# 0x00500540 CWorldMap::LoadRegion -- B12A run 5 (2026-12-08); best v/L1.cpp DIFFER(2445v2412) 106 hunks; 4 grades
Lessons applied: regrade the newest draft first (acctB_large 2026-11-26 compiles on today's headers: 2460v2412; the codex_released
closest version is SRC_FAIL); FableWin bodies for inline wrappers; FableWin.pdb locals / scopes before frame-layout work.

- L0 (acctB_large draft, unchanged): DIFFER(2460v2412) 109 hunks. Front residue: SetRegionTheme / SetTheme were declaration-only calls.
- L1: overlay CEnvironment.h FABLE_RETAIL_CENVIRONMENT_SETREGIONTHEME_INLINE (FableWin 0x01C87BD0 / 0x01C87C10 bodies over SetThemeWeight
  0x006B3600) + FABLE_RETAIL_CENVIRONMENT_SETTHEMEWEIGHT: DIFFER(2445v2412) 106 hunks; the theme block now matches retail's instructions;
  what is left is mostly frame-slot offsets (retail [esp+18h] = 0 and engine at [esp+60h], ours +14h / +5Ch; region index*0x58 at
  [esp+40h] v ours [esp+2Ch]) and the CLevelFiles fill.
- FableWin.pdb (module 486, `llvm-pdbutil dump -symbols -modi 486` on the 4k repack -> fw_mod.txt; FableWin LoadRegion 0x01C86780, 3984
  bytes; fw.txt / fw_named.txt / fw_tail.txt): function scope this, index, load_type, load_navigation, region_maps, visible_maps,
  level_files, pload_object, engine, section_names; block {pregion_def, {n}, {camera_pos, ptcd_emitter}, {phero, {ptcd_emitter}}};
  {c1, {thing_filename, pmap_file, pthing_file}}; {c1}; {thing_manager, {val}} (the last is a later-build error-flag MessageBox +
  UnloadRegion tail that retail does not have). No `last` local: FableWin fills the pushed CLevelFiles through level_files.back() four
  times, and opens with an ASSERT (DoErrorMessage) + GFOutputDebugString that retail does not keep.
- L2 (back() x4 + camera ptcd_emitter at the camera-block level, PDB name) and L3 (back() x4 only): both DIFFER(2460v2412) 132 hunks
  (worse: VC7.1 does not CSE back() across the CCountedPointer assignment calls, so retail kept a pointer / reference -- a TLC-era form
  the later FableWin build does not show). Keep L1.
- Next: work the frame layout from the PDB scopes (declaration order of engine / level_files / region_maps / section_names /
  pload_object against retail's slot order), then the CLevelFiles fill form (reference local v pointer). Local names: use the PDB's
  (ptcd_emitter) once the layout is settled.
