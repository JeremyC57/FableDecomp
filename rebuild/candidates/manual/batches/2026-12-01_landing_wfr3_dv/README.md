# wfr3 landing (2026-12-01): unit wh5a_defvirt (F-WN3A-1), 14 rows, 14 naming moves

- Headers: declaration-only opt-ins `FABLE_RETAIL_<CLASS>_VIRTUAL_DECLS` (Transfer / Copy / GetSizeofClass overrides) on
  `engine/CVillagePeopleDef.h`, `CTextureReplacementDef.h`, `CCreatureGeneratorDef.h`, `CFishingDef.h`, `CTurncoatDef.h`,
  `CExplosionDef.h`, `CReplaceableMeshDef.h` (CReplaceableMeshDef wraps an existing declaration: body change, includers proven).
- Seven units, each the implicit-constructor owner of the header class (0x004525B3 0x00454673 0x004DE1DF 0x004DE8F5 0x004DEBA3 0x004E1341
  0x004E3E4C) plus its Option S thin `??_G` row (0x00453AF9 0x004563AD 0x004E0529 0x004E0DCF 0x004E0FB2 0x004E30AC 0x004E3E6D), the landed
  0x0045264E / 0x00453BA8 model.
- Moves: the 7 thin rows rtti_identified -> agree_pdb and the 7 destructors (wfb1) split_fixable -> agree_pdb; agree_pdb 32,849 -> 32,863.
- Gates: land_all pre / land / tracker (exactly the 14 expected moves) / pk / witness (35 / 35 table lines reproduced) OK; purity
  genuine on all 14. Verifier: one T3 omission (nf303 0x009FC550, a relocation target of the gained ??1 copies), added by the
  coordinator as a pull-and-restore line.
- Debt: anonymous-namespace emission harness (RN-WN3A-3); unchanged HEAD tests that do not link the row (R-WFB1-TEST); the witness stage
  derived 7 slot pairs onto stand-in targets, withheld under R527-1.
