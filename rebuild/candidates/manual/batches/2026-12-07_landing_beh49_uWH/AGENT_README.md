# runs/uWH (agent BEH49, 2026-12-07): the Whisper IsValid slot selves and their two CCombatSequence `??_G` rows (nf293 family) -- READY (independent)

4 rows, ACCEPT 4/4 strict headers + strict leaf.

| address | was | now | name source | grade |
|---|---|---|---|---|
| 0x00908D80 | ?CCombatSequenceWhisperAttackBigCombo_IsValid@@YIEPAUS@@@Z (made-up free __fastcall) | ?IsValid@CCombatSequenceWhisperAttackBigCombo@@UBE_NXZ | Ego_r 0x0092F2F0 + FableWin 0x02B43FC0 | MATCH PASS (HEAD test) |
| 0x00908D90 | ?CCombatSequenceWhisperAttack360_IsValid@@YIEPAUS@@@Z (made-up free __fastcall) | ?IsValid@CCombatSequenceWhisperAttack360@@UBE_NXZ | Ego_r 0x0092F300 + FableWin 0x02B442B0 | MATCH PASS (HEAD test) |
| 0x008B4AE0 | ?ScalarDeletingDestructor@CCombatSequenceWhisperAttackBigCombo@@QAEPAXI@Z | ??_GCCombatSequenceWhisperAttackBigCombo@@UAEPAXI@Z | FableWin only (one PDB) | RELOCATION_MATCH PASS |
| 0x008B4B60 | ?ScalarDeletingDestructor@CCombatSequenceWhisperAttack360@@QAEPAXI@Z | ??_GCCombatSequenceWhisperAttack360@@UAEPAXI@Z | Ego_d carved only (one PDB) | RELOCATION_MATCH PASS |

- The target flag test: `GetTarget().GetTypeFlags() & 0x20` (the inline FableWin accessors ?GetTarget@CCombatSequenceBase@@IBEABVCThingCreatureBase@@XZ
  0x02A39400 and ?GetTypeFlags@CThing@@QBEKXZ 0x01900150; ThingTypeFlags is +0x6C retail, Target +0x20 retail). No PDB set has a named member for the
  0x20 bit (CThing / CThingCreatureBase / CThingPlayerCreature Is*, IsThingOfType: searched in all three sets), so the test stays the literal mask the
  landed rows use (0x00846DD0, 0x008597A0, ...: "bit 0x20: the hero"). Only the `if (..) return false; return true;` spelling gives retail's byte load
  (`return !(..)` / `== 0` keep a dword load; trial log in NOTES).
- The `??_G` rows use the uSG form (genG.py: `_INLINE_CTOR` + unnamed-namespace helper). Their vftables carry slot 12 = the two IsValid rows above,
  so vtgate2 is BAD only on those two slots against HEAD's bindings (logs/vtgate2.txt) and OK 4/4 with VTG_EXTRA = SELF_SYMBOLS (logs/vtgate2_extra.txt).
- T3: both IsValid rows are keyed by nf324 (`port`, "the body uses sequence typed `S*`"). This run ports them: T3_PULL.tsv holds the two exact lines.
  land_check pre (no-claim) PASS with T3PORT="00908d80:nf324 00908d90:nf324" (the local copy's switch; the coordinator retires the two lines before pre).
- Headers: CCombatSequenceWhisperAttackBigCombo.h / CCombatSequenceWhisperAttack360.h (`_INLINE_CTOR`, add-only; one moved assert pinned). hdrcheck2
  every macro `=same`; includer proof 6/6 SAME. pk_all NEQ=0 x4. Relocation symbols: ??1CCombatSequenceBase, ??3 (operator delete), ??_7 only.
- Callers: no retail E8/E9 site targets any of the four (vftable-only); no other landed source names the old spellings (evidence/callers_scan.tsv).
- No table line: the old made-up selves are bound by no reloc_bindings line. EXPECTED_MOVES: the 4 rows rtti_identified -> agree_pdb.
