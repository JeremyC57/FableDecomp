# K6_TEXTEQ EQUALITY OF A STRING WITH A TEXT (004115a0): READY, 1 rows; graded and tested 2026-12-23 (SR24)

READY TO BUILD after K5, or beside it (no common row). 004115a0 closes when both are in: K5 carries its other wrong binder 004fe630.

004115a0 is `CBasicString<char>::operator==(const char*)`; its own name is right. 006d41f0 (`CPersistTraits<std::pair<CCharString, long> >::TransferIn`) bound it as Equal of a local class. The row is written on the shared CCharString, CStringParser, CPersistContext and CPersistTraits now, and six callees get their right names with it.

New header engine/CCharString_TextEqualsExpanded.h (text: ORIG_OPEN/newh_K6/engine/), claimed for B. Retail expands the operator at the first of the three compares and calls it at the other two. The shared operator gives "called" or "expanded" at all three: 24 variants of switches, statement forms and the shared pair template were compiled, none gave retail's split (sizes 241, 287 and 307 against 295). The header spells the expanded form for one compare; it says that it is scaffolding. No landed file includes it and no landed header changes.

Why a new header and not an opt-in in an existing one: the only place for an opt-in is include/fable_string.h, because the helper needs CBasicString, CCharString and the protected Compare. That is the most widely included header of the tree and shared with account A; a new block there means a check of every includer for the sake of one row, and it would stand beside the real operator as if it were part of the class. In its own file the scaffolding is marked as such, reaches only the row that includes it, and can go away as a whole when somebody finds the retail spelling.

Source of the draft: SR29 (ORIG_OPEN/src4/006d41f0.cpp), there with the two accessors as local classes.

Closes by OPEN.tsv:  (0).

## Rows (1)

- 006d41f0 `<plans>/src_K6_TEXTEQ/006d41f0.cpp`: RELOCATION_MATCH; test PASS (text unchanged); self stays
  - call 0099e4b0: `??0CCharString@N006d41f0@@QAE@XZ` becomes `??0CCharString@@QAE@XZ`
  - call 009ba790: `?ReadAsString@Parser@N006d41f0@@QAE?AUCCharString@2@XZ` becomes `?ReadAsSymbol@CStringParser@@QAE?AVCCharString@@XZ`
  - call 00411570: `?Compare@N006d41f0@@YIHPBD0@Z` becomes `?Compare@?$CBasicString@D@@KIJPBD0@Z`
  - call 0099eae0: `??1CCharString@N006d41f0@@QAE@XZ` becomes `??1CCharString@@QAE@XZ`
  - call 004115a0: `?Equal@CBasicString@N006d41f0@@QBE_NPBD@Z` becomes `??8?$CBasicString@D@@QBE_NPBD@Z`
  - the whole namespace N006d41f0 of local models is gone, and the comment lines (Layout, hand621, NF144) that describe it.

Lines table: `<plans>/K6_TEXTEQ_lines.tsv` (1 self, 1 source, 1 test, 5 call, 1 kind, 5 binding, 4 stays_open, 2 move).

## Names that stay open after this kit

- 00411570: stays: 00431606 binds ?Compare@@YIJPBD0@Z 004316cf binds ?Compare@@YIJPBD0@Z 004636cf binds ?Compare@@YIJPBD0@Z 004af610 binds ?Compare@@YIJPBD0@Z
- 004115a0: stays: 004fe630 binds ??8?$CBasicString@D@X_004fe630@@QBE_NPBD@Z
- 0099e4b0: stays: 009cb910 binds ?HelperReset@C3DAnimationBlendState@@QAEXXZ 00a16d50 binds ?Init@SubInit@@QAEXXZ
- 0099eae0: stays: 005dcf70 binds ??1CCharString@NErase005dcf70@@QAE@XZ 00820e20 binds ??1CCharString@NManager00820e20@@QAE@XZ 00546140 binds ??1CCharString@NUISystem@@QAE@XZ 006e11f0 binds ??1CCharString@X_006e11f0@@QAE@XZ

## Checks

- lmpre: 0 new models, OK. selpick: 0 STOP, 0 LOOK. split.py: no name that is right today becomes split.
- Copies: no copy of a function with a home. The out-of-line copies of the four small inline helpers (`CCharString::operator==`, the three of the new header) are unused and have no retail address.
- 009ba790 (CStringParser::ReadAsSymbol) closes by the binders of the last build; it is not in OPEN.tsv.
- The test text is unchanged. It holds a copy of the old local text of the function, as at HEAD.
- Newly emitted copies of names with a home outside the kit (nk): none, so no strong home.
