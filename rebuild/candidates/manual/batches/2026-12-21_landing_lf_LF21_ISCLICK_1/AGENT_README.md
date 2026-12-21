# LF21_ISCLICK_1: The CScrollBar vfunc_132 stand-in at 0x0055A370 takes its FableWin name NUISystem::CDraggable::IsClickable (slot 132 of both the CDraggable and CScrollBar vftables)

LF3 link-first hand kit (group 1, collisions). Built with `respell_batch.py prep / build --headers` (hand row edits; `logs/LF21_ISCLICK_1.tsv`, `logs/edits.patch`). Built at a38d5a54ac. Gated at a38d5a54ac: `KIT_LF21_ISCLICK_1_GATES_PASS` (`logs/land_check.log`).

**Rows (1).** 0x0055A370 `?IsClickable@CDraggable@NUISystem@@UBE_NXZ` (was `?Get@T@@QAE_NXZ`).

**Headers.** engine/NUISystem_CScrollBar.h: additive guarded opt-in `#ifdef FABLE_RETAIL_CDRAGGABLE_ISCLICKABLE virtual bool IsClickable() const; #endif` in CDraggable (main 2026-12-21). It overrides CClickable's slot-132 virtual, so no new slot; includers without the define see the header unchanged.

**Source.** LF21 group-1 stand-in ?Get@T@@QAE_NXZ (gapscan_sub0055a370); main 2026-12-21 approved the guarded opt-in.
**Catalog.** RELABEL.tsv moves the catalog label NUISystem::CScrollBar::vfunc_132 to NUISystem::CDraggable::IsClickable.
**Rows.** MATCH (try with the patched header), no NEQ copy.
**Home changes:** none. **Header changes:** NUISystem_CScrollBar.h additive opt-in (patch LF21_ISCLICK).

**Link items cleared (1).** group 1 collision definer removed: ?Get@T@@QAE_NXZ loses 0x0055A370.

**Reservation check.** `reserved.py --kit` (stock): RESERVED_OK.

**Moves (1).** 0055a370 standin -> agree_pdb.

**Left.** 0 lines (LEFT.tsv).

## Landing
- Queue subject: `land: The CScrollBar vfunc_132 stand-in at 0x0055A370 takes its FableWin name NUISystem::CDraggable::IsClickable (slot 132 of both the CDraggable and CScrollBar vftables), 1 rows, 1 tracker moves (LF3 kit LF21_ISCLICK_1)`
- Body: `The draggable UI component's always-clickable answer takes its real name, CDraggable::IsClickable, instead of a shared made-up stand-in. Built at a38d5a54ac: 1 tracker moves expected (EXPECTED_MOVES.tsv).`
