# K_POOLINFO the texture manager's pool info vector: READY, 4 rows; graded and tested 2026-12-23 (SR29)

vector<CTextureManagerPoolInfo>: the insert path and its two helpers with the tag of namespace std. No header edit. Lands after B_CALLERNAMES_7 (p9_b7/k9m).

- **00b3ea70** `_M_insert_overflow`, **00b3e340** `__uninitialized_copy`, **00b3e390** `__uninitialized_fill_n`: the names of the shared containers header, `std::__false_type` instead of a global `__false_type`.
- **00b3e920** `vector(unsigned)`: calls 00b3e390 by that name.

Copies: 0085e200 0085db50 0085d7a0 hold this vector's name today for another element type (they differ, two of them are used). k9m renames them, hence the order. After it only 00b3cb30 holds copies of 00b3ea70 and 00b3e920 that differ, used, byte for byte as at HEAD; that row is in kit khn (p9_b7).
Both copies in 00b3cb30 do the same as their homes: emu_valid.py on HEAD's object, on memory that fits. 00b3e920 (95 / 94 bytes, --mem reserve:20): same, 60 runs, blocks 3/3 and 3/3, deliberate mistakes found 12 of 15. 00b3ea70 (247 / 232 bytes, --mem insert:20): same, 60 runs, blocks 15/15 and 15/15, 39 of 42. The six mistakes not found change nothing: four are the address of the empty tag object, two are the finish pointer, which is written again before the function ends.
Closes by OPEN.tsv: 00b3ea70.
To claim: 00b3e340 00b3e390 00b3e920 (no line). 00b3ea70 is B's.

Rows (4):

- 00b3ea70 `<plans>/src4/00b3ea70.cpp`: RELOCATION_MATCH; test PASS; new self ?_M_insert_overflow@?$vector@VCTextureManagerPoolInfo@@V?$allocator@VCTextureManagerPoolInfo@@@std@@@std@@IAEXPAVCTextureManagerPoolInfo@@ABV3@ABU__false_type@2@I_N@Z
- 00b3e340 `<plans>/src4/00b3e340.cpp`: MATCH; test PASS; new self ??$__uninitialized_copy@PAVCTextureManagerPoolInfo@@PAV1@@std@@YIPAVCTextureManagerPoolInfo@@PAV1@00ABU__false_type@0@@Z
- 00b3e390 `<plans>/src4/00b3e390.cpp`: MATCH; test PASS; new self ??$__uninitialized_fill_n@PAVCTextureManagerPoolInfo@@IV1@@std@@YIPAVCTextureManagerPoolInfo@@PAV1@IABV1@ABU__false_type@0@@Z
- 00b3e920 `<plans>/src4/00b3e920.cpp`: RELOCATION_MATCH; test PASS; self stays

Names that become equal to the original (2): 00b3e390 00b3ea70.

Lines table: `<plans>/K_POOLINFO_lines.tsv` (4 self, 4 source, 4 test, 3 call, 2 move). lmpre.sh: 0 new models, OK. closes.py: no name that is right today becomes split.
