# B_SUPPORTEDTYPES_1: the primitive managers' GetSupportedTypes members call vector<long>'s own overflow member

Account B link-first kit (B4). Built with `respell_batch.py prep / build` of FullDecomp (hand row edits; `logs/B_SUPPORTEDTYPES_1.tsv`, `logs/HAND.tsv`, `logs/edits.patch`).
Built at 579f73568a. Gated at 1a1b7c7327. It needs no other open kit. Six new shared headers, one add-only opt-in in a seventh; no compiler flag changes.

No home changes from strong to pick-any.

## 1. What changes

**Problem.** Nineteen GetSupportedTypes members and one back_insert copy call std::vector<long>::_M_insert_overflow 0x00440990 under other names. Eighteen of them wrote a vector struct of their own, and two of these (0x00BA6EF0, 0x00BD27F0) also define its member strongly with a body that does not grow the vector. In a link the other callers would have gone to that wrong body. All now use CEnginePrimitiveTypeList, a CArray<long> in both PDBs, from the shared headers.

**Names closed: 1, on the original list.** 0x00440990. Every landed row binds one spelling.

**Rows (20).** 0x00BA6EF0 0x006DC2E0 0x00B9BFA0 0x00BA7770 0x00BABF30 0x00BACD10 0x00BB1600 0x00BB6BE0 0x00BBAC20 0x00BBCF30 0x00BBEA30 0x00BC5BC0 0x00BC6540 0x00BC97C0 0x00BCA910 0x00BCC7C0 0x00BCE030 0x00BD27F0 0x00BE1A80 0x00BE2280

**Names of the rows' own functions.** SELF_SYMBOLS.tsv. Sixteen members had free-function names (`..._GetSupportedTypes`, __stdcall). They become the public virtual const members of both PDBs, slot 2 of each class's vftable, so sixteen class tables get the right entry too. 0x006DC2E0 stays std::__copy.

**Shared headers.** The six new ones hold the whole class as declarations: names from both PDBs, bases from the executable's RTTI, addresses from rebuild/manifest/rtti-vtables.tsv, sizes from the allocations in retail (cited in each header).

| Header | What | Row |
|---|---|---|
| CEnginePrimitiveChangerManager.h | new | 0x00BC5BC0 |
| CEnginePrimitiveGroupManager.h | new | 0x00BC6540 |
| CEnginePrimitiveManagerDecal.h | new | 0x00BBAC20 |
| CEnginePrimitiveManagerLines.h | new | 0x00BC97C0 |
| CEnginePrimitiveManagerWeaponTrails.h | new | 0x00BCC7C0 |
| CEnginePrimitiveManagerWeatherMask.h | new | 0x00BB6BE0 |
| CEnginePrimitiveManager2DParticleGroup.h | FABLE_RETAIL_CENGINEPRIMITIVEMANAGER2DPARTICLEGROUP_GETSUPPORTEDTYPES_DECL: declaration of the member | 0x00BE1A80 |

## 2. Copies, tests, checks

**Copies that differ from a home that the kit does not change (NEQ).** One: std::vector<long>::push_back 0x00485FF3 in 0x006DC2E0, unused, as at HEAD (that row keeps its own small vector; only the name of the callee changes).

The nineteen members expand push_back and carry an unused copy of it. They define the landed opt-in FABLE_RETAIL_STLP_VECTOR_LONG_PUSHBACK_OWNER_PASS26, whose body and mode are those of the home, so all nineteen copies are IDENTICAL to 0x00485FF3 (comdat_cmp). The copies of 0x00440990 in 0x00BA6EF0 and 0x00BD27F0 are IDENTICAL to their home too.

**Models that stay in a row.** Every class model that `local_models.py` finds in the staged row sources. All are at HEAD.

| Models | Rows |
|---|---|
| __true_type, allocator, back_insert_iterator, random_access_iterator_tag, vector | 0x006DC2E0 |

**Tests.** All landed tests stay. `logs/kit_tests.log`.

**Call targets.** Every call and data reference of the 20 functions was compared with retail before the build: 24 references, no wrong target.

**Proof that the leaves are unchanged.** `logs/leafeq.txt`.

**Text left.** CRetailVector_dword::InsertGrow stays in comments of 0x009D0630 and 0x006A2220, where it means two other functions (0x00464ACE, 0x00436AC0). No row outside the kit binds the old name.

**Moves.** EXPECTED_MOVES.tsv.

## Landing

- Queue subject: land: B_SUPPORTEDTYPES_1, GetSupportedTypes of the primitive managers call vector<long>'s overflow member
- Body: 20 rows. Nineteen GetSupportedTypes members and one back_insert copy bind std::vector<long>::_M_insert_overflow 0x00440990, two strong stand-ins with a wrong body are gone, and sixteen members get their virtual names.
