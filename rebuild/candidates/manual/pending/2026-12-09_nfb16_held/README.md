# NFB16 held work (2026-12-09)

Agent NFB16 (brief `pending/2026-12-06_alloc_factories/BRIEF_NFB16.md`), coordinator account A. Agent files: AGENT_*.
- Landed (8 records, 87 rows): `batches/2026-12-08_landing_nfb16_{erase,pkctr1,pkctr2,pkctr3,pkctr4,longfind1}`.
  The PKCTRRedblackTree family has 45 of its 46 A binders ported.
- **runs/longfind2 is a draft; do not land it.** It ports 4 binders of the long-key finds (0x00801920, 0x0055F3B0, 0x007735D0, 0x008028D0) onto the
  template find with existing macros; all 4 grade strict RELOCATION_MATCH. Its TABLE_CHANGES are not written: the census of other objects that still
  reference the non-template spellings (0x00773790, possibly CTargetingDef.h includers) was cut off. The rest of the 19 binder lines are in
  `batches/2026-12-08_landing_nfb16_longfind1/evidence/BINDERS.tsv` (D-NFB16-4).
- Held:
  - H-NFB16-1, 0x00C46860: it defines its own `PKCTRList<T>` on a local CPKList with an embedded tree, which clashes with libpk/PKCTRList.h.
  - F-NFB16-8, 0x00C09380: ~CSoundSystem calls ~CSoundEventManager through a local non-virtual model; port onto libpk/CSoundEventManager.h.
  - 0x004AC8A0 / 0x00519F50 keep the made-up `??1CRetailTree_erase004a9cb0@@QAE@XZ` (one name at two addresses).
- **Rulings:**
  - R-NFB16-1 (B's 0x00C2CC60 still calls the QAE destructor): asked in COORDINATION_LOG; A does not port a B row without an answer.
  - R-NFB16-2 (0x00C46860): port onto the libpk list header (its root vtable becomes `??_7CTypedListBase`), or keep it local with the QAE spelling?
    A header-shape decision; the owner decides.
- Process note from the agent: it once ran test compiles of its own files (under its work dir only) while a landing was in progress, against
  the brief's lock rule. No landing was affected (each landing's pre / post passed on its own objects).
