# B_SH_TREEIT_1: map iterator steps and insert functions of five trees, and one map operator[], get their STLport names

Account B link-first kit (B4; sheets TREEIT_DEC and TREEIT_INC, checked at 5af3fec296). Built with `respell_batch.py prep / build` (hand row edits; `logs/B_SH_TREEIT_1.tsv`, `logs/HAND.tsv`, `logs/edits.patch`).
Built at 2d46fe70ac2. Gated at 0942e48c2c.

**Problem.** The homes of these map functions are landed under stand-in names (`CRetailTreeIterator::Decrement`, `CRetailTree_00792a70::InsertUnique_...`). The landed hinted `insert_unique` rows bind the STLport names, so a link leaves the calls open.

**Fix.** Each home gets the name its callers bind.

| Tree (key, value) | iterator step | insert_unique(const V&) | _M_insert | hinted insert_unique (caller) |
|---|---|---|---|---|
| void*, CTCGraphicAppearance::CMeshEffectPriorityEntry | 0x004C29F0 -- | 0x004C5040 | 0x004C4F70, with _M_create_node 0x004C4A20 | 0x004C5480 |
| CThingCreatureBase*, CTCDivineWrath::PerCreatureInfo | 0x0078E650 -- | 0x00792A70 | 0x007929A0 | 0x00792C40 |
| CThingCreatureBase*, CTCUnholyPower::PerCreatureInfo | 0x00793BB0 -- | 0x00797D70 | 0x00797CA0 | 0x00797F40 |
| EEngineRenderLayer, CEngineSceneRenderStats | 0x00B95570 ++, 0x00B960C0 -- | 0x00B96E40 | 0x00B96D70 (right at HEAD) | 0x00B97370 |
| CCharString, vector<CCharString> | 0x007AC970 -- | 0x007AE2D0 (right at HEAD) | 0x007AE1D0 | 0x007AE870 |
| void*, CBulletTimeManager::CBulletTimeInfo | | | operator[] 0x004C6E00 | 0x004C6BC0 (not edited) |

The bodies of the iterator steps are the same bytes in every tree; the caller's tree gives the element type. STLport names are in no PDB set (both PDBs are Dinkumware builds).

**Form.** 17 rows are explicit instantiations from stlport/fable_map.h on the element's shared header. Four rows keep their landed text with a corrected word: 0x007929A0 and 0x00797CA0 (`_M_insert` is private in STLport, letter A), 0x004C4A20 and 0x004C4F70 (`allocator` is a class; the iterator has its traits argument).
STLport's `_M_insert` is private, and the callers on the shared header bind the private name; that is why the `_M_insert` rows are in the same kit.

**Shared headers** (four add-only opt-ins, off by default, no layout change).
- engine/CBulletTimeManager.h, FABLE_RETAIL_CBULLETTIMEINFO_CTOR: the empty constructor of CBulletTimeInfo (FableWin.pdb ??0CBulletTimeInfo@CBulletTimeManager@@QAE@XZ). Retail 0x004C6E00 inserts the default value without storing zeros. Only 0x004C6E00 sets it.
- engine/CTCDivineWrath.h and engine/CTCUnholyPower.h, FABLE_RETAIL_CTCDIVINEWRATH_CREATURE_MAP_PUBLIC / FABLE_RETAIL_CTCUNHOLYPOWER_CREATURE_MAP_PUBLIC: the existing private typedef MapOfCreaturesToPerCreatureInfo can be read outside the class. VC7.1 accepts the private PerCreatureInfo in the return type and class name
  of an explicit instantiation, but not in its parameter list (C2248). Set by 0x00792A70, 0x00792C40, 0x00797D70 and 0x00797F40.
- engine/NGraphicAppearance_CTCGraphicAppearance.h, FABLE_RETAIL_CTCGRAPHICAPPEARANCE_EFFECT_ENTRY_PUBLIC: the protected struct CMeshEffectPriorityEntry can be read outside the class, for the same reason (C2248). Set by 0x004C5040 and 0x004C5480.

**Copies.** The rows take the existing FABLE_RETAIL_STLP_RB_GLOBAL_DECREMENT_SIZE_BODY / _INCREMENT_SIZE_BODY_PASS27, so the `_Rb_global<bool>` steps 0x004294E2 and 0x004292C0 that they emit equal retail. `logs/copies.txt` (kit rows), `logs/definers.txt` (landed definers outside the kit).
The three landed copies outside the kit (0x004C5B90, 0x00B97B60 twice) were compiled and compared: all are identical.
The ++ steps of eight more trees (0x004C1C70, 0x004C63B0, 0x00553040, 0x00565680, 0x005E8980, 0x00612A40, 0x00612B80, 0x007E8EA0) were left out. Their hinted insert callers refer to a 12-byte ++ from a row-local iterator, a copy that differs from the home, so home and caller must change in one kit: B_SH_TREEIT_2. The two kits share no row, so either can land first.

0x007AE1D0 on the shared headers emits CCharString::operator< and less<CCharString>::operator() in the bytes the landed 0x007AD060 has; both copies differ from retail at HEAD too, and nothing in the object refers to them (the leaf expands them). PK_DEBT.tsv books the two, with a note line each in the source.

**Link order.** 17 of the 21 rows are in LINK_BREAKING_OPEN. 0x004C5480, 0x007AE870 and 0x00B97370 are here because they call `_M_insert` under its public spelling; 0x004C4A20 because its only caller 0x004C4F70 changes the class name it belongs to.

**Proof that the leaves are unchanged.** `logs/leafeq.txt`: every row's leaf against its HEAD object, and the pick-any copies that differ from retail (NEQ) at HEAD and now.

**Tests.** `logs/kit_tests.log`. The landed tests are unchanged. **Moves.** EXPECTED_MOVES.tsv.

## Landing

- Queue subject: land: B_SH_TREEIT_1, map iterator steps and insert functions of five trees get their STLport names
- Body: 21 rows. Six iterator steps, four insert_unique, five _M_insert / _M_create_node functions and one map operator[] no longer have stand-in names; five hinted insert rows move to the shared map header.
