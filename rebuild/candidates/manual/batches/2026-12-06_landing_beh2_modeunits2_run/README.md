# BEH2 modeunits2 run: 3 NCreatureMode ctor respells (2026-12-06, Account A)

Drained 0x007413C0, CarryingPlateStand 0x0073FC10, SitFloor 0x0073FF70 move to `??0CModeX@NCreatureMode@@QAE@AAVCThing@@@Z`
(both PDB name sets + type records). Leaf bytes raw-equal to HEAD; strict now RELOCATION_MATCH (HEAD: HEADER_POLICY).
land_check (`checks/`): pre OK; land 3 / 0 held, multi-target 22 -> 22; HAND rewitness (`??_7CModeSitFloor@@6B@` -> 0x008AC3C0, which
still emits it) applied; relabel applied; 2 descriptive_names.tsv lines removed; tracker exactly the 4 expected moves (agree_pdb 33,358);
rename OK; witness 0 of 4 missing, control 3 of 3. pk: the same `??_GCAnimFilterBase@@UAEPAXI@Z` EQ_AMBIG copy as the modeunits run
(EQ at equal length vs 0x00834CD0, NEQ vs the 29-byte 0x0041CCE4 / 0x00429A45, leafref n / reach n): R-WFB1-AMBIG, accepted.
Held units (HELD_UNITS.tsv): IceTroll 0x00743BE0 and JackOfBladesFlash 0x008D7E60 (landed dtor rows define the ctor as a vftable
harness), Intangible / DragonFlying (base owner 0x0073EAC0, T3 nf298), HoverNormal (0x008EAC40 self still `PAVCThing`).
