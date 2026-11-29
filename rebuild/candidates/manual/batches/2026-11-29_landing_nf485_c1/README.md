# Landing nf485 c1 + c2 (Account A, 2026-11-29): 14 T1 callers onto their PDB names (agree_pdb 31,131 -> 31,139)

Hand-back: `pending/2026-11-29_nf485_handback/` (NOTES, STATUS, RESEARCH, NAME_FIXES, RULINGS_NEEDED, TRIAGE). Tools:
`naming_batch/agent_tools/nf485/` (ast485 locator, abicut485, dtorid485, strictpair485, master485, open485, status485).

## Rows
- **c1 (8):** 00595582, 006AC910, 006C9350, 007E5230, 007ED170, 007FBE50, 00934920, 0095B280 (gen15 rows and the two prechecked q2 tests).
  007ED170 / 007FBE50 / 0095B280 rely on R485-1 (locator flag), 006AC910 on R485-3 (arguments in PDB order).
- **c2 (6):** 00746EB0, 0078954D, 00799120, 0083F640, 008F7BD0, 00BDC4F0 (hand respells, "declaration shares its line" family).
  00799120 relies on R485-4 (bodiless class after a forward declaration, member call).

## Gates (NF485)
vland HEAD = new at one path, objgate ALL_EQ with `.drectve` equal, name_gate NO_WORSE, pk 0, /FORCE link (duplicates unchanged; the new
unresolved names are renames of data names unresolved at HEAD, linkv PASS), xrcheck / xr2 0 bad, compiled census, and the **r449d strict
check** HEAD v new: no landed row flips (0x0057462C did, and is held in c2_hold).

## At landing
NF485's 14 locks released; land_scripted.py 8 / 8 and 6 / 6 PASS (no `; target` marks, so every graded symbol was checked); table 12 deletes
+ 1 add (0 misses), HAND 3 rewitness (0 misses). No row object of either batch names a deleted spelling. Tracker: agree_pdb 31,139, T1 1,696
(8 targets split_fixable -> agree_pdb), NF485's dry run.

## Research (no edits; RESEARCH.tsv)
- R481-3 cut (callee `ret N` v parameter bytes, VC7.1 fastcall rule): 41 BOTH / 8 P_FITS / 4 P_FITS_REG / 2 UNKNOWN / 0 witness-only, so no
  proven name is in doubt; the BOTH / P_FITS lines go back to the generator.
- R481-7: the CMode* / CLevelLoader / CInputProcess destructor lines are normal base-destructor calls (names stand). Proposed mislabel:
  0x004E0D7E = `??1CBossDef@@UAE@XZ`, 0x004E424B = `??1CHeroMorphDef@@UAE@XZ` (the real ~CPatchTesselationEdgeStrip is 0x00BFC410):
  needs the vftable / label_trust check before a gated batch.
- R481-11: 0x0041A3F0 = GetDVDMusicDir, 0x0041A3D0 = GetHDMusicDir (call order in RegisterMusic and both donors, TU order); the landed
  caller 0x0042DED5 is the one to respell, after a body check. Not applied at this landing.
