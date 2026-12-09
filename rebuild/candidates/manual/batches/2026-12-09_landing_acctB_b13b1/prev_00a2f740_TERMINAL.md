# 0x00A2F740 C3DMeshStats::InitialiseFromFileData -- TERMINAL (B12F, 2026-12-08)

State: terminal. Best = `v/c0.cpp` (= `differ/00a2f740_c0.cpp`, the Codex pass-28 text), DIFFER(3017v3051), 150 hunks, flags /Gr, empty
header overlay. Grades: 6 by B12A (run 10; its b0 was SRC_FAIL) + 2 by B12F (s1, s2). No evidenced source form moves the residue; what is left is one decision of
VC7.1's live-range splitter, now measured down to the block edges (below). Nothing here may be landed.

## Exact residue (unchanged)
- Retail keeps `this` in ebp from the entry to the packed-names memmove (one hole at the helper-point CRC loop, reload `mov ebp,[esp+7Ch]`
  0x00A2F8C6) and reloads it from its home in the sphere / box tail (0x00A300F3, 0x00A30194). Ours: `this` esi in the entry block only,
  in memory through the point and dummy loops, ebp from the volume loop on.
- Everything else follows from that: `dummy_name` takes ebp in ours (retail: esi def + spill [esp+38h] -> frame 0x170 v 0x16C), the entry
  zero is in esi (retail ebx, byte stores through bl, `cmp edi,ebx`), root's chunk pointer is reloaded twice (retail esi across HasHelpers /
  GetHelpers), the volume loop hoists &MeshVolumes (retail `lea edi,[ebp+58h]` in the loop).
- The sphere / box tail, the three inlined CRC loops and every call target already equal retail.

## What B12F checked
1. FableWin locals (fw_mod1079.txt, S_GPROC32 `C3DMeshStats::InitialiseFromFileData`): this, name, file_data, animated, pool, root,
   helper_points, dummy_objects, mesh_volumes, helper_point_names, dummy_object_names, packed_names, bounding_sphere_data,
   bounding_box_data; block { helpers, point_data, dummy_data, volume_data; { helper_point } { dummy, local_origin, dummy_name;
   { objname, generator } } { mesh_volume } } { center, diag }. c0 has exactly these, in these scopes. No missing or extra local.
2. Body visibility of the three std::sort instantiations (retail-TU COMDATs 0x00A355F0 / 0x00A35150 / 0x00A351B0), the one gap the earlier
   agents reasoned about but never measured: s1 = c0 + FABLE_RETAIL_STLP_SORT_FASTCALL + _BODY -> DIFFER(3017v3051), 150 hunks, same bytes.
3. IL regime (c2.dll gate 0x1077BE49, 10000 tuples): the function has 1556 tuples in 176 blocks -> normal regime; not a regime-1 row.
4. Allocation trace of c0 (c2probe/c2prio.py --trace --blocks; c2/c0.trace, c2/c0.blk): same picture as the acctC traces. `this` is
   allowed ebx / ebp only (rep movsd excludes esi / edi); first split at the CRC text pointer (hole = blocks 12-13); sphere Info takes ebp
   (priority 0, only register left); `this` loses its last register and is split again into entry / helpers / PackNames pieces
   (priorities 136 / -347 / 390); `dummy_name` (-18) beats the helpers piece.
5. NEW: the split-region sets of c2 for that second split, read from the compiler (c2/df.py, df_host.py, dfshow.py; gdb on a copy of c2):
   - 0x1078B346 builds per block GEN (+0x30), KILL (+0x34), GEN2 (+0x2C) by walking the tuples backward; an IL tuple of opcode 0x1C carries
     a list of candidates and makes its block a KILL block for them. 0x1078B51C solves (backward liveness, then forward reach);
     0x1078B372 makes one piece per reached region. The 0x1C tuples are written by the no-register walker 0x107A9634 / 0x107A9518
     (called from 0x10722D49) when a candidate is left without a register.
   - First split: three 0x1C tuples, all in block 13 (the depth-2 CRC loop), line 204. Region of `this` = blocks 1-11, 14-146. Retail has
     this hole too.
   - Second split (sphere Info -> ebp): 38 such tuples, each listing the five candidates that had only ebp left: #87 (`this`), #92 (the
     zero constant), #140 (references in blocks 1, 2, 134, 141 = root's chunk pointer), #42 and #89 (pieces of the locals with lines
     194..252 / 193..252, referenced in blocks 1, 132 and 164-167; not identified further). They sit on block boundaries: end of blocks 1, 2, 10, 11, 32, 133, 140 and start of
     blocks 4, 14, 15, 34, 132, 134, 141 (then the tail, where ebp really is taken). So KILL(`this`) = {1, 2, 4, 10, 11, 14, 15, 32, 34,
     132, 133, 134, 140-142, 145} and the solver returns the three regions block 1 / blocks 35-119 / blocks 132-133.
   - In CFG terms the barriers outside the tail are the edges 1->132 (helpers skipped), 2->34 (no helper points), 32->4 and 32->34 (point
     loop back edge and exit), the edges round the CRC hole, and 133->134. c2's own live sets (block +0x40 / +0x48 / +0x50, c2/c0df6.json) show
     no candidate holding ebp, and none holding all of esi / edi / ebx, at those edges, so plain register occupancy does not explain
     them. Unexplained lead: the block set at +0x54 is large (19-23 ids, among them dummy- and volume-loop values) in blocks 1, 2, 34,
     132, 133, 134, 141 (all barrier blocks) but also in 36, 79, 119, 131 (not barriers), and small in the barrier blocks 4, 10, 11,
     14, 15, 32.
   - MEASURED what-if (diagnostic only; the object is not a plain compile; c2/df.py `wi_split`, objects c2/wi1.obj / wi2.obj, listings
     c2/wi1.txt / wi2.txt, compared with c2/objcmp.py): the candidate lists of the 0x1C tuples in the blocks below 134 emptied inside c2 at
     that one split, c0's source untouched.
       wi1 (all of blocks 1, 2, 4, 10, 11, 14, 15, 32, 34, 132, 133): 3051 bytes (retail 3051), frame 0x170, `mov ebp,ecx`, `xor ebx,ebx`,
         root pointer in esi; differing lines v retail 101 -> 43 with registers kept (57 -> 19 with registers masked). With relocation
         operands set aside, the entry, the dummy loop, the volume loop, the PackNames block and the tail are retail's; what is left is
         inside the point loop 0x00A2F89A..0x00A2FA26 (where `this` is reloaded after the CRC, two pads, the scratch registers of the
         pair copy / _M_insert_overflow arguments).
       wi2 (the same but the four CRC-hole blocks 10, 11, 14, 15 kept): 3051 bytes, frame 0x170, `mov ebp,ecx`, but the entry zero back in
         esi and the root pointer in edi (46 / 24 lines).
     So c0's IL is retail's to within the point loop: retail's allocation is the one c2 makes when these boundary barriers are absent.
6. s2 = c0 + FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL_DECL (the one STLport opt-in the landed siblings 0x00A91640 / 0x00A8B990 carry and
   c0 lacks): DIFFER(3055v3051), 152 hunks, prologue unflipped -> worse, dropped. (Their other extra opt-in, FABLE_RETAIL_STLP_MAP, was
   measured byte-identical by the acctC 6th and 14th agents.)
7. Diagnostic (not a source): the helpers `if` removed -> a different allocation altogether (`this` cut per reference block at the first
   split); it does not isolate the 1->132 barrier.

## Not repeated (measured negative by earlier agents; see prior/ NOTES)
Extra `this` references, `MemoryPool` in the volume ctor, the D2 / D3 diagnostics, k unused locals, dead asserts, for-loop and do-while
forms, name / object / flag orders, raw aliases of the chunks, counted-pointer and vector-map header forms, STLport map / set bodies,
finder bodies, the volume ctor body, include order (B12A), /d2inlT 35..110, /G5 /G6 /G7 /Ox /Os /Oy- /GX /Zi.

## What evidence would be needed
- The rule by which 0x107A9518 puts a 0x1C tuple on a block boundary for a candidate whose register set is empty: which fact of the
  boundaries of blocks 1, 2, 4, 32, 34, 132, 133 (and 10, 11, 14, 15) it tests. The what-if shows that this one rule is the whole
  residue outside the point loop. With that rule the question becomes concrete ("what in retail's IL removes these four
  barriers"), and a source form can be looked for; without it every further variant is a guess.
- Or retail-side evidence for a different statement shape of the helpers section (the first `this` reference after the entry is the
  generator push_back; the point loop has none): none exists in Ego_r, FableWin (which agrees with c0 statement for statement) or the
  360 PDB (which has no copy of this function).

## Next experiment (for whoever reopens the row)
Hook 0x107A9518 with c2/df.py's method and log, per tuple it visits for candidate `this` at the second split, the two working sets it
keeps (copies of block +0x40 and of its set argument) and the branch it takes to 0x1078BD48 (new 0x1C tuple) or 0x107A9672 (add to an
existing one). That names the test. Then look for the source fact that makes the test fail at those boundaries (the what-if wi1 is
the target: its object is retail outside the point loop), and for the point loop compare wi1's and retail's reload of `this`
(0x00A2F8BF v 0x00A2F8C6).

## Landing notes (if it ever matches)
c0 defines strong same-TU copies of GetRoot 0x00A32620, AllocateBuffers 0x00A2E760, PackNames 0x00A2EEF0, a `vector<char>::_M_fill_insert`
specialisation and two `CPreAllocVectorMap::Initialise` specialisations: each needs a `// Debt (R3 ...)` line or a declaration (2026-11-27
step 3). Its `// Inline-budget:` header line is stale (flags are /Gr only).
