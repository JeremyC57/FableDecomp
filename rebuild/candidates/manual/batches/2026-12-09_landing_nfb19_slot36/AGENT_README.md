# run slot36 (agent NFB19, 2026-12-09): 0x00C3F450 / 0x00C3F460 take their voice-slot names (R-NFB18-1), PRIORITY nfb6

2 rows, both ACCEPT: MATCH + test PASS, strict headers + strict leaf and non-strict. FABLE_ROOT wt_BEH69 at cbf7f3fdea.

| address | was | now | slot |
|---|---|---|---|
| 00c3f450 | ?Get@T@@QAE_NXZ (gapscan stand-in) | ?IsCreated@CSalBaseVoice@@UBE_NXZ | 6 of 0x012B5C10 / 5C60 / 5CD0 / 5D70 / 0x012B8AE0 (+ OpenAL voice tables) |
| 00c3f460 | ?ClearField0C@CCodaVoice@@UAEJJ@Z (descriptive) | ?SetBuffer@CSalBaseVoice@@UAEHPBVCCodaSource@@@Z | 3 of the five voice tables |

## Names (R-NFB18-1, ruled)
Best-evidence slot-position names: DESCRIPTIVE_NAMES.tsv has one line each, basis `slot-position (SDK 2.10 fork; body differs)`. No PDB set
names either. Retail bodies: `xor al,al; ret` (SDK IsCreated tests a status flag) and `mov dword ptr [ecx+0Ch],0; xor eax,eax; ret 4`
(SDK SetBuffer returns 0 only). Both declarations already exist in engine/CSalBaseVoice.h (public virtual); no header change.

## The cut and its closing proof (R-NFB4-2): evidence/CUTS.tsv, evidence/REFGRAPH.tsv (regenerated at cbf7f3fdea)
- 0 retail code references (only .rdata vftable slots, which the landed stand-in emitters do not bind).
- 0 reloc_bindings lines for either address, and neither new spelling occurs anywhere in self_symbols / reloc_bindings / descriptive_names /
  fold_list / landed sources (one name, one address).
- Leaf bodies: the port spells no callee. No B row references them. So every landed caller and every witness is in the run (there are none).

## Gates
- Grades (evidence/GRADE_*): HEAD ns MATCH x2, HEAD st LEAF_MISMATCH on 0x00C3F450 (its stand-in leaf, the reason for the respell); new ns / st
  MATCH PASS x2. The new-grade STANDIN_LEAF warning on 0x00C3F460 (catalog CCodaVoice::ClearField0C) is cleared by relabel.tsv.
- relsym 2 objects, 0 problems; pk_all: each object defines only its leaf, no NEQ (evidence/pk_new_*).
- symeq: no ??_G / ??_E gained (evidence/SYMEQ.txt). purity: genuine/genuine x2.
- tracker (evidence/TRACKER_MOVES.txt): exactly 00c3f450 standin -> agree_descriptive, 00c3f460 agree_unverified -> agree_descriptive
  (EXPECTED_MOVES.tsv; computed with the run's descriptive lines applied).
- land_check pre: stops at the claim stage (coordinator's); lcrest PASS (holds, results, stale: orig/ equals HEAD and the main checkout).
- Tests: `// Pass:` equals the catalog PassPattern of each row (`PASS_00c3f450`, `00c3f460_TEST PASS`), so CATALOG_CHANGES.tsv is header only.
  Production-linked: raw storage at the header layout, qualified non-virtual call; IsCreated checks false + no byte changed; SetBuffer checks
  0 returned, +0x0C cleared, no other byte changed.
- TABLE_CHANGES / HAND_TABLE_CHANGES / T3_PULL / CATALOG_CHANGES: header only (no reloc_bindings line deleted or respelt; no T3 line names a
  row; flags unchanged). No HEADERS/.
- self_symbols: 0x00C3F460 has no line at HEAD; SELF_SYMBOLS.tsv inserts one (MATCH).
