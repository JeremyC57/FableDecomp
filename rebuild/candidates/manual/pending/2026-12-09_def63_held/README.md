# DEF63 held work and resume notes (2026-12-09)

Agent DEF63 (brief `pending/2026-12-06_alloc_factories/BRIEF_DEF63.md`) landed ten runs, 60 rows (batches/2026-12-09_landing_def63_*):
- the eight nB1 script families: steal, follow, wait, dig, picklock, givechest, openchest, watch;
- hover1 and hover2.

- **Held:** Steal Main 0x00EEBDF0 (held/steal_main/). It is ported and graded, but its landed test holds an 80-character all-zero literal that
  land_check's HEX_RUN screen rejects (F63-1; GOTCHAS).
- **Debt (AGENT_DEBT.tsv):**
  - The Mains of Follow 0x00EEA020, Wait 0x00EEA460, Dig 0x00EEA7C0, Picklock 0x00EEB7B0, GiveChest 0x00EEC410 and OpenChest 0x00EEC890 model
    their class on a base neither PDB gives, so each needs a body re-port.
  - FollowThread 0x00EEA240 has no row yet.
  - WatchForHeroDeath 0x00EE8FE0 still uses a local CScriptBase stand-in.
  - The comment lines joined in engine/NCreatureMode_CModeHoverBase.h (hover2 record).
- **Not reached (rest of `PRIORITY beh71`, then `PRIORITY nfb21`):**
  - The other ~18 CModeHoverBase rows. They need the hover predicate classes, STLport find_if and the animation-queue members in the header.
  - 0x00743DB0: a new row, the CModeWalkInAllDirections(CThing&) ctor. It needs a catalog line and a test.
  - 0x008E3720, and beh66..beh60.
  - All of nfb21: D-NFB17-1, D-NFB17-2, 0x00519F50.
- **Flags:** F63-1; F63-2 (the 0x00743DD0 file name says "CModeBase").
