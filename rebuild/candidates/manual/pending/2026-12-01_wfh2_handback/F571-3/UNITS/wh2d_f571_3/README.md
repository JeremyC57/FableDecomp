# Unit wh2d_f571_3 = F571-3 (WH2D, workflow wfh2; HEAD cce341f68e; tracker base = own sandbox base, 0 differences from lwh1/post_trk)

One row, one unit. 0x0040BB30 CUserProfileManager::ProcessPendingTutorials keeps its self and its body. Its row-local
CRetailDequeIterator / CRetailDeque / CRetailQueue models give way to stlport/fable_deque.h's std::queue over std::deque (new opt-in
FABLE_RETAIL_STLP_QUEUE_POP_DECL_ONLY), so the call at +0x3C binds the PDB spelling of its target 0x00410ED0 (the landed self) instead of
the stand-in `?pop_front@?$CRetailDeque@W4ETutorialCategory@@@@QAEXXZ`.

## Rows
- **0x0040BB30** self `?ProcessPendingTutorials@CUserProfileManager@@QAEXXZ` (unchanged; FableWin). rows.txt holds this row only.
  Source edits:
  - `#define FABLE_RETAIL_STLP_QUEUE`, `_QUEUE_POP_DECL_ONLY`, `FABLE_RETAIL_STLP_STACK_EMPTY`, `FABLE_RETAIL_FLIGHT_PASS29` and
    `#include "stlport/fable_deque.h"`;
  - the three CRetail* templates are dropped, and `PendingTutorialCategories` is typed `std::queue<ETutorialCategory>`;
  - the comment lines name the callee `queue<ETutorialCategory>::pop` (FableWin.pdb, one PDB set).
  The kept row-local CUserProfileManager is HEAD's character for character except for that one member-type line. That line is the
  model move itself: the queue/deque class goes onto its header (RHP35-2 / R522-7). `// Leaf:` is unchanged and defined in the new
  object.
- **0x00410ED0** (target, NOT in rows.txt): `stdqueue_pop_00410ed0.cpp` is self-contained (its own std:: deque/queue, no
  fable_deque.h). Its self is already `?pop@?$queue@W4ETutorialCategory@@V?$deque@W4ETutorialCategory@@V?$allocator@W4ETutorialCategory@@@std@@@std@@@std@@QAEXXZ`
  (fablewin_pdb_names.tsv 0x0188CA00; not in Ego_r / Ego_d, so the FOLLOWUPS' "(Ego_r)" was wrong and the comments here say FableWin).
  The unit does not touch its source. It appears in EXPECTED_MOVES, T3, the link set and the absolute callee pairs.
- Test: unchanged. The HEAD test is a standalone model that does not link the row. Nothing is in tests/.
- self_symbols.tsv has no 0x0040BB30 line at HEAD. SELF_SYMBOLS.tsv records the unchanged self for the hand-back shape only.

## Header (HEADERS/, HEADERS_wh2d_f571_3.diff against the current repo copy; add-only: 9 lines added, 0 removed)
- stlport/fable_deque.h, after line 254 (`void push(...)`, inside `#ifdef FABLE_RETAIL_STLP_QUEUE`):
  `#if defined(FABLE_RETAIL_STLP_QUEUE_POP_DECL_ONLY) && !defined(FABLE_RETAIL_STLP_DEQUE_PASS22_POP) && !defined(FABLE_RETAIL_DISPLAYNEXTMESSAGE_PASS30)`
  adds `bool empty()const{return c.empty();}`, `typename Sequence::reference front(){return c.front();}` and `void pop();` (declaration
  only), plus a 4-line comment. The code is NF571's ov/bb30 hunk; the file was cmp-equal to ov/bb30 before one comment word was
  corrected (Ego_r.pdb -> FableWin.pdb).
- The macro is new: a grep of rebuild/ and tools/ finds it only in HEADER_QUEUE.tsv.
- No new header, so the RHP37-3 census does not apply.
- pin_asserts (evidence/pin_asserts.txt): pinned 0. fable_deque.h has no FABLE_STATIC_ASSERT and no `__LINE__`.

## Gates (evidence/)
- **vland** (vland/; repo vland.py --recheck-landed, overlay on the new side only; final text = run u2):
  - non-strict: HEAD RELOCATION_MATCH PASS, new RELOCATION_MATCH PASS;
  - strict: HEAD HEADER_POLICY, new HEADER_POLICY. That is not worse: the same SHARED_HEADER_AVAILABLE CUserProfileManager warn on
    both sides (DEBT).
  - The comment-only correction came after the first grade. The u2 objects are SYMS_EQUAL / SECTIONS_EQUAL to the first run's, on
    both sides.
- **objects** (objcmp/, syms/):
  - leaf raw-equal and masked-equal, 89 / 89;
  - .drectve EQUAL (drectve.txt);
  - exactly one undefined symbol changes: `?pop_front@?$CRetailDeque@W4ETutorialCategory@@@@QAEXXZ` becomes the queue::pop above,
    string-equal to 0x00410ED0's `// Leaf:`;
  - defined pick-any COMDATs: the CRetail* empty/front/pop go. Gained: deque/queue empty/front and `_Deque_iterator::operator*`.
    No landed self or table line names any of the gained symbols;
  - no `??_7` / `??_G` / `??_E` / `??_R` in either object, so no vftable probe is needed.
- **pk** (pk/; repo pk_all --leaf=<self> --tsv --merge-anon --fold-eg): `# leaf` names the self on both sides, source_a=yes. Every copy
  on both sides is NOADDR with leafref n, reach n (HEAD 6, new 6; 5 of the new ones are gained). They may land (R524-1); no `--addrs` is
  needed.
- **layout** (layout/spec_wh2d.tsv, LAYMOVE_wh2d.tsv; committed laymove.py r3, --new-inc = overlay): 12 / 12 SAME_OFFSET, all numeric.
  - CUserProfileManager: sizeof 216; UseNewProfileValues 12, TutorialSystemEnabled 23, PendingTutorialCategories 152,
    TutorialSystemEnabledNewProfile 215; `.c`, `.c._M_start` and `._M_cur` at 152; `.c._M_finish` and `._M_cur` at 168.
  - CRetailQueue<ETutorialCategory> v std::queue<ETutorialCategory>: 40 = 40.
  - CRetailDeque<ETutorialCategory> v std::deque<ETutorialCategory>: 40 = 40.
- **definer link** (link/; the expectation is stated in tools/job_d.sh before the run): the set is 0x00410ED0, 0x00407330 and
  0x0040B790 (HEAD sources) plus HEAD v new 0x0040BB30.
  - Duplicates 1 -> 1, added 0. job_d.sh stated "0 -> 0"; the run found 1 -> 1. The extra duplicate is pre-existing and the same in
    both sets: IsTutorialCategoryGiven is defined by 0x0040B790's inline body and by 0x00407330. The stated "added 0", "control +1" and
    "unresolved -1" all matched.
  - Control (+ a planted second copy of the new object): added exactly 1, the self, as stated.
  - Unresolved 24 -> 23: the new set resolves queue::pop against the 0x00410ED0 object (link/unresolved_counts.txt).
- **callee pairs** (callee/pairs.txt; witness501s grade_src = reloc_identity.check, data refs included):
  - both sides grade RELOCATION_MATCH at 89 bytes, with the same offsets [1, 60, 68, 82];
  - differential = exactly the one respell at 0x00410ED0;
  - absolute: SELF_EQ for 0x00410ED0, 0x00407330 and 0x0040B790. SELF_NE for 0x01375740 `?g_tutorialsEnabled@@3_NA`, whose tracker
    self is empty (split_fixable). It is unchanged from HEAD and not this item's.
- **name_gate** (ng/): FAIL(6) -> FAIL(2). The two left are both in HEAD: the 0x01375740 datum spelling (landed
  ?GEnableTutorials@NGlobalConsole@@3_NA) and SHARED_HEADER_AVAILABLE CUserProfileManager. The three LOCAL_CLASS fails and the 0x00410ED0
  RELOC_NAME fail are gone.
- **table** (table/derive.txt; TABLE_CHANGES.tsv; apply_table_dry.txt): of the 3 lines witnessed by 0040bb30, 2 reproduce and 1 does
  not. That one is replaced, `pop_front(CRetailDeque) -> queue::pop` at 00410ed0: the new pair is in no line, so it keeps the same target
  and witness.
  - apply_table --dry: replace 1, misses 0, multi-target 21 -> 21.
  - HAND_TABLE_CHANGES.tsv: none (dry 0, 21 -> 21).
- **old-spelling census** (census/old_spellings.txt): `?pop_front@?$CRetailDeque@W4ETutorialCategory@@@@QAEXXZ` is bound only by
  0x0040BB30 (reloc_bindings line 8951) and by nothing in self_symbols.
  - Text census: CRetailDeque with pop_front and ETutorialCategory appears only in this row and in 0x00410ED0's comment.
    0x00411630 / 0x004127e0 use CRetailDeque<ETutorialCategory> without pop_front.
  - After the unit no landed object emits the old spelling. The new spelling is the target's self and is bound only by this row
    (RHP14-5: no header inline body binds it; the header declares pop only).
- **includers** (includers/, equiv/):
  - hclosure of stlport/fable_deque.h: 84 rows.
  - equiv_check, real tree: 0 / 84 differ.
  - Token tree (a planted `int HP31_TOKEN_n;` in fable_deque.h) flags 50 / 84. Those are exactly the 50 rows whose source or test
    opens the header (equiv/noflag_why_fable_deque.h.txt, gcc cpp -H with the equiv stub dir: 50 INCLUDED). The other 34 reach it only
    through conditional include paths: NOT_INCLUDED in both source and test.
  - Sample HEAD v overlay (includers/sample_objeq.txt; ccl.py /O2 /Oy, the same flags both sides): 29 / 29 SYMS_EQUAL SECTIONS_EQUAL.
    Sibling opt-in definers come first (includers/optin_definers.txt):
    - every FABLE_RETAIL_STLP_QUEUE definer: 00492973, 00409fd0, 0040b790, 0040bca0, 0040c790 and 0040cec0 (+DEQUE_PASS22_POP),
      00437800, 0043b570, 00444ed0, 00445390, 004454e0, 0064a639;
    - STACK_EMPTY: 0059686d, 00597b20, 007b3120 (+GUARD_FRAMEUPDATE_PASS29);
    - FLIGHT_PASS29: 009130d0;
    - one per remaining opt-in: 0059672a, 00599e3f, 0059a8f3, 0059ac41, 0059ad35, 0059afd7, 0059b576, 00912ba0;
    - then 00596cce and 00913f30 (no opt-in, open the header);
    - closure controls 004075c0, 004083e0 and 00839940, which are NOT_INCLUDED (conditional paths). So 26 of the 29 open the header.
  - Overlay positive control (includers/overlay_control.txt): rows/0040bb30.cpp through the same job_obj.sh / ccl.py path compiles with
    the overlay, and its object is SYMS_EQUAL / SECTIONS_EQUAL to vland's new object. Without the overlay it fails with C2039 on
    empty / front / pop. So ccl.py does apply FABLE_HDR_OVERLAY.
  - DISPLAYNEXTMESSAGE_PASS30 is defined only by 0x006E5A00, which does not reach fable_deque.h. GUILDSEAL_DEQUE_POP_PASS30 has no
    definer.
- **hash-keyed lists** (hashlists.txt): 0 lines for 0040bb30 (case-blind) in datum_witnesses / einit_anchors / einit_thunks.
- **T3** (T3_PULL.tsv, T3_CLOSED.tsv, t3_grep.txt over the row and its 4 relocation targets 00410ed0 / 00407330 / 0040b790 / 01375740,
  with and without 0x): one line, nf303 926 (0x00410ED0 in column 2, a census of stand-in bindings). It is closed: the unit answers it,
  since the tracker shows 00410ed0 at n 2 -> 1. Nothing names 0x0040BB30.
- **tracker** (tracker/; trkdiff.txt; EXPECT.txt written first):
  - The own sandbox base matches lwh1/post_trk/trk/after.json at every address (0 differ).
  - agree_pdb 32,730 -> 32,731, split_fixable 3,726 -> 3,725.
  - One address changes: 00410ed0 split_fixable -> agree_pdb, n 2 -> 1, pdb_sets -> fablewin = EXPECTED_MOVES.tsv. This is as
    EXPECT.txt stated.
  - 0 NEW_SPLIT.

## Gated text v final text
- equiv, the objeq sample, laymove, pk, pin_asserts, callee pairs and the tracker ran on the header and row before one comment word was
  corrected: `Ego_r.pdb` -> `FableWin.pdb` at line 257 of the header and line 4 of the row, with the same line count
  (evidence/ov_bb30_vs_final.txt).
- vland was rerun on the final text (u2), and its objects are SYMS_EQUAL / SECTIONS_EQUAL to the first run's. cpp -P drops comments, so
  equiv is unaffected.
- Census of the gained pick-any symbols: 0 `// Leaf:` lines under rebuild/src/compiled, and 0 self_leaf / names / pdb_spelling in the
  lwh1 tracker base (self_symbols.tsv has no line for either row, so it is not the proof). No landed row defines them, so the link set
  stands.
- `work/` (objects, oracle.tsv, link outputs) is not part of the hand-back. land_check pre screens the unit dir OK and stops only at the
  open `wfh2` claim (evidence/land_check_pre_rundir.txt).

## Locks / landing
- Lock 0040bb30 (WH2D) was taken at HEAD with the marker absent and is released at hand-back (LOCKS.txt).
- orig/ (source + test) is cmp-equal to the repo; so is the header base.
- Lands: rows/0040bb30.cpp, HEADERS_wh2d_f571_3.diff, TABLE_CHANGES.tsv (1 replace).
- T3 close: nf303 926.
