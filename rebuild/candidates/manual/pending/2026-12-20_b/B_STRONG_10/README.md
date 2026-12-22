# B_STRONG_10: five families of STLport vector helpers get their real element type, and their callers bind them

Account B link-first kit (B4, strong-copy rows, group 2: wrong binding). Built with `respell_batch.py prep / build` (hand row edits; `logs/B_STRONG_10.tsv`,
`logs/HAND.tsv`, `logs/edits.patch`). Built at 7737e0534c. Gated at 96a1733850.

**Problem.** Ten STLport helpers (`__uninitialized_copy`, `__uninitialized_fill_n`, `__destroy_aux`) carry made-up names (`UninitCopy_SPair...`, `SElem`, private namespaces) or
are reached under one, and so are the vector members that call them.
A link therefore keeps the callers' names unresolved, or a private copy, and never reaches the rows.

**Fix.** Each edited STLport row is now the explicit instantiation of the shared stlport/fable_containers.h template on its real element type, with opt-ins that already exist
(FABLE_STLP_OUTOFLINE_UNINIT_COPY / _FILL_N, FABLE_RETAIL_STLP_DESTROY_AUX_NOINLINE_FASTCALL and the like). No header edit. Homes and callers then agree on one spelling, and
every home is a pick-any COMDAT, as a template instance is in the retail build.

**Rows (21).** T is the element type. "Homes" are the helpers whose binding was wrong, "vector members" the callers that are homes themselves, "callers" the rows edited only
so that they use the right callee name. A star marks a home that is bound, not edited: it has the right name and is pick-any at HEAD already, and every copy of it in this kit is comdat_cmp IDENTICAL to it.

| Group | T and its evidence | Homes | Vector members | Callers |
|---|---|---|---|---|
| gametext_group | NGameText::CDataBankGroupEntry: CDataBank.GroupEntryBuffer (Ego_r); reserve in FableWin | 0x009CA530 0x009CAC00 | 0x009CB5C0 0x009CB790 | 0x009C8660 |
| gametext_tag | NGameText::CTextTag: CTextEntry.Tags (Ego_r); resize in Ego_r and FableWin | 0x009C9CC0 0x009CA190* | 0x009CAD20 | - |
| pair_float | std::pair<CCharString, float>: CFillEvents.Events (Ego_r) and the signature of C3DAnimationStats::GetAllEvents 0x00A50BF0; reserve in both | 0x006FB1C0 0x006FB200 | 0x006FC130 0x006FC520 0x00A55500 | 0x006FCC80 |
| skeletal_morph | CRandomAppearanceMorph::CMorphSet::CMorphSetSkeletalMorph: CMorphSet.SkeletalMorphs (Ego_r) | 0x0086AB10 0x0086AB50 | 0x0086D370 0x0086D7D0 | 0x0086B900 |
| genericvar | CGenericVar: vftable 0x0129C3E4 stored by the copies; push_back and reserve of vector<CGenericVar> in both | 0x009EE0A0 0x009EE100 | 0x009EFA50 | - |

**Self changes: 15 of 21 rows.** SELF_SYMBOLS.tsv has the list. The element types come from both PDBs (member types and the vector instances they hold) and from the callers, as the table
says. The STLport internals (`__uninitialized_copy`, `_M_insert_overflow` and so on) are in no PDB name set, because the PDB builds use Dinkumware; their spelling is the one the shared
header emits, as in the rows landed before. So there is no DESCRIPTIVE line. Several bodies have byte twins with another element type; only the callers separate them.

**Rows that keep their text, with small edits.**
- 0x009C8660: the group range destroy is now `std::__destroy_aux`. The text-entry range keeps its HEAD name (0x009CABC0 is not in this kit).
- 0x0086B900: the local vector gets its allocator argument and the protected member.
- 0x006FCC80: a made-up body of `_M_insert_overflow` (a stand-in that would have taken the home's name) is removed; the shared header supplies the real one.

**Row count.** The kit was built with 39 rows first (the plan's 41, plus 0x009EE0A0 and 0x009EE100, less four homes that need no edit). Step 6b, run alone, found clashes in five families and at 0x00A55880, so
those 18 rows wait for later kits: composite_blend, input_package, pair_long, both weapontrail families, and 0x00A55880.

**What agrees from outside the kit.** Four landed rows already bind four of these rows under the new spellings: 0x009C87C0 (0x009CAC00), 0x009CAF60 (0x009CAD20),
0x009EFDF0 (0x009EFA50) and 0x00A50BF0 (0x00A55500). For genericvar, A's LF22_TINST_X1 lists the spellings it expects at 0x009EFA50 (`logs/HAND.tsv` there); they are the ones used here.

**Not touched.** 0x00A55880 keeps its HEAD name for 0x006FC130, so that table line stays. The element copy constructor and `_M_clear` of the pair_float vector (0x006FBE60) are called under the shared-header spelling.

**Link order.** Rows not listed in LINK_BREAKING_OPEN are here because a listed home needs its caller to change with it: 0x009CB790 (calls 0x009CB5C0), 0x006FC520 and 0x006FCC80 (call 0x006FC130), 0x0086B900 and
0x0086D7D0 (call 0x0086D370). All other rows are listed.

**Proof that the leaves are unchanged.** `logs/leafeq.txt`: every row's leaf against its HEAD object, with the renames of LEAFEQ.tsv, and the pick-any copies that differ from retail
(NEQ) at HEAD and now. Every row grades as at HEAD.
**Copies.** `logs/copies.txt`: comdat_cmp of every copy of a home's symbol in a caller of this kit against the home's own object. `logs/strongdef.log`: gate step 6b run alone, which
compares each new self with the copy that every landed definer emits.

**Tests.** `logs/kit_tests.log`. No test text changes.
**Moves.** EXPECTED_MOVES.tsv.

## Landing

- Queue subject: land: B_STRONG_10, five families of STLport vector helpers on their real element types
- Body: 21 rows. Ten STLport vector helpers and the vector members that call them become explicit instantiations of the shared templates on their real element types, so homes and callers share one spelling.
