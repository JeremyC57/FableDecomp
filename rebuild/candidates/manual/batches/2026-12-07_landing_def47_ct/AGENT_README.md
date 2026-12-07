# runs/ct (DEF47): CTCInventoryStats::CTCInventoryStats 0x005CD2A6 and CTCInventoryStats::Alloc 0x004D2FDC (R45-4 step 2)

Lands **after runs/mp** (the ctor calls map<unsigned long,long>::map() by its new spelling). One header change.

## Header: engine/CTCInventoryStats.h (add-only, `runs/ct/HEADERS/`)
New opt-in `FABLE_RETAIL_CTCINVENTORYSTATS_CTOR`: declarations only of `CTCInventoryStats(CThing&)` and `static CTCBase* __fastcall
Alloc(CThing&)`, both public (Ego_r + FableWin `??0CTCInventoryStats@@QAE@AAVCThing@@@Z` / `?Alloc@CTCInventoryStats@@SIPAVCTCBase@@AAVCThing@@@Z`).
No layout or vtable change. hdrcheck2 (evidence/HDRCHECK2.txt): CHANGED, default=same and every existing macro =same, the new macro DIFF.
Includers: all 74 landed includers preprocess the same with and without the overlay (evidence/INCLUDERS_PP.txt). The header is not in
BRIEF_BEH54's set (BEH: CAIStateGroup*, NCreatureMode*, CTCCreatureModeManager*, NScript*, CScript*, CThing*, plus the BEH51-54 additions).

## Rows
- **0x005CD2A6** (full port): the base / screen-base / map out of line, the two vftable stores, the zero-register initialisers. Self
  `??0CTCInventoryStats@@QAE@PAVCThing@@@Z` (made-up pointer form) -> the PDB `@AAVCThing@@` form.
- **0x004D2FDC** (full port): `return new CTCInventoryStats(thing);`. Self `?CTCInventoryStats_Alloc@@YI..` (made-up) -> the PDB static.

## Tables
- Deletes: `??0CCreatureKillMap@@QAE@XZ` -> 004533c5 and `??_7CTCInventoryStats@@6BCTCInventoryBase@@@` -> 01254adc (witness 005cd2a6; the
  R45-4 line, ending 0x01254ADC's split); `??0CTCInventoryStats@@QAE@PAVCThing@@@Z` -> 005cd2a6 (witness 004d2fdc).
- Adds (witness derive): the map() spelling -> 004533c5 (witness 005cd2a6), the ctor's PDB spelling -> 005cd2a6 (witness 004d2fdc).
- Not added: the derived slot line `??_ECTCInventoryStats@@UAEPAXI@Z` -> 005d88fa (evidence/WITNESS_derived_slot_line.tsv); 0x005D88FA's self is
  the made-up nf334 spelling, and landing def46 skipped the same line. It follows nf334's port (HELD).

## Gates
- Grades: both RELOCATION_MATCH PASS non-strict and strict headers + strict leaf (HEAD: HEADER_POLICY).
- relsym 0 problems; ppcheck same; pk_all: with mp's selves as `--addrs`, the map / tree / base-ctor copies are EQ (evidence/PK_ADDRS_SIM.txt);
  the ??_GCTCInventoryStats copy is NOADDR in pk and bytes EQ in vtmi.
- vtmi (stock, on the trkrun sandbox holding mp + ct's after tables): GATE2 OK, 0x01254ADC 90 slots, 0x01254AC4 4, ??_G bytes EQ (28)
  (evidence/VTMI_stock_after_tables.txt).
- No other landed source defines either symbol (constructor / static: strong definitions). R52-1: link.exe over ct + mp + mc objects, both
  orders, 0 LNK2005.
- Tracker: exactly the 3 moves in EXPECTED_MOVES.tsv (after mp). Witness: see runs/mp (9 of 9, all runs).
- land_check pre (stock): stops at the missing DEF47 claim line; lcrest PASSes (no T3 line names either row).
