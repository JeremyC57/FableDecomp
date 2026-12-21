# STATE_LF20 (link-first group 1 collisions, successor of LF19)
S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad. Predecessor: $S/p9_lf19/STATE_LF19.md (FINAL block).
Env $S/p9_lf20.env (prefix LF20_, INFLIGHT $S/p7_inflight/LF1.txt, pause files incl. GEN1.txt). Kits $S/p9_lf3/kits; build p9_lf10/tools/build_kits.sh 3 via lf5lock; gate p9_lf15/tools/gate_kits.sh 3 (census final_refresh23 FINAL_OK).
Tools: p9_lf20/tools (copied from p9_lf19/tools, paths fixed). LF1 backup p9_lf20/LF1.bak.start.
## Log
- start 2026-12-21: ELEM20RESIZE_1 landed b2ff6b81c6 (LF1 lines 0046acce 005c2a13 005c2a5c were already absent).
- LF20_SCOPEDPTR_1 (4 rows: selves 004193a0 0041940c, binders 0041732a 00417418): scope note sent, main APPROVED (README: 00417418 local CMainGameComponent/CDisplayEngine pre-existing, full port via EVENTPACKAGES = follow-up). Probes p9_lf20/sp (MATCH x2, RELOCATION_MATCH x2). Kit p9_lf3/kits/LF20_SCOPEDPTR_1; chain p9_lf20/bc1.sh -> b1.log / c1.log. LF1 +4.
- NOTE (main): third identical scoped_ptr reset body 0x0042FD58 (no callers, no abs refs, no row): not taken.
- SCOPEDPTR_1 build #1 refused selves (Flags line vs catalog) -> HEAD pragma form (no Flags line); rebuilt OK at 70e6320785 (4 rows, 2 moves, 0 LEFT, hpcheck OK); gating (c1.log).
- LF20_TRADELISTS_1 (4 rows 0042cd3e 0042cd61 0042d437 0042d44a; CTCInventoryTrade.h opt-in FABLE_RETAIL_CTCINVENTORYTRADE_ITEMLISTS_INLINE, patch p9_lf3/hdr/LF20_CTCInventoryTrade.patch; rule-3 form (b) homes; HAND 4 callee lines): probes p9_lf20/it RELOCATION_MATCH x4. main APPROVED (README: three pragma measurements; homes by address). Chain bc2.sh (waits c1 CHAIN_DONE) -> b2.log / c2.log. LF1 +4.
- OWNER (main, 7048599323): symbol map outranks catalog labels; P1-P3 map name is a source by itself (one-PDB if in a PDB set, else descriptive `symbol-map:<tier>`); never map alone for byte-identical twins, no Dinkumware spellings for STLport code, CAND tier = evidence only. Check the map first when naming.
- Candidate list: p9_lf20/cands.tsv (tools/cands.py). Whole-collision groups: 00468ee2/00475dc7, 0046486f/00465820/00469728/004e85dc (GFSerialiseVectorBinaryOut), 005f93c1/005f93e6 (make_heap), 00d27c00/00de1770, 0040f110/0040f220, 0042b636/0042b677, 00655164/0065e17c/008feb05 (??_G CIntelligentPointer), 0059326d/00593288.
- SCOPEDPTR_1 GATES_PASS 70e6320785 (4 rows, 2 moves) REPORTED; main: shipped, queued second.
- TRADELISTS_1 build #1 failed: rows 0042d437/0042d44a HEAD align 16 (no pragma at HEAD) -> new align 1 needs R1c (build leafeq has none) -> those two rows drop the pragma (alignment debt, README). Rebuilt OK (4 rows, 0 LEFT, hpcheck OK); gating c2.log.
- LF20_GFSEROUT_1 (6 rows 0046486f 00465820 00469728 004e85dc 00468ee2 00475dc7; explicit instantiations of CPersistContext.h GFSERIALISEVECTORBINARYOUT_BODY; HAND 3 callee lines): probes p9_lf20/gf RELOCATION_MATCH x6. Map: 0046486f/00465820 map P1a <J> = twin propagation (J landed 00466a75), not used. Chain bc3.sh (waits c2) -> b3/c3. LF1 +6.
- TRADELISTS_1 GATES_PASS eda20beeb4 (4 rows + header, 6 moves; RELABEL 0042d437/0042d44a) REPORTED; main: shipped, queued behind SCOPEDPTR_1.
- GFSEROUT_1 built eda20beeb4 (6 rows, 7 moves, 0 LEFT); gating c3.log (main: gate when built, no scope note needed).
- LF20_STLACC_1 (4 rows 0042b636 0042b677 0040f110 0040f220: list::size x2, vector::operator[] const x2, FableWin one-PDB, placed by sole caller row binding): probes p9_lf20/ls MATCH x4. Chain bc4.sh (waits c3) -> b4/c4. LF1 +4.
- LF20_MAKEHEAP_1 (2 rows 005f93c1 005f93e6, make_heap front ends, HAND 2 callee lines): probes p9_lf20/mh RELOCATION_MATCH. Chain bc5.sh (waits c4) -> b5/c5. LF1 +2.
- SCOPEDPTR_1 landed badbb585fb: LF1 4 lines cleared.
- GFSEROUT_1 gate #1 STOP: vland LINK_FAIL (tests linked old free stand-ins). Tests rewritten (src/*_test.cpp, 00463f6a form). Rebuild+gate bc3b.sh -> b3b/c3b (after c4).
- TRADELISTS_1 landed e0603add6f: LF1 4 lines cleared.
- STLACC_1 gate #1 STOP (6b): 0x0041E6D3's referenced pick-any copies of both list::size spellings DIFFER (46 v 16, out-of-line distance call); 00684610 list<long>::size copy differs too. List pair HELD (sources p9_lf20/held_list; needs R4b caller edit in 0x0041E6D3). Kit trimmed to vector pair 0040f110/0040f220 (4 outside copies DIFFER 15 v 12, unreferenced? -> see gate).
- GFSEROUT_1 build #2: header policy LEFT 3 rows (tests gained local CDefString/CRGBColour/CDataOutputStream) -> tests moved onto engine/CDataOutputStream.h spies (+ forward CDefString / CRGBColour.h). Chain bc6.sh: kchain GFSEROUT (gf2) then STLACC (sa2), after c5.
- New symbol map out_d1bddab846: still gives <J> at 00466a75/0046486f/00465820 (P1a ref) = twin propagation; GFSER placement unchanged.
- MAKEHEAP_1 GATES_PASS ce1559d4db (2 rows, 4 moves) REPORTED.
- main: MAKEHEAP_1 shipped. STLACC vector pair: OUTSIDE_COPIES.tsv written (4 unreferenced 15-byte frame-pointer copies; POST_BUILD copies it to the kit). GFSEROUT build #3 OK 6 rows; gating c_gf2.log.
- GFSEROUT_1 GATES_PASS 833ed2eb83 (6 rows + 6 tests, 7 moves) REPORTED.
- MAKEHEAP_1 landed 4ff37f5655: LF1 cleared. GFSEROUT_1 shipped.
## RESUME POINT (LF20, ~01:45)
Kits: SCOPEDPTR_1 (landed badbb585fb), TRADELISTS_1 (landed e0603add6f), MAKEHEAP_1 (landed 4ff37f5655), GFSEROUT_1 (GATES_PASS 833ed2eb83, shipped; LF1 6 lines until landed), STLACC_1 (vector pair 0040f110/0040f220 + OUTSIDE_COPIES.tsv; gating c_sa2.log; needs main's SHIP_DIFFCOPY_OK read; LF1 2 lines).
Held / follow-ups:
- list<..>::size pair 0x0042B636 / 0x0042B677 (FableWin names, probes p9_lf20/held_list MATCH): 0x0041E6D3's referenced pick-any copies differ (46 v 16) and 0x00684610's list<long>::size copy differs (24 v 16) -> R4b decl edit in 0x0041E6D3 first.
- 0x0042D437 / 0x0042D44A alignment debt (no size pragma; R1c accept needed in build leafeq).
- 0x00417418 donor CMainGameComponent/CDisplayEngine models -> port onto engine/CMainGameComponent.h via EVENTPACKAGES.
- STLACC outside copies (0065a075, 00cbf6dc, 005f6793, 00646762: 15-byte frame-pointer operator[] copies) -> make identical later.
- 0x0042FD58: third identical scoped_ptr reset body (no callers, no row) - not taken.
Surveyed, not started: 00d27c00/00de1770 (CQ_EndGameScript::CheckGuildEntering / CQ_RansomVictimScript::WatchForNewRegion by PDB proc order + map CAND cdxr; need NScript class header ports), 0059326d/00593288 (_List_base ctors over malloc allocator; callers 0058af10 + unlanded), 00655164/0065e17c/008feb05 (??_G CIntelligentPointer: ??_G rows held per brief).
Tools added: p9_lf20/tools/secalign.py (section align per COMDAT), cands.py (tier C candidates), p9_lf20/kchain.sh KIT ROWS TAG (build+checks+gate).
- GFSEROUT_1 landed f39d5cb805: LF1 6 lines cleared.
## FINAL (LF20 hand-back, ~01:50) -- supersedes earlier blocks
- STLACC_1 GATES_PASS 71249a0038 (2 rows 0040f110 0040f220, 2 moves; 6b 112 definers / 108 identical / 4 outside copies in OUTSIDE_COPIES.tsv) REPORTED; awaits main's SHIP_DIFFCOPY_OK read. LF1: 0040f110 0040f220 (clear when landed).
- Landed: SCOPEDPTR_1 badbb585fb, TRADELISTS_1 e0603add6f, MAKEHEAP_1 4ff37f5655, GFSEROUT_1 f39d5cb805 (LF1 cleared for all four).
- Held / follow-ups / surveyed: see RESUME POINT (~01:45) above. Next for a successor: list::size pair (R4b in 0x0041E6D3), then tier C from p9_lf20/cands.tsv (tools/cands.py; filter out landed rows), use symbol map out_d1bddab846.
- No chains running.
