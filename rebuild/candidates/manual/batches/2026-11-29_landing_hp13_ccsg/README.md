# HP13 units (2026-11-29): CCombatSequenceGeneric's 7 rows, the two MiniMap units, 0x0082CD00 and the CEngineLandscapeRenderer `??_7` definers

The hand-back is in `pending/2026-11-29_hp13_handback/`. The header commit is `../2026-11-29_landing_hp13_csd/`. The batch dirs
`2026-11-29_landing_hp13_{minimap,small}/` point here.

## Landed (land_scripted, 14 rows, 0 held)
- **hp13_ccsg (7 one-row units):** 0x008B0660, 0x008B0670, 0x008B0680, 0x008B0690, 0x008B06B0, 0x008B06E0 and 0x008B0700. Each moves
  from a stand-in onto CCombatSequenceGeneric.h's retail branch, HP11's `_VIRTUALS` list, CCombatSequenceBase.h's retail branch and the
  new CCombatSequenceDef.h. Each self is now its PDB override.
- **hp13_minimap:**
  - Unit _a: 0x00644179 (`?IsFinishedOpening@CDrawMiniMap@NPlayerGui@@QBE_NXZ`, now const) with its caller 0x00437830.
  - Unit _b: 0x00643E52 (`?GetRingAlpha@CDrawMiniMap@NPlayerGui@@QBEEXZ`, from a free fastcall stand-in to a member) with its caller
    0x00437880.
  - CATALOG lines first: 0x00437830's name and Module, 0x00437880's Module, 0x00643E52's Module. Two table `add` lines.
- **hp13_small:**
  - 0x0082CD00: `SMember10_14` becomes CSurface, after Ego_r's CMinimapData. One table `delete`. With it come the two descriptive removals
    (0x009F2E40 / 0x009F2E50, RHP12-1) and the close of T3 nf303's 0x009F2E70 line (R504-3, T3_CLOSED.tsv).
  - The celr unit: `FABLE_RETAIL_CENGINELANDSCAPERENDERER_VIRTUALS` on the two `??_7` definers 0x00B67920 / 0x00B69000. No code byte
    changes, and all 13 slots read retail.
- **self_symbols:** the lander wrote the 14 rows' lines. 0x00B676A0's line (HP13's SELF_SYMBOLS_ADD) is added; its Leaf line agrees.

## The coordinator's checks
- **Staleness:** orig/ equals HEAD for every run dir. HP13's locks are released and its claim is closed.
- **Definer link by Leaf line (R507-4):** no landed row outside a unit carries any of the 14 new selves as its `// Leaf:`.
- **0x0082CD00:** 0x009F2E70's Leaf at HEAD is `??4CSurface@@QAEAAV0@ABV0@@Z` (hp12_csurface). The absolute callee check, run against
  today's self_symbols, reads its `??4CSurface` pair as SELF.
- **pk_all with each row's own leaf** on the lander's objects for the strict-debt rows (0x00644179, 0x0082CD00, 0x00B67920): 0 NEQ.
- **Tracker** against the dump after NF507: exactly the 14 moves HP13's dump stated, and agree_pdb is 31,882.
  - The 7 CCSG rows: rtti_identified -> agree_pdb.
  - 0x00437830 / 0x00437880: split_fixable -> agree_pdb.
  - 0x00643E52 / 0x00644179: agree_unverified -> agree_pdb.
  - 0x009F2E70: split_fixable -> agree_pdb.
  - 0x009F2E40 / 0x009F2E50: agree_descriptive -> agree_pdb.

- **Re-witness (witness501)** of the 14 rows: 9 RELOCATION_MATCH, 5 MATCH; 0 missing pairs; the positive control reproduces 13 of 13 table lines.

## pk_all leaf choice (found during this landing)
- Without `--leaf`, pk_all grades the object's largest function, not the row's self. For 0x009BCF70 / 0x009BCFC0 (nf506 D2) that was
  `Reset`, which flagged a leaf-referenced `DeleteData` copy. With each row's own Leaf, the 18 strict-debt rows of the NF507 landing's
  pass have 0 leaf-referenced NEQ copies, so the two D2 rows stay landed with no hold line.
- **The earlier holds, rechecked with each row's own Leaf.** The 12 R506-4 reverts and HP11's 3 CGST holds were compiled from their
  new sources on today's tree. All 15 still have a leaf-referenced NEQ copy, so they stay reverted and held.
- 0x008B0B60 (hp13_b60) also still has one, so its hold line stands.
