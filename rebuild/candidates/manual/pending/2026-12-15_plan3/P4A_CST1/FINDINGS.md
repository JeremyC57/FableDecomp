# P4A_CST1 findings (round 23)

1. **6b is the limit of the template unit, not the port.** All 29 measured ports (20 simple, 8 container, 0x004ACF90) are BYTES EQ to HEAD.
   But any landed binder that still spells its own local CThingSearchTools model inlines the template body and emits a pick-any copy of the
   new PDB self. 6b compares that copy with comdat_cmp; the binder's copy differs (different local filter / list models), so the row stops.
   Cheap pre-screen before staging: compile each binder that defines the new self and cmpc its copy against the row's (copies.py). It
   predicted every 6b stop of runs 1 and 2. The 18 stopped rows need their binders ported onto engine/CThingSearchTools.h first (or the
   NF562 shared-body route), one binder kit per family.
2. **LEAFEQ map comes from rows.tsv columns 5/6, not RENAME.tsv.** A callee rename in a leaf (here PeekTypeList stand-in -> PDB) must be a
   map pair in LEAFEQ.tsv columns 4/5, or 7d stops with "leafeq".
3. **S2_CST-5 opt-ins still needed:** FIRSTLEAFTHING_DECL and BESTLEAFTHING_DECL (their only rows were dropped here). The C7 rows
   0x00685EE0 (binder 0x00684210) and 0x00914AA0 (binder 0x00914C60) are the simplest next users.
4. **Pending folder overlap:** S2_CST's pending folder still stages engine/CThingSearchTools.h identical to the landed HEAD. If the queue
   compares head_sha1 for that path, land P4A_CST1 after S2_CST is retired from pending.
5. **C7 natural respells can be PDB names.** For C7 split_unknown rows, check `ghidra_out/egor_pdb_names.tsv` / `fablewin_pdb_names.tsv`
   column 2 for the Methods -> Class respell before treating the row as descriptive.
