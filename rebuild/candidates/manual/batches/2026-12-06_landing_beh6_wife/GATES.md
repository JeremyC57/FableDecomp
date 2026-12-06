# runs/wife -- gates (agent BEH6, 2026-12-06; worktree wt_BEH6 1d6ab4d391; repo HEAD sources / payload / CTCWife.h identical, checked)

| gate | HEAD | new |
|---|---|---|
| vland --recheck-landed non-strict (evidence/vland_*_nonstrict.log) | 4 MATCH/RM PASS, 9 WARN SHARED_HEADER_AVAILABLE | 4 MATCH/RM PASS, 1 WARN (00985f40 CAIBrain, pre-existing) |
| vland strict headers + leaf (vland_*_strict.log) | 006ceef0 / 006ced50 / 00985f40 HEADER_POLICY, 006cecd0 LEAF_MISMATCH | 006ceef0 RM, 006cecd0 MATCH, 006ced50 RM PASS; 00985f40 HEADER_POLICY (CAIBrain only; HEAD had CAIBrain + CTCWife): not worse |
| leafcmp HEAD v new (leafcmp.txt) | - | raw EQUAL 44/44, 20/20, 336/336, 201/201; relocation offsets SAME; .drectve EQUAL; renames = the 3 table lines |
| object symbols (nm_*.txt) | stand-in selves; binder U PBJ / PAJ spellings | PDB selves; binder U the two PDB spellings; U ?AppearanceChangePriorities@CTCWife@@0QBJB |
| pk_all --leaf=<self> (pk_*.txt) | 0 NEQ (NOADDR 1 / 0 / 1 / 11) | 0 NEQ (NOADDR 2 / 0 / 3 / 11): gained GetConstantFPS / CDefPointer<const CHeroMarriageDef>::Get / operator-> inline COMDATs, all leafref n reach n |
| relocation-symbol check (xcheck_new.txt) | - | every external a PDB spelling bound in the table or a self of this run (NOBIND until landing); ConstantFPS / AttitudeStrings / LowerBound / the 0x013BAB40 prefix as HEAD |
| table re-derive | - | TABLE_CHANGES.tsv: 3 replaces; 0 adds, 0 deletes; census: no other emitter of an old spelling |
| hdrcheck2 (../../hdrcheck_latest.txt) | - | CHANGED engine/CTCWife.h default=same, every pre-existing macro =same (FABLE_RETAIL_CTCWIFE=same[1184]) |
| tracker dry run (tracker_*; shadow = wt_BEH6 + 4 rows + self_symbols + 3 replaces + descriptive line removed) | 006ceef0 standin, 006cecd0 split_unknown, 006ced50 agree_unverified, 0125ed00 agree_descriptive | exactly the 4 EXPECTED_MOVES (written before the run), all -> agree_pdb; 0 other moves |
| land_check pre (land_check_pre.txt) | - | screen OK; **holds FAIL**: T3 nf378 (0x006CEEF0; this run is that port: T3_PULL.tsv). Stale checked by hand: orig/ = repo HEAD, head/payload.json = a fresh recheck.py payload from the repo |
