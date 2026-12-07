# runs/uFP (agent BEH49, 2026-12-07): CCombatSequence_WillForcePushLongRange's six made-up slot selves and its `??_G` 0x008B53D0 (nf293 family) -- READY (independent)

7 rows, ACCEPT 7/7 strict headers + strict leaf.

| address | slot | was (made-up free __fastcall) | now | name source | grade |
|---|---|---|---|---|---|
| 0x008B5370 | 13 | ?CCombatSequence_WillForcePushLongRange_IsToPreferSequenceWhenValid@@YI_NXZ | ?IsToPreferSequenceWhenValid@CCombatSequence_WillForcePushLongRange@@UBE_NXZ | FableWin 0x02A37870 (one PDB) | MATCH PASS |
| 0x008B5380 | 15 | ?CCombatSequence_WillForcePushLongRange_GetZone@@YIHXZ | ?GetZone@CCombatSequence_WillForcePushLongRange@@UBEKXZ | FableWin 0x02A37880 (one PDB) | MATCH PASS |
| 0x008B5390 | 6 | ?CCombatSequence_WillForcePushLongRange_IsInterruptableDueToZoneChange@@YI_NXZ | ?IsInterruptableDueToZoneChange@CCombatSequence_WillForcePushLongRange@@UBE_NXZ | FableWin 0x02A378A0 (one PDB) | MATCH PASS |
| 0x008B53A0 | 5 | ?CCombatSequence_WillForcePushLongRange_IsInterruptable@@YI_NXZ | ?IsInterruptable@CCombatSequence_WillForcePushLongRange@@UBE_NXZ | FableWin 0x02A378B0 (one PDB) | MATCH PASS |
| 0x008B53B0 | 19 | ?CCombatSequence_WillForcePushLongRange_IsToEvadeAllHits@@YI_NXZ | ?IsToEvadeAllHits@CCombatSequence_WillForcePushLongRange@@UBE_NXZ | FableWin 0x02A378C0 (one PDB) | MATCH PASS |
| 0x008B53C0 | 7 | ?CCombatSequence_WillForcePushLongRange_IsMeleeSequence@@YI_NXZ | ?IsMeleeSequence@CCombatSequence_WillForcePushLongRange@@UBE_NXZ | FableWin 0x02A378D0 (one PDB) | MATCH PASS |
| 0x008B53D0 | 0 | ?ScalarDeletingDestructor@CCombatSequence_WillForcePushLongRange@@QAEPAXI@Z | ??_GCCombatSequence_WillForcePushLongRange@@UAEPAXI@Z | Ego_d carved (one PDB) | RELOCATION_MATCH PASS |

- Header engine/CCombatSequence_WillForcePushLongRange.h (add-only): new `_VIRTUAL_MODEL` block ahead of the older `FABLE_RETAIL_CCOMBATSEQUENCE_WILLFORCEPUSHLONGRANGE`
  class. It includes the shared CCombatSequenceBase.h and turns on that class with `_ONCREATE` and a new `_OVERRIDES` list (GetName, IsInterruptable,
  IsInterruptableDueToZoneChange, IsMeleeSequence, IsToPreferSequenceWhenValid, GetZone, OnStart, IsToEvadeAllHits: slot 19 is the class's own, as in
  CCombatSequence_WillForcePush.h), plus `_INLINE_CTOR` (FableWin one PDB 0x02A377F0) on the uSG form. hdrcheck2: default and every pre-existing macro
  `=same`; the new `_VIRTUAL_MODEL` reads DIFF by design (it is the new opt-in: it turns the class on); `_OVERRIDES` / `_INLINE_CTOR` `=same`.
  Includer proof 2/2 SAME (0x00909A00, 0x00909520 keep the older macro).
- vtgate2: HEAD bindings show only the six slots BAD (logs/vtgate2.txt); with VTG_EXTRA = SELF_SYMBOLS GATE2 OK 7/7 (logs/vtgate2_extra.txt).
- T3: the six slot rows are keyed by nf324 (`port`: the header did not declare the member). T3_PULL.tsv holds the six exact lines. land_check pre
  (no-claim) PASS with T3PORT="008b5370:nf324 ... 008b53c0:nf324".
- pk_all NEQ=0 x7. Relocation symbols: ??1CCombatSequenceBase, ??3, ??_7 only. Callers: no E8/E9 site (vftable-only); no table line binds the
  old spellings (evidence/callers_scan.tsv). EXPECTED_MOVES: the 7 rows rtti_identified -> agree_pdb.
