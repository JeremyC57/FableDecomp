# CAnimateThing::CalcCachedAnims
The contiguous retail function ends at 0070E50A, after 618 bytes. Six INT3 bytes precede a separate jump thunk at 0070E510. The catalog gap is 640 bytes.

The editor calls both interpolations in order with 0.0f and 1.0f, makes both assignments, checks the blend counts and animation indexes in the debug configuration, and looks up the morph in ParentThing before the two conditional writes. The editor statement listing is included here.

| Compile | Result |
|---|---|
| 01, recording the debug loop without its debug guard | 661 bytes |
| 02–05, debug guard, original ParentThing access, PeekTC chain and counted release scopes | 618 bytes, eight different frame displacements |
| 06, preceding interpolation method from animate_thing.obj visible to the compiler | 618 bytes, all frame displacements equal |
| 07, identical combined includes but declaration-only interpolation method | All eight differences return |
| 08, inline interpolation definition for diagnosis | 618 bytes, all frame displacements equal |

The production proposal uses the non-inline original owner as an Option S compilation unit, with a thin selection source. A second strong owner would duplicate the interpolation symbol. The stock owner already documents an approved release-constant inference in its combination-animation path. The new method contains no additional inference for its stack layout.

All 15 leaf operands resolve to the correct image addresses. All 28 entries in the seven emitted virtual tables match after recovering the two C3DAnimationStateAlpha overrides. The new header opt-in selects the same constellation of slots as the native RTTI tables. The scalar deleting destructor of C3DAnimationTransitionState calls its out-of-line destructor at 00710900. The original explicit empty-destructor proposal for this callee produced 65 bytes, because it reinstalled the derived vptr. Asking VC7.1 to emit the implicit destructor produces the native 59 bytes, including the final base vptr. An alternative forced direct-clear member destructor encodes 95 bytes and was discarded.

The header-only control still differs in eight places. With both original methods visible the 2395-byte interpolation method and 618-byte cache update both match. See operands.tsv, vtables.tsv and copy-census.tsv. Six INT3 bytes separate the 618-byte body from the independently checked five-byte jump at 0070E510. The atexit name _$E2 is local to animate_thing.obj and is checked only against its registered thunk at 01229630.

## Catalog staging checkpoint

The ordinary Option S overlay is under revisit/option-s/rebuild. The owner in src/compiled/00/70 now matches the overlay. Its prior source is in revisit/before. GROUP_SECTIONS.tsv and GROUP_OPERANDS.tsv in revisit cover 34 sections and 179 operands. The eight primary sections matched through all eight catalog entries (64 grades). The Option S checker passed. All nine catalog entry tests passed with LLD, including the separate complete destructor entry, as recorded in revisit/option-s/CATALOG_FIXTURES-lld.tsv. The independent cache, caller and destructor fixtures passed with both Microsoft and LLD.

Remaining catalog checks are the nine ordinary entry tests with Microsoft LINK and the post-install pool regrade. The row's NEW_NAMES.tsv and REGISTRY_REMOVE.tsv and the downstream BINDINGS.tsv files remain staged for the master ledgers.
