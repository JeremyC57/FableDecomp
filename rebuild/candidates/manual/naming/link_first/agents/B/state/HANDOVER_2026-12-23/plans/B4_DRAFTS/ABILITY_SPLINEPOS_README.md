# B_SH_ABILITY: vector<EHeroAbility> growth helpers and the CSplinePosParamData constructor get their real names

Account B link-first kit (B4; sheets ABILITY and SPLINEPOS_CTOR). Built with `respell_batch.py prep / build` (hand row edits; `logs/B_SH_ABILITY.tsv`, `logs/HAND.tsv`, `logs/edits.patch`).
Built at __BASE__. Gated at __GATED__.

**Problem.** Six homes are landed under stand-in names or with row-local models. Their landed callers bind the STLport and PDB names, so a link leaves the calls open.

| Home | Is now | Evidence |
|---|---|---|
| 0x005F79BD | `__uninitialized_copy<EHeroAbility*, EHeroAbility*>` | called by 0x005F9495 and 0x005F9633 |
| 0x005F8220 | `uninitialized_fill_n<EHeroAbility*, unsigned int, EHeroAbility>` | bound by the vector's fill constructor 0x005F8EC0 |
| 0x005F82FB | `__copy_backward_ptrs<EHeroAbility*, EHeroAbility*>` | its one callee is `__copy_backward<EHeroAbility*, ..>` 0x005F7C13; STLport's body verbatim. No landed caller |
| 0x005F9495 | `vector<EHeroAbility>::_M_insert_overflow` | bound by push_back 0x005F9BCD |
| 0x005F9633 | `vector<EHeroAbility>::_M_fill_insert` | bound by resize 0x005F9DF8 |
| 0x00B21A00 | `CPSCSplineBase::CSplinePosParamData::CSplinePosParamData(const CCardinalSpline&)` | Ego_r.pdb and FableWin.pdb |

STLport names are in no PDB set (both PDBs are Dinkumware builds).

**Fix.** Four of the vector homes are explicit instantiations of stlport/fable_containers.h. 0x005F82FB takes the text of the landed 0x0048563D; it only declares `__copy_backward`, because this unit's frame-pointer setting would give a copy that differs from 0x005F7C13.
0x00B21A00 is the shared engine/CPSCSplineBase.h inline constructor, so it is the same pick-any copy that DatabaseSerialise 0x00B22670 emits; a small unnamed-namespace function makes the compiler emit it.

**Callers.**
- 0x005F1B10 and 0x005F519F: the opt-ins of the home (FABLE_STLP_OUTOFLINE_UNINIT_COPY, FABLE_RETAIL_STLP_UNINIT_FILL_N_FORCEINLINE), so their copies of 0x005F9495 equal retail. 0x005F519F also takes FABLE_RETAIL_QUICK_MENU_PAIR_CONSTRUCT_PASS27, which makes its copies of
  `__uninitialized_copy<pair<long,long>*>` 0x00592D43 and `vector<pair<long,long> >::push_back` 0x005947B6 equal to retail.
- 0x005F6E40: the same two opt-ins, and `#pragma optimize("y", on)` as the last line: the template copies the compiler emits at the end of the unit have no frame pointer in retail. With it the copies of 0x005F9495, 0x005F9DF8 and 0x005F7F4C equal retail.
- 0x00B22310, 0x00B22530 and 0x00B22B40 pass the spline by reference. 0x00B22B40 emitted a copy of the constructor under the pointer form; it is now identical to the home.

**Shared header.** stlport/fable_containers.h: new opt-in FABLE_RETAIL_STLP_VECTOR_STRING_OVERFLOW_DECL, `vector<CCharString>::_M_insert_overflow` 0x00433530 declared only. Only 0x005F6E40 sets it; without it nothing changes.
Retail kept another unit's copy of 0x00433530 and of its helper 0x0044B120, with a frame pointer. One unit cannot give both that and the frameless ability copies.

**Copies.** `logs/copies.txt` (kit rows) and `logs/definers.txt` (landed definers outside the kit).

**Link order.** 0x005F79BD, 0x005F8220, 0x005F9495, 0x005F9633 and 0x00B21A00 are in LINK_BREAKING_OPEN. The others are here because a listed row needs them: 0x005F82FB calls the listed 0x005F7C13 under a stand-in name; 0x005F1B10, 0x005F519F and 0x005F6E40 hold
differing copies of 0x005F9495; 0x00B22310, 0x00B22530 and 0x00B22B40 use the constructor's pointer form.

**Row-local models.** 0x005F82FB declares two empty STLport tags (`__false_type`, `random_access_iterator_tag`): the shared header would give it the body of `__copy_backward`.

**Proof that the leaves are unchanged.** `logs/leafeq.txt`: every row's leaf against its HEAD object, and the pick-any copies that differ from retail (NEQ) at HEAD and now.

**Tests.** `logs/kit_tests.log`. New test text for 0x005F8220, because the old one modelled the old name; the pass pattern is unchanged. **Moves.** EXPECTED_MOVES.tsv.

## Landing

- Queue subject: land: B_SH_ABILITY, five vector<EHeroAbility> helpers and the spline position constructor get the names their callers use
- Body: 12 rows. The growth helpers of vector<EHeroAbility> and the CSplinePosParamData constructor no longer have stand-in names, and every landed copy of them is equal to retail.
