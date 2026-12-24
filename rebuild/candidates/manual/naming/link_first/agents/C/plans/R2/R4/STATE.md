# R4 state (2026-12-24, about 08:35 UTC): paused on the owner's word until R5's scan is done
Counts of the 1,520 rows: 679 READY, 51 COMPILED, 117 NOEDIT, 673 HAND, 0 OPEN. Outside the list, needed by it: 118 READY, 1 COMPILED, 6 NOEDIT, 22 HAND.
PLAN.tsv holds READY, COMPILED and NOEDIT; PLAN_HAND_1.tsv and PLAN_HAND_2.tsv hold HAND (split because of the 380 KB limit). patches/ is current.
COMPILED = own function equal and new name in the object; the check of used copies and binders over the whole set has not run (list: work/unsettled.json).
READY was checked against FullDecomp-C 4fad79fee0, which contains E2_STHINGBODY_1. Patches start from that head too.

## Next steps, in this order
1. `python3 work/refresh_head.py` (new head), three-way merge of changed headers with ov/engine, delete work/idx.pkl, run work/users_upd.py.
2. The 30 rows of work/scriptthing_rows.txt see engine/CScriptThing.h: take the new header, compile again. No patch of mine edits that header.
3. ov/engine/CThingSearchTools.h was a wrong edit and is deleted. Use the flattened class's own opt-ins (ALLTHINGS, FIRSTTHING, BESTTHING), in work/hc6.py
   (written below as a plan, the script itself was not run): 00618e60 00617bb0 0066e5a0 0085b0d0 00783090 00783110, and 00569b30 (enum of CTCHeroOnlineScoreboard).
4. Go on with hand cures, tools work/hc1.py to hc5.py (go3, whole, st, lst, ser) and tools/hopt.py (vopt = real virtuals in place of the flattened vptr,
   dopt = declarations). About 50 of the 101 "own name" rows look possible. Of the rows tried this way so far most came out equal.
   - destructor rows: `new X` or a call of ~X with inline_depth(0) in a marked helper makes VC7.1 write the implicit destructor (landed example 0x00AC2070).
   - 006b6840: the replacement did not match (blank line before the closing brace), try again. 007c5080 and 0079a6e0 family: see question 1.
   - then the 286 "call name" rows, same way; they had tool passes only.
5. assemble.py, slim.py, settle.py over the rows of work/unsettled.json, merge.py, state.py, plan.py.
6. Class table rows of CDiskFileWin32 wait for kit C_DISKFILE_1. 0073e500 and 00910830 can be written like 007413c0.
7. blocks/ (CIntelligentPointer opaque opt-in with its rows), KITS.tsv, OWNER.tsv, REPORT.md: not written yet.

## Open questions (to go into OWNER.tsv)
1. Used ??_G copies of CIntelligentPointer<T> that are equal in work but differ in /Os against /O2 form from the one home: 004e2250 0065fcca 006604d1 0065fcef
   00660505 00668b60 0079a6e0 0093e7e0 00789515 00901178 007c5080. Settings that cure the copy change the own function. Proposal: accept, the linker keeps one.
2. 0x0099BDB0: landed SetSubstring, PDB ?GetSubString@CWideString@@QBE?AV1@KK@Z, 12 callers. Proposal: take the PDB name.

## Lines still needed in descriptive_names.tsv
0129d25c INVALID_SAMPLE_ID; 01436e54 GPWaterRenderer; 01436e44 GPWeatherRenderer; 013b7d60 GMaxGraphicHeight; LHA::CAllocator Allocate and Free; LSocket::Attach.

## Not cured, reason known
006dca50 00a6bcd0 (compiler error C1001 in the variant), 00747890 (C2908), 0070b240, 0070ec30 (home 0070b8a0 differs), 00aad020 (class table still has vfunc_1..4), 00a6a360,
00b6b700 00b6bb10 (??_GCVertexShader copy differs from home 009c1ae0 with the shared header too), 006bed50 (its iter_swap copy is not used; can count as clean).
