# Unit wh3d_f568_1 = F568-1 (wfh3 header-port agent WH3D; HEAD 3cbf82b96b)

Started at HEAD 3cbf82b96b; re-checked after the wfn1 landing (2026-12-01 ~12:16 UTC): the six headers, orig/, head/payload.json and
the table lines are unchanged; the tracker dry run was re-run on the new tree (same moves); T3 nf308 moved to line 1063.

## STATUS: READY (one probe spent, passed; every gate below ran, land_check pre by hand)
- **land_check pre was NOT run as a command:** its stale stage runs `git ls-files` / `git show HEAD:` and this lane runs no git. Every
  stage was re-done by hand (evidence/pre/pre_manual.txt; details under Gates); the coordinator's own `pre` is still to run.
- **Probe (RWH2C-1, budget one, hard):** WH2C's P3 form plus ONE row line, `#define FABLE_RETAIL_STLP_RB_INCREMENT_SIZE_OWNER_PASS27`.
  That selects the repo's own 0x004292C0 size-owner block in stlport/fable_map.h: an explicit specialization of
  `_Rb_global<bool>::_M_increment` under optimize("s", on) / optimize("", on). The header tags it "Fidelity: scaffolding, not retail".
  The row has no optimize pragma of its own, so the block's "consuming TU's pragmas after this include" condition holds.
  Result: `?_M_increment@?$_Rb_global@_N@std@@SAPAU_Rb_tree_node_base@2@PAU32@@Z` reads **EQ at 0x004292C0 (44 v 44)**. It read
  NEQ 54 v 44 before. The four instances, GetSubDef<T> x4, lower_bound 0x00738D10 and ??9 0x0041C830 stay EQ. pk reads
  0 NEQ and `.drectve` is EQUAL. vland passes with this exact source. Log: evidence/probes/PROBES.md. No other source form was compiled.
- **RWH2C-1's question (definer link, run first after the probe):** the four instance rows' own definitions do **not** collide.
  Their instance symbols are COMDAT Any in each instance row's object and Any in this unit's object (measured with llvm-readobj:
  evidence/link/comdat_selection.txt). The link merges them silently: 0 LNK lines name an instance, and the .map holds each
  instance once. **The four instance rows do not join the unit.** Details are under Gates.
- **HOLDS lines this unit discharges (retire before `pre`):**
  - `rebuild/candidates/manual/pending/2026-11-29_research/HOLDS.tsv` line 286: `00734320	wfh2 held (RWH2C-1; was RWH1A-1)	the _BODY form
    clears the /alternatename lines but gains a pick-any _M_increment that reads NEQ at 0x004292C0 (54 v 44; NF559-1)	one probe: ...	RWH2C-1 / -2 / -3`.
  - The saved hand-backs' own HOLDS lines (`pending/2026-12-01_wfh1_handback/F568-1/HOLDS.tsv` `0x00734320 RWH1A-1`;
    `pending/2026-12-01_wfh2_handback/F568-1/HOLDS.tsv` `00734320 ... RWH2C-1, RWH2C-2, RWH2C-3`).
- **Claim:** the only open claim line naming 0x00734320 is the coordinator's wfh3 claim (status `claimed`). Set it to done before `pre`.

## Row
- **0x00734320 -> `?ResetBlockPercentageChance@CTCCombat@@QAEXXZ`** (Ego_r.pdb + FableWin.pdb, two PDB sets: evidence/names/pdb_sets.txt).
  It was the made-up free `?Dest_val_allocator@@YIXPAX@Z` (catalog `_global::Dtor_ResetBlockPercentageChance_CCoBase_00734320`), which
  called four extern "C" __fastcall stubs. Catalog relabel: relabel.tsv / CATALOG.tsv (`CTCCombat`, `ResetBlockPercentageChance`).
- The source is WH2C's P3 row (WH1A's port plus `FABLE_RETAIL_CTCCOMBAT_RESETBLOCKPERCENTAGECHANCE_BODY`) plus the probe define. The
  test is WH1A's self-contained model in tests/00734320_test.cpp with its classes given test-only names (name_gate; PASS string
  DESTVAL_OK unchanged). The four instance rows are not edited.

## Headers (HEADERS/, HEADERS_wh3d_f568_1.diff against the CURRENT repo headers; add-only: 0 removed, 101 added)
- These are WH2C's six hunks, re-applied onto HEAD 3cbf82b96b. All six repo headers were byte-identical to WH2C's base
  (evidence/header_base_sha1.txt), and the patched files equal WH2C's. RWH2C-2 allowed the six-header scope.
  - engine/CTCCombat.h: `FABLE_RETAIL_CTCCOMBAT_RESETBLOCKPERCENTAGECHANCE` (declarations) and `..._BODY` (member template body after the class).
  - stlport/fable_map.h: `FABLE_RETAIL_STLP_TREE_LOWER_BOUND_NOINLINE` (`__declspec(noinline)` on the default `_Rb_tree::lower_bound`).
  - engine/CCombatAbilityBlock{Unarmed,LightWeapon,HeavyWeapon,ProjectileWeapon}AttackDef.h: `..._STATGETTYPENAME`. The four
    `?StatGetTypeName@...@@SI?AVCCharString@@XZ` names are in **FableWin.pdb only (one PDB set)**, so they are used as proven with no
    descriptive line.
- pin_asserts: 0 to pin in all six (evidence/pin/pin_asserts.txt, run on a copy). Includer closures from hclosure.py (a text superset,
  in evidence/includers/): CTCCombat.h 80, fable_map.h **6,910** (6,909 at WH2C's base), each AttackDef header 4. Union 6,910.
- No new header, so the RHP37-3 census does not apply. 0 `??_7` in the HEAD and new objects (evidence/vftables.txt).

## Gates (evidence/)
- **vland** (repo vland.py --recheck-landed; overlay on the new side only; vland/): HEAD and new, non-strict and strict, all
  RELOCATION_MATCH PASS with 0 WARN. Graded symbol: HEAD `?Dest_val_allocator@@YIXPAX@Z`, new `?ResetBlockPercentageChance@CTCCombat@@QAEXXZ`.
- **Leaf:** raw-equal and masked-equal, 30 / 30, in both modes (obj/objcmp_{ns,st}.txt). The `// Leaf:` symbol is defined by the new
  object (COMDAT NoDuplicates).
- **.drectve:** EQUAL in both modes (drectve/): `/DEFAULTLIB:"LIBC" /DEFAULTLIB:"OLDNAMES"` on each side. RWH1A-1's four
  `/alternatename` lines are gone.
- **pk_all** (repo pk_all `--leaf=<self> --tsv --merge-anon --fold-eg --addrs=pk/addrs.tsv`, on the vland objects, ns and st):
  - **11 EQ, 0 NEQ, 62 NOADDR.** Every NOADDR line is leafref n / reach n.
  - Gained reach-y copies, all EQ at their addresses: the four instances 0x00739030 / 0x00739140 / 0x00739250 / 0x00739360
    (262 v 262, leafref y), GetSubDef<T> x4 0x007380D0 / 0x007381F0 / 0x007382B0 / 0x00738370 (182 v 182), and lower_bound
    0x00738D10 (44 v 44).
  - EQ n/n: `_M_increment` 0x004292C0 (44 v 44) and `??9_Rb_tree_base_iterator@std@@QBE_NABU01@@Z` 0x0041C830 (22 v 22).
  - HEAD's object defines only its self.
- **Layout (R484-1):** not applicable. No row-local model is swapped, because HEAD's self takes a `void*`; the headers add only bodies and
  declarations. Every header offset the `_BODY` uses (PCombatTypeDef, CombatAbilities, the block def's CombatAbility / WeaponClass /
  PercentageChance) is exercised by the four instance copies, which read EQ at their retail addresses (262 v 262, relocations masked).
- **New-spelling census (R508-2 / RHP14-5)** (census/new_spelling.txt): no repo or overlay header has an inline body that calls the
  non-template `ResetBlockPercentageChance()` (the overlay only declares it and defines the member template); the four instance rows'
  models define only the template member; table and self_symbols hold 0 lines of the new self. This unit is its sole definer.
- **Definer link (RHP8-6)** (link/; expectations in EXPECT.txt, written before the run; result in RESULT.txt).
  - Definer set: grep of every landed `// Leaf:` against the 77 gained symbols. That gives the four instance rows and the four
    GetSubDef rows. The owners of 0x004292C0 / 0x00738D10 / 0x0041C830 have made-up selves, not the gained spellings. No landed row
    binds 0x00734320.
  - Set A is HEAD's 9 objects; B swaps in the new unit object. Both have duplicates on the same 4 symbols, the four GetSubDef<T>
    (their NoDuplicates rows against the first Any copy). **Added by symbol: 0, and added lines: 0** (4 v 4).
  - Planted control (stated first: exactly +1, the self, NoDuplicates v NoDuplicates): **+1,
    `?ResetBlockPercentageChance@CTCCombat@@QAEXXZ`**, as stated.
- **Callee pairs** (reloc_identity.check; callee/). Differential: the same 4 targets at the same offsets (+0x4 / +0xB / +0x12 /
  +0x1A); only the spellings change. Absolute: each new spelling is its target's landed self (tracker rec self_leaf). 0 hard, 0 warn.
- **Table:** the row witnesses 4 reloc_bindings lines (@sub_A_00739030@4, @sub_B_00739140@4, @sub_C_00739250@4, @sub_D@4). All 4
  are GONE from the new object, and TABLE_CHANGES.tsv replaces each with the PDB instance spelling (table/rederive.tsv).
  - `apply_table --dry` on TABLE_CHANGES: replace 4, 0 misses, multi-target **21 -> 21**. HAND_TABLE_CHANGES is empty, 0 misses,
    21 -> 21 (table/apply_table_dry.txt).
- **Old-spelling census** (census/old_spelling.txt): `sub_A_00739030`, `sub_B_00739140`, `sub_C_00739250`, `sub_D` and
  `Dest_val_allocator` appear only in 0x00734320's HEAD source and test. No other landed object emits them, so the lines are
  replaced, not kept.
- **Hash-keyed lists:** 0 lines in datum_witnesses / einit_anchors / einit_thunks, checked both by address and by row_sha1 (HEAD
  374402dd..., new edc79ed7...). No HASHLIST_CHANGES (hashlist/check.txt).
- **Token equiv over the closure** (equiv/): equiv_check.py ran HEAD tree v new tree (repo plus overlay) and HEAD tree v a planted
  tree (new plus one token per edited header). The 6,910 rows ran in 7 chunks, each under timeout 900.
  - New tree: **0 rows differ**. The first pass flagged 7 rows, but only on a `__FILE__` path artifact in GFDebugPDynamicCast.h:
    the old tree was given as a relative path, so its absolute path was not masked. Rerun with the absolute old path, those 7 give 0
    (rerun7_new.tsv). A full second pass over all 6,910 rows with the absolute old path also gives 0 (abs_rerun_new.txt).
  - Planted: **4,162 of 6,910 rows flag**. The other 2,748 rows were checked with gcc cpp -H against the planted tree, source and
    test. **All 5,496 files: NOT_INCLUDED**, meaning none of the six headers is opened; their hclosure text path is conditional
    (unflagged_why.tsv).
  - Per header: CTCCombat.h 80 / 80 and each AttackDef 4 / 4 flag; fable_map.h 4,162 / 6,910.
  - Positive control for that reader (equiv/posctl_summary.txt): on 94 flagged rows (the 80 CTCCombat.h rows, the 4 AttackDef rows,
    11 flagged fable_map.h rows) every row's source is INCLUDED; every CTCCombat.h closure row opens CTCCombat.h itself and the 4
    AttackDef rows open all four AttackDef headers. The 83 NOT_INCLUDED lines there are all self-contained tests.
- **Includer objeq sample** (objeq/): 22 rows, HEAD payload graded by vland with no overlay v the overlay, then coordinator objeq.sh.
  - Order: rows defining the sibling `_NOINLINE` opt-ins first (0x00783F00 / 0x00869020 / 0x009AAF70: MINSERT / CREATE_NODE). Next,
    RWH2C-2's starts 0x00734340 / 0x0044C72B / 0x00736AE0. Then the AttackDef closure rows 0x00454DC5 / 0x00461AC8 / 0x007355F0;
    CTCCombat.h includers 0x004D3533 / 0x0068EF50 / 0x00733B70; the PASS27 users 0x006EB700 / 0x005ACEDA; GETSUBDEF_NOINLINE
    0x008C2550; instance row 0x00739030; and six stratified fable_map.h rows.
  - **19 SYMS_EQUAL / SECTIONS_EQUAL.** Three rows (0x00869020, 0x004D3533, 0x00D0D910) differ only in anonymous-namespace hashes
    `?A0x<hash>`; with those normalised, 0 symbol diffs and 0 section diffs.
  - Control: two HEAD compiles of 0x00869020 in different directories already get different hashes, so the hash varies per compile
    (objeq/anon_control.txt).
  - All 22 grade identically on both sides (PASS), and the WARN lines are identical.
- **name_gate** (repo name_gate.py, row + test; name_gate/):
  - HEAD: FAIL (5), all names: self agree_unverified plus the 4 split_fixable stub callee spellings.
  - New, final: **NAME_GATE PASS** (ng_new_testrename.txt): self agree_pdb, the 4 callees take their PDB spellings, no header finding.
  - The first new run (ng_new.txt) had 5 `SHARED_HEADER_AVAILABLE (test)` findings from WH1A's self-contained test model (classes
    named CTCCombat and the four AttackDef classes). tests/00734320_test.cpp now gives the model test-only names (CombatModel,
    UnarmedBlockTag ...); same behaviour, PASS string DESTVAL_OK. The row source is unchanged (sha1 edc79ed7...), so this is not a
    second probe. Regrade: vland new ns and st RELOCATION_MATCH PASS, 0 WARN (vland/vland_new_*_testrename.log); the regraded objects
    are SYMS_EQUAL / SECTIONS_EQUAL to the first graded ones (obj/objeq_testrename_v_first.txt), so every object gate above stands.
- **Tracker dry run** (tracker/), re-run after the wfn1 landing (tracker/post_wfn1/; the first run, at 3cbf82b96b, is tracker/*.txt
  and compare.tsv, same result). Sandbox: my own base at the current tree, then relabel first, the row, TABLE_CHANGES and SELF_SYMBOLS.
  - Expected moves (EXPECT.txt, written first) all happened, and nothing else moved: **00734320 agree_unverified -> agree_pdb**,
    **00739030 / 00739140 / 00739250 / 00739360 split_fixable -> agree_pdb**. **0 new splits.** EXPECTED_MOVES.tsv matches.
  - Post-wfn1: agree_pdb 32,762 -> 32,767, agree_std 5,343 stays (at 3cbf82b96b: 32,738 -> 32,743, 5,342; that base equalled the
    coordinator's lwh2 base, 0 changed addresses).
  - SELF_SYMBOLS applied 0 of 1: self_symbols.tsv has no line for 0x00734320, so the tracker takes the self from the row's `// Leaf:` line.
  - The sandbox's naming_status.py is a copy whose `git()` returns "", so no git ran.
- **T3** (T3_PULL.tsv / T3_CLOSED.tsv): I grepped T3_PORT_QUEUE.tsv case-blind for the five addresses and for every relocation
  target or gained-copy address. The only hit is nf308 line 1063 after the wfn1 landing (1105 at 3cbf82b96b; column 2 0x00739360, column 4 "binder 0x00734320: extern "C"
  @sub_D@4 stub for the member template: port").
  - It is not a hold: 0x00734320 is not in columns 2 / 3.
  - This unit answers it, so close it on landing.
- **land_check pre:** not run as a command, because its stale stage runs `git ls-files` / `git show` and this lane runs no git. Its
  stages were re-done by hand (pre/pre_manual.txt):
  - screen: no binaries, oracle.tsv, file over 400 KB or hex dump in the run dir.
  - results: one header and one line per row; the test is in tests/.
  - stale: orig/ is cmp-equal to the working tree at HEAD, and head/payload.json equals a fresh recheck.py payload.
  - holds: 0 T3 col-2/3 lines. The only open claim is the wfh3 claim, and my lock is released at hand-back.
  - HEAD grade and pk_head: vland/ and pk/pk_head_*.tsv.

## Not changed / notes
- RESULTS old/new: `?Dest_val_allocator@@YIXPAX@Z` -> `?ResetBlockPercentageChance@CTCCombat@@QAEXXZ`. UNITS.tsv: the single row.
- In set B's link map, the merged `_M_increment` is this unit's 44-byte copy, which is EQ. The instance rows' own 54-byte copies
  stay NEQ at 0x004292C0, as at HEAD (pre-existing, not gained).
