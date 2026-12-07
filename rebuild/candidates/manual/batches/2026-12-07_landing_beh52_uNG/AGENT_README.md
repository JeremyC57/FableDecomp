# BEH52 run uNG: CCreatureAction_NymphGetHitDie::FrameUpdate 0x008C9F40 + its prototype TU 0x006F5C10 (2 rows; landing beh50 NAME_FIXES lead)

| row | what |
|---|---|
| 0x008C9F40 | port + respell: row-local CTCPhysicsBase / CWorldMap / CCombatActionBase / CCreatureActionBase / class models -> the shared headers on the sibling 0x008C9FC0 FinishAction row's prelude; engine/CCreatureAction_NymphGetHitDie.h new add-only `FABLE_RETAIL_CCREATUREACTION_NYMPHGETHITDIE_FRAMEUPDATE` (declaration only). Self `?FrameUpdate@CCreatureAction_NymphGetHitDie@@QAEXXZ` (public non-virtual) -> `?FrameUpdate@CCreatureAction_NymphGetHitDie@@UAEXXZ` (Ego_r 0x009015D0 + FableWin 0x02A2EF00; retail vftable 0x012640CC slot 56). |
| 0x006F5C10 | CCreatureActionBase::StatRegisterClass (the prototype TU that emits CCreatureAction_NymphGetHitDie's vftable): one added line, `#define FABLE_RETAIL_CCREATUREACTION_NYMPHGETHITDIE_FRAMEUPDATE`, next to the `_FINISHACTION` define BEH50 uDS added there, so the emitted slot 56 names the PDB override. Self unchanged; bytes unchanged. |

Callees now by PDB spellings: 0x006925E0 `?GetPercentageComplete@CCreatureActionBase@@QBEMXZ` (Ego_r 0x00518F30 + FableWin 0x01DB9290; was the
made-up `?GetProgress@CCombatActionBase@@QAEMXZ`), 0x00692C10 `?GetWorldMap@CCreatureActionBase@@IAEAAVCWorldMap@@XZ`, 0x0063E480
`?GetHeightZBelowPos@CWorldMap@@QBEMABVC3DVector@@@Z`, 0x00859D80 `?FrameUpdate@CCombatActionBase@@UAEXXZ`. The physics call `call [edx+78h]` is
CTCPhysicsBase slot 30 = `SetPosition(const C3DVector&)` in engine/CTCPhysicsBase.h (CTCBase's 28 slots, then GetOffsetVector /
GetOffsetVector3D); the row's made-up `SetPositionOnGround` is in no PDB set. It is a virtual call, so no symbol, and the name follows the header.

Table: 1 delete, `?GetProgress@CCombatActionBase@@QAEMXZ` -> 006925e0 (witness 008c9f40, its only emitter: grep of rebuild/src + tests). No relabel
(manifest already FrameUpdate / CCreatureAction_NymphGetHitDie). T3_PULL: none. EXPECTED_MOVES: 008c9f40 rtti_identified -> agree_pdb.

## Gates
- vland strict headers + strict leaf (logs/vland_strict.log): both RELOCATION_MATCH + test PASS (the HEAD tests, unchanged); 0x008C9F40 on the
  first attempt. Warnings: 0x006F5C10's two RELOC_NAME pair-dtor labels, as at HEAD. No RELOC_IDENTITY.
- pk_all 0x008C9F40: EQ 0 / NEQ 0 / NOADDR 3, the same as HEAD (land_check's fresh HEAD pk).
- vtgate2: 0x008C9F40's object emits no vftable (GATE2 OK). The emitter is 0x006F5C10: its HEAD object reads GATE2 BAD on its prototype
  vftables (known debt, R48-4), 1012 BAD lines with and without VTG_EXTRA; slot 56 of ??_7CCreatureAction_NymphGetHitDie is one of them (HEAD emits
  the base ?FrameUpdate@CCreatureActionBase@@MAEXXZ there). With this run's define and VTG_EXTRA=SELF_SYMBOLS.tsv: 1011 BAD lines, the slot-56
  line gone, no new BAD line (logs/vtgate2_006f5c10_{head,extra,new_extra}.txt). The rest of that vftable stays BAD as at HEAD (slot 11 Clone,
  slot 12 Initialise: the HELD 0x006F8980 lead and the class's Initialise override).
- 0x006F5C10 pk: the same pk_all run on its HEAD and new objects gives identical lines (42 EQ, 2 EQ_AMBIG, 1 NEQ, 65 NOADDR; the one NEQ is
  R48-4's `_Rb_global<bool>::_M_decrement` debt, unchanged). Its 30 Option S includers (thin rows) were regraded with the new owner at the include
  path: 30 / 30 MATCH or RELOCATION_MATCH + PASS, strict headers + strict leaf, no RELOC_IDENTITY (logs/includers_regrade.txt).
- hdrcheck2: CHANGED, default and every pre-existing macro `=same` (the new macro also `=same`: inert without _PROTOTYPE). Includer proof
  3 / 3 SAME. The header is not in BRIEF_DEF44's / DEF45's set (DEF45: DEF44's set; CWorld.h / CThingManager.h stay BEH).
- Relocation symbols (logs/relocs.txt): all PDB spellings, all bound (GetPercentageComplete by witness 008cc7a0).
- Callers (evidence/callers_scan.txt): no E8/E9 site; one imm32, the vftable slot 0x012641AC.
- land_check pre: stock stops at exactly `holds: no claim line starts with 'BEH52'`; the no-claim diagnostic copy PASSes.
