# runs/sa (DEF48): two of the three map() binders (PRIORITY def48 scope 1; R47-3 / R47-4)

Two rows ported onto the shared headers, no header change, no T3 line.

| row | was | now |
|---|---|---|
| 0x00453888 | self `??0CStringOwner_00453888@@QAE@XZ` (made-up), row-local model calling the made-up `??0CMember_004533c5Member@@QAE@XZ` | self `??0CSpecialEffectsStringMap@@QAE@XZ` (FableWin.pdb 0x019354B8, one PDB): the implicit ctor of engine/CSpecialEffectsDef.h's CSpecialEffectsStringMap, calling map() 0x004533C5 by its FableWin spelling |
| 0x0045C8D3 | row-local model binding `??0CSpecialEffectsStringMap@@QAE@XZ` (the name of 0x00453888) at map(), plus made-up `??1CULongLongMap@@` / `?GFSerialiseMapBinaryIn_ULongLong@@` / `?GFSerialiseMapBinaryOut_ULongLong@@` | the same self, on engine/CSpecialEffectsDef.h + CPersistContext.h + CPersistTraits.h (the landed 0x004F9B63 form); calls map(), `~_Rb_tree` and the two PDB `GFSerialiseMapBinary*` spellings already bound |

The third binder (0x00454629, `??0CMember_004533c5@@`) is HELD (run sb, `held/sm_b/`): its port emits the vftable and `??_GCSpecialEffectsDef`,
and no /Os form reproduces retail's 0x00454647 (the implicit destructor inlined); see NOTES.md. T3 nf303 (keyed 0x00454629) therefore stays.

## Tables
- TABLE_CHANGES: 5 deletes, 0 adds. Every replacement spelling is already bound to the same target by another landed witness (map() by
  005cd2a6, `~_Rb_tree` by 005cd2fe, both `GFSerialiseMapBinary*` by 005d8978), so no add is needed (witness derive: 0 missing pairs).
- After the run the table holds no line witnessed by these two rows; land_check post's witness stage then NOTEs "nothing to reproduce"
  (NF526 A3), it does not fail.
- relabel: 0x00453888 -> CSpecialEffectsStringMap::CSpecialEffectsStringMap (no header line).
- No T3 line names either row.

## Gates (evidence/)
- Grades: both RELOCATION_MATCH PASS non-strict and strict headers + strict leaf (GRADES.txt; HEAD's 0x00453888 was LEAF_MISMATCH strict).
- relsym: 0 problems (RELSYM.txt). ppcheck: same (PPCHECK.txt).
- pk_all vs HEAD (pk_new_*.tsv): no new NEQ except `??0CSpecialEffectsStringMap@@QAE@XZ` in 0x0045C8D3's object, which HEAD's table binds
  at map() 0x004533C5 (the misplaced binder this run deletes). With the run's tables (`--addrs` that spelling -> 0x00453888) every bound copy
  in both objects is EQ: 6 / 8 EQ, 0 NEQ (PK_ADDRS_SIM.txt). 0x0045C8D3 keeps `optimize("y", off)` on its own body only, so the STLport
  COMDATs it emits stay retail's frame-pointer-omitted /Os bodies (with a file-wide y-off, `_Rb_tree(less, alloc)` and `_M_erase` were NEQ).
- R41-1 census (CENSUS_raw.txt): 98 landed sources naming CSpecialEffectsStringMap / CSpecialEffectsDef.h / the made-up spellings, compiled
  with catalog flags: only HEAD 0x0045C8D3 (replaced here) defines any of them; no other landed object defines `??0CSpecialEffectsStringMap`.
- R52-1 (LINK_R52*.txt): one VC7.1 link of the two new objects with 15 HEAD objects, both orders: 0 LNK2005. The 15: the tree owners
  0x004533C5, 0x004518B7, 0x0045106F, 0x004518E1, 0x00451046, 0x004507A1; 0x005CD2A6, 0x005CD2FE, 0x00454629; and DEF47's other definers
  0x00A96E40, 0x00A90AE0, 0x0045C79E, 0x00A96DA0 plus the fable_map.h owner-note rows 0x00ADD020, 0x00AD9F10.
- DESCRIPTIVE_NAMES (top level): one line for 0x0045C8D3's unchanged self, basis `style`. Not applied by this run; applied, it moves
  0x0045C8D3 agree_unverified -> agree_descriptive (trk.py on top of sa). Multi-target symbols 1,169 before and after.
- vtgate2: neither object emits a `??_7`.
- hdrcheck2: no header changed.
- Tracker (`trkrun.sh sa sa`): exactly EXPECTED_MOVES.tsv (3 moves). 0x004533C5 goes split_pdb_multi -> split_fixable: the second PDB name
  is gone, one made-up binder (0x00454629) remains.
- Witness stage (gen/wit.sh, the F47-2 simulation copy): rows with a missing pair 0 of 2; table_lines 0 (WITNESS_*.txt).
- land_check pre (stock): see evidence/land_check_pre.txt (stops at the missing DEF48 claim line); lcrest (the rest of pre) PASS.

## Tests
HEAD tests kept (standalone; PassPatterns `00453888_TEST PASS` / `0045c8d3_TEST PASS`; F47-1).
