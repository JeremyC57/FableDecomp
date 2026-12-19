# LF4_PICKANY_2: CTCCombat::IsBlocking, CThing::IsLevelLess, CUserProfileManager::IsCameraResetting and CTCWife::IsInLoveWithHero take their PDB spellings as pick-any homes

LF4 link-first hand kit (group 2, wrong bindings). Built with `respell_batch.py prep / build --headers` (hand row edits; `logs/LF4_PICKANY_2.tsv`, `logs/edits.patch`). Built at 7b698819c3. Gated at 7b698819c3: `KIT_LF4_PICKANY_2_GATES_PASS` (`logs/land_check.log`).

**Rows (4).** 0x007331E0 `?IsBlocking@CTCCombat@@QBE_NXZ` (was `?M@C_007331e0@@QAEEXZ`), 0x004C7930 `?IsLevelLess@CThing@@QBE_NXZ` (was `?CThing_IsLevelLess@@YI_NPBVCThing@@@Z`), 0x006CF900 `?IsInLoveWithHero@CTCWife@@QBE_NXZ` (was `?IsInLoveWithHero@CTCWife@@QAEHXZ`), 0x00548690 `?IsCameraResetting@CUserProfileManager@@QBE_NXZ` (was `?fn_00548690@@YIDPAD@Z`).

**Headers.** None changed. Each row emits a body the shared class header already has (engine/CTCCombat.h, CThing.h, CUserProfileManager.h, CTCWife.h).

**Rule 3 pilot homes 12-15 of 20** (coordinator allotment, 2026-12-19): 12 0x007331E0, 13 0x004C7930, 14 0x00548690, 15 0x006CF900. Each home changes from a strong definition to pick-any selection with the anonymous-namespace address-taking scaffolding helper (EXTRA_RULES "A caller copy identical to a NODUPLICATES home", the r16 / 0x008C3510 form, as LF4_PICKANY_1).
**Copies (gate step 6b at 7b698819c3: 9 landed objects define the 4 new selves, all 9 identical pick-any copies; strong-definition pre-check 0 clashes; pk_all NEQ 0; owner link LNK2005 0).** IsBlocking: 0x007348C0, 0x00734C60. IsLevelLess: 0x004C84B0, 0x004C9120, 0x004CAA00. IsCameraResetting: 0x00873E10. IsInLoveWithHero: 0x006CFE80, 0x006CFEC0, 0x006D0630.
**Retail references.** Only direct calls (rel32); a 4-byte absolute search of Fable.exe finds no address reference to any of the four homes.
**Old views.** All four rows dropped their made-up padded or free `__fastcall` views. 0x004C7930 also clears HOLDS.tsv line 004c7930 (inline_comdat: landed objects emit pick-any copies).
**Tests.** All four rows keep their HEAD tests.

**Oracle names (1).** ORACLE_EDITS.tsv sets the auto-re-candidates name of 0x007331E0 (`_global::GetMember_byte0x63_007331e0` -> `CTCCombat::IsBlocking`).

**Link items cleared (4).** the four rows now define the spellings their callers bind (group 2 wrong bindings W_nonrow_copy_pickany): 0x007331E0, 0x004C7930, 0x00548690, 0x006CF900.

**Reservation check.** `reserved.py --kit` (stock): RESERVED_OK.

**Moves (3).** 004c7930 split_fixable -> agree_pdb; 00548690 split_fixable -> agree_pdb; 006cf900 split_fixable -> agree_pdb.

**Left.** 0 lines (LEFT.tsv).

## Landing
- Queue subject: `land: CTCCombat::IsBlocking, CThing::IsLevelLess, CUserProfileManager::IsCameraResetting and CTCWife::IsInLoveWithHero take their PDB spellings as pick-any homes, 4 rows, 3 tracker moves (LF4 kit LF4_PICKANY_2)`
- Body: `Link-first group 2: 0x007331E0, 0x004C7930, 0x00548690 and 0x006CF900 defined made-up views, so their callers bound pick-any copies in other rows. Each now emits its Ego_r/FableWin spelling from the shared header as a pick-any home (scaffolding helper; rule 3 pilot homes 12-15 of 20); every caller copy is comdat_cmp IDENTICAL. Built at 7b698819c3: 3 moves expected (split_fixable -> agree_pdb).`
