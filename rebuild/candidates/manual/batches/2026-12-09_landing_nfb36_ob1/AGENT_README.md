# run ob1 (agent NFB36, 2026-12-09): the CSalOutputDsReverb unit's /Ob1 flag on its other three rows (brief item 4, D-NFB35-5)

**Needs at landing:** CATALOG_CHANGES.tsv: CompilerFlags `/O2 /Oy /W3 /Ob1` on 0x00C56D30, 0x00C56E40, 0x00C56D70 (was no CompilerFlags), applied before the lander's
recheck. Each row source changes only its `// Flags:` line (`none` -> `/Ob1`) plus one comment line. No header, table, self, descriptive, T3 or tracker change.
**Base:** wt_BEH69 = b88be74589; not stacked.

| row | self (unchanged) |
|---|---|
| 0x00C56D30 | `??0CSalOutputDsReverb@@QAE@XZ` |
| 0x00C56E40 | `??_GCSalOutputDsReverb@@UAEPAXI@Z` (thin row on the 0x00C56D30 unit) |
| 0x00C56D70 | `?CreateReverbBuffer@CSalOutputDsReverb@@UAE_NI@Z` |

## Why
RN-NFB35-6 / D-NFB35-5: retail's CSalOutputDsReverb unit was built without auto-inlining (0x00C56D60 carries /Ob1 since NFB35 ds3); the four rows compile
to the same leaf bytes with and without it. This puts the whole unit on one flag. Inferred (not provable from the leaves): the flag is the unit's, not the row's.

## Not clean / for the coordinator
- The leaf bytes do not depend on the flag (graded RELOCATION_MATCH before and after); the change is fidelity of the unit, so it is optional. A ruling
  that rejects RN-NFB35-6 drops this run with it.
- Tests unchanged.

## Gates
evidence/GATES.txt.
