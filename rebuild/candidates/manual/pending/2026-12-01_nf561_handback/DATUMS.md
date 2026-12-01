# NF561 datums
- base1: taken after "HEAD moved" (FullDecomp db3f65cca0, NF559 landed), landing marker checked absent first: agree_pdb 32,559, agree_std 5,338
  (= the coordinator's figures), REPO_STABLE. work/trk/base2 is an `ln -sfn` alias of base1 for the inherited scripts; work/base2.done is a copy
  of setup.done with its mtime.
- base1 retaken after the second "HEAD moved" (FullDecomp 14127e071e, NF560 landed), marker checked absent first: agree_pdb 32,566, agree_std 5,338
  (= the coordinator's figures), REPO_STABLE. The db3f65cca0 base is kept as work/trk/base0_db3f (identity evidence only). orig/ re-compared
  with the tree after NF560 landed: 22 / 22 sources and tests identical; no NF560 old spelling in my objects; no overlap with NF560 / NF562 locks.
