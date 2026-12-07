# runs/uDG (agent BEH46, 2026-12-07): the two ?Dtor@ binder rows 0x008B5480 / 0x008B4F50 (deleting destructors) and 2StrikeCombo GetName 0x008B4F10 -- READY after uOC

3 rows, ACCEPT 3/3 strict headers + strict leaf. **Lands after uOC**: the WillPhysicalShield ??_7 this run emits binds slot 1 to 0x009092C0's UAEXXZ self, which uOC respells.

| address | change | grade |
|---|---|---|
| 0x008B5480 ??_GCCombatSequence_WillPhysicalShield@@UAEPAXI@Z | port + respell from `?ScalarDeletingDestructor@...@@QAEPAXI@Z` (row-local struct whose `?Dtor@CCombatSequence_WillPhysicalShield@@QAEXXZ` bound ~CCombatSequenceBase 0x008B0A60): the uCT helper form (unnamed-namespace `new` through a new `_INLINE_CTOR`) | RELOCATION_MATCH PASS |
| 0x008B4F50 ??_GCCombatSequence2StrikeCombo@@UAEPAXI@Z | same, for CCombatSequence2StrikeCombo | RELOCATION_MATCH PASS |
| 0x008B4F10 ?GetName@CCombatSequence2StrikeCombo@@UBE?AVCCharString@@XZ | port + respell from the made-up free `@CCombatSequence2StrikeCombo_GetName@12` (Ego_r + FableWin), needed by 0x008B4F50's vtable slot 2; new test (tests/, registered pattern STRIKECOMBO_GETNAME_OK kept) | RELOCATION_MATCH PASS |

- **Headers:** CCombatSequence_WillPhysicalShield.h / CCombatSequence2StrikeCombo.h, each a new `_INLINE_CTOR` (FableWin ??0...@@QAE@AAVCThingCreatureBase@@0@Z, one PDB;
  two parameters, so user-declared; body `: CCombatSequenceBase(creature, target) { }` as retail's COMDAT copies 0x008B53F0 / 0x008B4EF0 and the Alloc 0x008B6490
  expansion; needs the landed FABLE_RETAIL_CCOMBATSEQUENCEBASE_CTOR). hdrcheck2 `=same`, includer proof 12/12 SAME.
- **Name:** ??_GCCombatSequence_WillPhysicalShield@@UAEPAXI@Z / ??_GCCombatSequence2StrikeCombo@@UAEPAXI@Z are in the Ego_d carved name set only (one PDB, used as proven; FableWin lists ??_E / ??1).
- **TABLE_CHANGES** (2 delete): `?Dtor@CCombatSequence2StrikeCombo@@QAEXXZ` / `?Dtor@CCombatSequence_WillPhysicalShield@@QAEXXZ` (no PDB set; each emitted only by its row).
- vtgate2 against HEAD: BAD at 0x009092C0 (uOC) / 0x008B4F10 (this run); with uOC + uDG SELF_SYMBOLS as VTG_EXTRA both ??_7 read 19/19 OK (logs/vtgate2_extra.txt).
  pk_all NEQ=0. land_check pre (no-claim) PASS. EXPECTED_MOVES 4 -> agree_pdb (the three rows and 0x008B0A60 split_fixable: its two made-up `?Dtor@` lines go).
- The other 60 CCombatSequence ??_G rows keep `?ScalarDeletingDestructor@<C>@@QAEPAXI@Z` + `?Dtor@T@@QAEXXZ` (no table line): nf293's family remainder (NOTES).
