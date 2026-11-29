# HP11 CGameScriptThing pilot (2026-11-29): 27 rows on the derived-class override list

`tools/port_cgst.py` moved each row, with no hand edit, onto engine/CGameScriptThing.h's retail branch with
`FABLE_RETAIL_CGAMESCRIPTTHING_VIRTUALS` (landed in `2026-11-29_landing_hp11_headers/`). Each self is now the PDB override, present in
both PDB sets. Of the rows, 2 had placeholder names and 28 used the `CGameScriptThingMethods` stand-in. HP11 handed back 30; 27 land.
Hand-back: `pending/2026-11-29_hp11_handback/` (UNITS/hp11_cgst, VERDICTS.tsv, evidence/). Rulings RHP11-1..6.

## HP11's gates
- vland HEAD and new PASS.
- Leaves raw-equal. The only definition change is the old self to the PDB self; undefined symbols are unchanged.
- No `??_7` / `??_R`. Callee pairs are the same HEAD v new.
- Definer link 0 duplicates; the planted copy adds +1, as stated.
- All 14 witnessed table lines re-derive from the new objects.

## The coordinator's checks
- **Staleness:** no unit row, and none of the 257 MsgIsHitBy namers, changed after HP11 started. None is in NF505's 80 rows or in
  the 143 new table lines, and none is locked by another agent.
- **pk on the 10 strict-debt rows** (HEADER_POLICY HEAD and new; HP11 ran none). It was run on the landed objects:
  - 7 are clean: every copy EQ or NOADDR.
  - **3 are held and reverted to HEAD (R502-2):** each object defines a strong NEQ copy that the leaf references, at HEAD as well.
    - 0x008D0FB0: CTCEntityEventsNative::GetEvent, Bind3 / Bind2 (0x008D4840 / 0x008D47A0).
    - 0x008D1130: GetEvent, Bind4 x2 (0x008D48F0 / 0x008D49B0).
    - 0x008D29C0: IS_THING_ALIVE (0x0040DCE0).
  - 0x008D0FB0's catalog relabel (HP11's CATALOG.tsv) is withdrawn with its row.
- **Tracker** (against the same tree before the landing): exactly the 27 rows go rtti_identified -> agree_pdb.
- **Re-witness (witness501):** 25 RELOCATION_MATCH, 2 MATCH; their 9 table lines reproduce; 0 missing.
- **Debt (DEBT_BY_CLASS.tsv):**
  - the 7 strict rows (RHP6-1);
  - the HEAD callee stand-ins (R496-8);
  - the tests keep their flat stand-in copies (RHP11-3);
  - 0x008D4740's `??_7CGameScriptThing` definer is not switched yet.
- **Holds:** the 3 rows above, plus HP11's 8 out-of-shape rows (HP12 item 1).
