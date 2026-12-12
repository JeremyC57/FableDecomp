# Landing c32x_s2u (2026-12-12): Codex pass 32 row 0x012152D0, the unwind funclet of DecodeXboxAdpcm 0x00C425E0

Agent C32X (run S2U); coordinator account A landed it with `session_kit/batch_template.sh` (route R56-2) plus the C32 wrapper gates. The
source is the landed Unwind-row form: `// Flags: /EHsc` and an `#include` of the landed 0x00C425E0 source (Codex's own-tree include path
respelled to it). The test is the parent's landed link test, which reaches this funclet through its throwing cases. Agent README: AGENT_README.md.

| address | row | grade (strict + plain, /EHsc) | test |
|---|---|---|---|
| 0x012152D0 | self `?DecodeXboxAdpcm@@YIJPBXKKPAXK@Z`, leaf_given `Unwind@012152d0` (as the landed Unwind rows) | RELOCATION_MATCH | PASS |

## Gates
- vland --land 1 win of 1, strict headers + strict leaf; catalog `/O2 /Oy /W3 /EHsc` (from the source's Flags line); flags bad 0; manifest bad [].
  objcheck9's one `leaf:` line is the `Unwind@012152d0` placeholder, the landed Unwind-row form. No name line: the parent's descriptive name covers it.
- Table: TABLE_CHANGES empty. The gate's pairing of the funclet's jmp read `??1CImaAdpcmCodec@@QAE@XZ -> 9cc5efb0` (0x9C000000 past the real
  target 0x00C5EFB0, already bound with witness 00c425e0), so the agent dropped it; the coordinator checked that no `9cc5efb0` line was written
  (reloc_bindings unchanged). HEAD has one older line with the same offset bug (`??1CVtable_012b9584@@UAE@XZ 9cc69870 012165b8`); left for a fix pass.
- Tracker: exactly the 1 expected move (0x012152D0 untracked -> agree_unverified), 0 new splits.

## Debt (DEBT.tsv): 1 R-EHSTATIC line
The parent's `__ehhandler$?DecodeXboxAdpcm@@YIJPBXKKPAXK@Z` static reads NOADDR in pk_all; with `--addrs` it reads EQ at 0x012152D8
(evidence/PK_012152d0_ehcheck.tsv; `$L471`, this row's own funclet, reads SELF). Retail's push operand 0x012152D8 at 0x00C425E2 was read by
the coordinator for the s2b landing (batch 2026-12-12_landing_c32x_s2b, evidence/RETAIL_EH_BINDING.txt).

## Bookkeeping
The row leaves UNMATCHED_ROWS.tsv / UNMATCHED_NOW.tsv; its pass 32 RESERVED.tsv line reads `landed`.
