# HP15 headers (2026-11-29): MiniMap declaration blocks

The hand-back is in `pending/2026-11-29_hp15_handback/`. Rulings RHP15-1..6 are in BRIEF_NF_BATCH.md. The units land next
(`2026-11-29_landing_hp15_units/`).

- **engine/CPlayerGui.h:** HP13_DECLS gains DrawReceivedItems, DrawBettingHUD, OnEventAttack and ToggleQuickAccessCharge, plus a
  guarded forward declaration of CEnginePrimitivePrepareInfo. HP13_DECLS is an opt-in that two landed rows define (0x00437860,
  0x00437880), so the change reaches them (RHP15-6).
- **New HP15_DECLS blocks** in NPlayerGui_CDrawTargetInfo.h, NPlayerGui_CDrawQuickAccessIcons.h and NPlayerGui_CDrawNPCName.h. Every
  declaration is in both PDB sets.
- **The coordinator's checks:**
  - The diff applies to HEAD and gives HP15's files. 0 lines are removed.
  - **equiv_check** over the closure (207 rows): exactly 0x00437860 and 0x00437880 differ. With tokens in all four headers, 207 of 207
    flag.
  - **The two defining rows,** compiled HEAD v new: rows and tests are symbol- and section-identical, vland warnings are identical and
    WINS is 2 of 2. Tracker: 0 moves.
