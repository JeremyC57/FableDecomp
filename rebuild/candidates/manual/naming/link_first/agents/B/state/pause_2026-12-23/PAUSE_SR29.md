# PAUSE_SR29: freshness of the waiting kits and plans, stopped 2026-12-23 about 19:20 UTC, checked against origin/FullDecomp 577d62259c (B_EVENTVEC_QUEST_1, landed 19:07, is NOT in it)
Dry run, reads git only: `cd $S/sr/SR29/p4/fresh && python3 fresh.py origin/FullDecomp`; writes there patches.tsv (each header patch, -F0), rows.tsv (rows and included headers changed), collide.tsv, tworows.tsv. `python3 two.py`: what one kit's text of a row lacks of the other's. New kit: line in KITS (fresh.py); kit landed: name in landed.txt. Do not run mkplans.py (it rewrites plans.tsv).
FD = $S/sr/SR29/p4/fresh/renewed. 77 of the header patches and header copies looked at fit; only these need work:
| kit | file | what changed | cure |
|---|---|---|---|
| B_CALLERNAMES_6 | engine/CMapInfo.h | HEAD got a block behind the class (B_RESIZE_2); hdr.py stops at -F0 | FD/k74_CMapInfo.patch in place of hdr/1.patch (dry run clean) |
| B_CALLERNAMES_10 / B_SHARED_1 | engine/CCodeSectionManager.h | both add the same DEBUGINFO block; collide in both orders | SHARED_1 first, then FD/kx_CCodeSectionManager_after_SHARED_1.patch for that part of kx |
| O2_WIDE / B_SOUNDBANK_1 | engine/CSoundManagerLH.h | same place edited; collide in both orders | FD/hdr_O2_WIDE.patch, block moved; dry run clean on HEAD and after SOUNDBANK_1; NOT compiled; ORIG_OPEN/hdr_O2_WIDE.patch is still the old one |
| B_CONSTRUCT_2 / B_STLHOMES_1 | engine/CTCSkeletalMorph.h | same hunk twice | drop it from kst once CONSTRUCT_2 has landed |
| B_HOTNAMES_1 / K3_13 | NParticleEngine_CParticleEmitterInfo.h | same new file, equal text | the later kit drops it (also if C_RES_1 brings it) |
| B_SOUNDDTORS_1, B_GETDEF_2 | all rows | k5o: 14 of 14 are HEAD's text; k3a: 10 of 13 landed otherwise (B_SOUND_GETDEF_1), other 3 are in B_CALLERNAMES_5 | drop both kits |
| B_CALLTARGETS_2 | 0048d0d0 0048d5c0 004adcb0 006689e0 006fe5b0 008e57d0 008e60d0 | already HEAD's text | take them out |
| B_FILLN_1 after B_SHARED_1 | 005c2aa9 005c2ad8 | kfl's texts undo SHARED_1's changes | redo both on SHARED_1's text |
| B_STRONG_35 after B_SHARED_1; B_CUTSCENECOPY_1 after B_CALLERNAMES_4; B_CALLTARGETS_2 after B_CALLERNAMES_6; B_OWN_4 after B_HOTNAMES_1; B_HARMLESS_1 after B_CALLERNAMES_5 | 005c2831; 00603000; 006aee40; 00b2d330; 0070aaf0 0070b240 0070b350 | the later text lacks lines of the earlier one | compare, take them over where needed (HARMLESS_1 may mean to replace them) |
C3DGroup2.h (BANKTREES_1, RESIZE_1) and CAFile.h (BANKTREES_1, HOTNAMES_1) fit in both orders. 005c12a1 008405f0 004a3740 are marked changed in rows.tsv by mistake (base copy is not HEAD); 007634e0 changed (B_CALLERNAMES_2), its draft still matches.
Rows whose headers really changed, compiled on that HEAD with the kit's patch, all match: ITEMTABLES_1 (4), VTCURES_2 (4), SHAPES_1 0078d250 007634e0, STRONG_35 0090ca60 0092c5a0 004b26b0, CALLERNAMES_6 008664f0 00859ef0 00675820 004a3740 005150e0, CALLTARGETS_2 00619620 0056cb60. NEQ copies there, not compared with HEAD: 0078d250 4, 00859ef0 2, 004a3740 4.
NOT compiled: FILLN_1 00479875, STLHOMES_1 00991e10 0053848f, CALLERNAMES_5 00b33b50, K_SCANINCL 006ae830, K3_10 00a84940 (HEAD changed 17:35), O2_WIDE. Other header changes were read as add-only opt-ins, not compiled.
NOT looked at: B_REVERB_4 (tests only), ksi as a folder (its plans K_SCANINCL, K_POOLINFO, K6_GUILDSEAL were), K_LAST_1's four new rows, K3_10's two new rows; A's and C's kits. O2_CLEARA is A's: only its rows were compared.
00cbfb7d (point 3): compiles in 33 s. Its ??_I copy (home 00401400) is the 42-byte form, byte for byte that of 0121a7ca: 213 equal, 5 in the 42-byte form. PLANS/K_LEFT_2.md still says "not compared"; K_LEFT_2_DIFFCOPY_REF.tsv needs a fifth line (B_STRONG_35).
