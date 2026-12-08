# Landing nfb14_guid (2026-12-08): 0x012B8FF4 is the GameCODA SDK __uuidof(0) datum (B's acctB_b12b19 line 14471)

Agent NFB14 (brief `pending/2026-12-06_alloc_factories/BRIEF_NFB14.md`), coordinator account A. Agent README: AGENT_README.md.

## The name
- Both candidate names are non-PDB, and the SDK name wins over the style name `?g_anyDeviceGuid@@3U_GUID@@B`.
- `__GUID_00000000_0000_0000_0000_000000000000` is the pick-any datum VC7.1 emits for `__uuidof(0)`.
- GameCODA 2.10 SalOutputKS.obj defines it, and retail 0x012B8FF4 sits in that object's .rdata run.

## Row and tables
- 0x00C5DB40 now reads `&__uuidof(0)`. It stays RELOCATION_MATCH non-strict; strict is HEADER_POLICY as at HEAD (engine/CDSoundAccelerationQuery.h
  lacks the member; DEBT D-NFB14-2).
- reloc_bindings: 1 delete (`?g_anyDeviceGuid@@3U_GUID@@B 012b8ff4 00c5db40`), no add: B's 0x00C5E4E0 already binds the `__GUID_` name there.
- descriptive_names: the style line is removed, and a one-source:gamecoda-sdk line added (DESCRIPTIVE_REMOVES.tsv / DESCRIPTIVE_NAMES.tsv).
- Tracker: exactly 1 move, 0x012B8FF4 split_unknown -> standin. Multi-target 21 -> 21. pk: no NEQ. Witness control 5 of 5.
- A comment in B's 0x00C5E4E0 still names g_anyDeviceGuid. It is B's row, so the comment was left as it is.

## Same commit
NFB14's NAME_FIXES line: 0x00AE76E0's catalog label (landed with mapdesc) becomes
`std::__destroy_aux<std::set<unsigned long,std::less<unsigned long>,std::allocator<unsigned long> >*>`. The abbreviated form failed
reloc_identity.label_agrees and would warn on B's 0x00AE2E20; the full form passes.
