# HP29 landing (2026-11-30): CIntelligentPointer `??_G` rows, Def GetSizeofClass, 0x0082A460, 0x00BE8920; four header opt-ins

The hand-back is in `pending/2026-11-30_hp29_handback/`, and rulings RHP29-1..3 are in BRIEF_NF_BATCH.md.
- **Batches:** `_ip/` (this one), `../2026-11-30_landing_hp29_{defsize,fade,tempbuf}/`.
- **Result:** 19 rows plus four header changes. agree_pdb 32,007 -> 32,025.
- **The headers** landed first, in their own commit (2341e59c42).

## The units
- **ip** (15 rows): the `engine/CIntelligentPointer.h` slot pairs. The header was not edited.
  - The template dtor is already implicit and virtual (through CBaseIntelligentPointer), so each row moves to 0x004A9710's
    emission-harness form and emits `??_G?$CIntelligentPointer@<T>@@UAEPAXI@Z`.
  - All 15 names are in a PDB set: 9 FableWin, 6 Ego_d. Each is one PDB, used as proven.
  - Slot 0 of each emitter is the `??_E` spelling, so there are 15 HAND adds.
  - HP28's header_lane label for this header was a text-heuristic miss.
- **defsize:** 0x0045853A `?GetSizeofClass@CObjectFamilyDef@@UAEKXZ` and 0x00677350 `?GetSizeofClass@CThingBaseDef@@UAEKXZ`, on new
  `_HP29_DECLS` opt-ins. Two HAND slot adds.
- **fade:** 0x0082A460 onto the new `FABLE_RETAIL_CFADEINFADEOUTBASE_HP29_INLINE_CTOR`.
  - The leaf is raw-equal, the DEF / UND sets are the same, and objeq differs only in COMDAT order.
  - The R522-5 ctor duplicate stays until 0x00436560 is ported (RHP29-1, HP30).
- **tempbuf (landed by hand):** 0x00BE8920 and its test, on the new `FABLE_RETAIL_CTEMPORARYBUFFER_HP29_VIRTUAL_DTOR` in
  `candidates/landscape_background_patch_compressed.h`.
  - The vptr replaces the opaque `Unknown00` at +0x00 in the opt-in branch (RHP29-2).
  - The two asserts are pinned to their HEAD lines 48 / 49 (RHP29-3).

## The coordinator's checks
- **Headers:** add-only (6 + 6 + 16 + 16 inserted lines; the only removed lines are the two pinned asserts).
  - One includer per header was compiled before and after, all objeq SYMS_EQUAL / SECTIONS_EQUAL: 0x0074EC50 (CObjectFamilyDef),
    0x008329B0 (CThingBaseDef), 0x00643E52 (CFadeInFadeOutBase).
  - The landscape header's only includer is 0x00BE8920. Its HEAD source with the new header is object-equal, which proves the pin.
- **Table:** all table files `--dry` clean on the current table before landing.
- **pre**, on the three lander units: screen clean; holds none, except defsize; RESULTS shape OK; staleness OK; HEAD graded.
  - defsize was held on T3 nf324 lines 2370 / 2480 (column 2). Both were pulled, and are closed after the tracker
    (`_defsize/T3_CLOSED.tsv`).
- **land:** ip 15, defsize 2, fade 1 landed, 0 held. Multi-target lines 21 -> 21.
- **0x00BE8920 by hand:**
  - orig/ equals HEAD; the row and test were copied in.
  - The grade is DIFFER(328v365) on both sides.
  - The object diff is `??1CTemporaryBuffer@@QAE@XZ` -> `UAE`, its two relocations (`.text` +0x1CA and the EH unwind table), and
    compiler `$L` / `$T` labels renumbered by 2. Nothing else.
  - The TABLE_CHANGES delete of `??1CTemporaryBuffer@@QAE@XZ 00a98910` was applied by hand. The census: the header's only includer is
    the row, and 0x00BDE860 binds UAE since nf522.
  - T3 nf377 closes (`_tempbuf/T3_CLOSED.tsv`).
  - **Not run:** the row's test. The Linux lane has no test harness; HP29 reports the test drops its `Unknown00 = 0;` line.
- **HAND_TABLE_CHANGES applied by hand:** ip 15 adds, defsize 2 adds.
- **Tracker:** against the post-NF523 rec dump, with the moves written first. Exactly 18 moves, giving agree_pdb 32,025:
  - the 15 ip rows from standin;
  - 0x0045853A and 0x00677350 from rtti_identified;
  - 0x00A98910 from split_fixable.
- **pk_all `--leaf`:** 0 NEQ in all 18 lander objects.
- **Re-witness (slot reader):** 0 missing pairs. The slot emitters were passed as extras, so the HAND adds are reproduced, not just
  checked present:
  - ip: 30 rows, control 40 of 40 (15 through a slot);
  - defsize: 5 rows including HP28's 0x00431E40 / 0x0045851D, control 11 of 11 (8 through a slot);
  - fade: 3 of 3.
- **The derive's own slot adds** (ip 16, defsize 16, fade 1) are all other-spelling pairs: 0 equal their target's self. They stay
  unapplied (RHP25-5).
