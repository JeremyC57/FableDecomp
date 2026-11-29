# Landing nf489 (Account A, 2026-11-29): two destructor name fixes, the self-retype pilot (14 rows), 9 table deletes (agree_pdb 31,255 -> 31,267)

Hand-back: `pending/2026-11-29_nf489_handback/` (NOTES with the self-retype family ranking, STATUS, TRIAGE, RULINGS_NEEDED). Tools:
`naming_batch/agent_tools/nf489/` (ref_scan489 with the R487-2 rule, the retype generator, gates). Batch dirs `2026-11-29_landing_nf489_u1`
(this README), `_u2`, `_p1`, `_t1`.

## u1 / u2: R487-1 identity fixes, selves only (R489-1)
- 0x004E424B `??1CPatchTesselationEdgeStrip@@UAE@XZ` -> `??1CHeroMorphDef@@UAE@XZ`; 0x004E0D7E -> `??1CBossDef@@UAE@XZ`. Evidence: each
  caller is slot 0 of that class's vftable (rtti-vtables.tsv); both PDB sets carry the names, Ego_r puts each in tc_register.obj next to the
  class's `??_E`; the ~CPatchTesselationEdgeStrip labels are untrusted (label_trust), and the real one is 0x00BFC410 (left alone).
- Edit: the row's local `struct CPatchTesselationEdgeStrip` becomes `class <Class> : public CDefPointeeBase { public:` with a full mangled
  `// Leaf:` and the same rename in its test (landed with it). R480-5: the only remangled symbol is the `??1`; no `??_7` / `??_G` / `??_E`.
- Gates (NF489): vland RELOCATION_MATCH PASS, objgate ALL_EQ, `.drectve` equal, strict HEADER_POLICY -> HEADER_POLICY, name_gate against the
  new self no worse, pk, link PASS. No other address claims either new name (self_symbols, catalog, table checked at landing).
- Census of the old spelling: REFS only in the real CPatchTesselationEdgeStrip family (0x00BFC410's own definition, 0x00BE8E60); 0x00BE5D80
  (locked during the census) was checked at landing: its object does not name it. The real destructor keeps the name.
- Catalog (`CATALOG_CHANGES.tsv`): auto-re-candidates.tsv name, rebuild/manifest/functions.tsv name / module / parameter, build_candidates.ps1
  Module -> CHeroMorphDef / CBossDef (the file names keep CPatchTesselationEdgeStrip; a rename can follow). self_symbols.tsv takes both.
- T3: the nf423 identity line (both addresses) and the two nf334 self lines are closed (`T3_CLOSED.tsv`); the held deleting-destructor
  callers are booked instead (nf489 0x004E0D62: strict flip with a bodiless CBossDef; nf489 0x004E422F: name_gate WORSE, R489-2).

## p1: the self-retype pilot (14 rows, 12 units, R489-3)
Pointer -> reference (00408F50 006473B9 00749E40 00852750 009896B0), const (0063BBC0 00BF1030, 00A36010 + caller 00A36E70), integer
(009F9FA0 0080F210 00A892A0, 00408900 + caller 00548790). objgate ALL_EQ on all 14 under exactly old -> new (no byte changed); strict
HEADER_POLICY -> HEADER_POLICY; name_gate no worse with each self graded against its new PDB symbol; link PASS; census of the old spellings NONE
outside each unit. 0x00A36010 uses a byte-neutral `const_cast` (the PDB member it stores into is non-const). Table: 2 replaces. land_scripted
14 / 14 PASS; self_symbols.tsv takes the 14.

## t1: R487-2 (9 table-only deletes)
The 9 CInputProcess stale lines at 0x00A0D3D0: ref_scan489 (the scope token is waived only when a rebuild/include header declares the member
inside that class) -> 10 candidates, all compiled with the witnesses: NONE for all 9. Recall control over 20,700 cached (object, symbol)
pairs: 0 lost. Applied with apply_table.py, 0 misses.

## Census-hole cross-check (coordinator)
NF489 found 4,850 cached references that no row's text names (mostly vftable slots from shared headers), which the identifier rule cannot
see. Every W deleted in the 2026-11-28 / 29 batches (131 spellings no longer in the table) plus t1's 9 was intersected with the symbol tables
of all cached objects (1,902; 1,877 current): **0 hits in current objects**; 8 hits only in stale entries (pre-edit versions of the deleting
batches' own witnesses). The check covers cached objects only.

## After
Tracker: agree_pdb 31,267, T3 19,855, T1 1,680 (NF489's dry run; the two destructor targets stay split_fixable while their callers wait).
