# NF567 datums
- HEAD: FullDecomp 86aaa11bea (32e80dc364 + one docs-only commit, per the coordinator).
- base1 (marker checked absent first; tools/job_base567.sh): agree_pdb 32,630 (= the brief's figure), agree_std 5,340, split_fixable 3,794,
  rtti_identified 1,993; REPO_STABLE f21e486ed5f601bc9cd72dec7f915eb2. work/trk/base2 -> base1. work/addrs.tsv 77,637 lines.
- orig/: the 7 pool sources copied right after base1 (marker absent). Tests: 00979260, 008424f0, 009a6610 have tests in rebuild/tests.
- Locks: 2026-12-01T03:23:34Z, 4 edited rows (LOCKS.txt).
- 03:30Z: the S1 batch job stopped at its marker check (HP35 landing). No gate output was produced at 86aaa11bea.
- HEAD moved (coordinator): HP35 landed, FullDecomp aa96289278 (agree_pdb 32,631). hp35_spellings.tsv touches 0x006CEAE0 / 0x00960760 /
  0x006FEAE0 / 0x006C5630 only: no pool row, callee or table line of mine; no draft includes engine/CTCCreatureOpinionOfHero.h.
  orig/ re-compared (7 sources, 3 tests): identical. base2b taken after it (marker absent): agree_pdb 32,631, agree_std 5,340,
  split_fixable 3,794, rtti_identified 1,992; REPO_STABLE 16c6412a570239c3364db3a4c5022b27; work/trk/base2 -> base2b; addrs.tsv 77,635 lines.
  Every pool row (and 0x009E4AD0, 0x00669580, 0x00669D30, 0x009A6E80) has the same status, self and spellings as in base1.
  The screening probes (work/p/) ran at 86aaa11bea; every gate below runs at aa96289278.
- orig/008c8180_test.cpp copied (rebuild/tests has a test for it).
- Tools change (coordinator): HEAD 266677671b (tools/docs only since aa96289278); land_check pk runs --merge-anon --fold-eg. hptools/pk_all.py re-copied from the repo (lane_tools/pk_all/pk_all.py) and every pk call in my scripts now passes both flags; the v2 probe pk readings were re-run with both (unchanged: all NOADDR leaf=n reach=n).
- Cleared with clean.py after use: work/trk/base1 (superseded by base2b), work/cen_pa (the 0x008424F0 census objects; its nm reading is kept in
  evidence/census_008424f0/nm_all.txt), work/S1 and batches/S1 (the v1 gate run; evidence copied to evidence/s1_v1_gates).
- name_gate (HEAD and the v2 drafts with the overlay), the 0x008C8180 form pk and the 0x009A6610 slot reader ran at 266677671b (tools only).
