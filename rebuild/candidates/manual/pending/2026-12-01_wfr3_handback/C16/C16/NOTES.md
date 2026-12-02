# C16 (wfr3 closure pool, porter W3C16): notes

## For the coordinator
1. Conditional row: 0x00845270 (u27) waits on RULINGS_NEEDED C16-R1 (NF297 entry 60 / T3 nf297 line 383 skipped this port because PCreature
   is reached through the row-local CBaseIntelligentPointer stand-in; the row keeps that view and only respells the callee declaration). If
   C16-R1 is denied, drop it as RULINGS_NEEDED says; the other five rows stand alone (their moves, table lines and gates do not depend on it).
2. T3_PULL.tsv: close lines 2404 (nf324, names row 0x00BAF9E0 in column 2), 470 (nf300, names row 0x009B08C0 in column 3), 383 (nf297,
   conditional, names row 0x00845270 in column 3), 318, 630, 631; every other T3 line that names a row or relocation target is `keep`.
3. No header edit, no overlay, no test edit: the lander's pre stage grades HEAD as is.

## Result
- 31 units probed (VERDICTS.tsv, one reason each): **6 ported** (u12, u20, u27, u29, u30, u31), 12 header_lane (u2, u4, u5, u7, u9, u14,
  u15, u17, u19, u24, u25, u28), 13 held (u1, u3, u6, u8, u10, u11, u13, u16, u18, u21, u22, u23, u26), 0 not_naming.
- One land_scripted run dir, `batches/C16/`, 6 rows, one unit each (UNITS.tsv): 0x006FCE00 (u31), 0x00845270 (u27, conditional),
  0x009B08C0 (u29), 0x009C42F0 (u30), 0x00BAF9E0 (u12), 0x00BE1E70 (u20). RESULTS.tsv: 6 ACCEPT.
- Tracker dry run (one run, base then new in one session, both REPO_STABLE with the same stamp; spec with the batch's own TABLE / HAND files
  via apply_tables, no relabel; `evidence/trkdiff_C16.txt`): exactly the 8 moves of EXPECTED_MOVES.tsv (written first,
  `evidence/expected_written_before_run.txt`), 0 new splits, nothing else changed:
  - split_fixable -> agree_pdb: 0x006FCE00 (self), 0x006FCC80 (u31), 0x0084AEE0 (u27), 0x00B849F0 (u20), 0x009C4120 (u30), 0x00994780 (u29),
    0x00BADE40 (u12).
  - rtti_identified -> agree_pdb: 0x00BAF9E0 (self: the slot-7 override, Ego_r / FableWin).
  - Counts at that base (HEAD after the C14 and wfm4-STAM landings): agree_pdb 32,977 -> 32,985; split_fixable 3,569 -> 3,562;
    rtti_identified 1,937 -> 1,936.

## Route per row
- 0x006FCE00 (u31): the descriptive std::for_each<CEvent*, CCollectEventNames> -> STLport for_each (stlport/fable_algorithm.h
  FABLE_RETAIL_STLP_FOR_EACH_BODY, explicitly instantiated, the landed 0x008ED510 form) over const NAnimationEvents::CEvent*
  (engine/NAnimationEvents_CEvent.h) and the row-local NAnimationEvents::CFillEvents functor (no engine header; row-local in the landed target
  row 0x006FCC80 too). Self = FableWin ??$for_each@PBVCEvent@NAnimationEvents@@VCFillEvents@2@@std@@..., the spelling the landed caller
  0x006F9B50 binds; callee ??RCFillEvents@NAnimationEvents@@QAEXABVCEvent@1@@Z. Catalog label already `std::for_each` (no relabel).
- 0x00845270 (u27): the row-local NEntityEvents::CEventShownItem ctor declaration (no engine header declares the class) respelled to
  ??0CEventShownItem@NEntityEvents@@QAE@AAVCThing@@0@Z (Ego_r / FableWin); the call dereferences the same two CThing pointers.
- 0x009B08C0 (u29): the row-local non-virtual CFileDataInputStream -> engine/CFileDataInputStream.h (FABLE_RETAIL_CFILEDATAINPUTSTREAM) on the
  retail FABLE_RETAIL_CDATAINPUTSTREAM base; that base pulls engine/CBaseClassNonCopyable.h, so the row-local CBaseClassNonCopyable is replaced
  by the header (second probe; the first was a redefinition SRC_FAIL). The local stream's dtor call is ??1CFileDataInputStream@@UAE@XZ. This
  answers T3 nf300 line 470 (a bare `virtual` on the local model graded DIFFER 506v506; the full retail model matches).
- 0x009C42F0 (u30): the row-local CFileInstaller (with ProcessReadCompletionData(void*)) and CCriticalSectionLock_Retail -> engine/CFileInstaller.h
  (CriticalSection +0x04, `CActiveRead* volatile PCompletedRead` +0x74: the header's retail-volatile member keeps the re-read) and
  engine/CCriticalSectionLock.h (FABLE_RETAIL_CCRITICALSECTIONLOCK). Callees now the PDB ?PostFileReadCompletion@CFileInstaller@@IAEXPAVCActiveRead@1@@Z
  and the tabled ??0CCriticalSectionLock@@QAE@AAU_RTL_CRITICAL_SECTION@@_N@Z / ??1CCriticalSectionLock@@QAE@XZ.
- 0x00BAF9E0 (u12): the made-up free __fastcall CEnginePrimitiveManagerSprites_RenderPrimitive over the extern "C" __stdcall _SpriteHelper@4 ->
  the virtual override ?RenderPrimitive@CEnginePrimitiveManagerSprites@@UAE?AW4ERendered@@AAVCEngineInternalPrimitiveBase@@W4EEngineRenderLayer@@AAVCEngineSubPrimitiveChain@@@Z
  on engine/CEnginePrimitiveManagerSprites.h (_CLASS + _RENDERSPRITE; the landed FlareSprites twin 0x00BCDF10's form); retail vftable 0x012A55B4
  slot 7 = 0x00BAF9E0 (read from the retail image). Enable +0x08 from engine/CEnginePrimitiveManager.h; calls the protected RenderSprite.
- 0x00BE1E70 (u20): the row-local CEngineSubPrimitiveRenderer (RenderType(long, bool)) -> engine/CEngineSubPrimitiveRenderer.h (_ADD +
  _RENDERTYPE_PASS23), argument SUBPRIM_TYPE_2D_VIEWPORT (engine/CEngineRenderEnums.h). Its `// Leaf:` line is now the full self (HEAD's was
  the bare `Render`).

## Gates (batches/C16/evidence)
- vland --recheck-landed HEAD and new: 6/6 RELOCATION_MATCH / PASS both (vland/). Strict (r449d): HEAD 006FCE00 PASS, the rest HEADER_POLICY ->
  new 006FCE00 / 009C42F0 / 00BAF9E0 PASS, the rest HEADER_POLICY (not worse; three improve).
- objcmp: leaf RAW_EQUAL 54/54, 212/212, 506/506, 60/60, 30/30, 674/674, relocation offsets equal, `.drectve` equal on all six (SUMMARY.txt).
  Each Leaf is a symbol its new object defines (exact match).
- Symbols (syms/*_diff.txt): only the respelled undefined callees change, plus the self of 0x006FCE00 / 0x00BAF9E0 and three renumbered $L
  labels in 0x00845270's object; vt/dtor definitions equal (0x009B08C0: 2 / 2, the rest 0 / 0). The full gates were run on every row (no
  R521-1 reduced-gate claim).
- name_gate HEAD -> new: 006FCE00 FAIL (4) -> FAIL (1) (LOCAL_CLASS CFillEvents, DEBT C16-D2); 00845270 FAIL (8) -> FAIL (7); 009B08C0 FAIL (12)
  -> FAIL (9); 009C42F0 FAIL (9) -> PASS; 00BAF9E0 FAIL (5) -> PASS; 00BE1E70 FAIL (15) -> FAIL (13). No worse anywhere.
- purity: genuine on both sides for all six; no __asm / naked / _emit in any row; `volatile` only in engine/CFileInstaller.h's retail member
  (purity.tsv). clang precheck clean for orig and rows (clang_precheck.txt).
- pk_all --leaf on each new object (pk/): neq 0 new and HEAD for every row; no copy gained on any of the six rows (the pick-any sets are equal
  HEAD v new: 009B08C0's CDiskFileWin32 copies EQ / NOADDR as at HEAD, 00BE1E70's render-state helpers NOADDR as at HEAD).
- Layout (laymove r3, layout/): 7 / 7 lines numeric and SAME_OFFSET (CFillEvents Events / EventSymbolMap, CEvent Time, CFileInstaller
  CriticalSection +4 / PCompletedRead +0x74, CFileDataInputStream File +0x18, CEnginePrimitiveManagerSprites Enable +8).
- Definer link (expected counts written first, link_C16_expected.txt): C16 HEAD 0 / new 0; plant HEAD 1 / new 1 (the planted copies, as
  stated); C16def with the HEAD objects of 006FCC80, 006F9B50, 0084AEE0, 00B849F0, 009C4120, 00A62920, 00A629A0, 00994780, 00BADE40: HEAD 0 /
  new 0. Every respelled callee resolves on the new side except ??0CCriticalSectionLock@@QAE@AAU_RTL_CRITICAL_SECTION@@_N@Z: the landed
  0x00A62920 row defines its own stand-in self ??0CCriticalSectionLock@@QAE@PAUSCriticalSection@@_N@Z (the AAU spelling is already tabled under
  0x009C5110 / 0x009D5F10; not this unit's). 006F9B50's ??$for_each reference is unresolved at HEAD and resolved by the new 0x006FCE00 copy.
- Callee pairs: differential (callee/*_diff.txt: exactly the respells; 0x00BE1E70's HEAD read redone with the full self as leaf, the bare
  `Render` picks no section) and absolute against the dry-run records (callee_abs.txt: 36 SELF, 13 TABLE, 2 literals, 0 NOT_BOUND).
- Table: TABLE_CHANGES 6 delete + 3 add (rederive.tsv: every line the rows witness re-derived; the AAV ctor, ??RCFillEvents and RenderSprite
  pairs were untabled; RenderType W4, PostFileReadCompletion, the UAE dtor and the lock pairs are tabled under other witnesses, NF517, no add).
  HAND_TABLE_CHANGES empty. apply_table --dry on the sandbox copy (cmp-equal to the repo table): misses 0, multi-target 21 -> 21.
- Old-spelling census (oldspelling_census.tsv): each of the six deleted spellings is emitted by no landed object other than its batch row
  (the remaining repo hits are the rows' own HEAD sources and HEAD mock tests; the 0x00B849F0 test's RenderType(int, bool) is a different,
  test-only spelling): 6 deletes, no rewitness.
- T3 (T3_SCAN_full.txt: every column, with and without 0x, rows and relocation targets): 6 close (one conditional), 12 keep (T3_PULL.tsv).
- land_check by import (land_check_shape.txt): screen OK, results OK (6), holds stops only on the missing wfr3-C16 claim line (the
  coordinator's). All locks released (LOCKS.txt).
- Hash-keyed lists: no HEAD row_sha1 hit in rebuild/oracles/*.tsv or naming/*.tsv; no landed row includes a batch source (hash_lists.txt);
  datum_witnesses.tsv names none of the six rows. Hold lists: HOLDS.tsv, HEADER_QUEUE.tsv, COORDINATION_CLAIMS.tsv (open) and
  descriptive_names.tsv name none of the rows or their moved targets (0x00A62920 appears in HEADER_QUEUE F562-3 as an IsLocked opt-in,
  unrelated). orig/ equals the repo for all six at the end; rows/ equals drafts/. DESCRIPTIVE.tsv is header only (every spelling is in a PDB set:
  the for_each and ??RCFillEvents are FableWin only, one PDB set).

## Not handed although a probe matched
- u9: 0x00BACF70 and 0x00BAD040 each probed RELOCATION_MATCH (held/u9/), and 0x00BACF70's gained ??_GCEnginePrimitiveManagerSprites@@UAEPAXI@Z
  reads EQ at 0x00BB18B0 (retail vftable slot 0). But 0x00BACF70's emitted ??_7CEnginePrimitiveManagerSprites@@6B@ puts the base
  ?RenderSubPrimitive@CEnginePrimitiveManager@@ in slot 5 where retail has 0x00BAD2E0 (CEnginePrimitiveManagerSprites::RenderSubPrimitive):
  a wrong slot pair until the header declares the override (FOLLOWUPS C16-F5). 0x00BAD040 alone only narrows 0x00BACDB0. Locks released unedited.
- u23: 0x00E02E50 probed RELOCATION_MATCH on engine/CEntityScriptBase.h (held/u23/), 0x00EED6B0 did not (DIFFER 285v283, EH frame from the
  header's destructible CScriptThing member); alone 0x00E02E50 only narrows 0x00F35B10 (FOLLOWUPS C16-F9). Locks released unedited.

## Process notes
- Every probe, lock, orig/ copy, compile, link and tracker run checked LANDING_IN_PROGRESS first; two landings (wfr3-C14, wfm4-STAM) ran during
  the pool; work waited (reading only) and the sandbox oracles were re-copied and cmp-checked against the repo afterwards.
- Disk fell to 8.6 MB during the wfm4-STAM landing; nothing was written then. The tracker sandbox copy (tools/trk_sandbox_c16.py,
  tools/PATCHES/README_C16.txt) symlinks the read-only catalog oracle for a units-only spec instead of copying 22 MB.
- At most two compile jobs at once (in practice one). One tracker dump at a time (compacted, then cleaned). No git, no rm / sleep / kill, no
  writes outside this folder. Tools are C14's (tools/), paths changed to C16; link.sh and chainC.sh rewritten for C16's rows.
