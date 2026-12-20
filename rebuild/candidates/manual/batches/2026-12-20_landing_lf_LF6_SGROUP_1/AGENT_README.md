# LF6_SGROUP_1: CContextSensitiveItemDef::TargetCreatureLikelyToReactToDeed calls CThingAICreature::IsStateGroupPresentAndEnabled under its PDB name

LF6 link-first hand kit (group 2, wrong bindings). Built with `respell_batch.py prep / build --headers` (hand row edits; `logs/LF6_SGROUP_1.tsv`, `logs/edits.patch`). Built at e6ad5f718d. Gated at e6ad5f718d: `KIT_LF6_SGROUP_1_GATES_PASS` (`logs/land_check.log`).

**Rows (1).** 0x008302C0 `?IsStateGroupPresentAndEnabled@CThingAICreature@@QBE_NABVCCharString@@@Z` (was `?`).

**Headers.** None changed. The row-local CThingAICreature model's declaration is respelt (no layout change).

**Lead** (coordinator, from LF5_AISTATE_1): 0x008508B0 bound the made-up ?IsInScriptGroup@CThingAICreature@@QBE_NABVCCharString@@@Z at 0x008302C0, whose row now defines its PDB name.
**Edit.** The local CThingAICreature model's declaration and the one call site take the PDB name (the row models CThing locally; engine/CThingAICreature.h is not includable over its local CThing). OBJEQ_RENAME PASS (1 map line, 13 sections, 17 symbols): the object differs only in that relocation name.
**Tests.** The row keeps its HEAD test.
**Gate numbers.** step 5 pk_all NEQ 0 gained (EQ 1, NOADDR 9); step 6b 1 row objects, 0 clashes, 0 HEAD debt, 0 new selves, 0 objects outside the kit define them, 0 of those copies identical; step 7c OBJEQ_RENAME PASS; step 7b owner link 0 LNK2005 gained; step 8 moves 1 expected 1.

**Link items cleared (1).** group 3: the made-up spelling ?IsInScriptGroup@CThingAICreature@@QBE_NABVCCharString@@@Z leaves; 0x008508B0 binds the PDB spelling the landed row 0x008302C0 defines.

**Reservation check.** `reserved.py --kit` (stock): RESERVED_OK.

**Moves (1).** 008302c0 split_fixable -> agree_pdb.

**Left.** 0 lines (LEFT.tsv).

## Landing
- Queue subject: `land: CContextSensitiveItemDef::TargetCreatureLikelyToReactToDeed calls CThingAICreature::IsStateGroupPresentAndEnabled under its PDB name, 1 rows, 1 tracker moves (LF6 kit LF6_SGROUP_1)`
- Body: `Link-first: after LF5_AISTATE_1 gave 0x008302C0 its PDB name, TargetCreatureLikelyToReactToDeed 0x008508B0 still called it under the made-up IsInScriptGroup. Its row-local declaration now carries the PDB name; the object differs only in that relocation name. Built at e6ad5f718d: 1 moves expected (split_fixable -> agree_pdb).`
