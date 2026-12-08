# VC7.1 c2.dll (13.10.3077): where a live-range split puts its barrier tuples (IL kind 0x1C)

Agent C2B, 2026-12-08. Diagnostic work; nothing here was landed. c2.dll sha256 `bcd28f39...6b81e`, image base 0x10700000.
All addresses are in that file. "Measured" = read from the running compiler with `tools/grp.py` / `tools/bar.py` (gdb on a copy
of c2.dll); "read" = from the disassembly only (`tools/c2fn.py <entry>`, listings in `c2/fn_*.txt`).

## 0. Corrections to the request
- The barriers of 0x00A2F740's second split of `this` are **not** written by 0x107A9634 / 0x107A9518. Measured on c0.cpp: that
  pair ran three times in the whole function (candidates #32, #1, #5, before split 5). The second split goes through the
  **group pass 0x107A8F54**, which calls the per-block helper 0x10740EBC and writes its tuples through 0x107967B2 (a tuple
  with a
  whole id set) and 0x1078BD48 (a tuple with one id). `c2/c0_group_calls.txt`, `c2/c0_second_split_boundaries.txt`.
- Block +0x40 and +0x54 are sets of **register numbers** (1 eax, 2 ecx, 3 edx, 4 ebx, 6 ebp, 7 esi, 8 edi; +0x54 also
  holds numbers 58..73, not identified, which the integer class never tests), not candidate ids. B12F's df.py decoded them as
  ids, which is why "c2's live sets do not explain the barriers"
  (TERMINAL.md item 5). +0x54 is the set the rule tests.
- B12F's what-if wi1 is "retail outside the point loop" only with `[esp+N]` masked (objcmp.py masks it). Its frame slots differ
  from retail's in 100+ instructions (a second, independent residue; see ROWS.md).
- Block numbers: the text below uses B12F's numbers (priority-pass order). `grp.py` numbers blocks by their position in the
  function's block list at each call, which is B12F's number + 1 in c0 and v2 at the second split (the generated
  `c2/*_group_calls.txt` use list positions; `c2/c0_second_split_boundaries.txt` is converted back).

## 1. The rule in short
When one colouring step leaves **three or more** candidates without a register in a function whose block counter
(0x108817B8; measured 104 for a 104-block list, 174 and 180 for lists of 175 and 181) is **100 or more**, c2 splits them
together. It walks the blocks **in layout order** and groups them into
regions: a region is a set of blocks across which at least one register of the class is used by nothing (block +0x54). A
block joins the region of the **first predecessor in its predecessor list** that already has a region and still shares a free
register with it; failing that, of the first already-numbered successor; failing that, it opens a new region. Barrier tuples
go on every edge between two regions. The region test itself reads only which blocks the candidates are live in (+0x50), the
registers each block uses (+0x54) and the **order of the blocks and of the predecessor lists**; it does not read the
candidates' allowed sets, priorities or reference positions. (Those still shape its inputs: they decide which candidates end
up in the group, which registers the already coloured candidates occupy in each block, and where the candidates are live. A
block with no free register at all places its barriers by use position, section 3.)

**Checked by replay:** `tools/grpsim.py` recomputes pass 1 and pass 2 below from the dumped sets and lists and compares with
what c2 did. All ten group calls traced (3 in c0.cpp, 2 in v2.cpp, 5 in 0x005F59C7's b0.cpp; 21 to 172 blocks, 1 to 11
regions, 5 to 51 barrier placements) agree exactly: every block's region number, every region's register set, and the ordered
list of barrier sites (`c2/grpsim_result.txt`).

Fewer than three candidates, or fewer than 100 blocks: each candidate is walked alone by 0x107A9634 / 0x107A9518 (section 4).

## 2. The group pass 0x107A8F54(function, ids, class_regs) -- read, and measured on three sources
Called from 0x10740262 and 0x107A8FD8. `ids` = bit set of the candidate ids to split; `class_regs` = copy of the register
class's set (`0x108A7B40[class]`; measured {eax, ecx, edx, ebx, ebp, esi, edi}, without ebp in the ebp-framed 0x005F59C7).
```
0x107A8F54:
  if popcount(ids) < 3 (0x10782133) or [0x108817B8] < 100:            // 0x107A8F70, 0x107AE60F
      for each id in ids: 0x107A9634(candidate(id), class_regs)       // section 4
      return
  regions = empty list; count = 0; chain = none
  // pass 1 (0x10740ABE): blocks in layout order (block +0 = next)
  for block in function.blocks:
      if (block.live_or_referenced[+0x50] & ids) == 0: continue       // 0x1077B3C9
      block.chain[+0x3C] = chain; chain = block
      A = class_regs - block.regs_used[+0x54]                          // 0x10740ADC..0x10740AE6
      if A is empty:                                                   // 0x10740AEE: block.region[+0x38] stays 0
          for each id in ids: 0x10740EBC(block, candidate(id), class_regs)   // section 3
          continue
      for pred in block.preds[+0x08] (list order; node +4 next, +8 block):    // 0x10740AFB
          r = pred.region[+0x38]; if r == 0: continue
          if (A - regions[r].regs_used) is empty: continue             // 0x10740A6E..0x10740A8E
          block.region = r; regions[r].regs_used |= block.regs_used; goto next_block
      for succ in block.succs[+0x0C] (list order; node +0 next, +0xC block):   // 0x10740B32
          r = succ.region; if r == 0: continue
          if (A - regions[r].regs_used) is empty: continue             // 0x107275F7..0x1072762C
          block.region = r; regions[r].regs_used |= block.regs_used; goto next_block
      count += 1; regions[count].regs_used = copy(block.regs_used); block.region = count    // 0x10740B46..0x10740BAC
  // pass 2 (0x107409D8): the blocks of the chain, last to first
  for block in chain:
      r = block.region
      if r == 0:                                                       // 0x10740DE2
          barrier(ids) at the START of block and at the END of block
          continue
      n = number of preds; m = number of preds with region r          // 0x107409F0
      if m < n:
          if m == 0: barrier(ids) at the START of block                // 0x1074099F
          else: for each pred with region != r: barrier(ids) at the END of pred     // 0x10740DBC
      n = number of succs; m = number of succs with region r          // 0x10740A16
      if m < n:
          if m == 0: barrier(ids) at the END of block                  // 0x10740CCE
          else: for each succ with region != r: barrier(ids) at the START of succ   // 0x10740A4C
  clear +0x38 / +0x3C along the chain
```
`barrier(ids) at the START` = after the block's first tuple (+0x1C); `at the END` = before the block's end tuple (+0x20, its
+0x10 is the last tuple). If a kind-0x1C tuple is already there the ids are OR-ed into its set (tuple +0x18, 0x107AFAC0), else a
new tuple is made (0x107967B2: kind 0x1C, opcode word 0x2C7, +0x18 = id set, line = `[0x108A9120]`). The block gets flag
0x40000 at +0x18. A predecessor or successor that is not in the chain (the candidates are not live there) has region 0 and
counts as "not in my region".

The split pass 0x1078B2AA then reads the tuples: 0x1078B346 makes every block that holds a 0x1C tuple naming a candidate a KILL
block for it, 0x1078B51C solves, 0x1078B372 makes one piece per reached region (B12F's measurement; reproduced).

## 3. The per-block helper 0x10740EBC(block, cand, class_regs) -- read; its call sites and results measured
Used by the group pass for a block with no free register. It only puts barriers **before uses**:
```
  occupied = copy(block.regs_live_in[+0x40])       // register numbers held at block entry
  free     = class_regs - occupied
  for tuple in block (forward, +0 = next), real tuples only (tuple +9 bit 0):
      if tuple.opcode[+4] != 0x26B and tuple reads cand (source list +0x28: operand kind 1, +0x1C == cand) and free is empty:
          free = class_regs - occupied
          new 0x1C tuple {cand.id} before the tuple (0x1078BD48); block.flags |= 0x40000        // 0x107411CD
      for each source operand that is a last use (operand +0x15 bit 0x10, +0x14 sign clear) of a coloured candidate or a
          hard register: occupied -= its register                                               // 0x10741043
      if tuple.flags[+0x16] & 2 and not (cand[+6] & 2): free &= [0x108B0054]                    // measured {ebp, esi, edi}
      for each destination operand (+0x2C): a coloured candidate / hard register: free -= reg; occupied |= reg
                                            kind 0xB (a register set, operand +0x18): free -= set
      if tuple.opcode != 0x26A and tuple writes cand (operand +0x14 & 0xF == 0): free = class_regs - occupied
```

## 4. The per-candidate walker 0x107A9634(cand, class_regs) / 0x107A9518 -- read; its barrier sites measured
(c2/v2_group_calls.txt)
Used when fewer than three candidates are split or the function has fewer than 100 blocks (callers 0x10722D49, 0x1078473F,
0x107A8FAC).
```
0x107A9634:
  S = empty; n = 0
  for block from cand.first_block[+0x28] to cand.last_block[+0x2C]:
      if cand.id not in block[+0x50] or block.visited[+0x3C] != 0: continue
      n += 1; block.visited = -1
      if block.region[+0x38] == 0: block.region = n; S = empty  else S = class_regs
      if 0x107A9518(cand, block, S, mode 1, class_regs) and cand.id in block.live_out[+0x4C]:
          if any succ has a region already: barrier {cand} at the END of block (0x1073FBE3); continue
          push every succ with cand live in (+0x48) on a work list, succ.region = n
          while work list: b = pop
              if not 0x107A9518(cand, b, S, mode 0, class_regs): continue
              if cand.id not in b.live_out: continue
              if a succ has a region other than n: barrier {cand} at the END of b (0x107A9A72); continue
              push every succ with region 0 and cand live in; succ.region = n
  clear +0x38 / +0x3C from cand.first_block to cand.last_block

0x107A9518(cand, block, S, mode, class_regs) -> 1 = a register stayed free to the block end (S updated), 0 = stop here:
  occupied = copy(block.regs_live_in[+0x40]); free = copy(S)
  for tuple in block, forward:
      not a real tuple: if it is a 0x1C tuple naming cand: mode 0 -> return 0; mode 1 -> free = empty.   continue
      if tuple reads cand:                                                              // 0x107A9711
          if free is not empty: S = free
          else: free = class_regs - occupied; new 0x1C {cand} before the tuple (0x107A9747); mode 0 -> return 0
      if tuple.flags[+0x16] & 2 and not (cand[+6] & 2):                                 // 0x10730A2D
          free &= [0x108B0054]; if free is empty: free = (class_regs - occupied) & [0x108B0054];
                                                  new 0x1C {cand} before the tuple (0x10730A7F); mode 0 -> return 0
      last uses free their register from `occupied`; destinations: free -= reg, occupied |= reg; kind 0xB: free -= set
      if tuple writes cand: free = class_regs - occupied; mode 0 -> return 0
  if mode 0: block.visited = block.region
  if free is empty: barrier {cand} at the END of block (0x107A9672); return 0
  S = free; return 1
```
One set S is shared by the whole region and narrows in work-list order, not per path.

Other writers of 0x1C tuples, seen but not analysed: 0x10796896 (a wrapper round 0x107967B2 with a tuple in eax; it wrote the
three tuples of block 13 at the first split, and three or six more at later splits), 0x107ECC88 (16 tuples before the first
integer colouring step; not identified), 0x1078BEA2 (inside the split pass, on an edge to a successor; 13 calls late in c0).

## 5. 0x00A2F740: the per-boundary log of the second split (c0.cpp) and what decided it
`c2/c0_second_split_boundaries.txt` has all 51 barrier placements with the site that fired. The part that matters:

| region | blocks | registers still free | why it starts |
|---|---|---|---|
| 1 | 1-11 | ebp | first block |
| (none) | 12-13 | - | the helper-point CRC loop: the five candidates are not live there (first split) |
| 2 | 14-133 | ebp | block 14 = the loop's exit block. Its only predecessor is 13 (no region), its successor 15 is not numbered yet: new region |
| 3 | 134-140 | edi | sphere Info #118 has ebp from 134 on |

Block 15 (the join after the inlined `GetCRC`) has the predecessor list [14, 11, 10]. 14 comes first, so 15 joins region 2
although 10 and 11 are in region 1 and **both regions have the same free register (ebp)**. Everything after it follows 15.
The barriers B12F listed are exactly the edges between regions 1 and 2: 1->132, 2->34, 32->4, 10->15, 11->15 (ends of blocks
1, 2, 10, 11, 32; starts of 4, 14, 15, 34, 132), plus 133->134.

## 6. The source fact
Regions 1 and 2 are one region when the join block's **first** predecessor is a block of region 1. The inlined
`CCRC::Calc` decides that:

- `if (byteCount != 0) { for (...) ...; } return seed;` (FABLE_RETAIL_CCRC_CALC_BODY, c0.cpp): the zero-length test and the
  loop's zero-trip test both jump to the join; the join's predecessors are [loop exit, zero-trip test, length test]. Loop
  exit first -> new region -> the barriers above. Machine code: `je J ... jbe J`.
- `if (byteCount == 0) return seed; for (...) ...; return seed;` (FableWin's text 0x0186D2D0 per the comment in
  engine/CCRC.h and B12A's NOTES.md item 4: "early-return `if (byteCount==0) return seed;` form"; the existing opt-ins
  FABLE_RETAIL_CCRC_ORIGINAL_TYPED_LOOP_PASS27 / _PASS22_BODY / _BANK_STATEMENTS_PASS27): the early `return` keeps a block of
  its own (v2: block 11, successor = the join) and the `for` keeps its exit block (16, predecessors [loop exit 15, zero-trip
  test 12]). The join (17) has predecessors [11, 16]: the early-return block is first and is in region 1, so the join and
  everything after it stay in region 1. (How c2 orders a predecessor list was not read; these two lists, [14, 11, 10] and
  [11, 16], are the observations.) Measured (v2.cpp): region 1 = blocks 1-12, 17-139, free ebp; region 2 = the two
  loop-exit blocks 15-16. Machine code: `je J ... jbe X ; X: reload ; J:` -- which is retail's
  `je 0x00A2F8CA ... jbe 0x00A2F8C6`, a difference the graders hide because they normalise jump targets.

Plain compile, no c2 patch: 3017 -> 3051 bytes (retail 3051), frame 0x170, `mov ebp,ecx`, `xor ebx,ebx`; with `[esp+N]`
masked the whole function is retail's instruction for instruction (`tools/dcmp.py --slots`: 1 hunk, an alignment pad;
`tools/jcmp.py`: all 100 jump targets equal). The frame slots that were still different are a separate residue; with
`FABLE_RETAIL_STLP_MAP` added the row grades RELOCATION_MATCH (ROWS.md).

## 7. How to use this on another row (for MATCHING_PLAYBOOK.md)
1. Trace: `python3 tools/grp_host.py row.cpp out.json [flags]` with `GRP_CFG='{"func": "<substring of the mangled name>"}'`,
   then `python3 tools/grpshow.py out.json`. It prints every group call: the ids, each region's blocks and free registers, the
   barrier sites, and every per-candidate walker call.
2. A piece boundary retail does not have = two regions with a common free register that were not merged. Look at the first
   block of the later region: its predecessor list (and which predecessors had a region when it was visited, in layout order).
3. Levers are things that change the block list or a predecessor list without changing code: an inlined helper's early
   `return` (keeps a block; one measured case), `if (!c) return x; loop` v `if (c) { loop }`; possibly the order of the arms
   that reach a join (not measured).
   Read retail's **jump targets**: two tests that jump to one label in ours and to two labels a reload apart in retail are this
   rule's signature.
4. The region test does not read the candidate's priority or reference positions, so an edit aimed at those moves a group
   split only through its inputs (who is in the group, the registers used per block, liveness). Check with the trace whether
   the regions changed before reading bytes. A per-candidate split (section 4) does depend on use positions.
5. A fix to the split can leave a different residue visible (here: frame slots). Measurements made under the wrong split are
   void: re-test the recorded negatives on top of the fixed source. In 0x00A2F740 an opt-in measured byte-neutral under the old
   split (by two earlier agents, and again here: m0.cpp) was the whole remaining difference under the new one.
6. Mind the threshold: 3 candidates / 100 blocks. A row near either number changes algorithm when a spelling adds a block or a
   candidate.
