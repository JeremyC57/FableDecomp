# MC3_ENTITY_1: six entity-script factories and their small slots, plus CV_SingingStonesScript::Alloc

Missing-code kit (MC3 track, small referenced units of 256 B or less in `LEFT_SMALL.tsv`). 18 new rows, all plain C++, all graded
MATCH or RELOCATION_MATCH, tests PASS. Every name is the exact PDB spelling (Ego_r / FableWin name sets).

## Rows
| class (script) | Alloc (145 B) | other slots |
|---|---|---|
| CCROWDBANDITS (CQ_BanditCampBossBattleScript) | 0x00D0B2D0 | GetParentScript 0x00D0B370, OnPredicateFail 0x00D0B380 |
| CSpeedFriend (CQ_GuildTrainingScript) | 0x00D407C0 | GetParentScript 0x00D40860, Init 0x00D40870, OnPredicateFail 0x00D40880 |
| CBeggarBully (CV_BeggarAndChildScript) | 0x00E5B2D0 | GetParentScript 0x00E5B370, Init 0x00E5B380 |
| CLostTraderBrother (CV_LostTraderScript) | 0x00EA4FF0 | GetParentScript 0x00EA5090 |
| CTalkingTrader2 (CV_SickChildScript) | 0x00ECC960 | GetParentScript 0x00ECCA00 |
| CManWithDoorName (CV_SingingStonesScript) | 0x00ED16E0 | GetParentScript 0x00ED1780, Init 0x00ED1790 |

Plus `CV_SingingStonesScript::Alloc` 0x00ED39A0 (40 B): `return new CV_SingingStonesScript(data, game);`.

- Each Alloc is the entity factory the script's Main registers in its CEntityScriptBinding table. It is the PDB ctor inlined
  (`CEntityScriptBase(*parent.Game, me), ParentClass(...)`, then `PMasterData = data`), handed to a fresh `CCountedPointer<CEntityScriptBase>`.
  The class models come from the landed shared headers, with the same defines and includes as the landed `??_G` rows of each class.
- GetParentScript returns `&ParentClass` (reference member) or `ParentClass` (pointer member), as the header declares it.

## Headers (add-only, guarded)
- `CV_LostTraderScript.h`: opt-in `FABLE_RETAIL_CV_LOSTTRADERSCRIPT_BROTHER_ENTITY` declares the CLostTraderBrother ctor and its private
  virtual Init / OnPersist / OnPredicateFail. The final `FABLE_STATIC_ASSERT` is pinned as `FABLE_STATIC_ASSERT_AT(97, ...)` (its HEAD line),
  so the landed includers' text is unchanged (4b).
- `CV_SingingStonesScript.h`: opt-in `FABLE_RETAIL_CV_SINGINGSTONESSCRIPT_ALLOC` declares the CV_SingingStonesScript ctor and the static Alloc.
  No landed includer defines either macro.

## Gate notes
- Tracker: 17 expected moves `-` -> agree_pdb (11 small slots, 6 entity vftables; EXPECTED_MOVES.tsv).
- pk_all: EQ 18, NEQ 0. Each Alloc reaches two deleting destructors through the vftables it stores: the class's own `??_G`
  and `??_GCEntityScriptBase@@UAEPAXI@Z`. These are booked in `NOHOME_BOOK.tsv` as `addr:` shapes at the landed scalar-deleting-destructor rows
  (0x00D0B3C0, 0x00D40890, 0x00E5B390, 0x00EA5130, 0x00ECCA10, 0x00ED17B0; base 0x00CDEBF0). Each grades EQ.
  The other copies are unreached and listed in `logs/NOHOME_gained.txt`.
- reloc_bindings: the six entity vftables are bound with the Alloc as witness (TABLE_CHANGES.tsv). This follows the landed
  `??_7CBH_GangDeputy1` 0x012CA554 / 0x00D15FC0 precedent.
- vtgate2: retail has no RTTI for NScript entity classes, so vtgate2 reports "retail vftable not found" for each Alloc object
  (VT_ACCEPT.tsv, `logs/vt_<a>.expected`). The evidence tool vtnortti reads the tables from the bindings (`logs/vtnortti_<a>.txt`):
  - 00D0B2D0, 00E5B2D0, 00ECC960 and 00ED16E0: GATE2 OK, every slot OK.
  - 00D407C0 and 00EA4FF0: every slot OK, but RETAIL_LONGER is flagged. In both cases the next dword is slot 0 of the adjacent
    bound table (??_7CRaceMarker 0x012CDF44 and ??_7CLostTraderBanditSpawn 0x012EE050).

## Landing
- Queue subject: `land: MC3_ENTITY_1, six entity-script factories (Alloc) with their GetParentScript / Init / OnPredicateFail slots and CV_SingingStonesScript::Alloc, 18 rows (missing-code kit MC3_ENTITY_1)`
- Body: `The script Mains store these factories and the entity vftables name their small slots, but none had a manifest line, so the full-link probe found them unresolved. 18 new rows, all plain C++ under their PDB spellings over the shared class headers (MATCH / RELOCATION_MATCH, tests PASS). CV_LostTraderScript.h and CV_SingingStonesScript.h gain add-only opt-ins (one static assert pinned to its HEAD line). The reached deleting destructors are booked at their landed rows and grade EQ. The six entity vftables are bound with their Alloc as witness. vtgate2 has no RTTI for these classes; vtnortti reads every slot OK (VT_ACCEPT).`
