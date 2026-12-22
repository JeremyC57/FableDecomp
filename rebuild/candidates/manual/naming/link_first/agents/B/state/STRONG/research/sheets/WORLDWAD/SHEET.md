# WORLDWAD: 00502170 calls 00501d30 CWorldMap::GetLevelFilesFromWorldFile
- Home 00501d30 is right (PDBs) and not edited. 00502170 CWorldMap::CreateWorldLevelWad is landed RELOCATION_MATCH with a stand-in callee.
- With the right callee, declared or in one unit, it gives 404 v 383 (SR11/try/wad_decl_00502170 and wm_00502170): the address of the local vector escapes through vector<CWideString>::resize 00412b70.
- Next step (from SR11, not tried): a shared body of that resize in stlport/fable_containers.h, visible in this unit, plus the shared CWorldMap.h and CWADBank.h models. The body has to equal 00412b70, or it leaves a differing copy.
- The caller is also named by the pending kits P2_BF_1 and CX1_PDBSELF_2.

STATUS: OPEN (needs the shared resize body and a trial)
