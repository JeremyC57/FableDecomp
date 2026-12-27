# Open work, found by CB4 24 Dec 14:46: callees named with a signature that no PDB has (to go with ED1's SIG_1)
006d73d0 (QBE, PDB ABE), 00be5bb0, 0099b800 (PBG, PDB PB_W), 00b50c60, 00b5a0b0 (PAV, PDB ABV), 00b24500, 0044fc00, 004498c0, 00449910 (pointer, PDB reference), 00686db0, 00820b80 (J, PDB _N), 00b21a00, 00b21dd0 (PAV, PDB ABV)
Main's look: 00be5bb0, 0044fc00 and 00820b80 have the PDB's own name in self_symbols.tsv, so there the callers spell it wrong, not the home. 0099b800: ALL of HEAD spells wide text PBG (unsigned short); not a row fix, a project-wide choice.
24 Dec 15:45, CB4: 006d73d0 GetExperienceFallbackMultiplierForMultiplier is landed public (QBE), both PDBs private (ABEJJ@Z); 5 callers, among them 006d7f20 006d80e0 006d86d0. Home and callers together.
