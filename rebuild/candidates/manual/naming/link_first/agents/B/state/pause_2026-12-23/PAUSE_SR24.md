# SR24 paused 2026-12-23 (order of the owner through "main"). No process of SR24 is left.
READY (plans in ORIG_OPEN/PLANS/, drafts in ORIG_OPEN/src_<KIT>/, lines in ORIG_OPEN/<KIT>_lines.tsv):
- B_SMALL_1 (00b6b700 00b6bab0 00b5a0d0): waits for nothing, no header edit, closes 00b6b700 00b6bab0. clash6b 0 STOP. 00b5a0d0 may go into K3_10 (SR30) instead.
- K6_HOMES, K6_QUESTEL, K6_WMAP, K6_CLAN, K6_PUSH: with B4. K6_EVX: B4, B_LEFTOVER_1. K6_GUILDSEAL: B7, after K_SCANINCL. K6_TEXTEQ: in SR28's K_LAST_1.
- K6_DECAL: after K1_15.  K6_WAD: after C's kit with 009cc9f0 (C_CTABLES group BANK, not landed) and after 00414e30 of K6_HOMES (A's release).
00987cf0: solved at HEAD by C_COMP_1 (324ee8a45c). ?GetDebugName@CShaderBase@@MBE?AVCCharString@@XZ, slot 1 of the tables of CShaderBase, CPixelShader, CVertexShader (Ego_r + FableWin).
  Rows whose shader tables lack it set FABLE_RETAIL_SHADER_GETDEBUGNAME_BASE before engine/CVertexShader.h and engine/CPixelShader.h.
The rest of the list "plan, no builder folder" (each was looked up in the builder's objects or lines):
- 008e3240 (O2_10): closes with 0096c2e0, which is in B4's k_o10 (B_SHAPES_1). Nothing to do.
- 0078b230 (O2_3B/O2_3C): closes with 008c0900 008f3100, which are in B4's k_o9s (B_TARGETSORT_1). Nothing to do.
- K_LEFT_3: both rows are in B4's k_lo (B_LEFTOVER_1). 00b95fa0 closes when K3_10 is in too.
- K_FIXEDALLOC: with B4. Open point: SR29's draft src4/K_FIXEDALLOC/00a661d0.cpp (CreateChunk) grades MATCH alone; test not run, not in the kit.
- 00a3f470: SR28's K_LAST_1 with its present name. Evidence for ~pair<pair<CCharString,CCharString>,CSoundAtmosChannelLH*> was sent to SR28; SR28 or "main" decides.
HALF DONE: nothing.
Next commands (cd $S/sr/SR24/bk):
- repeat a kit at a new HEAD: remove its rows from grades.json and tests.json, ./hd.sh ADDR.. (new HEAD objects), nice -n 19 ./chain.sh KIT, python3 mkp.py KIT (texts/KIT.json)
- strong homes: python3 nk.py KIT; then B6's clash6b.py ks/KIT/n ks/KIT/h tmp/clash ks/KIT/HAND.tsv with W=$S/wt_coord
- 00a661d0: put the draft into a kit folder, add it to PL in bk.py, run chain.sh; then B4 can take it beside K_FIXEDALLOC
- K6_WAD: when 009cc9f0 has its full PDB name at HEAD, repeat the chain (vtpre must be right in slot 16), then hand it over
