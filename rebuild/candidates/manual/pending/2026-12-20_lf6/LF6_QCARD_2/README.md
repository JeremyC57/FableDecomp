# LF6_QCARD_2: CTCQuestCard::IsExclusive takes its PDB name at 0x007022A0 on the shared quest-card header

LF6 link-first hand kit (group 2, wrong bindings). Built with `respell_batch.py prep / build --headers` (hand row edits; `logs/LF6_QCARD_2.tsv`, `logs/edits.patch`). Built at b22f3c5c5f. Gated at b22f3c5c5f: `KIT_LF6_QCARD_2_GATES_PASS` (`logs/land_check.log`).

**Rows (1).** 0x007022A0 `?IsExclusive@CTCQuestCard@@QBE_NXZ` (was `?IsCore_2@@YI_NPAUQCard@@@Z`).

**Headers.** engine/CTCQuestCard.h gains the guarded add-only opt-in `FABLE_RETAIL_CTCQUESTCARD_ISEXCLUSIVE` inside the ACCESSORS block: the declaration `bool IsExclusive() const` (Ego_r.pdb 0x00723DC0 + FableWin.pdb 0x02554800). No layout change; no other includer defines the macro.

**Lead** from LF5 via the coordinator (2026-12-20): 0x007022A0 was the made-up free `?IsCore_2@@YI_NPAUQCard@@@Z` over a local QCard view; LF5_QCARD_1 put IsVignette 0x007022E0 on the same header (ISVIGNETTE opt-in), the pattern followed here.
**Grade.** MATCH (0 differing instructions), the define set of LF5's 0x007022E0 row.
**Binding.** The one reloc_bindings line at 0x007022A0 is the caller 0x004B0540's made-up `?SubCheck@@YI_NPAUSubNode@@@Z`; it stays an alias line (that caller's own model).
**Not in this kit.** IsCore 0x00702280: IsOptional 0x007022C0 emits a pick-any copy of ?IsCore@CTCQuestCard@@QBE_NXZ (its inline IsCore, needed for its block order), so a strong IsCore home would clash at gate step 6b; that home is the rule-3 pick-any shape and waits for RULE 3 CONFIRMED.
**Oracle name.** The auto-re-candidates name CTCQuestCard::IsCore at 0x007022A0 becomes CTCQuestCard::IsExclusive (one address, one name: IsCore is 0x00702280).
**File name.** The row keeps CTCQuestCard_IsCore_007022a0.cpp (no file renames this round, NAME-R1).
**Tests.** The row keeps its HEAD test.
**Tracker move.** 0x007022A0 goes split_unknown -> split_fixable: the row now defines the PDB name `?IsExclusive@CTCQuestCard@@QBE_NXZ`; the caller 0x004B0540's made-up `?SubCheck@@YI_NPAUSubNode@@@Z` alias stays (that caller's own model), so the address keeps two spellings.
**Gate numbers.** step 5 pk_all NEQ 0 gained (EQ 0, NOADDR 1); step 6b 1 row objects, 0 clashes, 0 HEAD debt, 1 new selves, 0 objects outside the kit define them, 0 of those copies identical; step 7d LEAFEQ PASS on 0x007022A0; step 7b owner link 0 LNK2005 gained; step 8 moves 1 expected 1.

**Oracle names (1).** ORACLE_EDITS.tsv sets the auto-re-candidates name of 0x007022A0 (`CTCQuestCard::IsCore` -> `CTCQuestCard::IsExclusive`).

**Link items cleared (1).** none from groups 1-3 (a naming fix): the address now defines its PDB member spelling; its one caller binding (0x004B0540's made-up SubCheck) stays an alias line.

**Reservation check.** `reserved.py --kit` (stock): RESERVED_OK.

**Moves (1).** 007022a0 split_unknown -> split_fixable.

**Left.** 0 lines (LEFT.tsv).

## Landing
- Queue subject: `land: CTCQuestCard::IsExclusive takes its PDB name at 0x007022A0 on the shared quest-card header, 1 rows, 1 tracker moves (LF6 kit LF6_QCARD_2)`
- Body: `0x007022A0 was a made-up free function `IsCore_2` over a local view. By Ego_r's member order and its body (the def's IsExclusive flag at +0x5A) it is CTCQuestCard::IsExclusive, now defined on engine/CTCQuestCard.h through a guarded declaration opt-in, MATCH. Built at b22f3c5c5f: 1 moves expected (split_unknown -> split_fixable).`
