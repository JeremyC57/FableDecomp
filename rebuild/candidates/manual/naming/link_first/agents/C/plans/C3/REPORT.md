# C3: engine spellings below 0x009E0000 (570 entries, 295 landed rows)

**Counts:** 570 = 172 auto + 269 hand + 12 open + 117 for_others. 9 auto entries also have a use on a held row (listed in FOR_OTHERS). In 48 of the 269 hand entries the new text is proven and only the gate's header policy stops it. 295 rows are ready (167 in C's range, 128 outside it that must be claimed); 47 more are proven but stopped.

**Coverage curve** (auto entries closed after each group): 55, 98, 110, 121, 130, 138, 145, 151, 157, 162, 167, 170, 171, 172.

**What is proven.** Each PROVEN row in RESULTS.tsv was compiled landed against edited (VC7.1 RTM, row flags): every section equal apart from names, own function equal to retail, changed names checked at retail's call target. Rows written new (RESULTS note "own function equals retail") were compared on their own function only. `patches/` apply to the worktree commit 4ff669056a (`git apply --check`: all clean). `blocks/*.patch` are the nine header edits.

**Order.** GROUPS.tsv. Best three: G02 strings, G01 base destructors, G03 shaders (110 of 172 entries). G01 needs B's row 0x0099A300 in the same kit.

**Corrected container order (A, 2026-12-23).** Five names changed: 0x009AC2B0, 0x009BE190, 0x009C7020, 0x009C7760, 0x009D80E0 are now ~list, their lower twins ~_List_base (entries 351, 426, 452, 459, 560). My draft had given both twins one name. No OPEN entry changed. 0x009C6730 and 0x009C67D0 have no same-type twin, so their decision stands. 0x0066A1C0 / 0x00669DF0 disagree with the rule: FOR_OTHERS.

**Pitfalls**
- The gate's header policy (hdr_gate.py) stops 47 rows whose text is otherwise proven: the stand-in becomes a local model of a class that has a shared header. They are `hand`; the patch shows the names. Most need one declaration added to CBankFile.h, CBankFileAsync.h, CFileInstaller.h or CDataOutputStream.h.
- Own names of rows change with some edits (GROUPS, risk): self_symbols, catalog and binding tables must follow. Stand-in bindings go only when the last user is done.
- `<KIT>` in the `??_G` patches must be replaced by the kit name.
- KIT.tsv holds five letters-only cases that the patches contain already: use one or the other. respell_batch.py was not run on it.
- CVertexShader.h and CSystemManager.h serve C7's half as well; so do CBaseClass / CBaseClassNonCopyable, CPSCBase and CEngineSubPrimitive*.

**Checks.** 20 random uses read with objdump from Fable.exe: 20 of 20 go to the decided address; a false address is refused. 6 of 6 deliberate mistakes refused by final.py / thinall.py; the first run let two through (wrong new name; changed own code), I fixed the comparison and reran the rows that could hide it: five false PROVEN rows fell out. onename.py: no new double name, and it finds a planted one.

**Not checked.** Host tests were not built. verify_and_land.py was not run. Of 605 / 685 includers of CPixelShader.h / CVertexShader.h, I recompiled those that name the class or the member and 60 random others; the other seven headers in full. Lists use the claims of the worktree commit; since then 22 of my PROVEN rows were claimed (CLAIMED_SINCE.tsv: 19 by C, 3 by B), and their patches must be merged with that work or handed over.
