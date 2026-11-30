# NF559 datums
- base1: taken after "HEAD moved" (FullDecomp 4b916d0039, NF556 + NF558 landed), landing marker checked absent first: agree_pdb 32,545,
  agree_std 5,338 (= the coordinator's figure), REPO_STABLE. work/trk/base2 is an `ln -sfn` alias of base1 for the inherited scripts;
  work/base2.done is a copy of setup.done with its mtime.
- Gate inputs unchanged during the run: `find -newer work/base2.done` over include / src / tests / oracles / build_candidates.ps1 / naming /
  tools/decomp_pipeline at both tracker times listed no file (evidence/kept/newer_at_trk.txt, newer_after_trk.txt); every tracker run (t_B1, t_B2, t_B3, t_ALL) REPO_STABLE with base1's stamp.
- No datum_witnesses / einit / fold / descriptive line is keyed to any row (naming_status.row_sha1 lookup: 0 hits, evidence/hashkeyed.txt);
  no catalog relabel (every row's label already names the PDB class and member; the tracker closes 0x0084D8B0 on its label as it is);
  no DESCRIPTIVE line (every new spelling is in Ego_r.pdb and FableWin.pdb, except ?Initialise@CHoverable@NUISystem@@UAEXXZ, FableWin only:
  one PDB, used as proven per the owner's 2026-11-30 rule; evidence/pdb_names.tsv).
