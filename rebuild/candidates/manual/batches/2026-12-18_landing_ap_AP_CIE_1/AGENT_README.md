# AP_CIE_1: seven CIEngine virtual self rows move off free shims onto engine/CIEngine.h and take their PDB spellings, 7 rows, 7 tracker moves

Autoport pilot (codex_review/autoport/autoport.py), unit class:CIEngine. Kit input `logs/AP_CIE_1.tsv`; source edits `logs/edits.patch`
(written by the tool, not by hand); proven and assembled by `respell_batch.py prep / build --headers`.

**Self ports (E3, 7).** 0x00B232E0 Release, 0x00B233D0 and 0x00B233E0 SetChildPrimitive (two overloads), 0x00B23430
CollectPrimitiveStatsForArea, 0x00B23440 ProcessPrimitiveStats, 0x00B23480 StartStaticMapUpdatePass, 0x00B235E0 UpdateTextureMorphCache
were landed as free shims (`void __stdcall CIEngine_<Name>(int, ...) {}`; Release as a `__fastcall` shim over a local
`CIEngine_Deletable`). Each now includes engine/CIEngine.h under `FABLE_RETAIL_CIENGINE` (the prelude of the landed CIEngine includers)
and defines the member the header already declares, with the PDB signature; the parameter types are the decorated name's own.
The names are the symbol map's (P1 or better; basis column of the decision leads in codex_review/trial/map2_A/PLAN.tsv); every row
moves rtti_identified -> agree_pdb. No shared header changes, no binder is respelt (each row is the only binder of its old spelling).

**Proof.** respell_batch build: 7 rows proven (whole-object rename equality, RENAME.tsv), 7 self respells, tracker check matches (7 moves),
0 lines left. Stub bodies stay empty as landed: the retail bytes are `ret N` (and Release `delete this`).

**Not in this kit (LEFT by the tool, same unit).** None of the unit's seven single-row signature decisions was handed back.

## Landing
- Queue subject: `land: seven CIEngine virtual self rows move off free shims onto engine/CIEngine.h and take their PDB spellings, 7 tracker moves (autoport pilot kit AP_CIE_1)`
- Body: `Autoport pilot, unit class:CIEngine. 0x00B232E0 Release, 0x00B233D0 / 0x00B233E0 SetChildPrimitive, 0x00B23430 CollectPrimitiveStatsForArea, 0x00B23440 ProcessPrimitiveStats, 0x00B23480 StartStaticMapUpdatePass and 0x00B235E0 UpdateTextureMorphCache define the members engine/CIEngine.h declares, with their PDB signatures (source edits written by the tool, proven by respell_batch whole-object rename equality). No shared header changes, no binder respelt. Gated at 19189dfaa1: 7 moves = expected.`
