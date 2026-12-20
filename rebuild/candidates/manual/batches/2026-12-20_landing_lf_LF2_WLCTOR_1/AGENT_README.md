# LF2_WLCTOR_1 — CCreatureAction_BuildUpWillLightningSpell ctor respelt by reference

Clears HOLDS `008bcb80` (self_respell; the MC2_WL_1 NAME_FIXES line).

| Address | Old leaf | New leaf | Grade |
|---|---|---|---|
| 0x008BCB80 | `??0CCreatureAction_BuildUpWillLightningSpell@@QAE@PAVCThingCreatureBase@@@Z` | `??0CCreatureAction_BuildUpWillLightningSpell@@QAE@AAVCThingCreatureBase@@@Z` | RELOCATION_MATCH |
| 0x007A2640 | `?FrameUpdate@CTCWillLightning@@UAEXXZ` (unchanged) | same; its four constructor calls pass `*m_cbpPlayer.Get()` and link to the new spelling | RELOCATION_MATCH |

Evidence for the name: Ego_r.pdb 0x008F51B0 and FableWin.pdb 0x02A1EB60 both spell
`??0CCreatureAction_BuildUpWillLightningSpell@@QAE@AAVCThingCreatureBase@@@Z` (creature by reference).
A reference parameter is pushed as the pointer, so the bytes are unchanged on both rows.

Changes:
- Self row 0x008BCB80: the parameter becomes `CThingCreatureBase&`. The row is also ported off its local CSoundPair / CCombatActionBase / CCreatureAction_BuildUpWillLightningSpell models onto the shared headers, which the strict regrade requires (HEADER_POLICY). It uses the define / include set of the sibling 0x008BCBE0 Release ctor with this class's VIRTUAL_MODEL + VM_CTOR opt-ins. Still RELOCATION_MATCH.
- Caller row 0x007A2640: the four `CCreatureAction_BuildUpWillLightningSpell(m_cbpPlayer.Get())` calls become `(*m_cbpPlayer.Get())`, and the callee comment line is updated.
- `CCreatureAction_BuildUpWillLightningSpell.h`: the `FABLE_RETAIL_CCREATUREACTION_BUILDUPWILLLIGHTNINGSPELL_VM_CTOR` declaration takes a reference. One comment line is added; no comment line is deleted or merged. The layout is unchanged and the size assert stays pinned at AT(29). 0x007A2640 is the only consumer of the opt-in.
- RESIDUAL_OK: the census hits for the old symbol's `Class::Method` outside the kit are copy-constructor uses: 0x008BE090 (row and test) and 0x008BE960 Clone.

No new homes, no pilot slot, one tracker move expected (below). No retail bug.

Tracker move (EXPECTED_MOVES.tsv): 0x008BCB80 agree_unverified -> agree_pdb.

Gated at cea980d23e (KIT_LF2_WLCTOR_1_GATES_PASS: step 5 pk_all NEQ 0; step 6b 0 clashes; owner link 0 LNK2005 gained; step 8 moves 1 expected 1).

## Landing
- Queue subject: `land: respell the CCreatureAction_BuildUpWillLightningSpell creature constructor by reference as both PDBs spell it`
- Body: `0x008BCB80 now carries ??0CCreatureAction_BuildUpWillLightningSpell@@QAE@AAVCThingCreatureBase@@@Z (Ego_r 0x008F51B0 + FableWin 0x02A1EB60); its caller 0x007A2640 and the VM_CTOR declaration are respelt with it. Both rows stay RELOCATION_MATCH. Clears HOLDS 008bcb80.`
