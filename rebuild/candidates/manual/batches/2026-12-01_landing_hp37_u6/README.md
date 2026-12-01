# HP37 landing (2026-12-01): F564-4, CIntelligentPointer.h EQUAL_RAW_ITEM_FIRST opt-in; 0x00933250 takes the FableWin operator== spelling

Hand-back: `pending/2026-12-01_hp37_handback/UNITS/hp37_u6`. agree_pdb 32,663 -> 32,664 (0x00933250 split_unknown -> agree_pdb).

## Header
engine/CIntelligentPointer.h: `FABLE_RETAIL_CINTELLIGENTPOINTER_EQUAL_RAW_ITEM_FIRST` (declaration of the free
`operator==(const CBaseObject*, const CIntelligentPointer<T>&)`) and `_BODY` (the owner row's body); add-only, pin_asserts 0.

## Rows (unit 00932990)
0x00932990 CAIStateGroup_MinionGuardReactToCriminal::IsRunnable (self unchanged) moves its row-local CThing / CIntelligentPointer / CCharString
onto engine/CThing.h, engine/CIntelligentPointer.h and fable_string.h; the kept model's PHero is typed CIntelligentPointer<CThingPlayerCreature>
(RHP37-4). 0x00933250 -> `??$?8VCThingPlayerCreature@@@@YI_NPBVCBaseObject@@ABV?$CIntelligentPointer@VCThingPlayerCreature@@@@@Z` (FableWin,
one PDB set); catalog `_global` / `operator==<CThingPlayerCreature>`. Table: 1 replace. `@Is_94b330@8` stays defined by four other landed rows (debt).

## Coordinator checks
- Includers: stratified sample of the 6,663-row closure (18 rows: other CINTELLIGENTPOINTER opt-in users, pointer comparers, the four other
  Is_94b330 copies): 18 / 18 grades equal HEAD v overlay; 35 / 36 objects SYMS_EQUAL / SECTIONS_EQUAL, 0x0072C790's differs only in an
  anonymous-namespace hash.
- land_all: pre, lander 2 landed / 0 held, multi-target 21 -> 21, tracker exactly the 1 expected move, pk clean, witness clean (control 3 / 3).
  T3: 15 relocation-target lines pulled and restored.
