# UNITS/EAX4 gates, round 2 (P50EAX, 2026-12-03; HEAD after the p50 PRED landing, tables 02:15:56Z; grades 02:18Z with no
# LANDING_IN_PROGRESS; the tracker was re-run after the p50-NEWEB landing, see below)

Shadows (work/tools/mkshadow.py, never the repo): **L** = the three rows/ files in place of the landed sources, catalog and table as
today (what land_scripted's recheck sees, since land_all relabels after the land stage); **S** = L + relabel.tsv + TABLE_CHANGES.tsv
(apply_table: delete 2, add 2, rewitness 1, misses 0, multi-target 21 -> 21, new []). Unmodified recheck.py run inside each shadow.

| gate | 0x00C51F00 | 0x00C68510 | 0x00C597E0 |
|---|---|---|---|
| vland non-strict, landing-faithful (L) | RM PASS, graded `?SetEAX4Source@CCodaEAX...` (the Leaf, under the old catalog name) | RM PASS, `?EAX4Source@CEAXBuffer...` | RM PASS, `?EAXSet@CSalBaseVoice...` |
| vland strict (S) | RELOC_IDENTITY: the one RELOC_NAME `?ProcessChanges@CCodaEAX...` -> 0x00C51A20 (label CEAXManager::QueueCommit): DEBT under R-P50EAX-1 | RM PASS | RM PASS |
| vland strict HEAD | HEADER_POLICY (SHARED_HEADER_AVAILABLE CEAXBuffer) | RM PASS | RM PASS |
| leaf HEAD v new | 76 bytes raw EQUAL; 2 relocs same offsets (symbols respelled) | 1184 raw EQUAL; 58 relocs same offsets ($L numbers only) | 55 bytes; only the DIR32 field +0x21 (addend 0 on g_pEAXManager v 0x18 on CODA: both retail 0x0143BB70); relocs same offsets |
| .drectve | EQUAL | EQUAL | EQUAL |
| test | PASS (real test, links the row object) | PASS (HEAD test, method renamed) | PASS (real test) |
| purity | genuine | genuine | genuine |
| pk_all --leaf (S objects) | harness `?Reference@?$CSetEAX4SourceReference@...@?A0x62e5d35c@@...` NOADDR n/n; 0 NEQ | 0 copies | `?GetEAX@CCodaContext` NOADDR n/n; 0 NEQ |
| name_gate (S, --descriptive, --local-ok) | HEAD FAIL (5) -> FAIL (1): the 0x00C51A20 RELOC_NAME (DEBT: split_unknown 3 spellings, unchanged) | HEAD FAIL (4) -> FAIL (3): HEAD's own test-model SHARED_HEADER_AVAILABLE (DEBT F-P50EAX-3) | HEAD FAIL (3) -> PASS |
| laymove | - | - | CCodaVoice.m_pEAXVoice 80 = CSalBaseVoice.m_pEAXSource 80 SAME_OFFSET; CCodaContext.m_EAX = 24 (0x18: CODA 0x0143BB58 + 0x18 = 0x0143BB70, the HEAD global; the second line's DIFF is two different fields by construction, printed for the numeric offset) |

- Harness (R-P50EAX-2): anonymous namespace, `// Fidelity: scaffolding, not retail`, class-template explicit instantiation naming the
  private `CCodaEAX::SetEAX4Source` (AAE), never called; objdump: the helper is in `?A0x62e5d35c`; pk NOADDR n/n; LOCAL_OK.tsv line;
  the same form as the landed 0x0098E770 / 0x00A1A170.
- R-P50EAX-1, DEBT branch: no PDB name set has any CODA / CCodaEAX / CEAXManager / QueueCommit / ProcessChanges symbol
  (evidence/pdb_grep_c51a20.txt: 0 hits in egod_carved_names, egor_pdb_names, egod_pdb_names, _fablewin_api, egod_pdb_func_names,
  egor_publics_noproc), so the 0x00C51A20 relabel is not PDB-proven; the RELOC_NAME stays as DEBT F-P50EAX-1, split 3 -> 3.
- Definer link (evidence/link; expectation EXPECT.txt written first): ext = HEAD objects of the 48 landed rows whose source names
  SetEAX4Source / EAX4Source / EAXSet / SetEAX4Buffer / GetEAX() (46 RM + 2 MATCH). A = ext + HEAD unit objects: 18 duplicates
  (pre-existing among ext). B = ext + new unit objects + NEW 00c51f50: 18, **added 0**. C (planted control) = B + a second copy of
  new 00c68510.obj: **added exactly 1**, `?EAX4Source@CEAXBuffer@@QAEHKPAXKPAPAU_CHANGES@@@Z`, as predicted.
- Table: apply_table --dry on the repo misses 0, multi-target 21 -> 21. Old-spelling census as in round 1 (README).
- Tracker (base H at the current HEAD, expectations EXPECTED_MOVES.tsv): H -> U: 00c51f00 agree_unverified -> agree_descriptive,
  00c68510 standin -> agree_descriptive, 00c597e0 spelling change at agree_descriptive; 0 new or wider splits; 0x00C51A20 stays
  split_unknown 3. U -> U+NEW: 00c51f50 none -> agree_descriptive; 0 new or wider splits.
- T3_PORT_QUEUE / HOLDS: no line names 00c51f50, 00c51f00, 00c68510, 00c597e0, 00c51a20, 00c4f600, 00c51eb0 or 00c52980.
- Headers: none.
