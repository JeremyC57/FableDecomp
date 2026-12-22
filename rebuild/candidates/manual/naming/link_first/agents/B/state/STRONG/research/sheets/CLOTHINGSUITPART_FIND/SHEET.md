# CLOTHINGSUITPART_FIND: std::find<EClothingSuitPart*>

## Names
- 005ba7f9 ??$find@PAW4EClothingSuitPart@@W41@@std@@YIPAW4EClothingSuitPart@@PAW41@0ABW41@@Z. Sources: its only callee is the landed __find<EClothingSuitPart*, EClothingSuitPart> 005ba30d (FableWin has the vector type), STLport 4.6 find: `__find(first, last, val, _STLP_ITERATOR_CATEGORY(first))`. Bytes: ebp frame, one tag byte, `ret 4`.

## Rows to edit (2; symbols and opt-ins: rows.tsv)
- 005ba7f9 (draft, NOT compiled: /opt/fable_lane/sr/sheets/CLOTHINGSUITPART_FIND/src/005ba7f9.cpp): explicit instantiation of an out-of-line find, form of landed 0053c8f8; new self.
- 005b43a2 (draft, NOT compiled: /opt/fable_lane/sr/sheets/CLOTHINGSUITPART_FIND/src/005b43a2.cpp): FindLong becomes a declared std::find and the local vector<long> gets its element type, so push_back 005bba94 binds its landed name too.

## Settled: do not decide again
- If the header the row includes already declares std::find under this define set, drop the added declaration.

## Read or inferred
- Read: retail bytes, both sources.
- Inferred: nothing else.

STATUS: READY TO TRY (compile 005ba7f9)
