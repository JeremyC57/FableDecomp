# tools02c: respell_batch rewrites a full old self `// Leaf:` line, and writes FILES.tsv column 4 kit-relative

A small follow-up to tools02 G2 and tools02b. It is one patch against `naming_batch/respell_batch.py` as applied at 9759264250 (unchanged
since); `git apply --check -p1` is clean at 88793e2a2f. Nothing changes until the coordinator applies it.

| file | what |
|---|---|
| `patches/01_respell_batch_self_leaf_files.patch` | the two fixes below (7 changed lines) |
| `test_tools02c.sh WT [OUT]` | replays S1_SW1's 0x004E55F1 with the applied tool (the gap must show) and with the patch (it must not); prints `TEST_TOOLS02C_OK` |
| `logs/` | `test_tools02c.log`; `test_tools02b_with_02c.log` (the tools02b S2_04 / S2_05 replays with the 02b + 02c tool: `TEST_TOOLS02B_OK`) |

## 1. A full old self Leaf line (finding S1_SW1-1)
`normalize_comments` rewrote a `// Leaf:` line only when it was plain (`// Leaf: Transfer`) or cut short. A full mangled Leaf line equal to
the row's old self stayed in place after a self respell. The tracker reads that line, so it went on seeing the old self:
- S1_SW1's first build: 9 rows read rtti_identified -> split_fixable;
- 0x006ED9E0 did not move.

The kit's Leaf lines were fixed by hand.

Now a Leaf line equal to the self line's old spelling X is rewritten to the new self, as the cut-short case is. HAND self lines (tools02b)
now carry their X too, so they are covered.

## 2. FILES.tsv column 4 (the coordinator, from S2_TSE)
Column 4 was the scratch path, relative to the repo the build ran in, so agents rewrote it by hand. It is now `stage/<path>`, the
kit-relative form the shared gate reads (`land_check.sh` step 1: `<kit>/stage/<path>`).

## Test (`logs/test_tools02c.log`)
The case is 0x004E55F1 at 88793e2a2f. The input is S1_SW1's staged source with the old full Leaf line put back, which is what the agent's
edit looked like before the hand fix.

| tool | result |
|---|---|
| applied (9759264250) | the gap shows: the Leaf line keeps `?Transfer@CHeroSuitDef@@QAEXPAVCPersistContext@@@Z`, the tracker check has 1 mismatch, and column 4 is a scratch path |
| patched | all six checks hold: the Leaf line is the new self, the tracker matches 1 move (rtti_identified -> agree_pdb), column 4 is `stage/<path>`, and the staged source equals S1_SW1's (hand-fixed) |

## Not here
- The header mode for `build` (finding S2_HDRA-5) goes in tools02d.
- So does the naming_status refinement from K03-2: a `??_7` whose template argument differs from the RTTI class at its address. Its full
  class comes from the slot functions' RTTI notes (`rtti-vtables.tsv` slot -> `labels_manifest_sync_2026-11-03.tsv`).
