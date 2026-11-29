# HP14 units (2026-11-29): the four CTCPhysics virtual letters (F506-2) and MiniMap unit 3

The hand-back is in `pending/2026-11-29_hp14_handback/`, and the header is in `../2026-11-29_landing_hp14_header/`. The run batch dirs
are `2026-11-29_landing_hp14_{ctcpl_oncreate,ctcpl_resetposition,ctcpl_move,ctcpc_oncreate,minimap_3}/`.

## Landed (land_scripted, 8 rows, 0 held)
- **The four letters (NF506 V3_hold):** 0x007232E0, 0x00723320, 0x00723360 (CTCPhysicsLight) and 0x00724F80 (CTCPhysicsControlled).
  Each row defines `FABLE_RETAIL_CTCBASE` and `FABLE_RETAIL_CTCPHYSICSBASE_VIRTUALS` (RHP14-4), and each self becomes its UAE spelling.
  0x00724F80 now calls the PDB self `?OnCreate@CTCPhysicsStandard@@UAEXXZ` at 0x00724010. Its stand-in line is deleted, and T3 nf372
  (0x00724010) closes (T3_CLOSED.tsv in the ctcpc batch dir).
- **minimap_3:** 0x004374F0 (IsOpen), 0x00437840, 0x00437860 and 0x004378D0, the 0x00437830 form with no header change.
  - Its 6 CATALOG lines were applied first.
  - 2 table `add` lines. HP14's third add (`?IsActive@CDrawMiniMap@NPlayerGui@@QBE_NXZ` at 0x00643E09) is already in the table with
    another witness (0x0064E019). apply_table refused it as a duplicate and wrote nothing. The other two were applied alone
    (TABLE_CHANGES_as_handed.tsv keeps HP14's three).

## The coordinator's checks
- **Staleness:** orig/ and head/payload.json equal HEAD. HP14's 8 locks are released and its claim is closed.
- **T3:** only nf372 names a unit's work (0x00724010). Its unit column is not an address, so it did not reserve the rows; it is closed
  by hand (R504-3).
- **HP14-5:** no inline body in rebuild/include names IsOpen, IsMiniMapFinishedClosing, IsMiniMapActive or ToggleMiniMapCentering through
  `->` or `.` (grep), so the text-scoped census is enough.
- **pk_all with each row's own leaf** on the lander's object of the one strict-debt row (0x00724F80): 0 NEQ.
- **Tracker** against the dump after HP13: exactly the 9 moves HP14's dump stated, and agree_pdb is 31,891.
  - The four letters: agree_unverified -> agree_pdb.
  - 0x00724010: split_fixable -> agree_pdb.
  - The four MiniMap rows: split_fixable -> agree_pdb.
- **Re-witness (witness501)** of the 8 rows: 6 RELOCATION_MATCH, 2 MATCH; 0 missing pairs; the positive control reproduces 4 of 4.
- **Holds:** NF506's four V3_hold lines are closed.
