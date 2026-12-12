# Landing c32x_s3ai (2026-12-12): in-place run s3ai of landing group C32XX

Agent C32X (Codex pass 32 regate), coordinator account A, landing group C32XX (land_cw.sh: session_kit/run_template.sh, land_check
pre / land / post). Agent README: AGENT_README.md.

## Rows (in place)

| address | new leaf | HEAD strict | new strict | new plain | test |
|---|---|---|---|---|---|
| 0x00A42CE0 | `??1CLipSyncDataBank@@UAE@XZ` | HEADER_POLICY | RELOCATION_MATCH | RELOCATION_MATCH | PASS |
| 0x00A42DA0 | `?Close@CLipSyncDataBank@@UAEXXZ` | HEADER_POLICY | RELOCATION_MATCH | RELOCATION_MATCH | PASS |
| 0x00A43500 | `??$__uninitialized_fill_n@PAVCLipSyncDataBankEntry@@IV1@@std@@YIPAVCLipSyncDataBankEntr...` | HEADER_POLICY | MATCH | MATCH | PASS |
| 0x00A43630 | `??$__uninitialized_copy@PAVCLipSyncDataBankEntry@@PAV1@@std@@YIPAVCLipSyncDataBankEntry...` | MATCH | MATCH | MATCH | PASS |
| 0x00A43670 | `??$uninitialized_fill_n@PAVCLipSyncDataBankEntry@@IV1@@std@@YIPAVCLipSyncDataBankEntry@...` | HEADER_POLICY | MATCH | MATCH | PASS |
| 0x00A43720 | `??$__copy_backward@PAVCLipSyncDataBankEntry@@PAV1@H@std@@YIPAVCLipSyncDataBankEntry@@PA...` | HEADER_POLICY | MATCH | MATCH | PASS |
| 0x00A438E0 | `??$__copy@PAVCLipSyncDataBankEntry@@PAV1@H@std@@YIPAVCLipSyncDataBankEntry@@PAV1@00ABUr...` | HEADER_POLICY | MATCH | MATCH | PASS |
| 0x00A43A00 | `??$__destroy_aux@PAVCLipSyncDataBankEntry@@@std@@YIXPAVCLipSyncDataBankEntry@@0ABU__fal...` | HEADER_POLICY | MATCH | MATCH | PASS |
| 0x00A43B20 | `?_M_insert_overflow@?$vector@VCLipSyncDataBankEntry@@V?$allocator@VCLipSyncDataBankEntr...` | HEADER_POLICY | RELOCATION_MATCH | RELOCATION_MATCH | PASS |
| 0x00A43FD0 | `??_GCLipSyncDataBank@@UAEPAXI@Z` | RELOCATION_MATCH | RELOCATION_MATCH | RELOCATION_MATCH | PASS |

## Coordinator's checks (land_check reports)
- screen (/tmp/claude-0/s/998039617953/scratchpad/land/C32XX/s3ai): no oracle.tsv, no binaries, no file over 400 KB, no hex dumps
- holds: claim C32XX done; no T3 line, live lock or open claim names any of the 10 rows
- results: RESULTS.tsv has one header and one line per row (10)
- stale: orig/ equals HEAD (20 files); head/payload.json equals a fresh payload for all 10 rows
- stale: HEAD graded into headwd/ and pk_all run on all 10 HEAD objects (pk_head_<addr>.tsv)
- lander: 10 landed, 0 held; multi-target lines 20 -> 20
- pk_all --leaf on all 10 landed objects: each `# leaf` line names the row's self; 0 leaf-referenced NEQ outside RN564-2; 0 NEQ debt line(s), each also NEQ in HEAD's object (listed in UNEXPECTED.txt)
- re-witness (slot reader, 10 rows): rows with a missing pair 1 of 10; control 6 of 6 table lines reproduced (0 through a slot), 0 not
(group) tracker against base.json: exactly the 5 expected moves; agree_pdb 34508, agree_std 5685

## Notes (coordinator)
- Codex pass 32's respell/ sources for nine owners, unchanged, plus the includer 0x00A43FD0 (`??_GCLipSyncDataBank`, which includes 0x00A42CE0's
  source; only a `// Flags: /Gr` line added). The STLport helpers move from NGameText::CDataBankTextEntry and stand-in names to their
  CLipSyncDataBankEntry instances; 0x00A42DA0 Close becomes virtual (`UAEXXZ`, Ego_r and FableWin). Strict 10 / 10 (HEAD 2 / 10).
- Catalog flags: Codex's sources rely on `/Gr` where HEAD's local models wrote `__fastcall`; CATALOG_FLAGS.tsv (8 lines, `/O2 /Oy /W3 /Gr`) was
  applied with session_kit/catalog_flags.py in land_cw.sh's MIDHOOK, before the land step; c32book flags afterwards: 0 bad.
- Tests: the ten landed tests, unchanged (model-only, existing R-HOSTMODEL debt carried from their original landings; no new debt). Codex's link
  tests were not used: 00a42ce0 / 00a42da0 ran cl.exe over 10 minutes at /Od (gap: they need a lighter fixture); 00a438e0 uses a banned
  `/alternatename` pragma.
- deflink: `??1CLipSyncDataBank` is defined non-COMDAT in both the 0x00A42CE0 and 0x00A43FD0 objects. HEAD's two objects give the same
  duplicate (0x00A43FD0 includes 0x00A42CE0's source); pre-existing, unchanged.
- Re-witness derived 1 hand add and 16 vtable-slot adds (derived_not_applied/); optional table coverage, not needed by any gate, not applied.

## Debt
None.
