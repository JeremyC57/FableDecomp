# Landing BEH9 b3 (2026-12-06): five Allocs BEST AFTER rs1, and the rulings on BEH9's questions

0x009026E7 MazeRangedCombat, 0x00902318 ButterflyWander, 0x008FF80E FireflyWander, 0x009021F9 MinionSitAtHome, 0x00902E3B PodiumEmoteNeutral:
RELOCATION_MATCH under strict headers and strict leaf, test PASS, no second spelling; R1 implicit ctors (both PDBs: compiler-generated).
Their vftables bind spellings that `2026-12-06_landing_beh9_rs1` created, so they landed after it. Headers (add-only, landed with b1):
`FABLE_RETAIL_CAISTATEGROUP_MAZERANGEDCOMBAT_VIRTUAL_MODEL` (new branch; the existing branches moved under its `#else`, byte-identical for
every includer) and `FABLE_RETAIL_CAISTATEGROUP_MINIONBEHAVIOURCROWDBASE_R1_IMPLICIT_CTOR`. Coordinator object check (`objcheck9.py`, every
`.rdata` relocation): 0 problems.

## Rulings on RULINGS_NEEDED.tsv
1. **CThingMarker 0x0052AD00: ruling 9 decides; held.** The NF532-4 identity waiver is about pick-any function copies; ruling 9 is about what an
   emitted vftable says. The landed 0x0083D460 Create object carries the same short vftables with the wrong slot 2 / 3 spellings, which is
   debt, not a licence. Fix CThingMarker's (and its base's) virtual model to retail's full slot list in the PDB spellings as an add-only
   opt-in, then regrade 0x0083D460 and 0x0052AD00 together (one run plus a BEST AFTER row).
2. **0x00A36F70 = `?CanAllocateClassInfo@CClassFactory@@QBE_N_N@Z`: accepted** (Ego_r + FableWin name sets; Ego_r.exe's `??2CThing@@KIPAXI_N@Z`
   calls it; CThingManager's RTTI base is CClassFactory). Respell run: the landed placeholder self `?M@C00a36f70@@QAE_NH@Z` and a table
   `replace` of `?CanAllocateThing@CThingManager@@QAE_N_N@Z` (witness 0x004C7380). Queued `PRIORITY beh9`.
   CThing::Alloc 0x004CD4D0 inlines `??2CThing@@KIPAXI_N@Z`, which retail also has out of line at 0x004C7380 (bound, witness 0x00527320).
   Do it the way retail did: if FableWin flags the operator inline, define it inline through a CThing.h add-only opt-in; if not, the two share
   a TU, so use the unit form with 0x004C7380 as the owner row.
3. T3-reserved rs1 rows: held (see `2026-12-06_landing_beh9_rs1/README.md`).
