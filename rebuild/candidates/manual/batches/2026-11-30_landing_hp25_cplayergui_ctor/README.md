# HP25 landing (2026-11-30): the 0x0043B570 unit (CPlayerGui::CPlayerGui) and the CDrawQuestInfo destructor pair

The hand-back is in `pending/2026-11-30_hp25_handback/`, and rulings RHP25-1..5 are in BRIEF_NF_BATCH.md.
- `_questinfo_dtor/` is the same landing.
- 3 rows plus three add-only header opt-ins. agree_pdb 31,982 -> 31,983 -> 31,982 after the R495-2 repair (0x00443D70 shows split until
  0x00445370 lands).
- Research HOLDS line 68 (RHP19-3) closes.

## 0x0043B570 (this batch)
- **Source:**
  - the twelve drawers whose copies the TU emits now come from their headers: Health, Stamina, StatUpdates, Perceivers, 2DText, QAI,
    AbilityButtons, GuildSeal, Melee, MiniMap (CDrawMiniMap.h `_TYPED_PASS26`), QuestInfo and STC;
  - `FABLE_RETAIL_NPLAYERGUI_CDRAWBASE_VSLOTS` is defined;
  - `FABLE_RETAIL_CDEFPOINTER_RELEASE_COUNTREF` is dropped (RHP24-1).
- **Headers (RHP25-1):** 0x0043B570 is the first definer of three add-only opt-ins:
  - HP25_DECLS in engine/CDrawMiniMap.h: the MiniMap ctor declaration, both PDBs;
  - HP21_DECLS in NPlayerGui_CDrawHealth.h;
  - HP20_DECLS in NPlayerGui_CDrawSpiritTargetingCursor.h.
- **The coordinator's header checks:**
  - The landed diff is insertions only, plus two `FABLE_STATIC_ASSERT` -> `FABLE_STATIC_ASSERT_AT(<HEAD line>)` pins (30 and 22, the
    asserts' HEAD lines).
  - The HP21 and HP20 blocks are byte-identical to their original hand-backs.
  - HP25's proof: equiv_check 0 of 24 includers differ, all 24 flag when a token is planted, pin_asserts 0, and r449d no change.
- **Gates (HP25):**
  - Leaf raw-equal 3661 v 3661; definer link 19 = 19, the control adds +1.
  - Strict HEADER_POLICY on both sides, with warnings 30 -> 18 (a strict subset).
  - Callee pairs unchanged; all 80 table lines re-derive, so TABLE_CHANGES is empty.
- **The coordinator's pk** (pk_all `--leaf`) on HEAD's object (built before landing) and on the landed object:
  - 73 EQ / 38 NEQ -> 107 EQ / 6 NEQ; 32 NEQ -> EQ and 0 EQ -> NEQ. Every drawer `??1` copy reads EQ.
  - The 6 NEQ are reach-only (leafref n), and all 6 were NEQ at HEAD:
    - the four stat-bar DeleteData copies (8 v 52 / 52 / 60 / 60, unchanged);
    - Damage / HTC DeleteData (now 63 v 76).

    RHP25-2: debt, not holds (DEBT_BY_CLASS).
- **Vftables (RHP25-4):** the landed object defines `??_7` for `CTBaseSingletonNoDefaultAlloc<CPlayerGui>`, `CDrawNPCName`,
  `CEnginePrimitiveHandle` and `CPlayerGui` (the same four as HEAD).
  - llvm-objdump `.rdata` DIR32: only CDrawNPCName's two slots change. They swap into retail 0x01231770's order: slot 0
    ClearPrimitivesIfNecessary@CDrawBase -> 0x00644627, slot 1 ClearPrimitives@CDrawBase -> 0x00442760.
  - The other three vftables' slots are identical.
- **RHP25-3 (GUI_FONT_NAME's path-hashed symbol):** the re-witness control reproduces it before landing (80 / 80) and after (85 / 85).
- **T3:** nf432 line 3556 names 0x0043B570 only outside columns 2 / 3, so the lander did not hold it. It is unchanged.
- **Debt closed:** DEBT_BY_CLASS 383, 384, 385, 422, 425, 427, 428, 435, 436, 444, 445, 446 and 452, plus NF518's F518-3 line. Line 392 is
  narrowed (71 -> 69), and line 377 is noted.

## The coordinator's checks (both batches)
- **Staleness:** orig/ (6 files) equals HEAD, and both head/payload.json files equal a fresh recheck.py payload. The HP25 claim was set
  to done before the lander.
- **Lander:** 2 + 1 landed, 0 held. Multi-target lines: 21 -> 21.
- **Tracker** against the post-NF518 base (31,982): 0x00444EB0 standin -> agree_pdb (31,983).
- **Re-witness** of the 3 rows plus 0x00445370, 0x00445470 and 0x0064F659:
  - 1 missing pair, as predicted: 0x00445370's `?Cleanup_00443d70@T@@QAEXXZ` -> 0x00443D70, added (R495_2_REWITNESS.tsv in
    `_questinfo_dtor/`);
  - after it, 0x00443D70 reads split_fixable (31,982).
