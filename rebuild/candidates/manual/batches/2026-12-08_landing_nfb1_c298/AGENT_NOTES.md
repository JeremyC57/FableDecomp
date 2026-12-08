# Agent NFB1 (2026-12-08): the naming fixes that hold account B's rows (FABLE_ROOT wt_BEH69 at fd4ade2476, read-only)

## Running count: 4 hand-backs = 13 rows (c298: 6 rows, 4 self respells + 2 funclets regraded; marker: MARKER.patch, 9 files;
## salsw_filter: 5 self respells; setfind_b2eb20: 1 self respell + its caller ported); 3 rows HELD (0x00C5AF50 / 0x00C5B300 / 0x00C5B480, R-NFB1-1)

## Landing order
1. **marker**: runs/marker/MARKER.patch (`tools:` commit; LF ps1 hunks; MARKER_ps1_crlf.patch for a CRLF checkout) + the VS 2003 view
   in the container and `export FABLE_VC71_VS2003=$S/wine/vc71rtm_vs2003` in env.sh (recipe: runs/marker/README.md).
2. **c298** (frees B's 0x00C298D0 + 0x00C29A30 / 0x00C29A3C). Then B lands 0x00C298D0 with /EHsc /Gr /MD (FLAGS F-NFB1-1).
3. **salsw_filter** (independent of 1-2) + its 5 DESCRIPTIVE_NAMES lines. Clears 3 of B's 0x00C5B7C0 RELOC_NAME warnings; 0x00C5B7C0
   stays held on the 3 voice rows (R-NFB1-1).
4. **H-NFB1-2** (stlport/fable_map.h add-only block) then **setfind_b2eb20** (independent of 1-3). Frees B's 0x0082AFA0 (its
   RELOC_CONFLICT is gone in the after-state regrade) without Q59-2 -- subject to R-NFB1-2 (0x00B2D9F0 is strict HEADER_POLICY at HEAD
   and after alike). The name rests on FableWin's unsigned long key + the STLport 4.6.1 _set.h text + the two-copies exclusion; the
   byte match is consistent, not discriminating (F-NFB1-8).

## reloc_bindings lines deleted or respelt (for account B)
- c298: none (TABLE_CHANGES.tsv header only).
- marker: none (tools only).
- salsw_filter: 5 deletes -- ?FilterRampedWithGain@CStateVariableFilter@@QAEXPAFK@Z 00c6b7c0 00c6b9d0; ?FilterRamped@CStateVariableFilter@@QAEXPAFK@Z
  00c6b8c0 00c6bae0; ?Process@CVoiceFilter@@QAEXPAFK@Z 00c6b9d0 00c5afc0; ?ProcessRamped@CVoiceFilter@@QAEXPAFK@Z 00c6bae0 00c5afc0;
  ?g_mixBlockLength@@3KA 0139c9f0 00c6b8c0. No adds.
- setfind_b2eb20: 1 delete -- ??$find@J@?$_Rb_tree@JJU?$_Identity@J@std@@U?$less@J@2@V?$allocator@J@2@@std@@QBE?AU?$_Rb_tree_iterator@JU?$_Const_traits@J@std@@@1@ABJ@Z
  00b2eb20 00b2d9f0. No adds.

## Learned
- B's park50 form (libpk/PKCHandleBasedMemoryPool.h + FABLE_RETAIL_LIBPK_HANDLEINFO_DINKUMWARE + one explicit instantiation) is the
  only strict-headers route for these rows: the landed models redefined PKCHandleBasedMemoryPool (HEADER_POLICY under strict).
- libpk's Dinkumware TU is /MD: the genuine _Xlen reaches basic_string<char> only through MSVCP71 imports under _DLL.
- Explicit instantiation of a protected member (`template void std::vector<T>::_Xlen() const;`) is accepted by VC7.1 and emits IBE/IAE.
- std::fill<CHandleInfo*,CHandleInfo> also compiles on the lane default (WinDDK xutility has the same template): no marker for 0x00C28FA0.
- Item order: item 2's voice half measured before porting: its callees are the CAudioRingBuffer / CircularQueue stand-ins with 2-6 landed
  users each (about 20 rows), so it is HELD with a ruling rather than ported; item 3 done before giving up on it (brief order changed).
- The SDK's StereoFilter is out of line (NODUPLICATES COMDAT); the header's inline body is a modelling shortcut (H-NFB1-1).
- libpk's truncation helper is not `(long)v`: round-half-even(v - 0.5), negatives +1, so -100 -> -99 and 32767 -> 32766.
- Private SDK members are tested production-linked by defining a public member of the same class in the test as the harness.
- STLport 4.6.1's set::find is a member template forwarding _KT (_set.h 171-173). VC7.1 inlines it and still emits its COMDAT:
  the source of the uncalled set-level wrappers 0x00B2EBF0 / 0x00616B70 (not "kept out of line").
