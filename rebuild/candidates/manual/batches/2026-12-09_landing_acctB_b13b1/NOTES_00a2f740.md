# 0x00A2F740 -- MATCHED (B13B run 1, 2026-12-09): RELOCATION_MATCH + test PASS, strict vland PASS, no WARN / RELOC_ lines
## What made it match (symptom -> source form)
- Whole register allocation (this esi v ebp, zero esi v ebx) -> FableWin's early-return CRC text (FABLE_RETAIL_CCRC_ORIGINAL_TYPED_LOOP_PASS27)
  in place of CCRC_CALC_BODY; frame slots -> + FABLE_RETAIL_STLP_MAP (C2B, pending/2026-12-08_c2barrier: RULE.md; byte-neutral alone).
## Landing prep (B13B, 9 grades this run, cumulative 17)
- s3 (C2B BEST_s3 unchanged) regraded at HEAD: RELOCATION_MATCH. Stale `// Inline-budget:` line removed (no inline control; flags /Gr only).
- Strong same-TU copies, measured one at a time (d1 = all three declaration-only: DIFFER(3062v3051)):
  GetRoot header form (FABLE_RETAIL_C3DMESHFILE_GETROOT_BODY) DIFFER(3080v3051) -> kept strong; PackNames declaration-only DIFFER(3054v3051)
  -> kept strong; AllocateBuffers declaration-only RELOCATION_MATCH -> declared only (its Initialise specialisations dropped with it).
  Both kept copies are EQ with retail at 0x00A32620 / 0x00A2EEF0; `// Debt (R3 ...)` line in the source.
- Pick-any: insert_unique copy was NEQ owner 0x004AC380 (leaf-bound) -> the owner row's own opt-ins CCHARSTRING_LESS_INLINE +
  CBASICSTRING_LESS_BODY make it EQ (declaration-only u1 regrades DIFFER(3051v3051)); less<CCharString> 0x0042AAB3 and _M_decrement
  0x004294E2 EQ through the existing size-pragma scaffolds STLP_LESS_CCHARSTRING_SIZE_BODY (+ CCHARSTRING_FORCEINLINE_LESS, its NF184
  pairing) and STLP_RB_GLOBAL_DECREMENT_SIZE_BODY (k3; leaf unchanged without them, only those COMDATs change).
- CRC table under its PDB spelling ?CRC32TAB@@3QBKB (Ego_r + FableWin) via FABLE_RETAIL_CRC32TAB_PASS29 instead of g_CRCTable (both bound
  to 0x0129A168 at HEAD).
- Final checks on r13/final2.cpp: pickany_vs_retail 37 EQ / 1 NEQ; pk_all.py (the generic every-copy checker; b24c's pk.py is a fixed
  table for 0x0070D940) 47 EQ / 11 EQ_AMBIG (??_GCCharString, many owners) / 1 NEQ. The NEQ: ??MCCharString@@QBE_NABV0@@Z, leaf=n
  reach=n, bound at HEAD -> debt, queued. It is a naming doubt for A: the header's inline operator< (pointer tests + CBasicString<char>
  ::operator< 0x00429950, the 0x004B9370 / 0x004AC380 model) and landed 0x009E6530 (length, then dword compare) are two bodies under one
  name; Ego_r says the operator is inline, FableWin names 0x009E6530. Not provable here, no NAME_FIXES line.
- Test r13/00a2f740_test.cpp: host model of the row's statement order; CRCs (retail table checked), sort order, generator split,
  packed-name block, bounds checked against independently computed values; a mutant (generator name off by one) FAILs.
- Hand-back: payload.json + oracle.tsv (source r13/final2.cpp, flags /Gr), vland.log (FABLE_EXE set: literal check ran, nothing printed),
  pk_all.txt, pickany_vs_retail.txt.

# 0x00A2F740 C3DMeshStats::InitialiseFromFileData -- B12A run 10 notes

## Lessons that apply (read first)
1. The re-port premise is stale: all 14 Account-C opt-ins (SETCENTERDIAG, TRANSFORMCTOR, GENERATOROBJECT_CTOR, the five chunk GETTERS /
   FINDERS / HELPERS, C3DMESHSTATS_INITIALISEFROMFILEDATA, C3DMESHVOLUME_CHUNKCTOR, CCHUNKEDFILE_GETCHUNKEDFILEROOT, C3DMESHFILE_GETROOT_BODY,
   STLP_COPY, engine/C3DMeshFile.h) are in today's repo headers. $W/hdr stays EMPTY.
2. The acctC 15th-agent draft (differ/00a2f740.cpp) does not compile on today's headers (C3DHelperPoint ctor is now gated by
   FABLE_RETAIL_C3DMESHSTATS_FILE_LOADER_PASS28 + C3DHELPERPOINT_LAYOUT_PASS27); with those two defines it grades DIFFER(3065v3051)
   (GETROOT_BODY inline header form = Codex "restore headers" 3065). The Codex pass-28 draft
   (batches/2026-11-22_landing_p28/codex/rows/00a2f740/00a2f740.cpp = v/c0.cpp: GetRoot / AllocateBuffers / PackNames defined in the TU,
   FableWin local names) grades DIFFER(3017v3051) 150 hunks on today's headers with an empty overlay = the record. Base = c0.
3. FableWin (0x031E2E40, mod 1079 lib_3d_mesh_stats) agrees with c0 call for call: argument order, the unused `mesh_volumes` local
   (retail __destroy_aux(0,0)), `pool` param ([ebp+14h]) into the C3DMeshVolume ctor (so the old "MemoryPool" diagnostic is NOT an
   evidenced form), member MeshVolumes (+0x5C in FableWin) for Insert/Update, sphere/box pointers at function scope default-constructed
   then SetStaticCast, helpers/point_data/dummy_data/volume_data all in the helpers block (S_BLOCK), not for-init. No asserts.
   => no statement-level lever left; residue is pure register colouring (`this` esi v retail ebp, entry zero esi v ebx, frame 0x16C v 0x170).
4. The inlined CRC loop body (0x00A2F8A0..0x00A2F8BD) is instruction-identical to retail; only alignment pads / slots differ.
   FableWin CCRC::Calc (0x0186D2D0) has no for-scope `xor/je/jmp` triad (early-return `if (byteCount==0) return seed;` form) -> the
   for-scope-macro block-frequency idea does not apply (0 grades).
5. /d2inlT: Codex measured budgets 35..110, all worse. Do not repeat. Prior acctC: /G5 /G6 /Ox /Zi identical, /G7 /GX /Os /Oy- worse.
6. Discriminator for any probe: the first three hunks (`sub esp,0x170` / `mov ebp,ecx` / `xor ebx,ebx`). Unflipped = root split untouched.

## Run 10 log
- b0 (acctC draft as is): SRC_FAIL (helper-point ctor gated). b1 (+2 gates): DIFFER(3065v3051) 159 hunks. c0 (Codex p28): DIFFER(3017v3051)
  150 hunks (twice; second saved c0.diff).
- i1/i2/i3 (include order of the nine mesh headers: stats last / full reverse / stats after the volume chunk): all DIFFER(3017v3051)
  150 hunks, prologue unflipped -> include order is not the lever (first measurement on this row).
- STOP (6 grades this run, no movement; advisor + coordinator budget ~10). Best = v/c0.cpp (copied to differ/00a2f740_c0.cpp with a
  grade line). Recommendation: route directly to B12F like 005f59c7 (300+ historical grades over 15 acctC agents + Codex p28/p31;
  diagnosis = c2 colouring split of `this` (acctC 8th/11th/15th c2prio traces: needs +12..+28 priority for `this` piece #89 with no
  extra instruction; forced what-if C2_FORCEPAIR="94:-347=-10" gives struct 44->20). No source lever found in FableWin text.
- R3 note for whoever lands it: c0 defines strong same-TU copies of three landed rows (GetRoot 0x00A32620, AllocateBuffers 0x00A2E760,
  PackNames 0x00A2EEF0) plus a vector<char>::_M_fill_insert specialisation: an R3 / pick-any decision is needed at landing.

# B12F (escalation) notes, 2026-12-08
- Base v/c0.cpp DIFFER(3017v3051). B12A used 7 grades (ATTEMPTS.log) before my first.
- (B12F) s1 = c0 + std::sort bodies visible (STLP_SORT_FASTCALL + _BODY): DIFFER(3017v3051) 150 hunks, byte-identical to c0. Not a body-visibility residue.
- (B12F) FableWin S_BPREL32 / S_BLOCK32 list re-read from fw_mod1079.txt: same locals, same block nesting as c0 (no local missing or extra).
- (B12F) IL size regime measured (c2/cnt_host.py, c2.dll 0x1077BE49 gate): 1556 tuples, 176 blocks -> regime 0 (limit 10000). Not a regime row.
- (B12F) New measurement, never done on this row: the split-region dataflow sets of c2 (0x1078B346 builds per block GEN +0x30, KILL +0x34,
  GEN2 +0x2C; 0x1078B51C solves; 0x1078B372 makes the pieces). Tools: c2/df.py + df_host.py + dfshow.py (gdb on the c2 copy; diagnostic only).
  Second split of `this` (the one triggered when sphere Info #118 takes ebp): KILL(this) = blocks {1,2,4,10,11,14,15,32,34,132,133,134,
  140,141,142,145}; the KILL blocks are those that hold an IL tuple of opcode 0x1C whose candidate list names the candidates being split.
  At the first split (CRC text pointer -> esi) there are 3 such tuples (block 13, line 204); at the second there are 38, all with line 252
  (`return true`) or 246. Retail's shape (one ebp piece from the entry to the memmove) needs blocks 1..34 and 132/133 NOT to be barriers.
- (B12F) Barrier positions of the second split, from c2 itself: end of blocks 1, 2, 10, 11, 32, 133, 140; start of blocks 4, 14, 15, 34,
  132, 134, 141. Edges 1->132, 2->34, 32->4, 32->34 are barriers in ours and cannot be in retail (one ebp piece entry..memmove).
  c2's live sets show no register-occupancy reason at those edges. The rule in 0x107A9518 that places them is not read yet.
- (B12F) STOP: 1 grade (s1), no movement, no evidenced form left -> TERMINAL.md. Tools kept in c2/ (df.py, df_host.py, dfshow.py,
  regions.py, occ2.py, cnt.py, cnt_host.py) and traces c2/c0.trace, c0.blk, c0df5.json, c0df6.json.
- (B12F) Correction: B12A used 6 grades (b0 was SRC_FAIL); B12F used 2 (s1, s2).
- (B12F) s2 = c0 + STLP_DESTROY_AUX_FASTCALL_DECL (sibling opt-in of 0x00A91640 / 0x00A8B990): DIFFER(3055v3051) 152 hunks, worse.
- (B12F) MEASURED what-if inside c2 (diagnostic, c2/wi1.obj): the boundary barriers of the second split emptied -> 3051 bytes, frame 0x170,
  `this` ebp, zero ebx, root esi; only the point loop still differs. Keeping the CRC-hole barriers (wi2) loses the entry again. TERMINAL.md 5.
- (B12F) Disclosures: the s1 fg.py call ran without PYTHONDONTWRITEBYTECODE=1 (fg.py and the verifier live outside the repo tree's
  write path here; no file under /home/user/FableDecomp was created by me -- not re-checked with git, which I may not run). co.py (compile
  only) compared c0's listing with retail without logging; it was run once, on the already graded c0, to read our tail.
  differ/00a2f740.cpp is now the c0 text (the acctC draft that SRC_FAILs is kept as differ/00a2f740_acctC15_srcfail.cpp).
