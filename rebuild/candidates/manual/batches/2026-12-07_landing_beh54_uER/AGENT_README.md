# BEH54 run uER: three thing_manager.obj persistence setters re-ported onto NThingManager_CEntityRuntimePersistence.h (3 rows; R522_7)

These are landing beh53's R522_7 leads for CEntityRuntimePersistence. Each row modelled CCharString, CArray and CEntityRuntimePersistence locally,
with a made-up container `CEntityScriptArray` whose `resize` was bound to 0x0052C6A0. All three now include the shared header (no row-local class)
and call STLport `vector<CEntityScriptInfo>::resize(size_type)` out of line at 0x0052C6A0, through the existing FABLE_RETAIL_STLP_VECTOR_RESIZE_ONE_DECL
(the FableWin spelling the owner 0x00523CF0 already binds there). The setters are declared by the header's existing opt-ins: `_SETLEVELSCRIPT`,
`_SETGAMESCRIPT` and ENTITY_LOAD_BINARY_PASS30. No header is changed.

| row | what |
|---|---|
| 0x00523790 | SetLevelPersistentScript: body unchanged (size read once, `index + 1 > count`). Its "Callers: 0x005239CD" comment is corrected to 0x005239C0 (0x005239CD is an address inside RuntimeSaveEntities; see NOTES) |
| 0x005237F0 | SetGamePersistentScript: body unchanged (`MAX` twice-evaluated size, as the landed 0x00523860) |
| 0x00523910 | SetGamePersistentSaveDataCompressed: SaveData's resize is STLport's `resize(size_type, const unsigned char&)` out of line at 0x00486189 (FABLE_RETAIL_STLP_VECTOR_RESIZE_VALUE_DECL_ONLY). It is spelt `resize(size, 0)`, the zero temporary STLport's inline `resize(n)` passes; with ONE_DECL on, the one-argument form would be out of line too. The buffer is CArray::GetAsCArray() (`size() ? start : this`). EQ on the first try |

## Gates
- Grade (`logs/vland_strict.log`, strict headers + strict leaf): 3 of 3 RELOCATION_MATCH + PASS (the tests are unchanged and self-contained).
- pk_all (`PK_post.tsv`): 0 NEQ. vtgate2: 3 of 3 OK (no vftable). Relocation symbols (`logs/relocs.txt`): all bound. `?resize@?$vector@EV?$allocator@E@std@@@std@@QAEXIABE@Z`
  is 0x00486189's self.
- Callers: the selves are unchanged; only callee spellings move.
- Census (`evidence/census_rows.txt`, `evidence/census_scan.txt`): 101 landed rows compiled at HEAD (every source naming CMemoryDataOutputStream, every
  row-local CArray with a two-argument resize, the owner unit, 0x005248B0, 0x006FA4E0), plus the 95 CDiskFileWin32 rows of uMO's census.
  - No object references `CEntityScriptArray`, so the made-up line is deleted.
  - 0x00BEC8D0 references `?resize@?$CArray@E@@QAEXIABE@Z` (another made-up spelling, bound to 00486189 with witness 00523910), so that line is
    not deleted: HAND_TABLE_CHANGES.tsv moves its witness to 00bec8d0 (the uTM precedent).
- Witness (`logs/witsim_*`, the post witness stage on a shadow with TABLE_CHANGES + HAND applied): rows with a missing pair 0 of 3. After the delete
  and the rewitness, the table holds no line witnessed by these rows (a stated note, not a pass).
- Link (`logs/linkt.txt`, VC7.1 link.exe): the three new objects plus the owner 0x00523CF0 and 0x005248B0. The one LNK2005 is 0x005248B0's same-TU
  SetGamePersistentScript body against 0x005237F0. HEAD gives the identical error (`uER_head`), so it is not new (R52-1); it is a lead (0x005248B0 is a
  thing_manager.obj function too, Ego_r module stream).
- hdrcheck2: no header changed.

Table: 1 delete (TABLE_CHANGES.tsv) + 1 HAND rewitness. Tracker (EXPECTED_MOVES.tsv): 0052c6a0 split_fixable → agree_pdb.
