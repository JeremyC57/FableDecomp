# NAVSECTION: 004fe630 calls 0099f2e0 CCharString::LoadFromFile
- Home 0099f2e0 is right (both PDBs) and not edited; fourteen rows bind it right, only 004fe630 binds a stand-in.
- 004fe630 is landed RELOCATION_MATCH on row-local classes in namespace X_004fe630. Ported to the shared headers it gives 453 v 440 bytes (SR12/recipes/partial_004fe630.cpp, ten spellings, best 453): c2 keeps the set parameter in ebp and spills the loop counter; retail keeps the counter in ebp.
- Everything else of the port is settled: right self and callee names, no differing copy, header opt-ins exist (fable_string.h, CAFile.h, CWorldMap.h).
- Not tried: the pair / set types of the row-local version one by one on the shared CCharString, to find which type moves the register.

STATUS: OPEN (no equal spelling with the shared classes yet)
