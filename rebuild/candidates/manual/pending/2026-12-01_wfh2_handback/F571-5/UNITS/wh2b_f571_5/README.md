# Unit wh2b_f571_5 = F571-5 (WH2B, workflow wfh2; HEAD cce341f68e; tracker base = own sandbox base, 0 differences from lwh1/post_trk)

One row, one unit. 0x004554AA (CInventoryDef's scalar deleting destructor, landed as the free stand-in
`?CInventoryDef_scalar_deleting_destructor@@YIPAXPAVCInventoryDef@@HI@Z`) keeps its self and its body. Its forward declaration
`class CInventoryDef;` and the free stand-in callee `CInventoryDef_dtor` give way to engine/CInventoryDef.h with a new opt-in,
FABLE_RETAIL_CINVENTORYDEF_DTOR_DECL (`public: virtual ~CInventoryDef();`, declaration only). The call at +4 therefore binds
`??1CInventoryDef@@UAE@XZ`, which is the PDB spelling of its target 0x004554C6 and that row's landed self.

## Rows
- **0x004554AA** self `?CInventoryDef_scalar_deleting_destructor@@YIPAXPAVCInventoryDef@@HI@Z` (unchanged; tracker rtti_identified, T3).
  rows.txt holds this row only. Source edits:
  - a `// Leaf:` line (HEAD had none; the tracker self is the same symbol) and 4 comment lines;
  - `#define FABLE_RETAIL_DEF_CLASS_BASE`, `#define FABLE_RETAIL_CINVENTORYDEF_DTOR_DECL` and `#include "engine/CInventoryDef.h"`;
  - `#pragma optimize("s",on)` moved after the include (F519-3). NF571's draft had it on line 1, so this is a new probe, graded here;
  - the call `CInventoryDef_dtor(def)` becomes `def->CInventoryDef::~CInventoryDef()` (qualified: a direct call, no vftable dispatch),
    and the `extern` stand-in declaration goes.
  The body is otherwise HEAD's. No row-local model, before or after.
- **0x004554C6** (target, NOT in rows.txt): its source is unchanged. It is self-contained, with its own row-local CInventoryDef and its
  own emission harness, and it does not include engine/CInventoryDef.h. Its self is `??1CInventoryDef@@UAE@XZ`, which is in Ego_r.pdb and
  FableWin.pdb (grep: egor_pdb_names.tsv 1, fablewin_pdb_names.tsv 1, the egod sets 0). It appears in EXPECTED_MOVES, T3, the link set,
  the absolute callee pairs and the layout lines.
- Test: unchanged. The HEAD test is a standalone model that does not link the row, so nothing is in tests/.

## Header (HEADERS/, HEADERS_wh2b_f571_5.diff against the current repo copy; add-only, 8 lines added, 0 removed)
- engine/CInventoryDef.h, after line 435 (the `#endif` of the ALLOC block, inside the class):
  `#ifdef FABLE_RETAIL_CINVENTORYDEF_DTOR_DECL` / 4 comment lines / `public:` / `virtual ~CInventoryDef(); // 0x004554C6` / `#endif`.
  This is NF571's ov/54aa hunk with the comment reworded (WH2B F571-5). It also adds one requirement: the opt-in needs
  FABLE_RETAIL_DEF_CLASS_BASE (proved by the vt_nodcb probe below).
- The macro is new: a grep of rebuild/ and tools/ finds it only in HEADER_QUEUE.tsv and NF571's pending hand-back.
- No new header, so the RHP37-3 census does not apply.
- pin_asserts (evidence/pin_asserts.txt): pinned 0, and the overlay is unchanged. All 10 asserts in the header are already
  `FABLE_STATIC_ASSERT_AT`, with 0 plain `FABLE_STATIC_ASSERT(`.

## Gates (evidence/)
- **vland** (vland/; repo vland.py --recheck-landed, overlay on the new side only):
  - non-strict: HEAD RELOCATION_MATCH PASS, new RELOCATION_MATCH PASS;
  - strict: HEAD RELOCATION_MATCH PASS, new RELOCATION_MATCH PASS, with 0 strict-header warns on either side: not worse. T3 nf481
    records an earlier r449d revert of this row (R481-9, a bodiless class after a forward declaration); the header route does not trip it.
  - HEAD's logs in both modes carry vland's leaf-name fallback WARN (leaf "`scalar_deleting_destructor'" matches no symbol: HEAD had no
    `// Leaf:` line). It goes because the new row has a `// Leaf:` line. It is not a strict-header warning.
- **objects** (objcmp/, syms/, drectve.txt):
  - leaf raw-equal and masked-equal, 28 / 28;
  - .drectve EQUAL;
  - exactly one undefined symbol changes: `?CInventoryDef_dtor@@YIXPAVCInventoryDef@@@Z` (HEAD) becomes `??1CInventoryDef@@UAE@XZ` (new),
    string-equal to 0x004554C6's `// Leaf:`;
  - defined symbols: the self only, on both sides. `??1CInventoryDef@@UAE@XZ` stays **undefined** in the new object: no pick-any
    implicit-destructor COMDAT, and no `??_7` / `??_G` / `??_E` / `??_R` on either side.
  - The `// Leaf:` symbol is defined (T) in the new object.
- **pk** (pk/; repo pk_all --leaf=<self> --tsv --merge-anon --fold-eg): `# leaf` names the self on both sides, source_a=yes, with no copies listed
  on either side. Nothing is gained, so no `--addrs` run is needed.
- **overlay control** (includers/overlay_control.txt): rows/004554aa.cpp compiled through job_obj.sh / ccl.py.
  - WITHOUT the overlay (the repo header has no declared destructor) it still compiles, but it DEFINES `??1CInventoryDef@@UAE@XZ`: the
    partial class's implicit destructor, a wrong body, plus the STLport vector COMDATs. That is the failure mode the declaration prevents.
  - WITH the overlay, `??1` is undefined and the object is SYMS_EQUAL / SECTIONS_EQUAL to vland's new object. So the overlay applies, and the
    gate objects are the opt-in's.
- **layout** (layout/spec_wh2b.tsv, LAYMOVE_wh2b.tsv; committed laymove.py r3, --new-inc = overlay): 22 / 22 SAME_OFFSET, all numeric.
  HEAD's row has only a forward declaration, so R484-1's case (a row-local model swapped for the header class) does not arise. The lines
  therefore compare the header class repo v overlay + DTOR_DECL:
  - under the row's define set (DEF_CLASS_BASE): sizeof 180; InitialCategoryMovementRepeatDelay 60, TrackSelectedItems 88,
    InitialInventoryClothingItems 92, InitialInventoryStandardItems 128, MeshAreaTLPos 164, MeshAreaBRPos 172;
  - the real new row (rows/004554aa.cpp) v the head probe: sizeof 180 and MeshAreaBRPos 172;
  - under FULL + TRANSFER + ALLOC + RTTI_DECLS: sizeof 2612 (= 0xA34, retail GetSizeofClass); GenericFont 204, QuestCardInfoTLPos 1952,
    QuestCardInfoTextOffset 1980, MainQuickAccessItemFlashTime 2608;
  - 0x004554C6's own row-local CInventoryDef (orig) v the header with FULL + DTOR_DECL: sizeof 2612, and 60 / 172 / 204 / 1952 / 2608 equal.
    So the class the declaration names is the class whose destructor the target defines.
- **vftable / no-new-slot probe** (probes/; RHP10-7 form, VC7.1 through job_obj.sh; FableVt5Probe : CInventoryDef, dtor only):
  - head (repo header, DEF_CLASS_BASE) and new (overlay + DTOR_DECL): one `??_7FableVt5Probe@@6B@` each, 25 slots each, every slot symbol
    EQUAL (vt_slots.txt, read with the witness501s slot reader).
  - The control (new + a planted extra virtual) reads 26 slots, so the reader sees a slot change.
  - vt_nodcb (DTOR_DECL without FABLE_RETAIL_DEF_CLASS_BASE) fails, as the header comment says: C2118 at the header's
    offset asserts, lines 453-456. That base is flattened and not polymorphic.
- **definer link** (link/; the expectation is stated in tools/job_d.sh before the run): the set is 0x004554C6 (HEAD source, which defines
  `??1CInventoryDef@@UAE@XZ`) plus HEAD v new 0x004554AA.
  - Duplicates 0 -> 0, added 0, as stated.
  - Control (+ a planted second copy of the new object): added exactly 1, the self
    `?CInventoryDef_scalar_deleting_destructor@@YIPAXPAVCInventoryDef@@HI@Z`, as stated.
  - Unresolved 4 -> 3 (link/unresolved_counts.txt), as stated: `?CInventoryDef_dtor@@...` (no definer) goes, and `??1CInventoryDef@@UAE@XZ`
    resolves against the 0x004554C6 object.
  - The link set stands: no other row binds 0x004554C6 (tracker rec: its only other spelling was this row's), and the unit gains no
    defined symbol, so no other row joins the set. A pick-any copy emitted implicitly elsewhere would not show in the text census.
- **callee pairs** (callee/pairs.txt; witness501s grade_src = reloc_identity.check, data refs included):
  - both sides grade RELOCATION_MATCH at 28 bytes, with the same offsets [4, 17];
  - differential = exactly the one respell at 0x004554C6;
  - absolute: SELF_EQ for 0x004554C6 `??1CInventoryDef@@UAE@XZ` and for 0x00BFE9BC `??3@YAXPAX@Z` (agree_pdb).
- **name_gate** (ng/; TRKBASE = lwh1 base): FAIL(2) -> FAIL(1). The 0x004554C6 RELOC_NAME fail is gone. The one left is in HEAD too:
  the stand-in self (agree_unverified; tracker fix "emit ??_GCInventoryDef@@UAEPAXI@Z", not this item; DEBT.tsv).
- **table** (table/derive.txt; TABLE_CHANGES.tsv; apply_table_dry.txt): 0x004554AA witnesses 1 line (reloc_bindings 38354), which does
  not reproduce. It is replaced, `?CInventoryDef_dtor@@YIXPAVCInventoryDef@@@Z -> ??1CInventoryDef@@UAE@XZ` at 004554c6: the new pair
  is in no line, so it keeps the same target and witness.
  - The `??3@YAXPAX@Z` -> 00bfe9bc pair is witnessed by 0x00403DB0 (other_witness, NF517: not missing), the same on both sides.
  - apply_table --dry: replace 1, misses 0, multi-target 21 -> 21.
  - HAND_TABLE_CHANGES.tsv: none (dry: 0, 21 -> 21).
- **old-spelling census** (census/old_spellings.txt): `?CInventoryDef_dtor@@YIXPAVCInventoryDef@@@Z` is in table line 38354 only, and in no
  self_symbols line.
  - Text: only in this row's HEAD source, and as a `static` (internal-linkage) helper in its standalone test, which emits no external
    symbol.
  - After the unit no landed object emits the old spelling, so the line is replaced, not kept.
  - The new spelling `??1CInventoryDef@@UAE@XZ` is in no table line. Text uses of `~CInventoryDef(` are 0x004554C6's source / test and
    this row; the other text hits are `~CInventoryDefPointer`.
  - RHP14-5: no header inline body can bind the member, because the header declares it only.
- **includers** (includers/, equiv/):
  - hclosure of engine/CInventoryDef.h: 9 rows (includers/CInventoryDef.h.txt); 0x004554AA joins it with this unit.
  - equiv_check, real tree: 0 / 9 differ.
  - Token tree (a planted `int HP31_TOKEN_n;` in CInventoryDef.h) flags 9 / 9: 8 through the source and 0x0045A154 through its test.
    0x0045A154's source does not open the header; its test does (equiv/noflag_CInventoryDef.h.txt: INCLUDED / NOT_INCLUDED per file).
  - Sample = the whole closure, HEAD v overlay (includers/sample_objeq.txt; ccl.py /O2 /Oy, the same flags on both sides): 9 / 9
    SYMS_EQUAL SECTIONS_EQUAL. Sibling opt-in definers come first:
    - ALLOC: 0x0044C72B, 0x00454DC5;
    - RTTI_DECLS: 0x004554A4;
    - ASSIGN + FULL: 0x0045A159;
    - TRANSFER: 0x004678E2;
    - FULL: 0x0061AD60;
    - then 0x0045A154, 0x0058578B and 0x005BD4CE (no opt-in).
  - No landed row defines FABLE_RETAIL_CINVENTORYDEF_DTOR_DECL except this one.
- **hash-keyed lists** (hashlists.txt): 0 lines for 004554aa (case-blind) in datum_witnesses / einit_anchors / einit_thunks.
- **T3** (T3_PULL.tsv, T3_CLOSED.tsv, t3_grep.txt over the row and its relocation targets 004554c6 / 00bfe9bc, with and without 0x):
  - nf303 line 706 (0x004554C6 in column 2, a census of stand-in bindings) is closed. The unit answers it: the tracker shows 004554c6 n 2 -> 1.
  - nf481 line 3348 is a family line that names 0x004554AA in column 4 only, beside 0x009F1540 and 0x0045791A. It is pull_and_restore
    (it restores unchanged) and is not closable. land_scripted reads columns 2 / 3, so it is no lander hold. The unit answers its
    0x004554AA part, and the coordinator may amend the line.
  - Nothing names 0x00BFE9BC.
- **tracker** (evidence/tracker/; trkdiff.txt; EXPECT.txt written first):
  - The own sandbox base matches lwh1/post_trk/trk/after.json at every address (0 differ).
  - agree_pdb 32,730 -> 32,731, split_fixable 3,726 -> 3,725.
  - One address changes: 004554c6 split_fixable -> agree_pdb, n 2 -> 1, pdb_sets -> egor,fablewin (= EXPECTED_MOVES.tsv).
  - 004554aa is unchanged (rtti_identified, T3, n 1). All of this is as EXPECT.txt stated.
  - 0 NEW_SPLIT.

## Locks / landing
- Lock 004554aa (WH2B) was taken at HEAD with the marker absent and is released at hand-back (LOCKS.txt; the take timestamp was not kept when the file was rewritten at release). No other lock was taken; the
  target's source is not edited.
- orig/ (source + test) is cmp-equal to the repo; so is the header base, re-checked right before hand-back.
- land_check pre (evidence/land_check_pre.txt): it screens the unit dir OK and stops only at the open `wfh2` claim.
- Lands: rows/004554aa.cpp, HEADERS_wh2b_f571_5.diff, TABLE_CHANGES.tsv (1 replace). T3 close: nf303 706.
- `work/` (objects, oracle.tsv, link outputs, tracker sandboxes) is not part of the hand-back.
