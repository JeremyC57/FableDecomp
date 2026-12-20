# LF6_PKHOME_1: CUserProfileManager::GetShowTargetingStatus and CTCInventoryAbilities::GetNumAssignedReceivedAbilities take their PDB names as pick-any homes on their shared headers

LF6 link-first hand kit (group 2, wrong bindings). Built with `respell_batch.py prep / build --headers` (hand row edits; `logs/LF6_PKHOME_1.tsv`, `logs/edits.patch`). Built at 01d78d3928. Gated at 01d78d3928: `KIT_LF6_PKHOME_1_GATES_PASS` (`logs/land_check.log`).

**Rows (2).** 0x00548740 `?GetShowTargetingStatus@CUserProfileManager@@QBE_NXZ` (was `?IsShowingTargetingStatus@CUserProfileManager_Retail@@QAE_NXZ`), 0x005EE146 `?GetNumAssignedReceivedAbilities@CTCInventoryAbilities@@QBEJXZ` (was `?GetNumAssignedReceivedAbilities@CTCInventoryAbilities_Retail@@QBEJXZ`).

**Headers.** None changed. engine/CUserProfileManager.h already defines GetShowTargetingStatus in class (FABLE_RETAIL_CUSERPROFILEMANAGER_ORIGINAL_TARGETING_QUERY + _TARGETINGSTATUS); engine/CTCInventoryAbilities.h declares GetNumAssignedReceivedAbilities (AVAILABILITY opt-in) and the row defines it inline out of class.

**Rule 3 homes** (RULE 3 CONFIRMED by the coordinator, f7887154cc; form (a): inline + address-of scaffolding helper in the row, the r16 / 0x008C3510 form as LF4_PICKANY_2 and the landed sibling 0x00548690). From LF4's PICKANY_HOMES_PENDING (copies SAME as retail, pick-any).
**Homes** (address, class, form, copies retired):
  - 0x00548740, CUserProfileManager::GetShowTargetingStatus, form (a) (the header's in-class body); copies retired: none (0x0064BFBA keeps its pick-any copy, comdat_cmp IDENTICAL).
  - 0x005EE146, CTCInventoryAbilities::GetNumAssignedReceivedAbilities, form (a) (the row's inline out-of-class body, the text SetAbilityAsAvailable 0x005F6BD6 expands); copies retired: none (0x005F6BD6 keeps its pick-any copy, comdat_cmp IDENTICAL).
**Was.** 0x00548740: the made-up CUserProfileManager_Retail::IsShowingTargetingStatus on a local view. 0x005EE146: the made-up CTCInventoryAbilities_Retail view.
**Grade.** Both MATCH (0 differing instructions); comdat_cmp pre-check v the callers' HEAD copies: IDENTICAL.
**Batch size.** Two homes: the other PICKANY_HOMES_PENDING lines of this shape are constructors / destructors (no address-of helper), sel-1 copies, or held (identical_bytes, icf_or_shared_target, decisions_check).
**Oracle name.** 0x00548740's auto-re-candidates name IsCameraResetting (the sibling's) becomes CUserProfileManager::GetShowTargetingStatus.
**Tests.** The rows keep their HEAD tests.
**Gate numbers.** step 5 pk_all NEQ 0 gained (EQ 0, NOADDR 5); step 6b 2 row objects, 0 clashes, 0 HEAD debt, 2 new selves, 2 objects outside the kit define them, 2 of those copies identical; step 7d LEAFEQ PASS on 0x00548740, 0x005EE146; step 7b owner link 0 LNK2005 gained; step 8 moves 2 expected 2.

**Oracle names (1).** ORACLE_EDITS.tsv sets the auto-re-candidates name of 0x00548740 (`IsCameraResetting` -> `CUserProfileManager::GetShowTargetingStatus`).

**Link items cleared (2).** group 2 wrong bindings W_nonrow_copy_pickany 0x00548740 and 0x005EE146: the rows now define the spellings their callers bind (they bound the pick-any copies in 0x0064BFBA / 0x005F6BD6).

**Reservation check.** `reserved.py --kit` (stock): RESERVED_OK.

**Moves (2).** 00548740 split_fixable -> agree_pdb; 005ee146 split_fixable -> agree_pdb.

**Left.** 0 lines (LEFT.tsv).

## Landing
- Queue subject: `land: CUserProfileManager::GetShowTargetingStatus and CTCInventoryAbilities::GetNumAssignedReceivedAbilities take their PDB names as pick-any homes on their shared headers, 2 rows, 2 tracker moves (LF6 kit LF6_PKHOME_1)`
- Body: `Link-first group 2: two accessor rows defined made-up names on local views, so their callers bound pick-any copies. They now emit the PDB spellings on the shared headers as pick-any homes (owner rule 3, form (a)); the caller copies are comdat_cmp IDENTICAL. Built at 01d78d3928: 2 moves expected (split_fixable -> agree_pdb).`
