# Landing fix1_r3 (2026-12-10, account A, agent FIX1): 0x008ED590 CObjectFamilyDef::GetRandomObject, now byte-exact

The row was in the landed catalog but never byte-matched (DIFFER(141v166); full scan 2026-12-09). It is ported off
candidates/object_family_compiled.h onto engine/CObjectFamilyDef.h, CMainGameComponent.h and GFRandom.h with existing opt-ins only (no header
change), in a single-exit form; new behaviour test. RELOCATION_MATCH PASS, non-strict and strict; purity genuine.
- Table (witness 008ed590): the stand-in spelling `?GFROR13@@YIKK@Z` at 00497890 is deleted (this row was its only binder) and the PDB
  spelling `?GFROR13@@YIJK@Z` added; `?PMainGameComponent@CMainGameComponent@@1PAV1@A` at 013b86a0 added. pk: the row and GFRandom (0x004CDAE0)
  EQ, no NEQ.
- Tracker: 00497890 split_fixable -> agree_pdb (its last stand-in spelling is gone).
- candidates/object_family_compiled.h has no landed includer left (debt: delete it with the other orphaned candidates headers).
- T3 nf312 0x008ED590 is resolved by this re-author and closed (`T3_CLOSED.tsv`).
