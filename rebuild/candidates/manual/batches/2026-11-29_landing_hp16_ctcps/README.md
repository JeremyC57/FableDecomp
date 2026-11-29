# HP16 landing (2026-11-29): 0x00724010 calls CTCPhysicsBase::OnCreate qualified, which closes 0x006B0780

The hand-back is in `pending/2026-11-29_hp16_handback/`, and rulings RHP16-1..4 are in BRIEF_NF_BATCH.md. The headers landed in the
commit before this one: three add-only HP16_DECLS opt-ins, 21 lines added and 0 removed. `2026-11-29_landing_hp16_minimap2/` is the
same landing.

## Landed (land_scripted, 1 row)
- **The change:** 0x00724010 `?OnCreate@CTCPhysicsStandard@@UAEXXZ` drops its local CTCBase / CTCPhysicsBase models and the
  `BaseOnCreate` stand-in. It now uses `engine/CTCPhysicsBase.h`, defining VIRTUALS + CTCBASE + GETMASS + HP16_DECLS above the first
  include, and calls `CTCPhysicsBase::OnCreate()` qualified.
- **Object:** one relocation changes, from `?BaseOnCreate@CTCPhysicsStandard@@QAEXXZ` to `?OnCreate@CTCPhysicsBase@@UAEXXZ`.
  The leaf is raw-equal (556 B). Strict HEADER_POLICY on both sides: warnings 11 -> 9.
- **Table:** 1 delete (the stand-in line). The PDB pair already has its line. `apply_table --dry` at HEAD gives delete 1, misses 0.
- **T3:** nf303's 0x006B0780 line is closed (`T3_CLOSED.tsv`, R504-3).

## The coordinator's checks
- **Staleness:** HP16's tree was 6e175a3cd2. orig/ and head/payload.json equal HEAD (fresh recheck.py payloads compare equal).
  HEADERS/ equals HEAD plus HEADERS.diff (0 lines removed).
- **The new opt-ins:** no HEAD row or test defines any HP16_DECLS macro, so every existing includer preprocesses the same. Only the
  three unit rows define them.
- **GetWorldMap's address:** the declared spelling `?GetWorldMap@CTCPhysicsBase@@IAEAAVCWorldMap@@XZ` is 0x006AF620 in
  reloc_bindings. The const twin `IBE...` is 0x006AF630.
- **Locks and claim:** HP16's three locks were released and its claim closed before the lander ran. The first run held the row on
  the open claim; that batch dir was moved to scratch and the run repeated.
- **pk_all `--leaf=?OnCreate@CTCPhysicsStandard@@UAEXXZ`** on the lander's object: the `# leaf` line names the self. 20 NOADDR
  copies, 0 NEQ, none leaf-referenced.
- **`??_7` / `??_R` / `??_G`:** 0 in the lander's object (llvm-nm), matching HP16's HEAD read (RHP16-4).
- **Tracker** against the dump after NF509: exactly the stated moves, agree_pdb 31,900 -> 31,902:
  - 0x006B0780: split_fixable -> agree_pdb (here);
  - 0x00437930: split_fixable -> agree_pdb (minimap2).
- `BaseOnCreate@CTCPhysicsStandard` has 0 hits in rebuild/oracles and rebuild/src.
- **Re-witness** of all 3 HP16 rows: 2 RELOCATION_MATCH, 1 MATCH; 0 missing pairs; the control reproduces 3 of 3.
- **HP16's one read-only `git log -1`** in setup (a departure from RHP4-7) is accepted and recorded here.
- **Rulings:** RHP16-1 lets the slot-52 call read `IsImmoveable()`, the name of 0x00724C40's landed self.

## Debt and holds
- **Closed:** DEBT `callee_standin_kept` for 0x00724010.
- **New:** HP16's DEBT lines (flat-view HP16_DECLS, strict HEADER_POLICY 9 lines, test flat copies).
- **HOLDS:** the GetSubDef route-2 pilot gets one retry (RHP16-3). 0x006AFDE0's QAE -> QBE name fix needs a census plus a unit.
