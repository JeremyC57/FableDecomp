# Arena entrance guard

The release compiler produces all 2,755 bytes of CEntranceGuard2::Main at 00CF0D20. The 130 COFF fields rebind to their named targets or exact literal contents, including their original addends. The final RET is 00CF17E2 and slot 1 at 012C6174 selects the guard.

Both game PDBs place the guard, CQ_SecretPassageScript::DoMission and its PhaseOne method in register_scripts.obj. The arena parent registers this guard through its factory. The separate Secret Passage mission calls PhaseOne at 00DF0147. Compiling these real call chains together, with the ordinary 3077 compiler and the shared class definitions, puts the counted-resource cleanup into the guard's retail form. The two level script parents and PhaseOne also reproduce their respective 960-, 531- and 162-byte bodies after masking their own relocation fields. BODY_GRADES.tsv records these secondary comparisons. The preexisting standalone address-taking helper was removed from this build.

From the pass32 directory run the normal compiler environment setup and then run PYTHONPATH=. python t1b/00cf0d20/parent-group/check.py. The row header in core adds the recovered entrance guard to the merged family header and preserves the fan constructor declaration. The symbol names and the two parent call sites use existing identities. There are no new catalog corrections.

The packet checker passes 14 of 16 mapped selectable copies. The entrance guard factory at 00CF0C40 and CSpawnedFuncBase destructor at 00CDD4C0 still differ. Both are referenced outside the primary. The earlier fixture and vtable receipts tested a different build. The grouped link, table and behavior checks are open.
