# runs/c1 (agent DEF17, 2026-12-06): 0x013B8A98 / 0x013B8AAC campaign (PRIORITY def7 / def8), run 1: the emitter census

No rows to land: a measurement for runs 2-5 of DEF15's plan (`batches/2026-12-06_landing_def15_orm/AGENT_NOTES.md`). Worktree wt_DEF17 (HEAD 81d9989781).

**Method.** Every landed source naming a campaign token (GPreviousSelected, g_frontEndNodeList, g_ListRegistry, g_ComponentList, g_ActiveListHead,
g_BoastList, g_QuickAccessList, g_PendingList, MenuStack_013b8a98, g_pActiveScrollingViewport, PViewportListeningToMouse, or the two addresses):
48 files, compiled with VC7.1 (base flags + the row's `// Flags:` line, worktree headers, no overlay; `gen/census8a98.sh`); `nm` of each object, the
global symbols matching the tokens (U = referenced, T = code defined, B = data defined). Cross-check from retail (`RETAIL_XREFS.tsv`): every
absolute 0x013B8A98 / 0x013B8A9C / 0x013B8AAC operand in an executable section (111 sites), mapped to the manifest function at or below the site.
The 5 landed functions the token grep missed (they reach the global through a header accessor, `GetPreviousSelected`) were compiled too
(appended to CENSUS.tsv: 0x0054AC90 and 0x00559A90 emit the target 1V; 0x0041C9C0 / 0x0041CA52 / 0x0053E8E0 emit nothing: their sites
0x0041CA1D, 0x0041CAD0, 0x0053E922 lie past those small rows, in functions with no manifest row). 0x0053E9A0 (CScrollingViewport vfunc_1, sites
0x0053EB8A / 0x0053EB9B) has no landed row.

**Result** (`CENSUS.tsv` per row, `SPELLINGS.txt` counts; 53 objects, all compiled):

| spelling at 0x013B8A98 / AAC | emitters (landed rows) |
|---|---|
| `?GPreviousSelected@CList@NUISystem@@1V?$list@..@A` (target, protected static) | 0x0048573D 0x005778CA 0x0057770A 0x00589D30 0x00587847 0x0059E2C7 0x0059F304 0x005E41E0 0x0059C8AE 0x005FCE60 0x00621720 0x00625A20 0x00621C80 0x0054AC90 0x00559A90 (U); defined (B) by 0x0121A6AC and 0x01228E44 |
| `?GPreviousSelected@CList@NUISystem@@2V?$list@..@A` (public static) | 0x0053A0A1 0x0053B321 0x00549440 0x00555CF0 0x0041E6D3 |
| `?g_ListRegistry@@3U?$list@PAVCList@NUISystem@@@@A` | 0x00536A30 0x0053B7F0 |
| `?g_ListRegistry@@3V?$list@PAVCList@NUISystem@@U?$allocator@..@A` | 0x0053852B |
| `?g_ListRegistry@@3UCListRegistry@@A` | 0x00587A41 |
| `?g_ComponentList@NUISystem@@3V?$list@PAVCComponent@NUISystem@@@std@@A` | 0x0053673B 0x005367F3 |
| `?g_frontEndNodeList@@3UCNodeList@@A` | 0x0047E07F |
| `?g_QuickAccessList@@3UCNodeList@@A` | 0x00625ED0 |
| `?g_PendingList@NUISystem@@3PAUSListNode@1@A` | 0x0053D200 |
| `?MenuStack_013b8a98@NUISystem@@3UStack@1@A` | 0x0053DDD0 |
| `?g_BoastList@@3PAUSListNode@@A` | 0x0056BE00 |
| `?g_ActiveListHead@NUISystem@@3PAUComponentNode@1@A` | 0x0041DA2D |
| `?g_pActiveScrollingViewport@NUISystem@@3PAVCScrollingViewport@1@A` (0x013B8AAC) | 0x0041DA2D 0x0053E950 0x0053EBF0 0x0053FC30 0x0053FC10 0x0053FC20 |

No landed row emits the 0x013B8AAC target `?PViewportListeningToMouse@CScrollingViewport@NUISystem@@1PAV12@A`. 0x0053E950 / 0x0053FC10 /
0x0053FC20 also define (T) the FableWin accessors `?GetPViewportListeningToMouse@CScrollingViewport@NUISystem@@SIPAV12@XZ` /
`?SetPViewportListeningToMouse@...@SIXPAV12@@Z` (COMDATs over g_pActiveScrollingViewport). Eleven rows name a token only in a comment and emit
nothing (0x0042B707, 0x0047D78B, 0x004855A3, 0x0053C9BC, 0x0053C7D9, 0x0053CA3C, 0x0121A710 / A730 / A750 / A6F0 / A770 data rows).

**For the next runs.** Every reloc_bindings spelling (12 at 0x013B8A98, 1 at 0x013B8AAC) has the emitters above; a spelling's binder line can be
deleted once all its emitters move. Run 2 (def8): the six g_pActiveScrollingViewport emitters (DEF15 listed four; 0x0053FC10 / 0x0053FC20 also
emit it). Run 5 (2V): five emitters (0x0053A0A1, 0x0053B321, 0x00549440, 0x00555CF0, 0x0041E6D3). The 1V target already has 15 emitters.
