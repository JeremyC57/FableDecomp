# B_STRONG_12: four more families of STLport vector helpers get their real element type, and their callers bind them

Account B link-first kit (B4, strong-copy rows, group 2: wrong binding). Built with `respell_batch.py prep / build` (hand row edits; `logs/B_STRONG_12.tsv`,
`logs/HAND.tsv`, `logs/edits.patch`). Built at 96fc459b30 with B_STRONG_10 applied. Gated at b8320c0978 with B_STRONG_10 applied.

**Problem.** Seven STLport helpers carry made-up names (`UninitCopy_...`, `SElem`, private namespaces) or are reached under one, and so are the vector members that call them.
These are the rows that B_STRONG_10 had to leave out: a landed caller of each family emitted a copy of `_M_insert_overflow` (or of `__copy`) that differs from the home.
A link therefore keeps the callers' names unresolved, or a private copy, and never reaches the rows.

**Fix.** Each edited STLport helper row is now the explicit instantiation of the shared stlport/fable_containers.h template on its real element type, with opt-ins that already exist
(FABLE_STLP_OUTOFLINE_UNINIT_COPY / _FILL_N, FABLE_RETAIL_STLP_DESTROY_AUX_NOINLINE_FASTCALL and the like). No header edit. Homes and callers then agree on one spelling, and
every home is a pick-any COMDAT, as a template instance is in the retail build.

**Rows (18).** T is the element type. "Homes" are the helpers whose binding was wrong, "vector members" the callers that are homes themselves, "callers" the rows edited only
so that they use the right callee name. A star marks a home that is bound, not edited: it has the right name and is pick-any at HEAD already, and every copy of it in this kit is comdat_cmp IDENTICAL to it.

| Group | T and its evidence | Homes | Vector members | Callers |
|---|---|---|---|---|
| input_package | CInputEventPackage: CInputManager.LoadedEventPackages (Ego_r); push_back and reserve in both PDBs | 0x009F6C00 0x009F6C90 0x009F6E00 | 0x009F6ED0 0x009F6FE0 | 0x009F5C80 0x009F69B0 |
| pair_long | std::pair<CCharString, long>: reserve in Ego_r and FableWin; reached from CTCWife::OnSerialise 0x006D2BD0 | 0x006D3770* 0x006D37B0 | 0x006D4680 0x006D4750 0x006D4970 | 0x006D2BD0 |
| weapontrail_points | std::pair<C3DVector, C3DVector>: signature of CTCWeaponTrail::GetLastWeaponTrailPoints 0x0076E4D0 | 0x0076F780 0x0076F7D0 | 0x007700D0 | 0x0076E4D0 |
| pair_float (rest) | std::pair<CCharString, float>: signature of C3DAnimationStats::GetAllEvents 0x00A50BF0 (both PDBs) | 0x00A55880 |  | 0x00A50BF0 |

**Self changes: 12 of 18 rows.** SELF_SYMBOLS.tsv has the list. The element types come from both PDBs (member types and the vector instances they hold) and from the callers, as the table
says. The STLport internals (`__uninitialized_copy`, `_M_insert_overflow` and so on) are in no PDB name set, because the PDB builds use Dinkumware; their spelling is the one the shared
header emits, as in the rows landed before. So there is no DESCRIPTIVE line. Several bodies have byte twins with another element type; only the callers separate them.

**This kit lands after B_STRONG_10.** It uses the name `_M_clear` of vector<pair<CCharString, long> > for 0x006D45C0; 0x00A55500, a row of B_STRONG_10, gives that name up.

**The callers that emitted a different copy.** Each now emits a copy that is comdat_cmp IDENTICAL to the home (`logs/copies.txt`, `logs/strongdef.log`).
- 0x006D2BD0: the existing opt-in FABLE_RETAIL_STLP_VECTOR_OVERFLOW_DECL_ONLY. The row only calls `_M_insert_overflow`, so it now holds no copy of it (nor of the one for CCharString, which differed from 0x00433530 at HEAD).
- 0x0076E4D0: the two existing opt-ins for out-of-line `__uninitialized_copy` / `_fill_n`, as retail calls them. Nothing else changes.
- 0x00A50BF0: the row had a whole local namespace `std` (about 40 lines). It now uses the shared stlport/fable_containers.h, stlport/fable_map.h and engine/C3DAnimationStats.h, with opt-ins that exist. No header edit.
- 0x00A55880: `pair` is a struct, the value is float and the iterator is the const one: the spelling its landed caller 0x00A50BF0 already binds.

**0x009F69B0 lands in its compiler-generated form.** The four conditions of the owner decision of 2026-12-19:
1. PDB flag: the type records of Ego_r.pdb and FableWin.pdb both list the copy constructor of CInputEventPackage as compiler-generated (compgen=1); its three other constructors have compgen=0.
2. Retail bytes: 0x009F69B0 copies every member once, in member order (Events through its copy constructor 0x009F66A0, then TimeStamp, Checksum, MousePos, JoystickPos), and does nothing else.
3. Match: it grades as at HEAD, 79 bytes, leaf equal. The copies its callers emit are comdat_cmp IDENTICAL to it.
4. Name: `??0CInputEventPackage@@QAE@ABV0@@Z` is the row's own name at HEAD already; it does not change.
The instantiation in that row only makes the compiler emit the constructor. It is scaffolding, not retail.

**Other row edited by hand.** 0x009F5C80 (~CInputManager): the package range destroy is now `std::__destroy_aux`.

**One caller left under an old name.** 0x009F5D70 (CInputManager::LoadAllEventPackages) binds push_back 0x009F6FE0 as a member of a local `CInputEventPackageVector`. It did not match the old self either.
The row now has a proven name, so its status goes from split_unknown to split_fixable (EXPECTED_MOVES.tsv). The caller is not claimed for this kit.

**Not touched.** The self of 0x009F66A0 (no allocator argument) differs from the shared-header spelling under which these rows call it, as it did at HEAD.

**Link order.** Five rows are not listed in LINK_BREAKING_OPEN. A listed row needs each: 0x009F5C80 calls 0x009F6E00, 0x006D4970 calls 0x006D4750, and
0x006D2BD0, 0x0076E4D0 and 0x00A50BF0 emit the copies described above. All other rows are listed.

**Still open.** soulswave (0x00F27BC0, 0x00F27D50): the visible `_Construct` body brings a copy of the constructor 0x00F28BA0, which is a strong definition, and a deleting destructor without an address, so it needs a header opt-in that only declares `_Construct`. weapontrail_strings (0x0076F700, 0x007704A0, 0x0076EB00): 0x0076EB00 emits copies of `_M_insert_overflow` for two element types that need opposite settings, so it needs a header opt-in for one element type. composite_blend (0x006CB010, 0x0070A570) follows after the CTCHEROMORPH kit, which holds 0x005BA48A.

**Proof that the leaves are unchanged.** `logs/leafeq.txt`: every row's leaf against its HEAD object, with the renames of LEAFEQ.tsv, and the pick-any copies that differ from retail
(NEQ) at HEAD and now. Every row grades as at HEAD.
**Copies.** `logs/copies.txt`: comdat_cmp of every copy of a home's symbol in a caller of this kit against the home's own object. `logs/strongdef.log`: gate step 6b run alone, which
compares each new self with the copy that every landed definer emits.

**Tests.** `logs/kit_tests.log`. 0x009F69B0: the test text defines the destructor of its CInputEvent, which the object now refers to. The cases are the same.
**Moves.** EXPECTED_MOVES.tsv.

## Landing

- Queue subject: land: B_STRONG_12, four more families of STLport vector helpers on their real element types
- Body: 18 rows. STLport vector helpers, the vector members that call them and their outside callers use the real element types, so homes and callers share one spelling.
