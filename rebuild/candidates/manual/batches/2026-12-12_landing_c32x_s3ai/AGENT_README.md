# C32X run s3ai (in place): the lip-sync bank's STLport helpers respelt to their CLipSyncDataBankEntry instantiations, ~CLipSyncDataBank and Close re-authored (land BEFORE s3a)

The Codex row s3a 0x00A43CD0 (vector<CLipSyncDataBankEntry>::_M_fill_insert) calls helpers that HEAD names for NGameText::CDataBankTextEntry or with stand-in names. This run applies Codex pass 32's respell/ sources for the nine owners, unchanged, and recompiles the one landed includer.

**Names (evidence).**
- The call graph is one vector<CLipSyncDataBankEntry>. Landed resize 0x00A43F20 binds _M_fill_insert 0x00A43CD0, `__copy<CLipSyncDataBankEntry*>` 0x00A438E0 and `__destroy_aux<CLipSyncDataBankEntry*>` 0x00A43A00 under exactly these spellings (reloc_bindings, witness 00a43f20). _M_fill_insert calls 0x00A43630 / 0x00A43720 / 0x00A43670 / 0x00A43890 / 0x00A43B20, and _M_insert_overflow calls 0x00A43630 / 0x00A43500 / 0x00A43A00. Retail has no ICF (one address, one name), so each helper is the CLipSyncDataBankEntry instantiation.
- Landed 0x00A43890 is already `std::fill<CLipSyncDataBankEntry*>`.
- Both entry types are 8-byte records (counted pointer + 4 bytes), which is why the bodies matched under the other type.
- The helper names are STLport 4.6's own template names (tracker class std). No PDB set has them (Ego_r and FableWin use Dinkumware), so no DESCRIPTIVE lines.
- `?Close@CLipSyncDataBank@@UAEXXZ` (virtual) and `??1CLipSyncDataBank@@UAE@XZ` are in two PDB sets (Ego_r 00B55720 / 00B55600, FableWin 0310D120 / 0310D050). HEAD's Close self was `QAEXXZ`. The header text for the virtual Close is already in HEAD (FABLE_RETAIL_LIPSYNC_BANK_CLOSE / _DTOR).

| Row | Change | Grades plain / strict (HEAD) | Test |
|---|---|---|---|
| 0x00A42CE0 ~CLipSyncDataBank | Codex re-author on engine/CLipSyncDataBank.h; calls the helpers by their std names | RELOCATION_MATCH / RELOCATION_MATCH (HEAD RELOCATION_MATCH / HEADER_POLICY) | landed, unchanged, PASS |
| 0x00A42DA0 Close | self `QAEXXZ` -> `UAEXXZ`; std helper names | RELOCATION_MATCH / RELOCATION_MATCH (RM / HP) | landed, unchanged, PASS |
| 0x00A43500 | `__uninitialized_fill_n<CDataBankTextEntry*>` -> `<CLipSyncDataBankEntry*>` | MATCH / MATCH (M / HP) | landed, unchanged, PASS |
| 0x00A43630 | `__uninitialized_copy` respelt | MATCH / MATCH (M / M) | landed, unchanged, PASS |
| 0x00A43670 | `uninitialized_fill_n` respelt | MATCH / MATCH (M / HP) | landed, unchanged, PASS |
| 0x00A43720 | stand-in `CopyBackward_DataBankTextEntry_00a43720` -> `__copy_backward<CLipSyncDataBankEntry*>` | MATCH / MATCH (M / HP) | landed, unchanged, PASS |
| 0x00A438E0 | stand-in `Copy_DataBankTextEntry_00a438e0` -> `__copy<CLipSyncDataBankEntry*>` | MATCH / MATCH (M / HP) | landed, unchanged, PASS |
| 0x00A43A00 | `__destroy_aux` respelt | MATCH / MATCH (M / HP) | landed, unchanged, PASS |
| 0x00A43B20 | vector<CLipSyncDataBankEntry>::_M_insert_overflow on the shared STLport vector | RELOCATION_MATCH / RELOCATION_MATCH (RM / HP) | landed, unchanged, PASS |
| 0x00A43FD0 ??_G | source unchanged except `// Flags: /Gr` (it includes the 0x00A42CE0 TU) | RELOCATION_MATCH / RELOCATION_MATCH (= HEAD) | landed, unchanged, PASS |

- Strict: 10/10 (HEAD 2/10). No gate is lowered.
- **Flags.** The Codex sources use `// Flags: /Gr`; HEAD's local models spelled `__fastcall` instead, and HEAD's catalog has no CompilerFlags for 0x00A42CE0, 0x00A42DA0, 0x00A43500, 0x00A43670, 0x00A43720, 0x00A438E0, 0x00A43B20 and 0x00A43FD0. CATALOG_CHANGES has a `CompilerFlags` line for each (`/O2 /Oy /W3 /Gr`), and CATALOG_FLAGS.tsv repeats them in session_kit/catalog_flags.py's input format (`address flags`), to run before the land step. (fx/grade.sh now grades a row with its own `// Flags:` line.)
- **Tests.** All ten are the landed tests, unchanged: model-only (existing debt, not new); several still model the old CDataBankTextEntry record, which has the same 8-byte shape. Codex's link tests were not used:
  - 0x00A42CE0 / 0x00A42DA0: cl.exe /Od ran over 10 minutes at full CPU on each (TCC_FAIL at the grader's 180 s, and over 10 min in a standalone try), so I stopped it. Gap: those link tests need a lighter fixture.
  - 0x00A438E0: it uses an `/alternatename` linker pragma (banned).
  - The other helper tests are two-line includes of the 00a43cd0 test; s3a carries that test as a link test of 0x00A43CD0.
- **Landed includer.** 0x00A43FD0 (`CLipSyncDataBank_scalardeletingdestructor_00a43fd0.cpp`) includes the 0x00A42CE0 source, so it is a row of this run: graded RELOCATION_MATCH plain and strict with the new text and /Gr. Its object and 0x00A42CE0's both define `??1CLipSyncDataBank@@UAE@XZ` non-COMDAT: the same at HEAD (deflink of HEAD's two objects), the included-TU pattern, not new.
- **No shared-header edit** (include/ is empty).

## Files
- RESULTS: 10 ACCEPT. SELF_SYMBOLS: 8 lines (every respelt self; 0x00A42CE0 and 0x00A43FD0 keep theirs).
- TABLE_CHANGES: 6 replaces, each witnessed by a row of this run (00a42ce0 x2, 00a42da0 x2, 00a43b20 x2): the old local / CDataBankTextEntry spellings of 0x00A43A00, 0x00A438E0, 0x00A43630 and 0x00A43500 become the std instantiation names. No HAND_TABLE_CHANGES.
- The NEW externals tabdiff lists for 0x00A42CE0 / 0x00A43FD0 are the vtable's slot references (data relocations); no pair names a target, so no table line; the tracker sim shows no effect.
- CATALOG_CHANGES: 3 auto_re_name (00a43630, 00a43720, 00a438e0) + 8 CompilerFlags. relabel: the same 3.
- No DESCRIPTIVE_CHANGES. NAME_FIXES: none (the old stand-in names occur only in these rows' own sources and in the landed 0x00A43720 test, which is unchanged).

## Checks
- gained: 0 holds on all 10 (evidence/GAINED.txt). postpk (s3ai landed): OK, 0 failing (evidence/POSTPK.txt).
- Tracker (evidence/TRACKER_SIM.tsv, s3ai alone): 5 moves, 0 new splits. 0x00A42DA0 rtti_identified -> agree_pdb; 0x00A43720 standin -> agree_std; 0x00A438E0 and 0x00A43A00 split_unknown -> agree_std; 0x00A43B20 agree_unverified -> agree_std. 0x00A43500 / 0x00A43630 stay agree_std.
- With s3a (evidence/TRACKER_SIM_GROUP.tsv): the same 5 moves, all in this run's EXPECTED_MOVES; 0 new splits.
- tabsim (s3ai then s3a): 0 misses. deflink (ten objects + s3a's): the one duplicate above, pre-existing.
- evidence/ holds no Python traceback; no banned text in rows/tests/README.

## T3_PORT_QUEUE lines settled
None (case-insensitive grep: no line).
