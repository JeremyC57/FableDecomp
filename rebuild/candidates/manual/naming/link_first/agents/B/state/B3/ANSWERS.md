
## B_MTHREADVEC_1 review (main, 2026-12-20): sent back, one fix
Four of the five self spellings ARE in PDB name sets (grep -F on the full mangled name): empty 0x00A44930 (egor + fablewin),
back 0x00A44A70, pop_back 0x00A44A80, push_back 0x00A44C20 (fablewin at least). One PDB set = proven, so those four take NO
DESCRIPTIVE.tsv line. Their moves are then split_fixable -> agree_pdb (check what naming_status gives), and the README / notes must
not say "in no PDB name set". Keep the descriptive line only for _M_insert_overflow 0x00A44B40 if it is really in no set. Fix
DESCRIPTIVE.tsv, EXPECTED_MOVES.tsv and README, regate, and hand back as B_MTHREADVEC_2. Do the check for every name in later kits:
grep -F each full spelling in ghidra_out/egor_pdb_names.tsv, fablewin_pdb_names.tsv and egod_carved_names.tsv. Everything else in the
kit looked fine (OBJEQ/LEAFEQ pass, 6b 6/6 identical, LNK2005 gained 0).

## B_PDBSELF_1 review (main): committed. One note for later kits
0x006A75D0 is OUT of band (band = 0x00900000-0x00BFFFFF); your README called it in band. Main corrected it in the log. In later kits,
list any address below 0x00900000 or above 0x00BFFFFF under "out of band", with "in no pause file" checked.
