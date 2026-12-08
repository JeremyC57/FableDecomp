# Header overlay for 0x006AA720 CThingPlayerCreature::SetPlayerCreatureActionForMelee (B12A, 2026-12-08)
Each file is the CURRENT repo header plus one additive, declaration-only opt-in (default branch token-identical; pin_asserts.py run).
| header | opt-in | evidence |
|---|---|---|
| engine/CCombatAction_StabThing.h | FABLE_RETAIL_CCOMBATACTION_STABTHING_CTOR (inside the _VIRTUAL_MODEL class) | Ego_r.pdb 0x00843680 ??0CCombatAction_StabThing@@QAE@AAVCThingCreatureBase@@AAVCThing@@@Z; retail `push 120h ; call operator new` then `call 0x0087FDF0` (0x006AAA9A..0x006AAAAF) |
| engine/CCombatAction_KickThingOnGround.h | FABLE_RETAIL_CCOMBATACTION_KICKTHINGONGROUND_CTOR (inside the _VIRTUAL_MODEL class) | Ego_r.pdb 0x00843590 ??0CCombatAction_KickThingOnGround@@QAE@AAVCThingCreatureBase@@AAVCThing@@@Z, bound at 0x0087FD20 (reloc_bindings); the header's MELEE-base branch declares the same ctor; retail `push 130h` + `call 0x0087FD20` |
| engine/CCreatureAction_InterruptableMidAttackAutoTurn.h | FABLE_RETAIL_CCREATUREACTION_INTERRUPTABLEMIDATTACKAUTOTURN_CTORS (inside the _VIRTUAL_MODEL class) | Ego_r.pdb 0x008408E0 / 0x008409C0 (both ctors, mangled names in the header comment); retail `push 12Ch` + `call 0x0087CDF0` / `call 0x0087CEC0`; FableWin 0x01DEED50 calls both |
The VIRTUAL_MODEL branches already give the class, size and base; they lacked only the constructors this row calls.
