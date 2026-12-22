# GEN_G02: generated link-only names for 34 deleting destructors and two tree-iterator increments

Owner 2026-12-21 "Allow generated names" (EXTRA_RULES, "generated link-only stand-in names"). No row here has name evidence: no PDB name set, symbol map, RTTI, string or
SDK name gives a class. Every leaf keeps its bytes and relocation shape.

- **34 deleting destructors** (`ScalarDeletingDestructor_<address>`, basis `generated:link-only:dtor-shape`). They come from the coordinator's list of NR2's GENERATE rows.
  Each is held only by RTTI-less vftables of the libpk sound library. The table's landed class name was checked for every row; the row note says why it is not evidence.
  26 of them carried `CLandscapeBackgroundPatch`, a label propagated across the body shape. They now use the neutral `struct T` form of GEN_G01, and their call to the
  plain destructor is spelt `T::Dtor_<address>`, as in the other landed rows of this shape.
  Second build: 21 rows of the first build left the kit because their tables' classes are now known; they take `??_G<class>` names in a later class kit.
- **Two tree-iterator increments** (`TreeIteratorIncrement_<address>`, 0x0059AB5F and 0x005B1546, coordinator 2026-12-22). Both were `CRegion::SetMiniMapRegionExitTextOffsetX`.
  The body is `_Rb_tree_iterator<T>::operator++()`; no call, jump or stored pointer to either exists, and the item type is not proven. NR3's weak lead for 0x0059AB5F is in its note.

**Tests.** Identifiers only.

**Definer comparison (gate step 6b, both directions).** Run on the built objects with `strongdef_check.py` and `comdat_cmp.py`; log `logs/kit_6b.log`.
- New selves: 36. Landed units that define one of them: 0 copies.
- Functions of other landed rows that the kit's objects emit: 0.

## Landing
- Queue subject: `land: generated link-only names for 34 deleting destructors and two tree-iterator increments (GEN kit GEN_G02)`
- Body: `36 selves with shared or wrong labels take a generated name (what the body does plus the address), marked generated:link-only. No name evidence exists for them. Every leaf keeps its bytes.`
