# 0x00C298D0 std::vector<PKCHandleBasedMemoryPool::CHandleInfo>::_Insert_n -- MATCHED, waiting (coordinator, 2026-12-08)

Owner 2026-12-08: "yes do it" (fetch the VS 2003 include set so this row can be built on the Linux lane).

**Result.** The park50 source and fixture (`pending/2026-12-04_interior_rows/00c298d0/`, unchanged) grade RELOCATION_MATCH 542/542 and
`00c298d0_TEST PASS (15960 insertion and alias cases)` under strict headers, flags `/EHsc /Gr`, with the genuine VS .NET 2003 RTM toolset view.
Every call relocation lands where retail calls (0x00C28DC0 _Xlen, 0x00BFEA1A new, 0x00C29340 _Uninit_copy, 0x00C294B0 _Uninit_fill_n,
0x00BFE9BC delete, 0x00BFEB84 _CxxThrowException, 0x00C29840 _Ufill, 0x00C29250 copy_backward, 0x00C28FA0 fill).

**Lane toolset view** (container state, not in git): `$S/wine/vc71rtm_vs2003` = `bin` -> `$S/wine/vc71rtm/bin` (RTM cl 13.10.3077),
`include` -> `$S/sdk/vs2003/include` (155 files of Vc7/include extracted from the lane's archive.org `$S/vs2003/VisualStudio2003.zip`, all
SHA-1 equal to `tools/decomp_pipeline/libsig/vs2003_include.sha1`), `lib` -> `$FABLE_VS2003_LIB` (the test needs VS 2003's own libs before the
DDK's). Grade: `FABLE_VC71=$S/wine/vc71rtm_vs2003 FABLE_VC71_LIB=$S/wine/vc71/lib LANDVERIFY_STRICT_HEADERS=1 vland.py ...`.
The lane default (`$S/wine/vc71rtm`, WinDDK 3790.1830 <vector>, no `_Insert_n`) still cannot compile it (C2039).

**Why not landed yet (two items for A):**
1. Four landed callees carry other spellings than the genuine header's instantiations (`NAME_FIXES.tsv`, queued `acctB_c298`): _Xlen and
   _Ufill are protected (IBE / IAE) in Dinkumware VC7.1, landed public; 0x00C28FA0 / 0x00C29340 are std::fill / std::_Uninit_copy, landed
   under made-up names. Landing now would bind a second name to each of those addresses.
2. No catalog field selects an include set: only `Compiler = 'qfe4035'` exists. Without a marker that `--recheck-landed` honours, this would
   be the one landed row the lane default cannot rebuild. Proposed: a `Compiler = 'rtm-vs2003'` value (verify_and_land: FABLE_VC71_VS2003,
   default `D:\Tools\vc71` on Windows, where the include set is already the genuine one: park50 matched there). Shared tool: A's call.
Then land with the catch blocks 0x00C29A30 / 0x00C29A3C (pending/2026-12-04_interior_rows/README.md). Pick-any copies not yet run under the view.
