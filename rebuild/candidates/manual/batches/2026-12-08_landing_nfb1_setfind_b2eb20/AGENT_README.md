# setfind_b2eb20 -- a proven spelling for 0x00B2EB20: set<long>'s tree find<unsigned long> (item 3)

Clears B's 0x0082AFA0 RELOC_CONFLICT (and A's own on 0x006D1250) without ruling Q59-2: after this run `??$find@J@` (find<long>)
is no longer 0x00B2EB20's self or bound there, so it names only the other copy 0x00616580 (B's binding).

| address | old | new |
|---|---|---|
| 00b2eb20 (self) | `??$find@J@?$_Rb_tree@JJU?$_Identity@J@std@@U?$less@J@2@V?$allocator@J@2@@std@@QBE?AU?$_Rb_tree_iterator@JU?$_Const_traits@J@std@@@1@ABJ@Z` | `??$find@K@?$_Rb_tree@JJU?$_Identity@J@std@@U?$less@J@2@V?$allocator@J@2@@std@@QBE?AU?$_Rb_tree_iterator@JU?$_Const_traits@J@std@@@1@ABK@Z` |
| 00b2d9f0 (caller) | key `const long filter_key = static_cast<long>(graphic_index)`, non-template set::find | key `const unsigned long filter_key = graphic_index`, STLport 4.6.1 set::find<_KT> |

## Evidence (two sources + an exclusion; the byte match is consistent, not discriminating)
1. **FableWin.pdb**: UpdateDiskCache's key local `graphic_index` is `unsigned long` (S_BPREL32; DEF59 q_b0082afa0).
2. **Genuine STLport 4.6.1** (STLport-4.6.1.tar.gz from the SourceForge "STLport archive", sha256 372a53f0...9e47f03, read here):
   `stl/_set.h` 171-173 `template <class _KT> iterator find(const _KT& __x) const { return _M_t.find(__x); }` under
   `_STLP_MEMBER_TEMPLATES && !_STLP_NO_EXTENSIONS`, the same condition as `_tree.h` 457-459's member-template find that the landed
   spelling already assumes. So a set<long> lookup with an unsigned long key instantiates `_Rb_tree::find<unsigned long>`.
3. **Retail reproduces** (consistent, not discriminating: HEAD's `const long` copy matches too, and no direct-pass variant of either
   reading matches; evidence/VARIANTS.txt): with that set::find (overlay, HEADERS/) and the key typed as FableWin has it, 0x00B2D9F0 is RELOCATION_MATCH
   (807 bytes; its call relocates to `??$find@K@` -> 0x00B2EB20). DEF59's "set::find kept out of line" was the COMDAT VC7.1 emits for
   the member template even when it inlines it: the caller calls the tree find directly; the emitted `??$find@K@?$set@...` wrapper
   is EQ to retail's uncalled 0x00B2EBF0 (PK_AFTER.txt), which explains both uncalled wrappers (0x00B2EBF0, 0x00616B70).
4. **Exclusion** (DEF59 points 3-4): two physical copies without ICF need two link names. 0x00616580's callers (IsGameMapActive, the spline, CTCWife, B's minimap / inventory) pass `long`: find<long> stays there.
The body of 0x00B2EB20 is unchanged (VC7.1 emits the same 71 bytes for K = long / unsigned long): MATCH.

Not proven: the scoped `const unsigned long filter_key` copy itself. FableWin lists no key local (raw scan: graphic_index is the only
one), yet every direct-pass variant misses (template 219 / 220 instructions; non-template or cast temporaries 216 but the key store
falls after the null-test branch at +0x16e). It is the landed shape with the PDB type; FLAGS F-NFB1-8.

## Header
H-NFB1-2.patch (-p1 against main, which equals the worktree here) adds one block; HEADERS/stlport/fable_map.h = HEAD + that add-only block `FABLE_RETAIL_STLP_SET_FIND_TEMPLATE` (STLport 4.6.1 _set.h text). The file
is outside this brief's header set, so it is HEADER_REQUESTS H-NFB1-2: the coordinator applies it (or rules) before this run.

## Tables
- TABLE_CHANGES.tsv: 1 delete -- `??$find@J@?$_Rb_tree@JJU?$_Identity@J@std@@U?$less@J@2@V?$allocator@J@2@@std@@QBE?AU?$_Rb_tree_iterator@JU?$_Const_traits@J@std@@@1@ABJ@Z 00b2eb20 00b2d9f0`.
  No add: the new call resolves to 0x00B2EB20's new self.
- SELF_SYMBOLS.tsv (00b2eb20), relabel.tsv (00b2eb20 `find<unsigned long>`). No descriptive line (two sources). EXPECTED_MOVES: none
  (00b2eb20 stays agree_std, 00b2d9f0 agree_pdb; TRACKER_setfind.txt).

## Gates (evidence/)
- PURITY.txt: genuine / genuine (HEAD / new) for both rows. VARIANTS.txt: the 13 caller variants, the tiny-TU probe, FableWin locals,
  the STLport excerpts.
- GRADE_new_ns: 00b2eb20 MATCH PASS, 00b2d9f0 RELOCATION_MATCH PASS. GRADE_*_st: 00b2d9f0 HEADER_POLICY at HEAD and new alike
  (pre-existing local bank / surface-cache models, header debt noted in the row), 00b2eb20 MATCH PASS.
- GATES.txt: relsym 0 problems; no new NEQ. PK_AFTER.txt with the new addresses: all EQ (set wrapper EQ to 0x00B2EBF0).
- CENSUS_setfind.txt: 107 landed sources on fable_map.h with set<long>, 0 CLFAIL: `??$find@J@` (QBE) is defined only by
  0x006D1250 (a pick-any copy) and 0x00B2EB20 (replaced); only 0x00B2D9F0 references it; nobody emits `??$find@K@` yet.
- REGRADE_006d1250.txt: A's CTCWife::CheckAppearanceChanges --recheck-landed in a sandbox with this run's after tables: the
  RELOC_CONFLICT (`??$find@J@` -> 00616580 here, 00b2eb20 in the table) is gone, RELOCATION_MATCH PASS.
- REGRADE_B_0082afa0.txt: B's 0x0082AFA0 (park50 continuation source, /Gr): HEAD RELOC_CONFLICT + RELOCATION_MATCH PASS; after:
  RELOCATION_MATCH PASS, no warning.
- land_check_pre stops at the claim (expected); land_check_rest PASS (the open claim naming 0x00B2EB20 is this agent's own,
  COORDINATION_CLAIMS line 1932, skipped with a local OWNCLAIM option).

## Strict mode
0x00B2D9F0 is HEADER_POLICY under LANDVERIFY_STRICT_HEADERS at HEAD and after alike (its local bank / surface-cache models;
header debt noted in the row). The binding delete needs this row re-landed, so RULINGS_NEEDED R-NFB1-2 asks whether a re-land that
keeps the pre-existing header debt is accepted (non-strict RELOCATION_MATCH PASS, as HEAD).

## Landing
H-NFB1-2 header block and R-NFB1-2, then this run (independent of c298 / salsw_filter). Then B can land 0x0082AFA0 with its 0x00616580 binding;
DEF59's NAME_FIX for 0x00616580's stand-in self (`?find@CRetailTree_longkey@@...` -> `??$find@J@...`) no longer waits on Q59-2.
