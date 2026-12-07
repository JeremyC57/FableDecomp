# runs/sa (DEF38 scope 1, R37-1): CTCInventoryAbilities' three slot owners respelt -- READY (R38-1 for the two narrow ports)

| row | old self | new self (PDB) | form | grade |
|---|---|---|---|---|
| 0x005EE418 FrameUpdate (slot 9) | `?FrameUpdate@CTCInventoryAbilities@@QAEXXZ` | `?FrameUpdate@CTCInventoryAbilities@@UAEXXZ` (Ego_r + FableWin) | narrow port (R37-2) | strict leaf RM PASS; strict headers HEADER_POLICY, the same 7 warnings as HEAD |
| 0x005F3DC6 Copy (slot 12) | `?Copy@CTCInventoryAbilities@@UAEXPBUCTCInventoryBase@@@Z` | `?Copy@CTCInventoryAbilities@@UAEXABVCTCBase@@@Z` (Ego_r + FableWin) | narrow port (R37-2) | strict leaf RM PASS; strict headers HEADER_POLICY, the same warning as HEAD |
| 0x005FA39C OnItemSelected (slot 33) | `?OnItemSelected@CTCInventoryAbilities@@QAEXHH@Z` | `?OnItemSelected@CTCInventoryAbilities@@UAEXJAA_N@Z` (FableWin, one PDB) | port onto engine/CTCInventoryAbilities.h (the landed ctor's opt-in set) | strict headers + strict leaf MATCH PASS |

- **Narrow ports:** 0x005EE418: the row-local CTCBase declares the slot-9 virtual, so its vfptr replaces the explicit `__vftable` word
  (ParentThing stays +4) and the override mangles UAE. 0x005F3DC6: only the override's parameter becomes `const CTCBase&` (same stack
  word; the source is reinterpreted, CTCBase being the object's first base); the qualified base calls keep their landed binder spellings
  (0x005BFB96 / 0x0066E7A6 have stand-in or non-PDB selves of their own: separate respells, HELD.tsv).
- **Every new self is the slot symbol the landed ctor 0x005F3BCF's vftable 0x01256AD4 emits** (evidence/SLOT_SPELLINGS.txt, from the
  def37_ab VTMI evidence): EQUAL x3.
- **HAND_TABLE_CHANGES.tsv:** three `add` lines binding each new self at its own address with witness 005f3bcf (outside this run): the
  derived slot adds skipped at landing def37_ab (R37-1, CONFLICT then; now = self, no second spelling). Optional: the tracker moves are the
  same with or without them.
- **Gates (evidence/):** relsym 3 objects, 0 problems; pk_all new = HEAD (0x005EE418: 1 NEQ + 6 NOADDR before and after, nothing gained;
  the others define no copy); ppcheck same x3; land_check pre PASS after the claim check (the DEF38 claim line is the coordinator's).
- **EXPECTED_MOVES:** 0x005EE418, 0x005F3DC6, 0x005FA39C agree_unverified -> agree_pdb.
- No relabel (catalog names unchanged), no header change, no T3 line, tests unchanged.
