# runs/tq: the 0x00621A20 TU (F40-1; retires T3 nf416)

One row; self unchanged (`?InitialiseQuestCardList@CTCInventoryQuests@@QAEXXZ`, FableWin). It grades strict headers + strict leaf,
RELOCATION_MATCH PASS, as HEAD does. There is no header or table change.

- **Change:** one explicit-specialization declaration, `template<> vector<NInventory::CItem>::~vector();` (out of line at 0x005C1E30), plus
  a comment.
- **Effect on the TU:** it no longer defines three pick-any copies that read NEQ at HEAD:
  - the expanded `~vector<NInventory::CItem>` (24 instructions, at 0x005C1E30; F40-1);
  - `??$__destroy_aux<NInventory::CItem*>` (at 0x005C18C6);
  - `??_GCItem@NInventory@@` (at 0x005C1390).
- **pk:** 13 EQ / 4 EQ_AMBIG / 5 NEQ, against 8 NEQ at HEAD. No new NEQ, and no gained symbol.
- **Leaf:** symeq-identical to HEAD's (210 instructions).
- **The five remaining NEQ copies are pre-existing** (FLAGS F42-1): `CIntelligentPointer<CThing>::operator=`, `~CCategory`,
  `CCategory::operator=`, `vector<CIntelligentPointer<CThing> >::_M_insert_overflow` and `__destroy_aux<CCategory*>`.
- **T3_PULL.tsv** (no header line) is nf416's line 2925, verbatim. It is the debt line for exactly the two copies this TU no longer defines:
  `??_GCItem` and the `__destroy_aux<CItem*>` copy. Stock `land_check pre` holds the row on it
  (`evidence/land_check_rest.txt: 00621a20 T3 nf416`). `evidence/land_check_rest_release_nf416.txt` is the rest stage with the release:
  PASS.
- **Gates:** relsym 0; ppcheck same; vtgate2 on `??_7?$CIntelligentPointer@VCThing@@@@6B@` OK (new and HEAD, `evidence/VTGATE.txt`);
  tracker 0 moves.
