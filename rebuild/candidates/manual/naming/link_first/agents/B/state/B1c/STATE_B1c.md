# STATE_B1c (B group-1 audit under A batch-3 rulings (1) + (2)). PAUSED 2026-12-20 ~22:50Z on the user's pause instruction (via main).
Env: source $S/p9_b1c.env (W=$S/wt_b1, FABLE_P5_WORK=$S/p9_b1c, INFLIGHT=$S/p7_inflight/B1.txt). Tools: $S/p9_b1c/tools (B1's copies,
paths -> p9_b1c; finish_lf3.py patched: META `link_n`, identity rows print "self unchanged"). Chain: cd $S/p9_b1c; setsid nohup bash
tools/run_kits.sh <KIT> > cN.log & (one at a time: shares $W; mk_lf3 resets $W to the origin tip). Hand-back: tools/hb.sh KIT "cleared" "notes".
Neighbour tools: nb2.py N addr.. (RETAIL function order = int3-padded 16-byte starts + NAMES rows; many band bodies are unrowed),
starts.py, xr.py (E8/E9 + dword refs), samec.py (other-container grep), ns/ = naming_status at 113115990b.
Census: rows landed since d4d506aeea may lack cache entries; refresh specific rows with `CENSUS_TAG=b1c python3 $S/census/drv.py 0 1 rows.txt`
(through the gate slot) when gate 3b reports "residual text hit with no census proof".

## Audit steps
- A (clear pairs, ruling 1): DONE. CLEAR_AUDIT.md. CLEAR_8 witnessed -> B_RTREECLEAR_8_2 (gated, handed back REVIEW). 3,4,5,6,7,9 held:
  withdrawn/B_RTREECLEAR_<n>/WITHDRAWN.md (main copies them into the committed kit folders).
- B (reword elimination twins, ruling 2): ANALYSIS DONE (elimination = 1,3,5,6,7,8,10,12,13,14,15; classic witness = 4,9,11; main's guess missed 7).
  Basis text lives in rebuild/oracles/descriptive_names.tsv (kit-carriable as DESCRIPTIVE.tsv `replace` + `was:<symbol>` in the note) and in the
  row comments (kit-carriable as row sources). Kit B_RTREEBASIS_1 PREPARED, NOT BUILT: kits/B_RTREEBASIS_1 (13 src, KIT.tsv identity rows,
  HAND_ADD identity lines, DESCRIPTIVE.tsv 13 replace lines, META.json). Regenerate with mkbasis.py then mkbasis2.py (re-read HEAD first).
  Kit 14's twin is in B_RTREEDTOR_14_FIX instead. Container-side lines NOT touched (main R-B1c-2: A fixes them).
- C (same-tree container, ruling 2): DONE. SAMECONTAINER.md. One hit: kit 14 (multimap<CCharString,float>). B_RTREEDTOR_14_FIX PREPARED, NOT BUILT.
- R-B1c-3 (main): B_RTREEDTOR_19 WITHDRAWN ($FABLE_KITS_OUT/B_RTREEDTOR_19/WITHDRAWN.md); rebuild B_RTREEDTOR_19_2 = 0x00A2DC20 respell only
  (clear 0x00A2DEB0 fails the witness test). PREPARED, NOT BUILT: kits/B_RTREEDTOR_19_2 (KIT.tsv 1 row, src/00a2dc20.cpp, META.json).

## Exact resume point
1. Sync: mk_lf3 resets $W itself; check `git -C $W status` clean first (`git -C $W checkout -- .` if a stopped gate left oracle edits).
2. `cd $S/p9_b1c; setsid nohup bash tools/run_kits.sh B_RTREEBASIS_1 > c4.log 2>&1 &` (untested form: identity-respell rows whose only change is
   comments; expect "0 with no wrong spelling", objeq IDENTICAL; if respell_batch refuses identity rows, ask main for the comment-only kit form,
   or fall back to BASIS_REWORD.tsv = DESCRIPTIVE.tsv content as a proposal).
3. Then B_RTREEDTOR_14_FIX, then B_RTREEDTOR_19_2; hb.sh each (BASIS_1 and 14_FIX flagged REVIEW).

## INFLIGHT ($S/p7_inflight/B1.txt, tag "(B1c)")
13 B_RTREEBASIS_1 rows (00b44290 009ef430 00ad2f60 009eff10 00a2cc20 00bce550 009f1130 009c2630 00b2f1f0 00b96b60 00ad6810 00ad4f30 00ad5f00),
B_RTREEDTOR_14_FIX (00a54950 00a54e10 00a54e50), B_RTREECLEAR_8_2 (00a61210 00a61400; clear once main collects it). Older B1/B1b lines kept
(00a2dc20 is used by B_RTREEDTOR_19_2). Kept on purpose for the resume; drop them if the kits are abandoned.
