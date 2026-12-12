# Landing c32x_s3a (2026-12-12): Codex pass 32 row 0x00A43CD0 vector<CLipSyncDataBankEntry>::_M_fill_insert

Agent C32X (slice S2C-3, run s3a); coordinator account A landed it with `session_kit/batch_template.sh` (route R56-2) plus the C32 wrapper
gates, on top of the in-place run s3ai (batch 2026-12-12_landing_c32x_s3ai: nine STLport helpers and CLipSyncDataBank members respelled to
their CLipSyncDataBankEntry instances, plus the includer 0x00A43FD0), committed together. Codex's source unchanged; Codex's test plus
`#define FABLE_TEST_LINK_SUBJECT`, so it links the row object. Agent README: AGENT_README.md.

| address | row | grade (strict + plain) | test |
|---|---|---|---|
| 0x00A43CD0 | `?_M_fill_insert@?$vector@VCLipSyncDataBankEntry@@V?$allocator@VCLipSyncDataBankEntry@@@std@@@std@@...` (STLport instance) | RELOCATION_MATCH | PASS, links the row |

## Names
An STLport template instance; the landed resize 0x00A43F20 binds this exact spelling. No descriptive line (std instance; objcheck9's one
`leaf:` line is that std leaf, R-STDLEAF). MANIFEST_RELABEL replaces the manifest's `Vector_InsertRange_CDataBankTextEntry`.

## Gates
- vland --land 1 win of 1, strict headers + strict leaf, own `// Flags:`; flags bad 0; manifest bad []. Table: 4 adds (witness 00a43cd0; one
  reported "dup add", the pair s3ai's replace already made); multi-target 20 -> 20.
- pk / gained (agent evidence, s3ai + s3a landed): OK, EQ 8 / NOADDR 25, every NOADDR copy leafref n / reach n; 0 gained holds. Alone (without
  s3ai) it would hold 6, which is why it lands after s3ai.
- Tracker: 0 expected moves, 0 observed (base taken after s3ai, which made the five moves of the pair).

## Debt
None.

## Bookkeeping
The row leaves UNMATCHED_ROWS.tsv / UNMATCHED_NOW.tsv; its pass 32 RESERVED.tsv line reads `landed`.
