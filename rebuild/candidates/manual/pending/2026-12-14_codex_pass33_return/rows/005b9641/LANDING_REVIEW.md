# 005b9641

- grade: REBOUND 1455B/55rel/0diff
- purity: PASS source scan
- copies: branch 163 NOADDR, 2 EQ_AMBIG, 39 EQ, 0 reached NOADDR
- strong: PASS
- names: leaf spelling; PDB basis in row packet
- tracker: 13 split relocations across byte-equal bodies
- vftable: 4 tables, 4 slots, 2 findings
- test: LINKED_RUN_PASS, 24 owned fixture names in full source index, 16 registry names

??_7C3DOrientationInterpolator@@6B@ 0: ??_EC3DOrientationInterpolator@@UAEPAXI@Z 004c2130 UNBOUND, self ?ScalarDeletingDestructor@C3DOrientationInterpolator@@QAEPAXI@Z
??_7C3DAnimationBlendState@@6B@ 0: ??_EC3DAnimationBlendState@@UAEPAXI@Z 004c3cd0 UNBOUND, self ??_GC3DAnimationBlendState@@QAEPAXI@Z

## Final preview links with the shared UI definition lookup

The original hold was a strict-header compile failure followed by a missing test. The optimized rendering function now rebuilds at 1,455 bytes. The separate preview test passes 16,384 scenarios, as does each production link order. The direct proof depends on the local owners listed in [the verification record](compatibility/VERIFIED_OWNER_LINKS.json). The frozen checker still shows six name warnings. [All 13 mismatches](compatibility/clothing-shared-ctors/shared-misc-def/direct-owner-review/STAGED_NAMES.tsv), including nine in the primary, have linked replacements. The [four primary table slots](compatibility/clothing-shared-ctors/shared-misc-def/direct-owner-review/DIRECT_VTABLES.tsv) all select the correct native function bodies. The frozen names for the orientation interpolator and animation blend state needed their recovered virtual scalar-deleting destructor spellings.

All 24 original fixture functions are selectable in the standalone test. None remain defined in the grouped preview test. The [selected code](compatibility/clothing-shared-ctors/shared-misc-def/direct-owner-review/ORIGINAL_FIXTURE_OWNERS.tsv) matches each native implementation in both orders. [All 55 primary fields](compatibility/clothing-shared-ctors/shared-misc-def/direct-owner-review/DIRECT_FIELDS.tsv) resolve to 52 production function references, the CRT free call, a literal and a float. Across each image the [211 checked function bodies](compatibility/clothing-shared-ctors/shared-misc-def/direct-owner-review/BODIES.tsv) and [625 decoded fields](compatibility/clothing-shared-ctors/shared-misc-def/direct-owner-review/FIELDS.tsv) match. The separately listed [link inputs](compatibility/clothing-shared-ctors/shared-misc-def/INPUTS.tsv) include the current primary object.

The virtual CManager::GetMiscThingsDef at 0041d8e7 now uses the shared headers throughout. It retains its name in all three PDBs, 163 bytes and 12 relocations. The existing source emitted a strong UI definition lookup. The proposed method uses the ordinary inline specialization for CUIMiscThingsDef, avoiding a duplicate definition. The 98-byte GetDef copy at 0042b312 was selected from the rendering object in the first image and the manager in reverse. Both have the same verified call to 009ad9e0. The separate manager test passes 8,192 lookups per order, including supplied and global managers, missing and invalid definitions, valid handles, reference counts and string lifetimes. The selected manager occupies UI slot 42 in both preview images.

The preview uses a live UI singleton. The separate [UI table](compatibility/clothing-shared-ctors/shared-misc-def/direct-owner-review/VTABLE.tsv) still has eight cold test services among 45 slots. Auxiliary loader, animation, skeletal and UI fixtures supply [36 and 37 catalogued names](compatibility/clothing-shared-ctors/shared-misc-def/direct-owner-review/TEST_FUNCTIONS.tsv) plus the key-map subscript operator. These services are outside the direct owner proof. LNK4078 remains for .rdata section attributes. This conditional result does not establish a complete game link.
