# runs/vd (DEF24, BRIEF_DEF24 scope 4): the Ego_d static becomes NUISystem_CScrollingViewport.h's default path (header only, no row)

Worktree HEAD eea6211a71. HEADERS/NUISystem_CScrollingViewport.h.diff; no row source, test or table changes; RESULTS.tsv has no row line.

- DEF18's vp2 (landed) made 0x013B8AAC the Ego_d protected static `?PViewportListeningToMouse@CScrollingViewport@NUISystem@@1PAV12@A` behind
  FABLE_RETAIL_NUISYSTEM_CSCROLLINGVIEWPORT_PVIEWPORTLISTENINGTOMOUSE, keeping the made-up namespace extern `NUISystem::g_pActiveScrollingViewport`
  on the #else path. This diff deletes the made-up extern and the #else accessors and declares the static unconditionally; the macro is
  still accepted and now changes nothing. The pinned FABLE_STATIC_ASSERT_AT(42, ...) is unaffected.
- No landed row or binding line uses the made-up spelling (reloc_bindings has no g_pActiveScrollingViewport line; the sources that name it
  do so in comments).
- hdrcheck2 (evidence/HDRCHECK2.txt): default=DIFF and PVIEWPORTLISTENINGTOMOUSE=DIFF **by design** (the default path is what changes).
  Proof in its place (evidence/OBJCMP*.txt): all 9 landed includers (0x0041D21B, 0x0041DA2D, 0x0053E950, 0x0053EBF0, 0x0053F1C0, 0x0053FC00,
  0x0053FC10, 0x0053FC20, 0x0053FC30; no test and no header includes it) compiled with HEAD and with the new header: disassembly with
  relocations and the symbol tables identical (local `$L` label numbers normalized: one fewer declaration shifts the counter by one), and
  every non-debug section byte-identical (only the .debug$S object path differs). RULINGS_NEEDED.tsv asks the coordinator to accept that
  proof in place of `=same`.
- EXPECTED_MOVES: none.
- vd has no rows; land_check was not run on it. The header diff applies to the main tree (worktree and main copies identical after BEH29).
