# NF563 datums
- base1: taken after "HEAD moved" (FullDecomp c00ee7fe90, NF561 landed), landing marker checked absent first: agree_pdb 32,578, agree_std 5,340
  (= the coordinator's figures), REPO_STABLE (work/trk/base1.stable). work/trk/base2 is an `ln -sfn` alias of base1 for the inherited scripts.
- orig/: the 25 pool / unit sources and their tests, copied from the tree right after base1 (marker absent).
- base3 (resume): taken after "HEAD moved" (FullDecomp b235edf632, NF562 landed), marker checked absent first: agree_pdb 32,587, agree_std 5,340
  (= the coordinator's figures), REPO_STABLE (work/trk/base3.stable). work/trk/base2 now points at base3 (`ln -sfn`); work/base2.done is a
  `cp -p` of base3.done. base1 (c00ee7fe90) kept for the identity evidence only.
- orig/ re-compared with the tree at b235edf632: every source and test identical (25 rows). The run dirs' orig/ copies equal orig/.
- NF562 spellings (r29/nf562_spellings.tsv, 20 old / new symbols, "(none)" / "(deleted)" dropped, grep -F -x -f): 0 hits in the drafts and
  0 in the new objects (evidence/nf562_xgrep.txt in each run dir after the re-run).
- The base3 statuses of my rows equal base1's (rtti_identified for the 13 S1 rows, split_fixable for 00958cb0 / 00958770 / 00958c00,
  agree_pdb for 00958e20 / 00930ee0 / 006610c7, split_fixable 12 for 008fcf90): EXPECTED_MOVES unchanged apart from dropping 00401690.
- Tracker dry runs v base3 (work/trk/t_S1, t_F8, t_ALL; all REPO_STABLE 78fe4873..., the base3 stamp): t_ALL agree_pdb 32,587 -> 32,603,
  agree_std 5,340 unchanged, rtti_identified 2,028 -> 2,015, split_fixable 3,799 -> 3,796; trkdiff_ALL = EXPECTED_MOVES exactly plus the
  stated 0x008FCF90 narrowing; 0 new splits. The only file newer than base3 at either tracker stamp: briefs/BRIEF_NF_BATCH.md (rulings text).
- Address map: work/addrs.tsv rebuilt from base3's rec (mkaddrs.py; 77,651 lines; the base1 map is work/old_c00ee/addrs_base1.tsv). The 39
  diff lines are NF562's spellings only; pk_all re-run for S1 and F8 (new and HEAD objects) with the base3 map: output identical, no NEQ.
- NF562-6 check: none of the 16 new selves is defined (code or pick-any) by any of the 36 census objects (work/nm_s1x.tsv), by an inline
  body in its engine header, or by a landed source other than the row itself (0x00958F00 only calls IsRunnable, U).
