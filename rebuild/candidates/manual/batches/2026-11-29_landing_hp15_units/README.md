# HP15 units (2026-11-29): the four CCombatSequenceDef rows, two IS_THING_ALIVE copies, MiniMap unit 4, 0x007232E0's direct base call

The hand-back is in `pending/2026-11-29_hp15_handback/`, and the headers are in `../2026-11-29_landing_hp15_header/`. The run batch dirs
are `2026-11-29_landing_hp15_{csd_assign,csd_models,r502_007e00d0,r502_008d29c0,minimap_4,ctcpl_oncreate_direct}/`.

## Landed (land_scripted, 12 rows in 6 runs, 0 held)
- **csd_assign (0x00461D50):** moved onto engine/CCombatSequenceDef.h's retail class.
  - Strict goes HEADER_POLICY -> PASS.
  - It now binds 0x00461DA1's FableWin-only vector `operator=`, so 0x00461DA1 gets a descriptive_names line (RHP15-1).
  - One table `replace`. T3 nf303's 0x00461DA1 line closes (RHP15-3, T3_CLOSED.tsv in that dir).
- **csd_models (0x0046C6F0, 0x006EC4F0, 0x0044C72B):** the row-local models are replaced by the header. Objects are identical to HEAD
  (RHP13-2). The leaf-referenced NEQ copies that 0x006EC4F0 / 0x0044C72B also had at HEAD are in HOLDS.tsv.
- **r502_007e00d0 / r502_008d29c0:** each row's IS_THING_ALIVE stand-in body is rewritten in engine/ThingAlive.h's shape, so the copy
  goes NEQ -> EQ. The rows also carry their earlier self respell (R506-4 / HP11's held rows). Their R502-2 hold lines are closed.
  0x008D29C0's EQ copy is strong, and duplicates the landed self 0x0040DCE0 at HEAD and new: a debt line.
- **minimap_4 (0x00437660, 0x00437D00, 0x004379B0, 0x00437A10, 0x00437A00):**
  - Its 3 CATALOG lines (six fields) were applied first. 4 table `add` lines.
  - HEAD's 4 `Run@T` stand-in duplicates go.
  - 0x00437A10 keeps its `enum EXboxControllerButton;` forward declaration: under `_MSC_VER` no header defines it (RHP15-5).
- **ctcpl_oncreate_direct (0x007232E0):** a qualified `CTCPhysicsBase::OnCreate()` binds the PDB self at 0x006B0780. One table `delete`.
  0x006B0780 narrows from 3 spellings to 2; HP16 item 1 takes the last rival.

## The coordinator's checks
- **Staleness:** orig/ and head/payload.json equal HEAD. HP15's 12 locks are released and its claim is closed. NF509 holds none of the
  rows.
- **T3:**
  - nf306 (0x0040DCE0) names 0x008D29C0 only in its reason text.
  - nf303's 0x006B0780 line stays open; its address column is not a unit row.
- **Table files:** each was dry-run first (apply_table `--dry`), 0 misses.
- **Objects (RHP15-4):** the coordinator compiled the four csd rows at HEAD and compared them with the lander's objects.
  - 0x0046C6F0 / 0x006EC4F0 / 0x0044C72B are symbol- and section-identical.
  - 0x00461D50's symbol difference is exactly the stand-in `??4CActionRegisteredTypeVector` out and the PDB vector `operator=` in,
    with no `??_7` / `??_G` name. Its two section lines are the relocation naming that symbol.
- **HP15-2:** the rebuild/include hits for MsgIsHitBySpecialAbilityFrom are quest-script calls through `CScriptThing Me`, which cannot
  bind the CGameScriptThing override.
- **pk_all with each row's own leaf** on all 12 lander objects:
  - 0 leaf-referenced NEQ except the two identical-object rows (RHP13-2);
  - the two IS_THING_ALIVE copies read EQ (0x0043DBD0 pick-any, 0x0040DCE0 strong).
- **Strict scan** of every row naming CCombatSequenceDef: 0 rows still carry a CCombatSequenceDef warning. The class's
  `local_model_not_ported` debt line is removed.
- **Tracker** against the dump after NF508: exactly the 8 stated moves. agree_pdb is 31,900.
  - The five MiniMap rows: split_fixable -> agree_pdb.
  - 0x007E00D0: agree_unverified -> agree_pdb. 0x008D29C0: rtti_identified -> agree_pdb.
  - 0x00461DA1: split_fixable -> agree_descriptive (one spelling).
  - 0x006B0780 stays split_fixable at 2 spellings.
- **Re-witness** of the 12 rows: 12 RELOCATION_MATCH; 0 missing pairs; the positive control reproduces 158 of 158.
