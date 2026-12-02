# C12 (wfr3 closure pool, porter W3C12): notes

## Result
- 27 units probed (VERDICTS.tsv, one reason each): **4 ported** (u4, u5, u11, u12), 4 header_lane (u6, u22, u23, u26), 19 held,
  0 not_naming. The batch has 5 rows because u26 (header_lane) also hands its 0x00889950 half (RULINGS_NEEDED C12-R1).
- One land_scripted run dir, `batches/C12/`, 5 rows, one unit each (UNITS.tsv): 0x0070D920 (u5), 0x00726660 (u11),
  0x00889950 (u26 partial, RULINGS_NEEDED C12-R1), 0x009CFB70 (u12), 0x00713010 (u4).
- Tracker dry run (one run, base then new in one session, both REPO_STABLE with the same stamp; spec with the batch's own TABLE / HAND
  files via apply_tables and the three relabels; `evidence/trkdiff_C12.txt`): exactly the 8 moves of EXPECTED_MOVES.tsv (written first,
  `evidence/expected_written_before_run.txt`), plus the stated non-move narrowing 0x006B5DF0 split_fixable 3 -> 2. 0 new splits.
  - split_fixable -> agree_pdb: 0x0070D580, 0x0070D920, 0x00712340, 0x00713010, 0x00726160, 0x00726660, 0x009B7B10.
  - standin -> agree_std: 0x00889950.
  - Counts at that base: agree_pdb 32,956 -> 32,963; agree_std 5,357 -> 5,358; split_fixable 3,586 -> 3,579; standin 8,374 -> 8,373.

## Route per row
- 0x0070D920 (u5): the made-up `__stdcall op_del` / `gd_sub` stand-in is CAnimateThing::Init(const CAnimInit&) (Ego_r / FableWin
  ?Init@CAnimateThing@@QAEXABVCAnimInit@@@Z; donor order SetMainAnim 0x00577F00 / Init 0x00578140 = retail 0x0070D580 / 0x0070D920; landed
  caller 0x00732850 binds it; engine/CAnimateThing.h already declares it under FABLE_RETAIL_CANIMATETHING_INIT): `SetMainAnim(init, 1, 0)`.
  relabel `0070d920 CAnimateThing Init`.
- 0x00726660 (u11): Ego_r `??$_For_each@PAPAVCThingCreatureBase@@VCApplyAdditionalPlayerImpulseToPlayerIfInsideUnpushableCreature@@...`, the
  spelling landed caller 0x00725B70 binds here; its sole callee is 0x00726160 (the PlayerImpulse operator() const). The functor stays row-local
  (no header declares it, as in the target row 0x00726160) with its Ego_r 4-byte layout and the inline user ctor (a POD functor moves the hidden
  result pointer, the 0x007FDA80 note); the element CThingCreatureBase* comes from engine/CThingCreatureBase.h. relabel `00726660 std _For_each`.
- 0x00889950 (u26 half): STLport random-access `std::__copy<CBlendedEnvironmentTheme*, CBlendedEnvironmentTheme*, int>` explicit instantiation
  (the landed 0x0074CA20 form) on engine/CBlendedEnvironmentTheme.h (FABLE_RETAIL_CBLENDEDENVIRONMENTTHEME_ASSIGN; sizeof 500 static assert)
  + fable_containers.h. relabel `00889950 std __copy`. Its unit partner 0x006B63C0 probed DIFFER(317v317) on engine/CEnvironment.h: the
  header's pack(1) CEnvironmentGameTickState has OldWindSpeed at +0xc19, retail (HEAD RELOCATION_MATCH model) +0xc1c (FOLLOWUPS C12-F4).
- 0x009CFB70 (u12): onto engine/CBankFile.h with the landed TU-mate 0x009CFBC0's opt-in set; the body is that TU's inline PostInitEntries
  written out of line (Update, the inherited CArray<pair<ulong, ulong> >::DeallocateUnusedMemory, PackRuntimeData). Self unchanged.
- 0x00713010 (u4): CSubtitledMessage::CCameraTag from engine/CSubtitledMessage.h (FABLE_RETAIL_CSUBTITLEDMESSAGE_PASS29 + fable_string.h /
  CVectorMap.h for its members), C3DVector from engine/C3DVector.h; both CActionTalkBase members private const (ABE) per Ego_r / FableWin;
  CActionTalkBase keeps its row-local layout view (no engine header defines it; engine/CTCBase.h forward-declares it). Self -> PDB spelling.
- No header edit, no overlay, no test edit: the lander's pre stage grades HEAD as is.

## Gates (batches/C12/evidence)
- vland --recheck-landed HEAD and new: 5/5 RELOCATION_MATCH / PASS both (vland/). Strict (r449d): HEAD 0x009CFB70 and 0x00713010
  HEADER_POLICY, 0x0070D920 / 0x00726660 / 0x00889950 STANDIN_LEAF / RELOC_NAME warnings -> new 5/5 PASS with no warning (graded with
  the relabels applied to the sandbox catalog copies: ps1 Module + auto-re-candidates name; the first run without them is evidence/run1).
- objcmp: every leaf RAW_EQUAL with relocation offsets equal (17/17, 63/63, 73/73, 69/69, 302/302); `.drectve` equal on all 5
  (SUMMARY.txt). Every Leaf names a symbol its new object defines (exact match).
- name_gate: HEAD FAIL (3 / 3 / 4 / 3 / 5) -> new PASS for 0x0070D920, 0x00889950, 0x009CFB70; new FAIL (1) for 0x00726660 and 0x00713010
  (LOCAL_CLASS of the header-less functor / CActionTalkBase, which HEAD had too: DEBT C12-D2). No worse anywhere.
- purity: genuine on both sides, no __asm / naked / _emit / volatile (purity.tsv).
- pk_all --leaf on each new object: neq 0 (HEAD neq 0). Gained copies: 0x009CFB70 begin / end of vector<pair<ulong, ulong> > (NOADDR, leafref n,
  reach n), ??_I (EQ 0x00401400), CVectorMap<ulong, ulong>::Update (tracker address 0x009B8AD0, read EQ with --addrs:
  pk/pk_n_009cfb70_addrs.txt); 0x00713010 C3DVector ctors / _fabsf / _sqrtf (NOADDR, n / n; no table or tracker address).
  New self names a census object also emits: 0x00725B70's HEAD object carries the `_For_each<..PlayerImpulse..>` pick-any copy, which reads
  EQ at 0x00726660 (a,b,o; pk/pk_census_00725b70_addrs.txt).
- Definer link (expected counts written first, link_C12_expected.txt; COMDAT selections comdat_selections.txt): C12 HEAD 0 / new 0;
  C12plant HEAD 1 (?PostInitEntries planted) / new 1 (?Init planted; the planted _For_each copy is Any); C12def with the HEAD census objects
  0x00725B70, 0x009B8AD0, 0x009CFBC0: HEAD 1 / new 1, the same pre-existing ?PostInitEntries pair (DEBT C12-D4). All as stated.
- Callee pairs: differential (callee/*_diff.txt) and absolute against the dry-run records (callee_abs.txt: 6 SELF, 3 TABLE, 0 NOT_BOUND).
- Layout (laymove r3, layout/): 16 lines, all numeric, all SAME_OFFSET (CBankFile RetailMode / ReadOnly / SymbolCRCIndices and its Compare /
  Dirty, the CVectorMap sizeof 16; CBlendedEnvironmentTheme sizeof 500; the functor's member and sizeof 4; CActionTalkBase's five members and
  C3DVector Z / sizeof 12). 0x0070D920's HEAD models no record.
- Old-spelling census (oldspelling_census.tsv): every dropped token grepped over all landed sources with its source-level spelling; each is
  emitted by its batch row only, so 5 deletes and no rewitness.
- Table: TABLE_CHANGES 5 delete + 1 add (the PlayerImpulse operator() pair, untabled before: rederive.tsv); every other new pair is already
  tabled under another witness (NF517). apply_table --dry on the sandbox copy (equal to the repo table): misses 0, multi-target 21 -> 21.
  HAND_TABLE_CHANGES header only.
- T3 (T3_SCAN_full.txt, every column, with and without 0x, rows and relocation targets): 5 lines (237, 253, 264, 290, 548); 4 close and
  264 stays (partial, note update) (T3_PULL.tsv). Line 290 names 0x0070D920 in column 2 and line 237 names 0x00713010 in column 3: the lander
  holds those two rows until those lines are pulled.
- land_check by import (land_check_shape.txt): screen OK, results OK (5), holds stops on the missing wfr3-C12 claim line (the coordinator's).
- Hash-keyed lists: no HEAD row_sha1 hit; no landed row includes a batch source (hash_lists.txt). orig/ equals the repo for all 5 rows and no
  header / oracle / catalog file changed after the gate run (orig_cmp.txt). HEAD descriptive_names.tsv names none of the rows or targets, so
  DESCRIPTIVE.tsv is header only.
- Tests: none edited; the HEAD tests are self-contained mocks (DEBT C12-D1, R-WFB1-TEST).

## Not ported (VERDICTS.tsv)
- header_lane: u6 (CTCChest.h UpdateAnimation, F3), u22 / u23 (fable_string.h Erase / Append / out-of-line MakeOwnCopyOfData, F1 / F2;
  RULINGS_NEEDED C12-R2: both row-local rename drafts probed RELOCATION_MATCH and are kept in drafts/), u26 (CEnvironment.h OldWindSpeed, F4).
- held (19): binder selves that are stand-ins / made-up or need their own respell first (u1, u3, u8, u9, u10, u13, u19, u20, u24, u27) and
  research-sized whole-row migrations of row-local models of header classes (u2, u7, u14, u15, u16, u17, u18, u21, u25).

## Process notes
- **Operations slip (once):** `setup489.sh` (the sandbox: rsroot with COPIED catalog + oracles) ran at the start while
  LANDING_IN_PROGRESS existed (I checked the marker in the same command but did not gate the setup on it). Nothing was compiled from it;
  once the marker cleared the oracles and the catalog were re-copied and diffed equal to the repo before any probe. After the later
  wfm4 audio landing (catalog / oracles / libpk header only) they were re-copied and diffed equal again before the gate chain.
- Every lock, orig/ copy, probe, census compile, gate chain and tracker run was gated on LANDING_IN_PROGRESS; one census compile
  (0x00725B70) was refused by its gate during a landing and re-run after; its re-run graded the recheck HEAD payload (the HEAD source).
- At most two compile jobs at a time. One tracker dry run (base + new), dumps compacted and cleaned by trkrun.sh.
- No git, no rm / sleep / kill, no writes outside this folder. Tools are C10's (tools/), paths changed to C12.
- Cross-pool overlap: none of the 5 rows or 8 moved targets is in another C-pool's rows.

## Final checks (2026-12-02)
- head/payload.json re-made by a fresh recheck.py on a repo-equal sandbox catalog (the earlier copy carried the sandbox relabel names for
  0x0070D920 / 0x00726660 / 0x00889950 in module / name / leaf; nothing else differed; grades unaffected; evidence/orig_cmp.txt).
- 0x00889950 emitter census, untruncated (evidence/emitter_census_00889950.txt): 124 landed sources touch the element or its headers; only
  0x00889F00 references 0x00889950. Its HEAD object emits the const-first (PB) __copy, not the batch's PA self, so no gained copy. Its
  pre-existing RELOC_CONFLICT goes to FOLLOWUPS C12-F7 (the shared model's PASS30 opt-in already names 0x00889950 the mutable instance).
- HOLDS / HEADER_QUEUE screen: none of the 5 rows or 8 moved targets is in naming/HEADER_QUEUE.tsv or any HOLDS.tsv
  (2026-11-29_research, 2026-12-01_wfr3_handback DEFG and THINGMGR, 2026-12-01_wfr1_handback wfh4 THINGMGR).
- Screen and results stages re-run on the final batch dir (OK / OK 5), and screen on drafts/, tools/ and the top-level files (clean);
  orig_cmp re-run (5/5 orig = repo). work/ and the scratch evidence_prev / empty dirs cleared with clean.py.
- .pyc: the only .pyc in the repo newer than the pool file is coordinator/__pycache__/witness501s (02:52Z, before this folder's tools
  existed; no C12 tool imports it). None from C12.
- Locks: all five released 04:4xZ (LOCKS.txt); no W3C12 owner file remains under nflocks.
