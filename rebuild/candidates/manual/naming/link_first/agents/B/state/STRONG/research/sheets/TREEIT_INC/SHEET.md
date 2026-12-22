# TREEIT_INC: _Rb_tree_iterator::operator++ of eight maps, their hinted insert_unique rows, and one map::operator[]
Nothing was compiled for this sheet. "Read" = seen in retail bytes, a source or a table; "inferred" is marked.
## Names (full symbols in rows.tsv; every ++ name is the one the landed hinted insert_unique of the same tree already binds, read)
| home ++ | tree (key, value) | hinted insert_unique row |
|---|---|---|
| 004C1C70 | void*, CRGBColour | 004C4D50 |
| 004C63B0 | void*, CBulletTimeManager::CBulletTimeInfo | 004C6BC0 |
| 00553040 | NUISystem::ETableSprites, CCountedPointer<NUISystem::CComponent> | 00553C50 |
| 00565680 | long, CCountedPointer<CTexture> | 00568AD0 |
| 005E8980 | long, unsigned long | 005E93E0 |
| 00612A40 | CHeroLogBook::CHeroLogBookEntry::ECategory, NUISystem::CComponent* | 00617520 |
| 00612B80 | long, pair<long,long> | 00617D50 |
| 007E8EA0 | CThing*, float | 007E9DE0 |
- 004C6E00 (CBulletTimeInfoMap stand-in) is `map<void*,CBulletTimeInfo>::operator[]`; landed caller 004C6170 already binds that name (read).
## Recipe
1. Homes: `template TIter& TIter::operator++();` on stlport/fable_map.h, one line each (form of landed 00AD0A30, iterator lines only; the RB_GLOBAL bodies there belong to that row, not to these).
2. Hinted rows: the explicit instantiation of the shared body, form of landed 00756790 / 00801EC0. Their selfs are right and stay. The emitted ++ copy then comes from the shared header, equal to the home by construction.
3. 004C6E00: form of landed 005698A0.
4. If a hinted row emits an unwanted insert_unique(const V&) copy, add FABLE_RETAIL_STLP_TREE_INSERT_UNIQUE_DECL_ONLY.
## Compare before the build (compare.tsv, 24 lines)
The operator[] rows and frame updates that emit their own ++ copy: each against the new home, 62 bytes. One table entry is known: the earlier measurement of 007E9D80 against 007E8EA0 gives 20 v 62 bytes (DIFFERENT, read), so this row must take the shared body or declare ++ only.
## Decisions
- One iterator per retail address: the ++ bodies are byte-identical, the element type comes from the caller tree. No folding.
- TREEITER_1 and TREEITER_2 do other trees; no row in common. TREEIT_DEC is the twin sheet for operator--.
- 005E5F30, 00607330, 006096E0 only declare the hinted insert: nothing to do.

STATUS: READY TO TRY (compile the 8 homes, the 8 hinted rows and 004C6E00; comdat_cmp of the 24 copies)
