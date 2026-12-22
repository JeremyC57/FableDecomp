# B_CONSTRUCT_1: soul wave vector, weapon trail string pairs and one input vector under their STLport names

Account B link-first kit (B4, strong-copy rows; groups soulswave and weapontrail_strings, with 0x009F5D70). Built with `respell_batch.py prep / build` (hand row edits; `logs/B_CONSTRUCT_1.tsv`,
`logs/HAND.tsv`, `logs/edits.patch`). Built at d4d75c5fa4. Gated at c5ead71981.

**Problem.** These rows define or call STLport members through local copies of the vector class, in a made-up namespace or with stand-in elements. A link has two or three names for one function.

**Fix.** Explicit instantiations of stlport/fable_containers.h on the real element types. Two of them need a header opt-in that did not exist.

## Header: stlport/fable_containers.h
Both opt-ins are off by default. No landed source or test names either of them, so the code text of every other includer is unchanged.

| Opt-in | Used by | Why |
|---|---|---|
| FABLE_RETAIL_STLP_CONSTRUCT_FASTCALL_DECL (nested in ..._CONSTRUCT_FASTCALL) | 0x00F27BC0, 0x00F27D50, 0x00F26E60 | `_Construct` declared only. Retail calls 0x00F26F00. A visible body adds copies of the element's copy constructor, whose home 0x00F28BA0 is strong, and of its `??_G`, which has no address of its own. |
| FABLE_RETAIL_STLP_STRING_PAIR_OUTOFLINE (with ..._OUTOFLINE_UNINIT_COPY and _FILL_N) | 0x0076EB00 | The function pushes back into a vector of strings and a vector of string pairs. Retail calls the two uninitialized helpers for the pair and expands them for the string. The pair's `_M_clear` is declared only. |

**Includer comparison.** Every landed row that includes one of the 1,608 headers reached by this edit, 26,809 rows, was compiled before and after it: 4 objects differ, all rows of this kit. Compared header: SHA-1 0469f191058993325d16c2aa3fd7513a2454bf3e
(FullDecomp's: 371ccce64d926f43b826d7e9332e834c96e3e2b6), the text this kit stages. The kit held one more row then, 0x01223CC0, now in B_SHADERSTATS_1; that row does not touch the header.

The first one replaces FABLE_RETAIL_STLP_CONSTRUCT_FASTCALL_NOINLINE, which B_STRONG_HDR_1 added for the same two rows. No landed row used it.

## Rows (8)
- soulswave: 0x00F27BC0 `vector<CHeroSoulsWaveDef>::operator=`, 0x00F27D50 `_M_allocate_and_copy`, 0x00F26E60 the copy constructor. The copy constructor was named after CClanMember by mistake: it calls 0x00F26F00, which stores
  the vftable of CHeroSoulsWaveDef (0x012FB498), and the landed 0x00F26DB0 already calls it by the name it gets here.
- weapontrail_strings: 0x0076F700 `__uninitialized_copy`, 0x007704A0 `_M_insert_overflow` and 0x007701C0 `_M_clear` of `vector<pair<CCharString,CCharString> >`, and the caller 0x0076EB00 `CTCWeaponTrail::InitialiseTrails`.
  0x007701C0 was called a destructor. Its caller is 0x007704A0, where STLport calls `_M_clear`.
- 0x009F5D70 `CInputManager::LoadAllEventPackages` calls 0x009F6FE0 as `vector<CInputEventPackage>::push_back`, the name that row got in B_STRONG_12. The catalog label of 0x009F6FE0 follows (MANIFEST_RELABEL.tsv).

**Differing copies.** 0x0076EB00 has two fewer than at HEAD: its copies of 0x007704A0 and of `vector<CCharString>::_M_insert_overflow` (0x00433530, 316 bytes) now equal retail. Seven others stay as at HEAD.

**Home changes.** 0x0076F700, 0x007704A0, 0x007701C0, 0x00F27BC0, 0x00F27D50 and 0x00F26E60 are template members and pick-any, as STLport's are.

**Link order.** 0x009F5D70 is not listed in LINK_BREAKING_OPEN. It bound a made-up name for the listed 0x009F6FE0.

**Proof that the leaves are unchanged.** `logs/leafeq.txt`: every row's leaf against its HEAD object, with the renames of LEAFEQ.tsv, and the pick-any copies that differ from retail
(NEQ) at HEAD and now. Every row grades as at HEAD.
**Copies.** `logs/copies.txt`: comdat_cmp of every copy of a home's symbol in another row of this kit against the home's own object.

**Tests.** `logs/kit_tests.log`. The test texts are the landed ones.
**Moves.** EXPECTED_MOVES.tsv.
**Text census.** The last line of RESIDUAL_OK.tsv was added by hand after the build. The text search for `std::__uninitialized_copy` also finds the landed row 0x00AD75F0, which had no census entry for its present text. The entry was
made with `census/drv.py`: the row binds and defines two other instances of the template, not this one.

## Landing

- Queue subject: land: B_CONSTRUCT_1, soul wave and string pair vectors under their STLport names, with two header opt-ins
- Body: 8 rows. The soul wave vector members, the weapon trail string pairs and two callers use the shared STLport templates, so a link has one name for each function.
