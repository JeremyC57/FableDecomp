# run tm3 (agent DEF77, 2026-12-09): the CPersistContext::TransferMap trio 0x00463334 0x00475026 0x0047550F: 0x009E2560 callee onto CPersistTraitsSLONG::TransferOut, the T3 nf291 port in 0x00475026 (GFSerialiseMapBinaryIn / Out), the STLport _M_increment callee

HAND_TABLE_CHANGES: 0 lines. No header change. Tests unchanged (self-contained models that do not include the row), not shipped. No catalog or descriptive change; relabel.tsv empty. SELF_SYMBOLS: 0 lines. 1 tracker moves. T3_PULL: 1 line (+ T3_REWRITE.tsv, a proposal). Base wt_T1B2 at 005cac7000.
Rows (3; rowchk + bchk + bchk2 2026-12-09: UNMATCHED 0, B pools 0, no B claim, not a landed row of any acctB / hand3c / landB batch (every file searched), T3 and claims as listed in evidence/ROWCHK.txt): 00463334 00475026 0047550f.

| row | self (old = new) | change |
|---|---|---|
| 0x00463334 | `?TransferMap@CPersistContext@@QAEXPBDAAUCStringLongMap@@ABJ@Z` | callee respell (queue lines 670 / 1783): the free stand-in `TransferOutLong_009e2560` at 0x009E2560 becomes `CPersistTraitsSLONG::TransferOut` (Ego_r.pdb + FableWin.pdb) through engine/CPersistTraits.h |
| 0x00475026 | `?TransferMap@CPersistContext@@QAEXPBDAAUCStringLongMap@@ABJ@Z` | callee respell (queue lines 670 / 1783): the free stand-in `TransferOutLong_009e2560` at 0x009E2560 becomes `CPersistTraitsSLONG::TransferOut` (Ego_r.pdb + FableWin.pdb) through engine/CPersistTraits.h |
| 0x0047550F | `?TransferMap@CPersistContext@@QAEXPBDAAUCStringLongMap@@ABJ@Z` | callee respell (queue lines 670 / 1783): the free stand-in `TransferOutLong_009e2560` at 0x009E2560 becomes `CPersistTraitsSLONG::TransferOut` (Ego_r.pdb + FableWin.pdb) through engine/CPersistTraits.h |

## What
The three held CPersistContext::TransferMap instances (DEF76 HELD; RN76-3 (b)), as one run because they share one table line. Three changes, bytes unchanged in all:
1. 0x009E2560 callee (all three rows; DEF76's kept sources x/keep/to4_tmap, unchanged): the free stand-in `TransferOutLong_009e2560` becomes
   `CPersistTraitsSLONG::TransferOut` through engine/CPersistTraits.h (the form of runs to1..to4). One table line deleted (witness 0x00463334).
2. T3 nf291 entries 41 / 42 (row 0x00475026 only): the stand-in callees `TransferMapIn_0043151d(CMemoryDataInputStream*, CStringLongMap&)` /
   `TransferMapOut_004314c8(CDataOutputStream*, CStringLongMap&)` become the Ego_r.pdb + FableWin.pdb templates
   `GFSerialiseMapBinaryIn / GFSerialiseMapBinaryOut <long, CCharString, less<CCharString>>` (stream by reference, the std::map by reference; the declarations of
   engine/CPersistContext.h and of the landed witness 0x00431493). The row keeps its local map model `CStringLongMap`; the two calls pass it as the
   `std::map<CCharString, long, ...>` it models (reference cast, no code). Two table lines deleted (witness 0x00475026); the PDB pairs are already bound (witness 0x00431493).
3. 0x004292C0 callee (rows 0x00475026, 0x0047550F): the made-up, untabled `?_M_increment@@YAPAUSMapNode@@PAU1@@Z` becomes `std::_Rb_global<bool>::_M_increment`
   through stlport/fable_map.h (FABLE_RETAIL_INVENTORY_ITER_CALL_PASS29), exactly as DEF56 did in the sibling 0x00463334. This removes the two inherited witness
   "missing" pairs and HEAD's two relsym problems (RELSYM_HEAD 2 problems -> RELSYM 0); no table change (the pair is bound, witness 0x00595222).

## T3 (land_check)
- land_check pre stops on `00475026 T3 nf291,nf291`: those are the two lines this run ports (evidence/land_check_pre.txt is that stop; the form of the landed
  def71_ctex batch). land_check rest was run with the nf291 release (REL=nf291) and passes. The hold is not waived by the agent: the coordinator releases it at
  landing if it accepts that this run is the nf291 port.
- T3_PULL.tsv: 1 line, nf291 0x004314c8 (the address reaches agree_pdb: measured on main).
- T3_REWRITE.tsv (proposal, not a run-form file): nf291 0x0043151d cannot simply be pulled. Its binder half is done here (no stand-in binder is left), but the
  self row 0x0043151D still defines `??$GFSerialiseMapBinaryIn@...@@YIXAAUCMemoryDataInputStreamReader@@AAV?$map@VCCharString@@JU?$less@VCCharString@@@std@@@std@@@Z`
  (a row-local stream reader type and a 3-parameter map model), so the address stays split. The line should stop naming 0x00475026 and read as a self port.
  Not done here: the self row is a 123-line model row (own std::map / pair / reader models) and a T3 target.

## Evidence / inference
- evidence/CENSUS_compile.txt: 186 landed sources naming a stand-in spelling, GFSerialiseMapBinaryIn/Out or either address, compiled at HEAD: the only objects
  referencing `TransferOutLong_009e2560`, `TransferMapIn_0043151d` or `TransferMapOut_004314c8` are the three rows of this run. evidence/CENSUS_only_binder.txt is
  the identifier grep (worktree and main) plus the table lines at the three targets.
- New objects (llvm-nm): 00475026 references both PDB templates, the PDB TransferOut and the STLport _M_increment, no stand-in; 0047550f / 00463334 likewise for theirs.
- 0x009E2560 does not move in the tracker by this run alone (the self row still defines ?AppendLongToString..., and runs to2..to4 were still landing when measured).
- Inferred: that nothing outside the 186 sources binds a further spelling at 0x0043151D / 0x004314C8 (the table has exactly the lines listed in the census file).

## Not done / inherited (identical at HEAD)
- The three rows keep their row-local models and their shared stand-in self `?TransferMap@CPersistContext@@QAEXPBDAAUCStringLongMap@@ABJ@Z` (three addresses, one
  symbol; the PDB selves are the member-template instances ??$TransferMap@<V><K>@CPersistContext@@QAEXPBDAAV?$map@...@std@@AB<V>@Z) and the other stand-in callees
  (erase / insert / clear / find of CStringLongMap, TransferMapIn_00463732 / TransferMapOut_0046367a, TransferMapIn_00475aa6 / TransferMapOut_00475a51): DEBT D-DEF77-1.
- pk NEQ (004115a0 ??8?$CBasicString@D@@QBE_NPBD@Z in all three, 0042bef2 map::find in 00463334): identical at HEAD (PK_WORKTREE head column; postsim "also in HEAD", 0 holds).
- Tests are self-contained models: unchanged, not shipped. Strict grade is exactly HEAD's (no row passes strict at HEAD or new: local models).

## Table (TABLE_CHANGES, 3 lines: 3 deletes, 0 adds)
- delete `?TransferOutLong_009e2560@@YIXPAVCPersistContext@@PAVCCharString@@PAJ@Z` -> 009e2560 (witness 00463334)
- delete `?TransferMapIn_0043151d@@YIXPAVCMemoryDataInputStream@@AAUCStringLongMap@@@Z` -> 0043151d (witness 00475026)
- delete `?TransferMapOut_004314c8@@YIXPAVCDataOutputStream@@AAUCStringLongMap@@@Z` -> 004314c8 (witness 00475026)
- Census before the deletes: evidence/CENSUS_compile.txt (compile census at HEAD, object symbols) and evidence/CENSUS_only_binder.txt (identifier grep, worktree and main).

## Queue lines (evidence/QUEUE_STATUS_diff.txt, main tracker before v after)
- 8148 | land1011by | 004314c8 | ??$GFSerialiseMapBinaryOut@JVCCharString@@U?$less@VCCharString@@@std@@@@YIXAAVCDataOutputStream@@ABV?$map@VCCharString@@JU?$less@VCCharString@@@std@@V?$allocator@U?$pair@$$CBVCCharString@@J@std@@@3@@std@@@Z | partial -> closed

## Gates (evidence/)
- Non-strict: RELOCATION_MATCH PASS head 3, new 3, after 3 of 3 rows. Strict: head 0, new 0; verdict lines identical at head and new (R-NFB11-3: strict exactly as at HEAD).
- relsym: head `relsym: 3 objects, 2 problems, 0 vftables unbound at the retail address`; new `relsym: 3 objects, 0 problems, 0 vftables unbound at the retail address`; after `relsym: 3 objects, 0 problems, 0 vftables unbound at the retail address`.
- pk (main tables + run): 2 distinct NEQ: 004115a0 `??8?$CBasicString@D@@QBE_NPBD@Z`, 0042bef2 `?find@?$map@VCCharString@@JU?$less@VCCharString@@@std@@V?$allocator@U?$pair@$$CBVCCharString@@J@std@@@3@@std@@QBE?AU?$_Rb_tree_iterator@U?$pair@$$C` (each also at HEAD: PK_WORKTREE.txt head column; postsim). postsim holds: 0.
- purity: ## crawl/purity.py classify, HEAD (orig/) / new (rows/): 00463334 genuine/genuine 00475026 genuine/genuine 0047550f genuine/genuine
- passchk: passchk: 0 bad; ppcheck: 3 same / 0 DIFF; vtgate2 / vtmi: all OK.
- land_check pre: STOPPED on the hold `00475026 T3 nf291,nf291` (the lines this run ports, see T3 above; evidence/land_check_pre.txt); rest with the nf291 release (REL=nf291): PASS (after the claim check).
- witness: {'reproduced': 15, 'reproduced_leaf': 15, 'table_lines': 15}; missing pairs: 0.
- Tracker (main, fresh before): 004314c8 split_fixable -> agree_pdb.
