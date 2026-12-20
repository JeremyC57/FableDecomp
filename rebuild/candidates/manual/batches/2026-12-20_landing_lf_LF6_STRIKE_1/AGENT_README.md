# LF6_STRIKE_1: CCountedPointer<CCombatActionBase::CStrikeEvent>'s DeleteData and constructor become explicit instantiations of the shared header under their PDB spellings, and SetupCombatStrikeEvents stops emitting a differing deleter copy (R4b)

LF6 link-first hand kit (group 2, wrong bindings). Built with `respell_batch.py prep / build --headers` (hand row edits; `logs/LF6_STRIKE_1.tsv`, `logs/edits.patch`). Built at 70572202b1. Gated at 70572202b1: `KIT_LF6_STRIKE_1_GATES_PASS` (`logs/land_check.log`).

**Rows (2).** 0x0085B090 `?DeleteData@?$CCountedPointer@VCStrikeEvent@CCombatActionBase@@@@SIXPAX@Z` (was `?DestroyNamedBufferOwner_0085b090@@YIXPAUCNamedBufferOwner_0085b090@@@Z`), 0x0085B250 `??0?$CCountedPointer@VCStrikeEvent@CCombatActionBase@@@@QAE@PAVCStrikeEvent@CCombatActionBase@@@Z` (was `?Destroy_0085b090@@YIXPAX@Z`).

**Headers.** None changed. DeleteData takes T from engine/CCombatActionBase.h's nested CStrikeEvent (COMBAT_POSSIBLE_STRIKE; its implicit destructor runs the vector, CIntelligentPointer and CCharString destructors retail shows), with the include set of the landed 0x00856F80; the constructor uses FABLE_RETAIL_CCOUNTEDPOINTER_DELETEDATA_DECL_ONLY. The caller 0x00859A70 defines the existing opt-in FABLE_RETAIL_CCOUNTEDPOINTER_DELETEDATA_DECL_ONLY before the header (R4b).

**Route A** (coordinator ruling 2026-12-19: explicit instantiation from the shared header; not rule 3). Both probes RELOCATION_MATCH (0 differing instructions).
**Ruling R4b** (EXTRA_RULES "2026-12-19 night advisor ruling R4b"): a declaration edit in the copy row. Gate step 6b stopped the first gate: 0x00859A70's local-model pick-any copy of the deleter spelling was comdat_cmp DIFFERENT from the new self.
**Caller edit** (caller: spelling -> home; caller copy size v retail home size): 0x00859A70 CCombatActionBase::SetupCombatStrikeEvents: ?DeleteData@?$CCountedPointer@VCStrikeEvent@CCombatActionBase@@@@SIXPAX@Z -> 0x0085B090; 26 v 50 bytes.
**One hop** (coordinator ruling 2026-12-20 on R4b condition 1, R4B.tsv `via=0085b250`): the leaf's census names the constructor home 0x0085B250 (`??0?$CCountedPointer@VCStrikeEvent@CCombatActionBase@@@@QAE@PAVCStrikeEvent@CCombatActionBase@@@Z`), not the deleter. The caller's pick-any copy of that constructor stores the deleter, and the build checks that copy comdat_cmp IDENTICAL (relocation names included) to 0x0085B250's new object. 0x0085B250's own census pair for the stored deleter targets 0x0085B090. Hop: 0x00859A70 -> ctor copy = 0x0085B250 -> DeleteData 0x0085B090.
**Departed helpers** (caller, symbol, size, selection 2): 0x00859A70 ??1CStrikeEvent@CCombatActionBase@@QAE@XZ 8 bytes; 0x00859A70 ??_GCStrikeEvent@CCombatActionBase@@QAEPAXI@Z 33 bytes. Only the departed copy referenced them.
**Cause.** 0x00859A70 models CStrikeEvent locally (a CCharString member only), so its copy destroyed one string; retail's home destroys the whole nested CStrikeEvent (vector, intelligent pointer, string). Retail stores the home from this caller (census reference), so the copy was never retail's. Leaf unchanged (leafeq), the object loses only the copy and the two helpers (decl_check.rest_equal).
**Why together.** The deleter 0x0085B090 is stored only by the constructor 0x0085B250, which bound it under a free `Destroy_0085b090` stand-in; the constructor now binds the deleter's PDB spelling (HAND callee pair, LEAFEQ).
**Defined externals.** The DeleteData object also emits the inline STLport vector<CThingGameObject*> destructor COMDATs it expands (pick-any); the constructor object the CCPPointerInfo constructor.
**Tests.** The rows keep their HEAD tests.
**Gate numbers.** step 5 pk_all NEQ 0 gained (EQ 6, NOADDR 46); step 6b 3 row objects, 0 clashes, 0 HEAD debt, 2 new selves, 1 objects outside the kit define them, 1 of those copies identical; step 7d LEAFEQ PASS on 0x00859A70, 0x0085B090, 0x0085B250; step 7b owner link 0 LNK2005 gained; step 8 moves 2 expected 2.

**Oracle names (1).** ORACLE_EDITS.tsv sets the auto-re-candidates name of 0x0085B090 (`_global::DestroyNamedBufferOwner_0085b090` -> `CCountedPointer<CCombatActionBase::CStrikeEvent>::DeleteData`).

**Link items cleared (2).** group 2 wrong binding: 0x0085B250 now defines the constructor spelling its callers bind (they bound the pick-any copy in 0x00859A70); the deleter 0x0085B090 leaves its free stand-in; 0x00859A70 now references the deleter home 0x0085B090 instead of its own copy (R4b).

**Reservation check.** `reserved.py --kit` (stock): RESERVED_OK.

**Moves (2).** 0085b090 split_unknown -> agree_pdb; 0085b250 split_fixable -> agree_pdb.

**Left.** 0 lines (LEFT.tsv).

## Landing
- Queue subject: `land: CCountedPointer<CCombatActionBase::CStrikeEvent>'s DeleteData and constructor become explicit instantiations of the shared header under their PDB spellings, and SetupCombatStrikeEvents stops emitting a differing deleter copy (R4b), 2 rows, 2 tracker moves (LF6 kit LF6_STRIKE_1)`
- Body: `Link-first group 2: CCountedPointer<CCombatActionBase::CStrikeEvent>'s constructor 0x0085B250 and deleter 0x0085B090 were stand-ins over local models, so callers bound a pick-any copy in 0x00859A70. Both are now explicit instantiations of the shared header under their Ego_r spellings. Built at 70572202b1: 2 moves expected (split_fixable -> agree_pdb, split_unknown -> agree_pdb).`
