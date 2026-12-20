# LF6_QCARD_3: CTCQuestCard::IsCore takes its PDB name at 0x00702280 as a pick-any home on the shared quest-card header

LF6 link-first hand kit (group 2, wrong bindings). Built with `respell_batch.py prep / build --headers` (hand row edits; `logs/LF6_QCARD_3.tsv`, `logs/edits.patch`). Built at 01d78d3928. Gated at 01d78d3928: `KIT_LF6_QCARD_3_GATES_PASS` (`logs/land_check.log`).

**Rows (1).** 0x00702280 `?IsCore@CTCQuestCard@@QBE_NXZ` (was `?CTCQuestCard_IsCore@@YI_NPAVCTCQuestCard@@@Z`).

**Headers.** None changed: engine/CTCQuestCard.h's ACCESSORS opt-in already declares `bool IsCore() const` (0x00702280). The row defines it `inline` out of class.

**Rule 3 home** (RULE 3 CONFIRMED by the coordinator, EXTRA_RULES status line f7887154cc; form (a): inline + address-of scaffolding helper in the row, the r16 / 0x008C3510 form as LF4_PICKANY_2).
**Homes** (address, class, form, copies retired): 0x00702280, CTCQuestCard::IsCore, form (a) inline + address-of scaffolding helper in the row; copies retired: none (IsOptional 0x007022C0 keeps its pick-any copy, comdat_cmp IDENTICAL to the home).
**Copy (comdat_cmp IDENTICAL: selection 2, bytes, relocation names).** IsOptional 0x007022C0 emits a pick-any copy of ?IsCore@CTCQuestCard@@QBE_NXZ (its inline IsCore, which retail expands there for the block order); a strong home would clash at gate step 6b.
**Was.** The made-up free `?CTCQuestCard_IsCore@@YI_NPAVCTCQuestCard@@@Z` over a local view (lead from LF5 via the coordinator, 2026-12-20).
**Grade.** MATCH (0 differing instructions), on LF5's 0x007022E0 define set.
**Tests.** The row keeps its HEAD test.
**Gate numbers.** step 5 pk_all NEQ 0 gained (EQ 0, NOADDR 2); step 6b 1 row objects, 0 clashes, 0 HEAD debt, 1 new selves, 1 objects outside the kit define them, 1 of those copies identical; step 7d LEAFEQ PASS on 0x00702280; step 7b owner link 0 LNK2005 gained; step 8 moves 1 expected 1.

**Link items cleared (1).** group 2 wrong binding W_nonrow_copy_pickany: 0x00702280 now defines the spelling its eight callers bind (they bound the pick-any copy in 0x007022C0).

**Reservation check.** `reserved.py --kit` (stock): RESERVED_OK.

**Moves (1).** 00702280 split_fixable -> agree_pdb.

**Left.** 0 lines (LEFT.tsv).

## Landing
- Queue subject: `land: CTCQuestCard::IsCore takes its PDB name at 0x00702280 as a pick-any home on the shared quest-card header, 1 rows, 1 tracker moves (LF6 kit LF6_QCARD_3)`
- Body: `Link-first group 2: 0x00702280 defined a made-up free-function view, so callers of CTCQuestCard::IsCore bound IsOptional 0x007022C0's pick-any copy. The row now emits the Ego_r/FableWin spelling on engine/CTCQuestCard.h as a pick-any home (scaffolding helper, owner rule 3); the copy is comdat_cmp IDENTICAL. Built at 01d78d3928: 1 moves expected (split_fixable -> agree_pdb).`
