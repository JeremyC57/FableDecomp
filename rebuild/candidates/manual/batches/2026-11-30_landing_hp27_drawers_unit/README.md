# HP27 landing (2026-11-30): the Damage / HTC drawers in 0x0043B570 on their shared headers (two add-only opt-ins)

The hand-back is in `pending/2026-11-30_hp27_handback/`, and rulings RHP27-1..3 are in BRIEF_NF_BATCH.md.
- 1 row plus add-only opt-ins on two headers. agree_pdb 31,996 -> 31,996: no status moves, a copy-equality fix.
- The stat-bar copies (item 2) are held (RHP27-1). Item 3, the bulk slot derive, is partial: 2,400 of 3,551 rows, output only.
- This is the first landing checked with `lane_tools/coordinator/land_check.py`.

## The unit
- **0x0043B570 CPlayerGui::CPlayerGui** drops its one-line `_body` models for CDrawDamage and CDrawHighlightingTargetingCursor and uses
  their engine headers. Its self is unchanged, and TABLE_CHANGES is empty.
- **0x0043FCF0 needed no respell:** its Leaf already spells the `_List_base<NPlayerGui::CDrawDamage::SDamageValue,...>` destructor the
  table binds.
- **The plain STLport instantiation fails** (a 25-byte own copy, NEQ 23 v 76), so the list-base destructor is a declared-only
  specialization (RHP26-3 / RHP23-2 form). NF518 guard: FableWin spells the element the same way.
- **Headers** (14 + 6 inserted lines, 1 removed):
  - `engine/NPlayerGui_CDrawDamage.h`: `_HP27_DECLS` (the ctor 0x0064D3DA) and `_HP27_LIST_BASE_DTOR_DECL`. The size assert becomes
    `FABLE_STATIC_ASSERT_AT(33, ...)`. Line 33 is its HEAD line, and that line is the only one removed.
  - `engine/NPlayerGui_CDrawHighlightingTargetingCursor.h`: `_HP27_DECLS` (the ctor 0x006542A4).
  - Both ctor names are in Ego_r and FableWin.

## HP27's gates
- Leaf raw-equal, 3,661 bytes.
- pk_all `--leaf`: DeleteData 0x00443840 / 0x00443930 NEQ 63 -> EQ 76; `??_G` 0x00442D50 / 0x00442E60 NEQ 71 -> EQ 78; ~CDrawDamage
  0x00441C70 NEQ 51 -> EQ 58; 0 EQ -> NEQ.
- Strict HEADER_POLICY on both sides, warnings 18 -> 16.
- equiv_check: real tree 0 of 5 differ, token tree 5 of 5 flag. pin_asserts: 0 moved.
- `??_7`: the 4 tables are identical HEAD v new. Definer link 0 -> 0, with the control adding the 2 duplicates stated beforehand.
- Re-witness: 82 of 82 reproduce; a planted slot swap fails exactly 2.

## The coordinator's checks (`land_check.py`, plus the headers by hand)
- **Controls first:**
  - `pre` stopped on the open HP27 claim, then, after the claim was set to done, on HP27's live 0x0043B570 lock.
  - It passed once the lock was released.
- **pre:**
  - screen of the run dir and of the copy committed here: clean, with five files over 300 KB kept in scratch (EXCLUDED.md);
  - holds: none;
  - staleness: orig/ (row and test) equals HEAD, and head/payload.json equals a fresh payload.
- **Headers (by hand):**
  - The agent's copies differ from HEAD by exactly the 14 + 6 inserted lines and the one assert line (HEAD line 33).
  - Three includers that define no HP27 opt-in compile object-equal before and after, with objeq SYMS_EQUAL / SECTIONS_EQUAL:
    0x00442D50, 0x0064BFBA and 0x0043FCF0.
- **land:** 1 landed, 0 held. Multi-target lines: 21 -> 21.
- **post:**
  - **pk_all `--leaf`:** the `# leaf` line names the self, and DeleteData 0x00443840 / 0x00443930 read EQ 76 v 76.
    - The stage stopped on the four stat-bar copies (8 v 52 / 52 / 60 / 60, leafref n, reach y).
    - These are DEBT line 460's counts from HP25's landing, also NEQ in HEAD's object, so they are debt, not a hold (RHP25-2). The
      remaining stages were then run.
  - **Tracker:** against the post-NF520 rec dump, with an empty EXPECTED_MOVES: 0 moves, giving agree_pdb 31,996.
  - **Re-witness (slot reader):** 0 missing pairs; control 82 of 82 table lines reproduced, 2 of them through a slot.
- **DEBT:** the Damage / HTC RHP25-2 line closes. The stat-bar line, the one-line-model line and the two r449d counts are updated.
