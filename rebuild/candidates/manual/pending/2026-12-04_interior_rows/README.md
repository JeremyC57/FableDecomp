# Interior rows: unmatched rows inside landed functions (2026-12-04, account A)

> **Ruled 2026-12-09 (owner): grade `interior_of_parent`.** All 33 interior rows, plus the two former stand-in catch tails
> 0x009F5DE9 and 0x00A446F4, are listed in `rebuild/manifest/interior_rows.tsv`. Each counts once, through its parent, while
> the parent is genuine (`tools/landed_metrics.py`). Their manifest rows and BOUNDS_FIX lines stay, they have left
> UNMATCHED_ROWS / UNMATCHED_NOW, and the two stand-in sources are retired. Rule: EXTRA_RULES "2026-12-09 owner ruling".

The owner asked to land the "not separate functions" rows together with their parents. A sweep of every unlanded
manifest row against the extents of the landed catalog rows found **31 unmatched rows whose address lies inside a
landed parent**, not the 18 first estimated. Every parent is already landed with its full retail length matching, so
nothing new could land: the bytes at these addresses are already matched, as part of the parent's compiled body.
"They count once their parent lands" was wrong: the parents have landed and these rows still do not count, because
the coverage tools count manifest rows, and these manifest rows are not function starts.

How each one is reached (capstone linear sweep of the parent, `.rdata` reference scan of the whole image):

| kind | rows |
| --- | --- |
| branch target of a jump inside the parent | 004a1c8e, 00564d5d, 007fae34, 0080aad1, 0080bfec, 008f92fd, 009277cb, 00a446ce, 00a446fa, 00a44719, 00a46594, 00ba115c, 00bd71cc |
| reached by fallthrough from the previous instruction of the parent | 004ca019, 005239cd, 00537e70, 005eadd6, 005eaf46, 005eb08d, 0074b77c, 0074bc30, 007c977c, 00bc3f3d, 00c0bf9b, 00d2988b, 00d6bb91 |
| catch block (handler of a FuncInfo HandlerType in `.rdata`) | 004a1c41 (.rdata 01369280), 008f92ef (.rdata 01369324) |
| SEH filter / `__finally` block of a CRT EH helper (scopetable in `.rdata`) | 00bfeea9, 00bfef20, 00f3fbe0 |

No row has a `call`/`jmp rel32` from outside its parent. Every row now has a BOUNDS_FIX `skip` line (14 new lines, pool
`interior-2026-12-04`, with the evidence), and its UNMATCHED status says which parent it is in.

**Not done (owner decision):** the rows stay in `rebuild/manifest/functions.tsv`. Removing them would raise the
coverage figures without new code, and no earlier commit removed a manifest row (the earlier MIDSTART lines in
BOUNDS_FIX were never in the manifest). If the owner rules them out, the change is 31 lines out of the manifest
plus the same 31 out of UNMATCHED_ROWS / UNMATCHED_NOW. `sync_manifest_from_catalog.py` would not re-add them,
because none of the 31 is a catalog row.

**Hidden code found on the way (not in the manifest, so not counted anywhere):** after 0x00564D50
`std::char_traits<char>::copy`, the gap 0x00564D80..0x00565030 holds 31 ret-terminated helpers (allocate/deallocate and
begin/end/size accessors). After 0x00A46530 `std::__linear_insert`, the gap 0x00A465E0..0x00A46680 holds 4 more. So the
unmatched total undercounts by at least these 35 functions.

**Two landed rows of the same kind already count:** 0x009F5DE9 (inside 0x009F5D70 CInputManager::LoadAllEventPackages)
and 0x00A446F4 (inside 0x00A446A0 ThreadEntry) are 6-byte catch-block tails, `mov eax,<continuation> ; ret`, landed as
stand-in members that return the continuation address as an integer literal. An owner ruling on interior rows should cover
them too. The other eight `Catch@` catalog rows are not interior (a naming question, not this one).

**Rows whose parent is not landed (outside this group):** 004199c0 and 005b9641 are not inside any catalog row.
0x00C29A30 and 0x00C29A3C are the catch blocks of 0x00C298D0, below.

## 0x00C298D0 std::vector<PKCHandleBasedMemoryPool::CHandleInfo>::_Insert_n (landed by B; draft retired)

**2026-12-08:** account B landed this row (`batches/2026-12-08_landing_acctB_b12b2_c298d0`), so the `00c298d0/` draft folder is removed.
The text below is kept as history.

`00c298d0/` holds the park50 primary and fixture, respelt onto `libpk/PKCHandleBasedMemoryPool.h` (owner naming
2026-12-03). It is not registered. Blockers:

1. **No genuine VC7.1 RTM `<vector>` in the Linux lane.** Both lane toolsets (`$S/wine/vc71rtm` and `$S/wine/vc71`) link
   `include/vector` to the WinDDK 3790.1830 `inc/crt/vector`, an older 616-line Dinkumware with no `_Insert_n`: an
   explicit instantiation fails with C2039. The owner's `D:\Tools\vc71` headers are expected to carry the VC7.1 one
   (not seen from this session; no computer folder was attached).
2. **Callee names.** The landed `_Xlen` (0x00C28DC0) and `_Ufill` (0x00C29840) carry public `QBE`/`QAE` spellings, while
   in Dinkumware VC7.1 they are protected (`IBE`/`IAE`). 0x00C28FA0 (`Fill_Elem0x4_00c28fa0`) and 0x00C29340
   (`UninitCopy_Dword_00c29340`) are still placeholders; with the genuine header they are `std::fill` and
   `std::_Uninit_copy` instantiations. Strict relocs fail until these four are respelt.

When the genuine header is available: build the primary with `/O2 /Oy /W3 /EHsc /Gr /MD`, respell the four callees, and
land 0x00C29A30 and 0x00C29A3C with it.
