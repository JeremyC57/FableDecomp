# CARRAYUSHORT_COPY: std::vector<unsigned short> copy constructor: two callers

## Names
- 00a87090 ??0?$vector@GV?$allocator@G@std@@@std@@QAE@ABV01@@Z (right at HEAD). Right at HEAD: seven rows bind the vector name. FableWin.pdb also has ??0?$CArray@G@@QAE@ABV0@@Z; in retail the inline CArray copy forwards here (landed 00a86b10), so the vector name stands.

## Rows to edit (2; symbols and opt-ins: rows.tsv)
- 00f3f960 (draft, NOT compiled: /opt/fable_lane/sr/sheets/CARRAYUSHORT_COPY/src/00f3f960.cpp): CArray<unsigned short> loses its own copy-constructor declaration: the implicit one calls the vector's.
- 00f3faa0 (draft, NOT compiled: /opt/fable_lane/sr/sheets/CARRAYUSHORT_COPY/src/00f3faa0.cpp): its real identity: vector<CArray<unsigned short>>::push_back; new self.

## Settled: do not decide again
- One address, one name: the vector's, by seven landed binders.

## Read or inferred
- Read: both binders, the home, 00a86b10, the self of 00f3f890.

STATUS: READY TO TRY (compile both; if the inline CArray copy changes the inlining in 00f3f960, declare the base copy call through an implicit constructor instead)
