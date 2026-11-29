# NF508 landing (2026-11-29): the tavern unit, V6 and P4, 8 rows in 3 runs

The hand-back is in `pending/2026-11-29_nf508_handback/`, and rulings R508-1..5 are in BRIEF_NF_BATCH.md. The batch dirs
`2026-11-29_landing_nf508_{v6,p4}/` point here.

## Landed (land_scripted, 0 held)
- **TAV (1 unit, 6 rows):** 0x005EA010 `?UpdateValues@CTCTavernGame@@UAE_NXZ` (Q -> U) with its five callers 0x007D0850, 0x007D4410,
  0x007D5730, 0x007D6F70 and 0x007D8AB0. One table `replace`.
- **V6 (1 row):** 0x008EA220 `?FrameUpdate@CModeStrafe@NCreatureMode@@UAEXXZ` (Q -> U).
- **P4 (1 row, F506-4 second datum):** 0x00406E30 reads 0x013CAA28 through `CTBaseSingletonNoDefaultAlloc<CDriveManager>::Get`. The
  stand-in global is still bound by 0x00407040, 0x004A2D70 and 0x004A05C0. So its table line is a `rewitness` to 0x00407040
  (HAND_TABLE_CHANGES.tsv, dry run first), not a delete. 0 moves: the datum stays split.

## The coordinator's checks
- **Staleness:** orig/ and head/payload.json equal HEAD. NF508's locks are released and its claim is closed.
- **T3:**
  - nf297 names 0x00406E30 in its unit column. It was pulled for the P4 run and restored, and the queue ends byte-identical.
  - nf321 (0x00406F70) only mentions a neighbour.
- **Census (R508-1 / R508-2):**
  - No row that changed after NF508's census stamp is in its 293-row census set. The one header change (CTCPhysicsBase.h) was
    re-keyed by NF508.
  - None of the four outside tests that name the classes includes a unit row's file.
  - gcen508 preprocesses each row with its own defines. Its presence match also counts string literals, which only adds rows.
- **Leaf grep:** no landed row outside a unit carries a self the units gain. P4's two added pick-any names are no row's Leaf.
- **pk_all with each row's own leaf** on the lander's objects for the 8 strict-debt rows: 0 leaf-referenced NEQ. The five tavern callers
  each carry one NEQ copy that the leaf does not reference.
- **Tracker** against the dump after HP14: exactly 0x005EA010 and 0x008EA220, agree_unverified -> agree_pdb. agree_pdb is 31,893.
- **Re-witness** of the 8 rows plus 0x00407040: 9 RELOCATION_MATCH, 0 missing pairs. The positive control reproduces 15 of 15.

## Holds
- 0x008EA220's line is closed.
- 0x007498E0 is reworded to R502-2 / F508-1: its stand-in GetDef copy. The pk TSV is in `2026-11-29_research_r502_copies/pk/`.
- 0x009D5EE0 is reworded to D-e / R508-4 (NF509 item 2).
