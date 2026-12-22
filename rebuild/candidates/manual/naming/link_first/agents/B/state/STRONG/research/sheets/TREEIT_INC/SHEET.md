# TREEIT_INC: _Rb_tree_iterator::operator++ of eight maps, and one map::operator[]
Nothing was compiled for this sheet. "Read" = seen in retail bytes, a source or a table; "inferred" is marked. Corrected 2026-12-22 (SR24): drafts in src/, the hinted rows need no edit.
## Names (full symbols in rows.tsv; every ++ name is the one the landed hinted insert_unique of the same tree already binds, read)
| home ++ | tree (key, value) | hinted insert_unique row (only caller besides frame code) |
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
## Rows to edit (9)
1. Homes (8): src/<address>.cpp, one explicit instantiation each; strong -> pick-any by explicit instantiation from the shared header (outside rule 3).
2. 004C6E00: src/, with header.patch (one add-only opt-in in engine/CBulletTimeManager.h). Without the empty constructor `CBulletTimeInfo()` is value-initialised and stores zeros, which retail does not. If the hinted insert or an iterator step is expanded or its copy differs, drop FABLE_RETAIL_STLP_TREE_INSERT_UNIQUE_HINT_BODY (declared only then).
## Settled, do not decide again
- The eight hinted rows need no edit: self and all callees are right at HEAD (read from their objects' symbol lists). Ports for them are in src/ in case a gate stops on their ++ copy.
- One iterator per retail address: the ++ bodies are byte-identical, the element type comes from the caller tree. No folding.
- 00612A40: `FABLE_RETAIL_CHEROLOGBOOK_DTOR_DECL` keeps ~CHeroLogBook out of the object; NUISystem::CComponent is only forward declared.
- 005E5F30, 00607330, 006096E0 only declare the hinted insert: nothing to do.
- Retail callers of the nine addresses: only rows of this sheet (read). No class-table slot.
## Compare (compare.tsv, 24 lines)
The operator[] rows and frame updates that emit their own ++ copy. One is known to differ: 007E9D80 against 007E8EA0, 20 v 62 bytes (read). It emits it already under that name today, so nothing is gained.
## Order
No row in common with TREEIT_DEC, TREEITER_1, TREEITER_2, TREE_SCOREBOARD. TREEIT_DEC (20) and this sheet (9) can be one kit.

STATUS: READY TO TRY (compile the 8 homes and 004C6E00)
CHECKED AT 5af3fec296
