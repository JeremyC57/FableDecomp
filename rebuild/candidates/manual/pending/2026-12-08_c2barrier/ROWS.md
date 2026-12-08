# Rows -- agent C2B, 2026-12-08 (diagnostic: nothing landed, no repo file touched; sources under rows/<addr>/)

Grader: `tools/g.py` (the lane's `verify_and_land.parity_of`, retail bytes read from Fable.exe; same compile and compare as
`lane_tools/q.py`). Every grade is in `ATTEMPTS.log`. 15 grade lines in all (14 on 0x00A2F740: c0 twice, v1, v2, v3, f1, f2, f3, s1, s2, s3 three times, m0; 1 on 0x005F59C7).

## 0x00A2F740 C3DMeshStats::InitialiseFromFileData -- best RELOCATION_MATCH (plain compile), was DIFFER(3017v3051)

**Best source: `rows/00a2f740/BEST_s3.cpp`** (= s3.cpp) = B's c0.cpp with two opt-in lines changed, flags `/Gr`, empty header
overlay, today's headers at the brief's commit:
```
-#define FABLE_RETAIL_CCRC_CALC_BODY
+#define FABLE_RETAIL_CCRC_ORIGINAL_TYPED_LOOP_PASS27      (CCRC::Calc as FableWin has it: early `return`)
+#define FABLE_RETAIL_STLP_MAP                             (the opt-in the landed siblings 0x00A91640 / 0x00A8B990 carry)
```
Checked three ways: `g.py` (verify_and_land.parity_of) RELOCATION_MATCH; the leaf symbol is the row's, 3051 bytes, 0 bytes differ
outside the 79 relocation fields (own compare against Fable.exe); `jcmp.py`: all 100 jump targets equal. The leaf's 79 relocations
name the same symbols in the same order as c0's (40 distinct names; `c2/c0_relocs.txt` v `c2/s3_relocs.txt`), so the added
opt-in rebinds no call. **This is a grade, not a
landing**: the relocation targets, the behaviour test, the strong same-TU copies (TERMINAL.md "Landing notes") and the stale
`// Inline-budget:` line are the lander's checks and were not run.

| source | change | grade | notes |
|---|---|---|---|
| c0.cpp | B's record (Codex pass 28 text) | DIFFER(3017v3051), 150 hunks | reproduced |
| v2.cpp | c0, `CCRC_CALC_BODY` -> `CCRC_ORIGINAL_TYPED_LOOP_PASS27` | DIFFER(3051v3051), 121 hunks | registers, code and jump targets all retail's; only `[esp+N]` differs (116 instructions) |
| v1.cpp / v3.cpp | c0, -> `CCRC_PASS22_BODY` / `CCRC_BANK_STATEMENTS_PASS27` | DIFFER(3051v3051), 121 | bytes identical to v2 (any early-return body does it; v2's is the evidenced text) |
| **s3.cpp** | v2 + `FABLE_RETAIL_STLP_MAP` | **RELOCATION_MATCH** | best |
| m0.cpp | c0 + `FABLE_RETAIL_STLP_MAP` (no CRC change) | DIFFER(3017v3051), 150 | bytes identical to c0: the opt-in is neutral under the old split, as acctC measured |
| s1.cpp | v2 + `STLP_SORT_FASTCALL` + `_BODY` | DIFFER(3051v3051), 121 | bytes identical to v2 |
| s2.cpp | v2 + `STLP_DESTROY_AUX_FASTCALL_DECL` | DIFFER(3096v3051), 139 | worse |
| f1.cpp | v2 + no `dummy_name` local | DIFFER(3042v3051), 161 | worse |
| f2.cpp | v2 + `local_origin` declared before `dummy_name` | DIFFER(3051v3051), 122 | worse |
| f3.cpp | v2 + `dummy_name` by value | DIFFER(3052v3051), 119 | worse |

How it went:
1. The CRC change removes the region break of the second split (RULE.md sections 5 and 6; `c2/v2_group_calls.txt`): size 3051,
   frame 0x170, `mov ebp,ecx`, `xor ebx,ebx`, root pointer in esi, the three CRC loops with retail's `je J / jbe X` targets, and
   the point loop that the c2 what-if wi1 had not fixed. `dcmp.py --slots` v retail: 1 hunk (a pad).
2. What was left was the frame packer: ten slots below esp+0x80 joined differently (`rows/00a2f740/v2_slotmap.txt`,
   `v2_frame_packer.txt`). B12F's what-if had the same frame as v2 (`dcmp.py c2/wi1.dis v2.cpp.dis`: the same 15 hunks with and
   without slot masking), so this residue was already under the split one; objcmp.py masks `[esp+N]`, which hid it.
3. Every earlier negative was measured under the wrong split, so I re-tested the three sibling opt-ins TERMINAL.md lists on
   top of v2. `FABLE_RETAIL_STLP_MAP` is the frame. Why it changes the packer's nodes was not looked at.

## 0x005F59C7 CTCInventoryAbilities::ConstructPCExpressionsList -- DIFFER(2649v2652), unchanged (1 grade: the baseline)

Source: `rows/005f59c7/b0.cpp` (the wfB1 draft B names as best). Reproduced: DIFFER(2649v2652), 174 hunks.
Traces: `c2/5f_b0prio.txt` (c2prio), `c2/5f_b0_group_calls.txt` (grpshow).
- The function has 104 blocks (counter 0x108817B8), so every split of three or more candidates goes through the group pass:
  five calls, the first after `const 0` #4 takes ebx (ids #1 `const -1`, #7 `parent`, #20 `this`: one region with edi free, and one block with no free register;
  block lists in `c2/5f_b0_group_calls.txt`). All five calls replay exactly with `tools/grpsim.py`.
- But the first wrong decision is **before any split**: `textBank` #70 (priority 56) is coloured before `const 0` #4 (48) and
  takes edi; retail has `const 0` in edi. That is the priority pass (K of the tail block), as the wfB1 agents measured. The
  barrier rule does not decide it, so I graded no variant.
- What the rule adds (leads, none measured against retail): (a) retail's `or ebx,-1` on two edges (loop bottom 0x005F60F8 and
  loop-skip edge 0x005F6122) is consistent with a region boundary of a group split (a barrier at the END of each predecessor
  of a mixed block), so once the first colouring is right the `-1` piece can be checked with `grpshow.py`; (b) the "block boundary that
  leaves no code" the earlier agents asked for is exactly what an inlined helper's early `return` leaves (RULE.md section 6:
  in 0x00A2F740 it is an empty block between two jump targets). Candidates are the helpers expanded in the tail block; I did
  not find one with evidence in the time I had. (c) 104 blocks is close to the 100-block threshold: a spelling that removes
  five blocks switches every split of this row to the per-candidate walker.

## 0x00F1EED0 NScript::CQ_ArenaScript::PlayWave -- not this class, not touched (0 grades)
Its one-byte residue is the order of two address operands in a `lea` (a hash of symbol numbers, TERMINAL.md). No split barrier
is involved; the rule has nothing to say about it.
