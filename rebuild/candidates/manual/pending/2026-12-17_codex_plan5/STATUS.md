# PLAN5 Codex package 01

Base: 60b6fec959b56b9b5304715eb83f9bacd7f09e62

FullDecomp. No commits, pushes or local landings. FEEDBACK.tsv has no entries at this base. Claude runs the shared land gate in the order below. Each tracker dry run uses the same base.

## Staged, awaiting review

| Kit in landing order | Tests passed | Expected moves |
| --- | ---: | ---: |
| CX_D8_PKCTRList_1 | 35/35 | 35 |
| CX_D8_PKCTRComparators_1 | 22/22 | 22 |
| CX_D8_PKCOneShotQueue_1 | 20/20 | 20 |
| CX_D8_InstanceMailboxes_1 | 44/44 | 25 |
| CX_D9_GameCODAMath_1 | 26/26 | 20 |

97 primary names, 25 compiler unwind records and 147 distinct checked owners in completed kits. 122 records staged out of 4851. No shared headers claimed or edited.

## Assignment census

Done counts confirmed landings only. Open excludes staged records and local port holds. The small families travel with their owner units.

| Family | Assigned | Done | Staged | Open | Parked | Reason for remaining work |
| --- | ---: | ---: | ---: | ---: | ---: | --- |
| D8_standin_libpk | 880 | 0 | 95 | 761 | 24 | List size cap, morphable port and further libpk units |
| D9_standin_audio_sdk | 257 | 0 | 18 | 239 | 0 | Decoder depends on mailbox source, HRTF needs more includers |
| C9_unknown_audio_sdk | 364 | 0 | 0 | 364 | 0 | Queued |
| C8_unknown_libpk | 1054 | 0 | 9 | 1045 | 0 | Mailbox binder closure and remaining split names |
| C2_unknown_vftable | 126 | 0 | 0 | 126 | 0 | Queued |
| D2_standin_vftable | 151 | 0 | 0 | 151 | 0 | Queued |
| D12_standin_game_class_placeholder | 695 | 0 | 0 | 695 | 0 | Queued |
| D13_standin_game_named_scope | 286 | 0 | 0 | 286 | 0 | Queued |
| C11_unknown_placeholders | 220 | 0 | 0 | 220 | 0 | Queued |
| C10_unknown_unverified | 618 | 0 | 0 | 618 | 0 | Queued |
| D11_standin_scripts_einit_area | 83 | 0 | 0 | 83 | 0 | Queued |
| C4_unknown_onto_descriptive | 93 | 0 | 0 | 93 | 0 | Queued |
| A2_pdb_multi | 2 | 0 | 0 | 2 | 0 | With owner unit |
| B2_binder_signature | 1 | 0 | 0 | 1 | 0 | With owner unit |
| B5_binder_other | 3 | 0 | 0 | 3 | 0 | With owner unit |
| B6b_self_alias | 3 | 0 | 0 | 3 | 0 | With owner unit |
| B6d_self_other | 1 | 0 | 0 | 1 | 0 | With owner unit |
| B7_fixable_vft_data | 1 | 0 | 0 | 1 | 0 | With owner unit |
| C3_unknown_data | 3 | 0 | 0 | 3 | 0 | With owner unit |
| C6_unknown_std_mixed | 4 | 0 | 0 | 4 | 0 | With owner unit |
| C7_unknown_pdb_hint | 2 | 0 | 0 | 2 | 0 | With owner unit |
| E1_rtti_emit_deleting_dtor | 1 | 0 | 0 | 1 | 0 | With owner unit |
| F1_unverified_pdb_hint | 3 | 0 | 0 | 3 | 0 | With owner unit |
| **Total** | **4851** | **0** | **122** | **4705** | **24** | |

## Review and findings

- PKCTRList has 149 records. Kit 1 takes seven complete specializations. Its LEFT table lists the remaining 114. Wait for feedback before another pending kit for that unit.
- Eight pass 33 g19 refusals in the comparators now have concrete item types, key accessors and method names. See the comparator README for evidence and the pre-existing duplicate helper definitions.
- The mailbox kit preserves the existing parent and unwind alias sets. Please review SELF_MULTI_OK.tsv under PLAN5 §0.4. Only the compiler-generated slices share a parent spelling. OPTION_S.tsv records existing source includes. No new shared compilation unit is proposed.
- The queue and mailbox kits use the gate's HDR_AS_HEAD path for 15 existing warnings. No new header warning was found.
- **PKCTRMorphable held, 24 records.** All 12 parents and their 12 unwind slices matched retail and passed tests and leaf equality. Each new object gained a CString::Init copy with no retail address through the shared model. Whole-object equality failed. No held edits are staged. The libpk list kit carries LEFT and T3_ADD entries for the hold. Port the shared CString dependency with its owner before another attempt.
- HRTF factory 00c55270 needs 14 additional includers outside the proposed kit. Resolve scope first. The decoder shares 00c39130 with this mailbox kit. The static queue reaches 00c49fe0 in lane A. All remain open.
- **Next kit** is CX_D8_PKCTRList_2 once kit 1 lands. Pull FullDecomp and read FEEDBACK.tsv first. Rebuild any held or stale kit before proceeding. CX_D9_CASyncDecoder_1 follows after the mailbox landing and a fresh shared-row check for 00c47f10.

## Combined verification

The five kits replace 153 source and test files. Their owner lists are disjoint. Reapplying all five in a scratch checkout reproduced the exact union of the five EXPECTED_MOVES tables. No address gained a spelling. No name gained an additional target. All 20 binding replacements applied.

| Result | Count |
| --- | ---: |
| MATCH with test PASS | 45 |
| RELOCATION_MATCH with test PASS | 102 |
| Whole-object rename equality | 147 |
| Additional leaf equality for unchanged selves | 25 |
| New NEQ copies with combined tables applied | 0 |
| Stand-in to descriptive agreement | 94 |
| Stand-in to compiler or standard agreement | 25 |
| Unknown split to descriptive agreement | 3 |

The comparator and GameCODA math owner-only links reproduce four and one base LNK2005 errors respectively. Both end with LNK1169 at the base and after the changes. The exact duplicates are in the kit READMEs. The other three owner links succeeded. The branch comparison found no gained symbol or definer in any kit.

The source and name evidence accompanies each individual decision. The 97 names are recorded as descriptive. Three F32vec4 functions have exact SDK section matches. A search for the proposed decorated names in Ego_r, Ego_d and FableWin found no direct PDB matches.

Extract at the repository root. Run `sha256sum -c rebuild/candidates/manual/pending/2026-12-17_codex_plan5/SHA256SUMS` there. The manifest covers every file except itself. Each kit retains the original land_check.sh stub.

The combined orphan check covered 42 removed table spellings and found no uncleared definition or reference outside the owner set.
