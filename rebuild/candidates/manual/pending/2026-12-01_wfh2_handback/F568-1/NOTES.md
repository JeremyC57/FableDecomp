# WH2C notes (wfh2, F568-1; 2026-12-01, HEAD cce341f68e)

- One unit, UNITS/wh2c_f568_1 (0x00734320). HELD: see its README (top section) and RULINGS_NEEDED.tsv (RWH2C-1..3).
- The item's own gate is met: with the _BODY the object's .drectve is EQUAL to HEAD's (RWH1A-1's four lines are gone) and pk reads the four
  gained instance copies EQ at 0x00739030 / 0x00739140 / 0x00739250 / 0x00739360 (--addrs). The hold is a different gained copy, the STLport
  `_Rb_global<bool>::_M_increment`, NEQ at its table address 0x004292C0 (NF559-1), identical to the copy the four landed instance rows already emit.
- Duplicate definitions (the item's question): the instance rows define the four instances by explicit instantiation, COMDAT Any; this
  unit's copies are Any too, and pk reads them EQ, so the link merges them silently (the instance rows need no port). The gained GetSubDef<T>
  copies (Any, EQ) meet the landed explicit specializations (NoDuplicates) with LNK4006, which HEAD's link already has for the same four symbols
  from the instance rows' own copies: 0 added by symbol (NF545-2). Stated, not measured: the definer link was not run (evidence/EXPECT.txt).
- Headers: six, add-only, new opt-ins (RWH2C-2). New macro names: FABLE_RETAIL_CTCCOMBAT_RESETBLOCKPERCENTAGECHANCE (WH1A's, re-applied),
  FABLE_RETAIL_CTCCOMBAT_RESETBLOCKPERCENTAGECHANCE_BODY, FABLE_RETAIL_STLP_TREE_LOWER_BOUND_NOINLINE,
  FABLE_RETAIL_CCOMBATABILITYBLOCK{UNARMED,LIGHTWEAPON,HEAVYWEAPON,PROJECTILEWEAPON}ATTACKDEF_STATGETTYPENAME.
- Tools: tools/ = WH1A's set (HP38's lineage) with paths moved to this folder; no new tool.
- Lock 00734320 taken with the marker absent and released at hand-back (LOCKS.txt). No repo writes, no git.
