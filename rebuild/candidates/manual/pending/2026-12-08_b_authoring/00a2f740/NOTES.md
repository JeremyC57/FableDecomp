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
