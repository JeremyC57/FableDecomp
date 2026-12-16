# PLAN4 kit P4A_E1R2: four more RTTI deleting destructors become thin rows of their destructor units

Staged and gated; nothing is landed. PLAN4 wave 1, item A4, agent A.

- E1 ranking tiers 3 and 5 plus 0x00A9A7A0, screened with the destructor row as parent.
- Gated on origin tip fda5b0d9b3 (`logs/GATED_AT.txt`, `logs/land_check.log`). The last line is `KIT_P4A_E1R2_GATES_PASS`, first run.

**Tracker moves: 7.** EXPECTED_MOVES.tsv equals the tracker at step 8. The numbers come from a tracker dry run (`logs/TRACKER_DRY.txt`).

| address | from | to |
|---|---|---|
| 0x006ED480 | split_fixable | agree_pdb |
| 0x006F5120 | rtti_identified | agree_pdb |
| 0x00A6B590 | rtti_identified | agree_pdb |
| 0x00A6B5B0 | split_fixable | agree_pdb |
| 0x00A9A7A0 | rtti_identified | agree_pdb |
| 0x00B94B50 | split_fixable | agree_pdb |
| 0x00B98A10 | rtti_identified | agree_pdb |

| tracker moves | count |
|---|---:|
| per kit (P4A_E1R2) | 7 |

- No address gains a spelling.
- 0x00A996D0 goes from 3 spellings to 2. The other is 0x00AA4A20's `?Dtor@C3DAnimFileXLoader@@QAEXXZ`, the action-family shape, left as the brief says.

**Result: 22 screened, 4 built and passed, 0 failed in the gate, 17 screened out (no build), 1 sent to agent B.**

| kind | screened | built / passed | screened out |
|---|---:|---:|---:|
| tier 3 (N3 destructor binders) | 10 | 0 / 0 | 10 (T3_ADD line) |
| tier 5 (no-callee rows; 0x00AA4A20 left as action family) | 11 | 3 / 3 | 7 (stay on N1_E1A's T3 line; reword below) + 0x00A46420 to B |
| tier 4 0x00A9A7A0 (its callee 0x00A996D0 already has the ruled self `??1C3DAnimFileLoader@@UAE@XZ`) | 1 | 1 / 1 | 0 |

Screen results (`screen.py`, `$S/p4a/e1r2/scr`; the parent is the destructor row):
- **NOLEAF:** the destructor unit emits no `??_G`. Rows: 0x005ED420, 0x00740520, 0x00743510, 0x007436B0, 0x007B8090, 0x007E4C50, 0x00ABEEB0, 0x00AA7440, 0x00AC69D0, 0x00BA80F0.
- **Parent NEQ copies:**
  - 0x007E24B0: `??0CTCFishingRod` NEQ.
  - 0x0077FED0: `?GetPItem@?$CIntelligentPointer` NEQ, plus a reached `??_G?$CIntelligentPointer@VCThing@@` stop.
  - 0x00BB6710: `??0CEngineClothRenderer` NEQ, plus reached `??_GCIndexBuffer` and `??_GCSimpleMemoryPool` stops.
- **Reached no-home stop:** 0x00AA4150 (`??_GCSimpleMemoryPool`).
- **BYTES_DIFF:** 0x0073DA30. The parent 0x008D7580's `??_G` is 93 B, against 30 B retail.
- **Clean, but vtgate2 cannot read the parent's multiple-inheritance vftables:** 0x007E1AA0 and 0x00A0A8A0. A hand vftable check is the follow-on.
- **Counted-pointer instance callee:** 0x00A46420 goes to agent B (`$S/p4a/for_B.tsv`).

## Rows
Each row becomes an Option S thin row of its landed destructor unit. That unit stores the class's vftable and emits the `??_G` byte-equal (screen BYTES_EQ). The tools are the round 9 to 12 ones in `$S/p4a/e1r2/tools`; `e1_build.py` is patched there for namespaced classes, though no namespaced row is in this kit. No source is renamed. Tests are unchanged.

| E1 row | new self | parent (destructor unit) | callee map | PDB unit (Ego_r and FableWin) | vtgate2 |
|---|---|---|---|---|---|
| 0x006F5120 | `??_GCCombatManager@@UAEPAXI@Z` | 0x006ED480 | `?Dtor@CCombatManager@@QAEXXZ` -> `??1CCombatManager@@UAE@XZ` | combat_manager.obj | OK |
| 0x00A6B590 | `??_GCManagedTextureData@@UAEPAXI@Z` | 0x00A6B5B0 | `?CManagedTextureData_dtor@@...` -> `??1CManagedTextureData@@UAE@XZ` | lib_texture_manager_2.obj | slot OK; parent BAD (RETAIL_LONGER), VT_ACCEPT |
| 0x00A9A7A0 | `??_GC3DAnimFileLoader@@UAEPAXI@Z` | 0x00A996D0 | `?C3DAnimFileLoader_dtor@@...` -> `??1C3DAnimFileLoader@@UAE@XZ` | lib_3d_anim_file.obj | OK |
| 0x00B98A10 | `??_GCEngineScene@@UAEPAXI@Z` | 0x00B94B50 | `?Dtor@CEngineScene@@QAEXXZ` -> `??1CEngineScene@@UAE@XZ` | engine_scene_grid.obj | OK |

Evidence and checks:
- **Identity:** retail RTTI slot 0 of each class's vftable. Scalar body, so the kind is `??_G`. Each row has two PDB name sets (listed in its source).
- **Map targets:** each new callee spelling is the target's live self (its `// Leaf:` line, the tracker's `(self)` spelling), checked against the tracker record. No table line was needed.
- **Includers:** none for the 4 rows or 4 parents (case-insensitive grep). include_gate: 0 includer lines.
- **Pending overlap:** no pending kit (origin, or `$S/p4b/kits`) names any of the 8 addresses.

## Tables
- reloc_bindings: 8 lines, misses 0.
  - 4 adds: each `??_G`, witnessed by its parent.
  - 4 deletes: the stand-in callee spellings only the HEAD rows bound, at 0x006ED480, 0x00A6B5B0, 0x00A996D0 and 0x00B94B50.
- Multi-target: 44 -> 44.
- self_symbols: 4 replaced. **Step 3c: 1,026 -> 1,026.**
- Oracle and manifest: 4 names become `` <Class>::`scalar deleting destructor' ``.

## Gates (`logs/land_check.log`)
- **1:** include_gate 0 not carried; 1e 0 gained warnings.
- **3d:** 8 symbols lose their last address; 0 uncleared. 3b: 0 residual binders.
- **4:** 4 / 4 RELOCATION_MATCH with PASS (strict headers and strict leaf).
- **5:** pk_all EQ 6, NOADDR 48, **NEQ 0**; debt copies changed 0. No-home copies: 0 stopping, 48 listed (the parents' helpers, as at HEAD).
- **6:** vtgate2, 4 objects: 3 OK, 1 VT_ACCEPT. 0x00A6B590 records the parent's own verdict (`logs/vt_00a6b590.expected`).
- **6b:** strong-definition 0 clashes, 1 HEAD debt.
  - New-self check: 4 new selves, 4 landed definers, 4 identical pick-any copies, 0 T3 debt.
  - **OUTSIDE: 0 pre-existing outside copies.**
- **7d:** LEAFEQ PASS 4 / 4.
- **7b owner link:** LNK2005 0, LNK1169 0 (HEAD also 0); gained 0.
- **8:** moves 7 == expected 7; 0 addresses gain a spelling.
- **N1_TOOLS3 lines:** NEQ 0; bookings 0; reached no-home copies stopping 0; listed 48; 3d uncleared 0.
- **Rows at or above 0x00840000:** 3 / 4.

## T3
**Reword (coordinator):** `N1_E1A "thin-row callee self first: no callee row"`, line 3191.
- It loses 0x006F5120, 0x00A6B590 and 0x00B98A10, which this kit lands. 0x00A46420 goes to agent B.
- The rest have new measured causes:
  - NOLEAF (the destructor unit emits no `??_G`): 0x00AA7440, 0x00ABEEB0, 0x00AC69D0, 0x00BA80F0.
  - Parent NEQ or reached stops: 0x00AA4150, 0x00BB6710.
  - vtgate2 multiple-inheritance form: 0x00A0A8A0.
  - Action-family shape, left: 0x00AA4A20.

**Added (T3_ADD.tsv, 1 line):** `p4a_e1r2`, the 10 tier-3 rows with their measured screen causes. None of them had a T3 line.

## Landing block
Queue subject: `land: four RTTI deleting destructors become thin rows of their destructor units (PLAN4 kit P4A_E1R2)`

Body:
> 0x006F5120 (CCombatManager), 0x00A6B590 (CManagedTextureData), 0x00A9A7A0 (C3DAnimFileLoader) and 0x00B98A10 (CEngineScene) take
> their RTTI deleting-destructor names (two PDB name sets each) as Option S thin rows of the landed destructor units that store their
> vftables and emit them byte-equal. Their stand-in callee spellings leave the table. Tracker: 7 moves to agree_pdb.
