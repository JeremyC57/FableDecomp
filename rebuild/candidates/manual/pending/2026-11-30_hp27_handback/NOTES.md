# HP27 notes (2026-11-30)

Folder: /tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w22/agentHP27 (A below). Lock owner HP27.
HEAD sides: everything below was recomputed after the coordinator's message (HEAD 41b73bb142, HP26 landed). 0x0043B570's source and the two
drawer headers are byte-equal to what I started from (cmp).

## Item 1: CDrawDamage / CDrawHighlightingTargetingCursor in 0x0043B570 (RHP25-2 debt) -- see "Item 1 result" below
- **0x0043FCF0 reconciliation:** it is landed (rebuild/src/compiled/00/43/stdListbase_Listbase_0043fcf0.cpp). Leaf
  `??1?$_List_base@VSDamageValue@CDrawDamage@NPlayerGui@@V?$allocator@VSDamageValue@CDrawDamage@NPlayerGui@@@std@@@std@@QAE@XZ` (an explicit
  instantiation of the shared STLport body through engine/NPlayerGui_CDrawDamage.h; its HEAD object defines exactly that symbol, llvm-nm),
  and the table already binds that spelling at 0x0043FCF0 (witness 0x00443840). HP26's probe declaration
  `std::_List_base<NPlayerGui::CDrawDamage::SDamageValue, allocator<...> >` mangles to the same name, so **there is nothing to respell**: the
  spelling HP26 left "unresolved" is only the catalog view HP26 read (it took 0x0043FCF0 for not landed). The new UND in 0x0043B570's
  object is resolved by the landed 0x0043FCF0 object (definer link below).
- **0x00A01C10:** landed (rebuild/src/compiled/00/a0/CBaseIntelligentPointer_CBaseIntelligentPointer_00a01c10.cpp), Leaf
  `??1CBaseIntelligentPointer@@UAE@XZ`, which its HEAD object defines (strong) and the table binds at 0x00A01C10 (witnesses 0x00692F30,
  0x008FD2CA, ...). The tracker reads it split_fixable T1 (13 spellings, pdb spelling = self): a naming-lane split of OTHER rows' stand-in
  spellings (`??1CMember_00a01c10@@`, `??1MazePointerBase@@` ...), not this unit's. The HTC half references exactly the self.
- **RHP26-3, the plain form first:** v1 (rows/i1/v1_0043b570.cpp: the shared headers + ctor opt-ins, no list-base declaration): VC7.1
  emits its own pick-any `~_List_base<SDamageValue>` (25 B, NEQ v 0x0043FCF0's 62 B: CLEAR_OUTOFLINE makes clear() a call) and
  DeleteData<CDrawDamage> reads NEQ 23 v 76 (HTC's reads EQ 76). So the plain STLport instantiation does not reproduce retail; the
  declaration-only form is needed (v3 = the unit). evidence/i1/pk_v1.tsv, pk_v3.tsv (pre-move probes).
- **NF518 guard:** FableWin spells the element `VSDamageValue@CDrawDamage@NPlayerGui@@` (its Dinkumware `??1?$list@...` / `_List_val`
  entries; no `_List_base` type there, STLport is descriptive-by-library as 0x0043FCF0's row says). Retail call-site census of 0x0043FCF0
  (tools/callsites.py, evidence/i1/callsites_0043fcf0.txt): 4 sites, all SDamageValue: `jmp` at 0x004406C0 (the uncatalogued 5-byte
  `~list<SDamageValue>` thunk after 0x004406A0's 25 B), `call` in ~CDrawDamage 0x00441C70 (uncatalogued, after ~CDrawPerceivers
  0x00441C20 + 75), in ??_GCDrawDamage 0x00442D50 and in DeleteData 0x00443840. No other element type binds 0x0043FCF0: guard passes.
- **Headers (HEADERS/, HEADERS.diff; add-only opt-ins + one assert pin, pin_asserts 0 further moves):**
  - engine/NPlayerGui_CDrawDamage.h `FABLE_RETAIL_NPLAYERGUI_CDRAWDAMAGE_HP27_DECLS`: the ctor declaration (0x0064D3DA); and
    `FABLE_RETAIL_NPLAYERGUI_CDRAWDAMAGE_HP27_LIST_BASE_DTOR_DECL`: `namespace std { template<> _List_base<NPlayerGui::CDrawDamage::SDamageValue,
    allocator<...> >::~_List_base(); }` (declaration only, RHP26-3 / RHP23-2). The unpinned size assert became `FABLE_STATIC_ASSERT_AT(33, ...)`
    (its HEAD line; the only `-` line of the diff).
  - engine/NPlayerGui_CDrawHighlightingTargetingCursor.h `FABLE_RETAIL_NPLAYERGUI_CDRAWHIGHLIGHTINGTARGETINGCURSOR_HP27_DECLS`: the ctor
    declaration (0x006542A4), in the default (#else) class. Its assert was already `_AT(40)`.
  - Both ctor names are in Ego_r.pdb and FableWin.pdb character for character; the table binds both at their addresses (witness 0x0043B570).
  - RHP24-2 grep: no other header defines either class; HP26's probe opt-ins (`_HP26_DECLS`) never landed, so these are new opt-ins (RHP15-6).
- **Item 1 result -- DONE: unit UNITS/hp27_drawers_unit (one row, 0x0043B570; UNITS.tsv `0043b570 0043b570 -`).** The row includes the two
  headers with the three opt-ins and drops its two one-line `_body` models (rows/0043b570.cpp; diff v HEAD = 2 comment blocks, 6 define /
  include lines, 2 lines removed). The unit is the definer of all three opt-ins (RHP20-2); no other Damage / HTC row is needed as a definer,
  so none was ported (see VERDICTS.tsv; the ctor rows 0x0064D3DA / 0x006542A4 stay split_fixable T3 with stand-in selves: a follow-on).
  - **Leaf raw-equal** HEAD v new (3,661 B; evidence/i1/objcmp_unit.txt). Self unchanged (rec dump agree_pdb). Strong DEFs unchanged; the
    object gains two pick-any copies (`??1?$CIntelligentPointer@VCThing@@@@UAE@XZ` 5 B, `??1?$list<SDamageValue>` 5 B, both NOADDR) and two
    UNDs (`??1?$_List_base<SDamageValue>` = 0x0043FCF0's self, `??1CBaseIntelligentPointer@@UAE@XZ` = 0x00A01C10's self); the
    `?GUI_FONT_NAME@?A0x..` hash differs only by build path.
  - **pk_all `--leaf`** (the `# leaf` line names the self; with `--addrs` for the ??_G / ~CDrawDamage copies that no table line names):
    HEAD 107 EQ / 6 NEQ -> new 109 EQ / 4 NEQ. Changed: DeleteData 0x00443840 / 0x00443930 **NEQ 63 -> EQ 76**, ??_GCDrawDamage 0x00442D50 /
    ??_GCDrawHighlightingTargetingCursor 0x00442E60 NEQ 71 -> EQ 78, ~CDrawDamage 0x00441C70 NEQ 51 -> EQ 58. **0 EQ -> NEQ**, 0 reach flips
    (evidence/i1/pkdiff_unit.txt). The 4 NEQ left are the stat-bar copies (item 2). Reset 0x004446E0 / 0x004448A0 stay EQ 103.
  - **pk rerun on HEAD 9d0d15f8bb** (NF520 landed; its table now binds 0x00445370 / 0x00445470 for QuestInfo), same two objects
    (evidence/i1/pk_{h1,n1}_o_9d0d.tsv, pkdiff_unit_9d0d.txt): HEAD 107 EQ / 9 NEQ (with `--addrs`) -> new 112 EQ / 4 NEQ; the same 5
    NEQ -> EQ, 0 EQ -> NEQ; QuestInfo's DeleteData 0x00445370 / Reset 0x00445470 read EQ in both. NF520 changed no row of this unit.
  - **Strict vland** (root_head / root_new, per-entry include mirrors, RHP26-4): HEAD HEADER_POLICY (18 SHARED_HEADER_AVAILABLE) -> new
    HEADER_POLICY (16: Damage and HTC gone): not worse. Non-strict new: RELOCATION_MATCH PASS (work/g_i1/new_ns).
  - **equiv_check** (closure hclosure on HEAD: 5 rows 0x00439070 0x0043FCF0 0x00442D50 0x0064BFBA 0x0064ED4F; 0x0043B570's HEAD text includes
    neither header): real HEAD v new **0 differing**; token tree (a token in each of the two headers): **5 of 5 flag** (6 lines; 0x00439070's
    test too). evidence/i1/equiv_real.tsv / equiv_tok.tsv.
  - **pin_asserts:** 0 asserts moved (the Damage assert is pinned at its HEAD line 33; HTC's was `_AT(40)` already).
  - **`??_7` definer** (adopted witness501s grade_src, HEAD source v unit source): the object's four vftables (CTBaseSingletonNoDefaultAlloc
    <CPlayerGui>, CDrawNPCName (2 slots), CEnginePrimitiveHandle, CPlayerGui) are identical HEAD v new; built leaf sha1 equal; leaf pairs equal
    but for the ?A0x hash. derive on HEAD's table (06:50 copy after the HP26 landing, work/rb_head41.tsv) with the head41 rec dump: 0 leaf adds,
    0 slot adds, both sides. control: 82 / 82 reproduced (80 leaf + 2 slot, the two coordinator slot lines) HEAD and new; **planted** (the two
    slot targets swapped, evidence/i1/PLANTS.tsv): exactly those 2 NOT_REPRODUCED.
  - **Definer link** (RHP8-6; tools/job_i1b.sh; set = HEAD objects of 0x0043FCF0, 0x00A01C10 (the UND definers), 0x00442D50, 0x00442E60,
    0x00443840, 0x00443930 (Leaf rows of symbols the object emits / changes) + 0x0043B570 HEAD v new). Stated before the run: added 0
    duplicates, 0 new unresolved; the control (+ a second copy of the new 0x0043B570 object) adds exactly 2 (`??0CPlayerGui@..`,
    `?PeekGuiDef@CPlayerGui@@SIABVCPlayerGuiDef@@XZ`, its only strong externals). Result: duplicates 0 -> 0, added 0; unresolved 8 -> 8 (only
    the ?A0x hash of GUI_FONT_NAME differs); control added exactly those 2.
  - **Table:** TABLE_CHANGES.tsv is empty (header only): the leaf is raw-equal, every line the row witnesses re-derives (82 / 82).
    apply_table --dry (FABLE_ROOT = the tracker sandbox): `{} misses 0`, multi-target 21 -> 21.
  - **Hash-keyed lists:** no datum_witnesses / einit_anchors / einit_thunks line names 0x0043B570 (grep -i).
  - **Census:** the new UND spellings are each a landed self (0x0043FCF0 Leaf; 0x00A01C10 Leaf) and table-bound at those addresses; no row
    defines another body under either name. No old spelling is retired (the one-line models bound only the PDB ctor names, unchanged).
  - **Tracker** (trk_sandbox25: HEAD baseline head41 v the unit spec, REPO_STABLE both): **0 changes** (expected 0: self and table unchanged);
    agree_pdb 31,988 = 31,988. evidence/i1/trkdiff_i1.tsv (and head41's SUMMARY.md in evidence/i1/trk_head41_status/). These ran on
    41b73bb142; their sandboxes (and the head41 rec dump the item 1 derive / control used) were cleaned for disk. On 9d0d15f8bb the unit's
    orig/ row, test and both headers are byte-equal to the repo (cmp), so the objects, strict, link and equiv results carry over; self and
    table are unchanged, so a tracker rerun is expected to give 0 changes again (not rerun).
  - **T3:** only nf432 (line 3553 at read) names 0x0043B570, in its reason column (CDrawNPCName slots; answered by HP25's VSLOTS); outside
    columns 2 / 3, so the lander does not hold it (as at the HP25 landing). Not closed by this unit. T3_CLOSED.tsv is empty.
  - **r449d (shared_header_redefinitions):** the unit removes 0x0043B570's CDrawDamage / CDrawHighlightingTargetingCursor lines (18 -> 16).
    No landed row flips: the headers already existed. Rows still flagged: Damage 0x0043A080 0x006472B2 0x0064D3DA 0x00644CE2 0x0065544C;
    HTC 0x00442E60 0x00646709 0x006542A4 (DEBT.tsv). 0x00443840 / 0x00443930 define the classes as `class __declspec(novtable) X` and the
    r449d regex does not read them (a blind spot, not a flip).
  - **Gained pick-any names v the rec dump** (self_leaf and names of every address): 0 hits for `??1?$CIntelligentPointer@VCThing@@@@UAE@XZ`
    and `??1?$list<SDamageValue>` (0x008EFD50 names the first in a comment only), so no further row joins the link set.
  - Lock held: 0x0043B570 (LOCKS.txt), for the coordinator's landing.

## Item 2: the four stat-bar DeleteData copies in 0x0043B570 -- HOLD (per-copy difference + prerequisites; no port)
- **Per-copy difference** (retail disassembly read in the terminal only; HEAD and unit objects equal for these four, pk NEQ in both):
  the 0x0043B570 copies are 8 B (`if (p) operator delete(p)`: the `_body` models have no members and no destructor). Retail:
  - 0x00444D90 DeleteData<CStatBar> 52 B and 0x00444DD0 DeleteData<CCrimeStatBar> 52 B: the CStatBar implicit destructor inline:
    `lea esi,[edi+64h] ; call 0x004407B0` (ChangeTexts' list clear, out of line), free the node (`mov esi,[esi] ; test ; push ; call free`),
    then `call 0x00442280` (??1CStatBase@NPlayerGui@@QAE@XZ, out of line), then operator delete. No vptr store (implicit dtor).
  - 0x00444E10 DeleteData<CMultiStatBar> 60 B and 0x00444E50 DeleteData<CAutoPickupBar> 60 B: first `lea ecx,[esi+68h] ; call 0x0043FD40`
    / `call 0x0043FD80` (the derived class's own list member, its list base destructor out of line), then the same CStatBar part and
    ~CStatBase, then operator delete.
- **Layouts: recoverable for all four.** CStatBar / CCrimeStatBar / CMultiStatBar have shared headers (engine/NPlayerGui_CStatBar.h,
  _CCrimeStatBar.h, _CMultiStatBar.h (`_PASS23` body)); CAutoPickupBar has none, but Ego_r gives it (148 B there = CStatBar 120 + Pickups
  list +120 (12 B Dinkumware), CurrentDefIndex, CurrentCount, CurrentTimeLeft, WaitingTimeLeft; retail with the 0x68 CStatBar and 4-B STLport
  list: Pickups +0x68, CurrentDefIndex +0x6c, CurrentCount +0x70, CurrentTimeLeft +0x74, WaitingTimeLeft +0x78 = 0x7c, the `new` size here);
  CAutoPickup = DefIndex, Count, TimeRemaining (12 B).
- **Header shape needed:** the three headers declare `~CStatBar(); ~CCrimeStatBar(); ~CMultiStatBar();` (user-declared, out of line). Retail
  inlines all four destructors into DeleteData, so a port needs `_IMPLICIT_DTOR` opt-ins (as CDrawBase / AbilityButtons / GuildSeal have) and a
  new NPlayerGui_CAutoPickupBar.h, plus declaration-only list base destructors for CStatUpdate / CAutoPickup (RHP26-3 form).
- **Not compiled:** the EQ shape above is read from retail disassembly, not from a probe compile (none was run: item 3's census held the one
  compile slot). The brief's stop rule (no recoverable layout) did NOT fire; the hold is on the definer-link gate below.
- **Why it stops here (the gate it cannot pass):** the EQ copies call three out-of-line functions whose landed rows define stand-in selves,
  so the 0x0043B570 object would gain three non-CRT UND references that no landed row defines (definer link gate):
  - 0x004407B0: the table binds `?clear@?$_List_base@VCChangeText@CStatBar@NPlayerGui@@...@std@@IAEXXZ` there, but the row's self is
    `?CGuiControlTreePane_SortTreeRecursively@@YIXPAUCGuiControlTreePane@@@Z` (head41 rec dump: self_leaf that spelling, split_unknown T3, 6
    spellings; the row has no Leaf line);
    14 retail call sites (evidence/i2/callsites.txt), and other stand-in element spellings bind it (`CListEntry`, `CStringRecordList`):
    the NF518 guard (does one element type own it?) is open;
  - 0x0043FD40 / 0x0043FD80: both rows have Leaf `?Destroy@List@@QAEXXZ` (one stand-in name, two addresses; rec: both split_unknown T3,
    2 / 3 spellings; 0x00444E10 / 0x00444E50 split_unknown T3 too). Their retail callers are the
    stat-bar family only: 0x0043FD40 <- jmp 0x00440710 (uncatalogued ~list thunk), 0x004431F0, 0x00443C50, 0x00444E10; 0x0043FD80 <- jmp
    0x00440720, 0x00443220, 0x00443CA0, 0x00444E50. FableWin's ??1 / ??_G order (CStatBar, CCrimeStatBar, CMultiStatBar, CAutoPickupBar) matches
    the retail runs 0x00443190 / 0x004431C0 / 0x004431F0 / 0x00443220 (landed as ??1CRecordWithEntryList x2, ??1CRecordWithTwoLists,
    ??1CDerived_00443220) and 0x00443BD0 / 0x00443C10 / 0x00443C50 / 0x00443CA0 (CGuiControlTreePane_Destructor_2 / _3,
    ??_GCRecordWithTwoLists, ??_GCRecordWithTwoListsB): the whole stat-bar destructor family is landed on stand-ins.
- **What retail calls 0x00444E10 / 0x00444E50** (NAME_FIXES.tsv): `?DeleteData@?$CCountedPointer@VCMultiStatBar@NPlayerGui@@@@SIXPAX@Z`
  (FableWin only: one PDB; the second source is retail Reset<CMultiStatBar> 0x00445270 storing 0x00444E10 as the deleter) and
  `?DeleteData@?$CCountedPointer@VCAutoPickupBar@NPlayerGui@@@@SIXPAX@Z` (Ego_r + FableWin; Reset<CAutoPickupBar> 0x004452E0 stores
  0x00444E50). The catalog names `CGuiControlTreePane_Destructor_4/5` are wrong. Not respelled here (naming lane).
- Route: RULINGS_NEEDED.tsv R1 (family respell first, then the 0x0043B570 stat-bar port), HOLDS.tsv, DEBT.tsv.

## Item 3: fresh bulk vftable-slot derive (output only: compile-only, no locks, nothing applied)
- **Input (work/i3/all.txt, 21,592 rows, 108 batches of <= 200):** the 3,551 landed rows that witness a `??_7` table line (HP24's prefilter,
  batches 000-017, first) plus every other landed row whose own source text (comments stripped) contains `virtual` (21,045 rows with it in
  all; 18,041 not in the prefilter). Not seen by this text filter: thin / Option S rows that get their classes only by including another
  row's file (`../src/compiled/`), and rows whose vftables come only from header inlines (an inline ctor / dtor of a header class) with no
  `virtual` in the row text; the prefilter catches those of them that witness a `??_7` line.
- **Run (tools/vtc3.sh <NNN>, one batch per call, one job at a time, tools/next3.sh launches the next):** census_cc.py (HP24's: ccl.py
  with the row's catalog flags; FABLE_ROOT = work/root_head, whose include tree is work/inc_headm, the per-entry HEAD mirror (RHP26-4)),
  then the adopted reader `witness501s.py slots_obj i3` (RV_A = A/rv, W501_OWNER=HP27, W501_COMPILE_ONLY=1; no compile, no lock), then the
  batch's objects are cleaned (clean.py) so work/ stays small. Output per row: rv/work/i3/xr/<addr>.json (the `??_7` slots, unresolved).
- **Derive / classify (tools/job_i3fin.sh <tag>, no compile beside it):** a fresh HEAD tracker baseline (trk_sandbox25 -> rec.json), then
  `witness501s.py derive i3 <rec> --table <that sandbox's table copy>`, then tools/slot_classify.py (SLOT_SELF_SAME.tsv, SLOT_OTHER.tsv,
  SELF_TARGET.tsv, HP25_B235.tsv, summary.txt), apply_table --dry of SLOT_SELF_SAME on the sandbox table copy, and two sandbox tracker runs
  with 3-column (symbol, target, witness) copies as `table_add_file` (SELF_SAME: the 0-move check; SLOT_OTHER: the before / after figure).
- **Freshness (tools/stale3.py):** rows whose source / test is newer than their xr JSON are listed for a recompile batch; the include
  mirror's entry lists are diffed against the repo (headers added after the mirror was built are not in it).
- **Result: PARTIAL (the full compile did not fit).** Batches 000-011 done: **2,400 rows** = the first 2,400 of the 3,551 prefilter rows
  (address order 0x0040.. upward; batches 000-017 are the prefilter), 0 compile failures, 2,400 CENSUS_OBJ xr JSONs. **Still to compile:
  19,192 rows** (evidence/i3/TO_COMPILE.txt = batches 012-107: the prefilter's last 1,151, then the 18,041 `virtual`-text rows);
  evidence/i3/COMPILED.txt lists the 2,400 done; INPUT_ALL.txt the whole input. Resume: `tools/next3.sh` per call (it launches the lowest
  batch without a done file), then `tools/job_i3fin.sh <new tag>` (a sandbox name is never reused).
  - Freshness before fin (stale3.py, after HEAD 9d0d15f8bb / NF520): 0 of 2,400 rows have a source / test newer than their xr JSON; the
    include mirror has every repo entry; its two real copies equal the repo files. Batches 000-008 compiled on 41b73bb142 (HP26 landed), 009-011
    at or after the NF520 landing (9d0d15f8bb); NF520 changed no source among the 2,400 (stale3: 0).
  - **Known-answer check:** the five NF520 slot emitters (0x00455C8A, 0x00455E72, 0x00456D25, 0x004E3F21, 0x00717D40) are all among the
    2,400; each one's NF520 slot line reads same_witness (present) in PAIRS.tsv, and 0x0043B570's two coordinator `??_E` lines read
    same_witness too; only `missing` pairs reach SLOT_SELF_SAME / SLOT_OTHER, so none of them is re-added.
  - **derive** (evidence/i3/p12/derive, fresh baseline base_p12 on HEAD 9d0d15f8bb, so NF520's five slot lines read as present): 3,919
    vftables in all: 3,766 resolved (row_line 2,791, single_line 975), 153 unresolved (multi_line 47, no_line 106), 24,197 slots read, no_retail_slot 149,
    in the table already 2,042 (other_witness 2,018 + same_witness 24), self_target 168, missing 21,826 (+12 missing_anon) =
    **6,484 distinct folded (symbol, target) slot adds** (0 also a leaf add).
  - **SLOT_SELF_SAME.tsv (RHP26-1 bulk channel): 1,842 pairs** (self from the rec dump's self_leaf for all 1,842; 0 from the
    one-spelling fallback). `apply_table --dry` on the base_p12 table copy: `{'add': 1842} misses 0`, multi-target 21 -> 21, new [].
    **Sandbox tracker with the 1,842 added (3-column table_add_file; log `table_add lines 1842`): CHANGED 1,842, 0 NEW_SPLIT, 0 status
    moves** (every status count equal to base_p12; agree_pdb 31,996 = 31,996). Nothing applied.
  - **SLOT_OTHER.tsv: 4,642 pairs** (1,842 + 4,642 = 6,484 = derive's slot add lines): placeholder 2,458 (stand-in pattern 1,683,
    __purecall 521, local-model spelling where the self is proven 254), pdb_name 1,283 (slot symbol in a PDB set, self not 1,202; both
    PDB, different 81), base_name 602, alias 2, unclassified 297 (neither spelling in a PDB set 166, no self 118, stand-in self 13).
  - **Before / after for HANDOFF (sandbox only, SLOT_OTHER added):** agree_pdb **31,996 -> 30,477 (-1,519; 1,553 leave, 34 arrive)**;
    NEW_SPLIT 3,263, CHANGED 630; split_fixable 4,127 -> 6,387, split_pdb_multi 45 -> 639; total targets 64,210 -> 64,288.
    agree_pdb lost by the class at the target: placeholder 995, base_name 520, pdb_name 23, mixed 15. On 2,400 of 21,592 input rows only.
  - **Self-target pairs (SELF_TARGET.tsv, 168):** RHP26-2 skip (slot symbol == the row's own self, exact) 99; emit 69 = 58 whose slot
    symbol is the `??_E` alias of the row's `??_G` self (fold-equal; RULINGS_NEEDED R2) + **11 real contradictions** (all a placeholder
    `?v00@<stand-in class>@@UAEXXZ` in a row whose self is that class's `??_G`, e.g. 0x0052E2F0, 0x0079BDF0, 0x00ABECF0). HP25's own self-target
    pairs (SLOT_CANDIDATES lines with witness == target): 61 there (not 54; HP26's 54 is its own join), 58 of them inside my 2,400: skip 28 /
    emit-alias 23 / emit-contradiction 7. (Column hp25_54 marks any HP25 candidate pair, 66; superseded by this count.)
  - **Not in any output table:** the 69 RHP26-2 "emit" pairs (58 alias pending R2, 11 contradictions) are only in SELF_TARGET.tsv; they
    are neither in SLOT_OTHER.tsv nor in the before / after figure, so 4,642 and -1,519 exclude them.
  - **HP25's 235 unclassified (b) pairs (HP25_B235.tsv):** HP25's figure is 1,691 - 752 - 254 - 450, but 45 base_scope pairs are also in
    the 752, so the residual set is 280 pairs. Classified on today's rec dump: placeholder 145, unclassified 82, pdb_name 46, alias 2,
    self_same_now 5 (the target was respelled since HP25).
