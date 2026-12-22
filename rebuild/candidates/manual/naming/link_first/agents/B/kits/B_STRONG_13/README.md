# B_STRONG_13: seven families of STLport vector helpers get their real element type, and their callers bind them

Account B link-first kit (B4, strong-copy rows, group 2: wrong binding). Built with `respell_batch.py prep / build` (hand row edits; `logs/B_STRONG_13.tsv`,
`logs/HAND.tsv`, `logs/edits.patch`). Built at 7737e0534c. Gated at 96fc459b30.

**Problem.** Fifteen helpers and one element copy constructor carry made-up names (`UninitCopy_...`, `SRecord1C`, private namespaces, a missing allocator argument) or are reached under one,
and so are the vector members that call them.
A link therefore keeps the callers' names unresolved, or a private copy, and never reaches the rows.

**Fix.** Each edited STLport helper row is now the explicit instantiation of the shared stlport/fable_containers.h template on its real element type, with opt-ins that already exist
(FABLE_STLP_OUTOFLINE_UNINIT_COPY / _FILL_N, FABLE_RETAIL_STLP_DESTROY_AUX_NOINLINE_FASTCALL and the like). No header edit. Homes and callers then agree on one spelling, and
every home is a pick-any COMDAT, as a template instance is in the retail build.

**Rows (30).** T is the element type. "Homes" are the helpers whose binding was wrong, "vector members" the callers that are homes themselves, "callers" the rows edited only
so that they use the right callee name. A star marks a home that is bound, not edited: it has the right name and is pick-any at HEAD already, and every copy of it in this kit is comdat_cmp IDENTICAL to it.

| Group | T and its evidence | Homes | Vector members | Callers |
|---|---|---|---|---|
| ctxitem | CTCInventory::CContextSensitiveItem: static ContextSensitivePreferredItems (Ego_d); push_back in Ego_r and FableWin | 0x005924D0 0x005924F4 | 0x00593F39 0x00594782 | - |
| housepos | std::pair<const CRegion*, C3DVector>: CTCHeroStats::HousePositions (Ego_r); vector instances in both | 0x0057F658 0x0057F683 | 0x00580A7B 0x00581132 | - |
| activity | CTCHeroOnlineScoreboard::CActivity: element of ActivityInfo in both PDBs, 16 bytes | 0x005657C0* 0x00566430 0x00567350* | 0x00568FC0 0x00569550 | 0x00562FF0 |
| fadeinout | CFadeInFadeOutBase (28 bytes): CTCInventory.ContextSensitiveFadeTimes (Ego_r); resize and reserve of vector<CFadeInFadeOutBase> in both PDBs | 0x00592D97 0x0059264A 0x005927AB 0x00592FD5 0x00593851 | 0x00594880 0x00594A73 | - |
| flares | CEngineOcclusionManager::COccluderFlareEntry (28 bytes): CEngineOcclusionManager::FlareTests (Ego_r) | 0x00B8EED0 0x00B8E930 | 0x00B8F370 | - |
| marriage | CHeroMarriageInfo (24 bytes): CTCHeroStats::Marriages (Ego_r) | 0x0057A3A2 0x0057F24E 0x0057F279* 0x0057F2D1 0x0057F338* | 0x00580928 | - |
| entityscript | std::pair<unsigned __int64, CCountedPointer<CActiveEntityScriptBase> > (16 bytes): element of CScriptBase::EntityScripts in both PDBs | 0x00CBA3E0 0x00CBA420 | 0x00CBC850 | 0x00CB88B0 |

**Self changes: 27 of 30 rows.** SELF_SYMBOLS.tsv has the list. The element types come from both PDBs (member types and the vector instances they hold) and from the callers, as the table
says. The STLport internals (`__uninitialized_copy`, `_M_insert_overflow` and so on) are in no PDB name set, because the PDB builds use Dinkumware; their spelling is the one the shared
header emits, as in the rows landed before. So there is no DESCRIPTIVE line. Several bodies have byte twins with another element type; only the callers separate them.

**Rows with a different kind of edit.**
- 0x0057A3A2: the row was a free function on a stand-in struct. It is `CHeroMarriageInfo::CHeroMarriageInfo(const CHeroMarriageInfo&)` (the same spelling in the Ego_r and FableWin name sets), now emitted
  from the body in engine/CHeroMarriageInfo.h. It is compiled for size, as its callers are: the section alignment goes from 16 to 1, and the retail address is 2 mod 16
  (ruling R1c). Bytes are equal. respell_batch does not pass the address to leafeq.py, so the build used a copy of the tool that does (one argument, as gate step 7d has it).
- 0x00CB88B0: caller of the entity-script map; its row-local model is replaced by the shared headers.
- 0x00562FF0 (~CTCHeroOnlineScoreboard): the range destroy moves into `std` and `CActivity` becomes the nested class; the rest of its HEAD text is untouched.
- 0x00593F39 calls 0x00592260 (`allocator::allocate`, held by A, not touched) as a member of `allocator<CTCInventory::CContextSensitiveItem>`; only the binding line is added.

**0x00592D97 lands in its compiler-generated form.** The edited helpers emit a copy of this constructor, and its row was a strong definition on a local model. The four conditions of the owner decision of 2026-12-19:
1. PDB flag: the type records of Ego_r.pdb and FableWin.pdb both list the copy constructor of CFadeInFadeOutBase as compiler-generated (compgen=1); its default constructor and destructor have compgen=0.
2. Retail bytes: 0x00592D97 copies every member once and does nothing else (the four colour bytes in the order of the inline CRGBColour copy).
3. Match: MATCH as at HEAD, 84 bytes, leaf equal. The copies its four callers emit are comdat_cmp IDENTICAL to it.
4. Name: `??0CFadeInFadeOutBase@@QAE@ABV0@@Z` is the row's own name at HEAD already; it does not change.
The instantiation in that row only makes the compiler emit the constructor. It is scaffolding, not retail.

**The flare vector gives the camera-tag names back.** Retail has two STLport vectors with 28-byte elements. The landed 0x00B8F370 was named `_M_insert_overflow` of the camera-tag vector, so the table
binds the camera-tag helper names to 0x00B8EED0 and 0x00B8E930. They are the flare vector's:
- 0x00B8F370 is called only from 0x00B8F625, in `_M_fill_insert` 0x00B8F4E0 of the flare vector, which resize 0x00B8F780 calls on FlareTests. 0x00B8F4E0 is landed and binds all three rows under the names used here.
- 0x00B8EED0 is called from 0x00B8F3CB, 0x00B8F438 (in 0x00B8F370), 0x00B8F581 and 0x00B8F5E9 (in 0x00B8F4E0).
- 0x00B8E930 is called from 0x00B8F41C (in 0x00B8F370), 0x00B8F5C9 (in 0x00B8F4E0) and 0x00B8EF4A. The last lies in the 18-byte wrapper 0x00B8EF40, which is not landed; no call, jump or address constant refers to it.
After this kit the camera-tag helper names are bound nowhere. B_CAMERATAG_1, a later kit, gives them to their owners 0x004CFA10 and 0x004CFA70; until then those two keep their HEAD names. No name has two addresses at any step.
0x00B8F370 is open in group 4 of LINK_BREAKING_OPEN; the two helpers (group 2) need it, because it is the row that binds them wrongly.

**Two table lines written after the build.** The delete lines of the old spellings `std::fill` for 0x0059264A and 0x0057F279. respell_batch kept them because the text of 0x00758220 names `std::fill`, and that thin row has
no census entry. In the symbol index of all landed objects only the kit's own 0x00594A73 and 0x00580928 use these spellings (RESIDUAL_OK.tsv).

**Homes that turn from strong to pick-any.** Every landed copy was compared before the build. `logs/emitters.txt` lists each landed
row outside the kit that emits a copy of a new self (from the symbol lists of the landed objects) with its comdat_cmp result: all IDENTICAL. 0x0058044A is the only one for the marriage homes 0x0057F24E and 0x0057F2D1.
0x00CBC850 emits a copy of both 0x00CBA3E0 and 0x00CBA420, so the three stay in one kit.

**Link order.** Three rows are not listed in LINK_BREAKING_OPEN. A listed row needs each: 0x00593F39 calls 0x005924D0 and 0x005924F4, 0x00594880 calls 0x00592FD5 and 0x00593851, and 0x00CB88B0 binds 0x00CB9840 and
0x00F359F0 under wrong names. All other rows are listed.

**Left (families that were planned with these rows).** Landed callers emit a copy of the growth function that differs from the home, and the existing opt-ins for out-of-line helpers do not make it equal:
- EHeroAbility (homes 0x005F79BD 0x005F8220 0x005F9495 0x005F9633, caller 0x005F82FB). With the opt-ins the copies in 0x005F1B10 and 0x005F519F are 175 bytes, in 0x005F6E40 170, against 180 at 0x005F9495; the first two
  then hold an equal copy of 0x005F79BD, the third does not.
- CBodyPartMesh and its CVectorMap (homes 0x0086D870 0x0086E3B0 0x0086E4B0 0x0086E5C0). The opt-ins make 0x006755A0 equal. 0x0086BFB0 still differs at 0x0086E5C0 (348 bytes against 333), and 0x0086E880 and 0x0086EA80
  hold short stand-in bodies (42 and 35 bytes) of 0x0086E3B0 and 0x0086E4B0.
- CProng (0x006EFF60 and its vector) and the camera-tag vector follow in B_CAMERATAG_1.
- 0x00594D36 (`pair<long, CDefPointer<const CContextSensitiveItemDef> >`, with 0x00593800 and 0x0059382B) waits: its caller 0x00594E15 is held by A.
- 0x00CB8960 waits for the second header kit; it keeps its HEAD names, so 0x00CB9840 and 0x00F359F0 still have a second spelling, bound by that row.

**Proof that the leaves are unchanged.** `logs/leafeq.txt`: every row's leaf against its HEAD object, with the renames of LEAFEQ.tsv, and the pick-any copies that differ from retail
(NEQ) at HEAD and now. Every row grades as at HEAD.
**Copies.** `logs/copies.txt`: comdat_cmp of every copy of a home's symbol in a caller of this kit against the home's own object. `logs/strongdef.log`: gate step 6b run alone, which
compares each new self with the copy that every landed definer emits.

**Tests.** `logs/kit_tests.log`. 0x00B8EED0 and 0x00B8E930 have new test texts, on engine/CEngineOcclusionManager.h: the old ones linked the rows under their made-up names. 0x00592D97: the test text only declares the constructor now, so that it tests the row; before, it had a copy of its own. The cases are the same.
**Moves.** EXPECTED_MOVES.tsv.

**Two rows that change status without being finished** (EXPECTED_MOVES.tsv).
- 0x00580928: standin -> split_unknown. It has its real name now; one caller, 0x005811F1, still binds it as a member of a local `CRetailVector_elem24`. That caller is not claimed for this kit.
- 0x00F359F0: split_unknown -> split_fixable. 0x00CB88B0 now binds it as `CSpawnedFuncBase::SetFuncAsPaused(bool)`. 0x00CB8960 (waits for the second header kit) and 0x00CB7B00 still bind older names, and so does the row itself.

## Landing

To rebuild this kit, use respell_batch.py of 1eba439abf or later. The kit was built just before that commit, with the same one-argument change: `--retail-addr <row>` passed to leafeq.py. Without it 0x0057A3A2 is reverted (alignment 16 -> 1, ruling R1c).

- Queue subject: land: B_STRONG_13, seven families of STLport vector helpers on their real element types
- Body: 30 rows. STLport vector helpers, two element copy constructors and the vector members that call them use the real element types, so homes and callers share one spelling.
