# 0x00CA7200 as a Vendor-library row, for account A to land

    0x00CA7200 becomes a Vendor-library row (like 0x00CAFD90 and 0x00CAF070).
    Source: 00/ca/CRendererInputPin_CRendererInputPin_00ca7200.cpp replaces 00/ca/CVolume_ReleaseVolume_00ca7200.cpp
    Catalog: Module _global -> CRendererInputPin, Grade toolchain_library added, TestSource and PassPattern removed (tests/00/ca/CVolume_ReleaseVolume_00ca7200_test.cpp goes)
    self_symbols.tsv: 00ca7200, empty symbol, LIBRARY_MATCH, ??1CRendererInputPin@@UAE@XZ
    reloc_bindings.tsv: the line _ForwardTarget_00ca8940 (row 00ca7200) goes with the old text
    Proof (lib_verify.py --source): MATCH, 5 bytes at 0x00CA7200, 4 masked relocation bytes, 1/1 relocations proven: +1:REL32:??1CBaseInputPin@@UAE@XZ=0x00CA8940[ok:lib]

A kit cannot carry it: the kit gate has no way from compiled code to a library row, so it needs verify_and_land, as for 0x00CAFD90 and 0x00CAF070. The exe confirms the proof: opcode E9 at 0x00CA7200, target 0x00CA8940, which is landed as ??1CBaseInputPin@@UAE@XZ. B_DSHOW_2 (32 rows) lands after it.
