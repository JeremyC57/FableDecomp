# NFB25 hand-back (2026-12-09) -- SalSw Release / destructor / ctor unit, base main cf7522be6d (wt_BEH69)

Two runs handed back land-ready, 5 rows; no git used, nothing written outside $A. Landing order: either (independent).

| run | rows (old -> new self) | tables | headers | other |
|---|---|---|---|---|
| salvoice | 00c596a0 ??0C3DAnimationUtil -> ??0CSalVoice; 00c3e4b0 _Forward -> ??1CSalVoice; 00c596c0 stand-in vecdel -> ??_GCSalVoice; 00c3f450 ?IsCreated@CSalBaseVoice -> ?IsCreated@CSalVoice | 2 adds (??_7CSalVoice@@6B@ 012b8f78; ??1CSalVoice 00c3e4b0), no delete; descriptive 5 | engine/CSalVoice.h: PURE_SLOTS, IMPLICIT_DTOR, OUTOFLINE_CTOR, RETAIL_SLOT_ORDER (ppid 118 same) | CATALOG /EHsc x3; T3 nf370 to be narrowed to 0x00C3F600 (line text in the run README) |
| delobj | 00c33100 _Forward -> ??3CCodaObjectBase@@SAXPAX@Z (thin row of the 0x00C3DDE0 TU) | none (self_symbols line binds it); descriptive 1 | none | CATALOG /EHsc x1 |

Moves: runs/EXPECTED_MOVES_ALL.tsv. Rulings: R-NFB25-1 / -2 / -3 answered; R-NFB25-4 open (RULINGS_NEEDED.tsv).

## Verified v inferred
Verified (read or run here): every grade and gate of the two runs; the SDK COMDAT comparisons (evidence/SDKCMP.txt in each run,
evidence/IDENT_00c3f600_00c3f760.txt); the retail vftable 0x012B8F78 words; the call-site scans; that the natural CSalBaseVoice ctor TU emits
the three CSalVoice members byte-equal; that no landed TU emits a voice vftable or references ?IsCreated@CSalBaseVoice (80 sources compiled);
ownership of the five rows (UNMATCHED_ROWS, acctB rows.txt, T3 queue).
Inferred: that retail's source left the CSalVoice ctor implicit; scalar v array delete at 0x00C33100; that 0x012B5CD0 is the CSalSwVoice
table; the closure of units U1 / U2 in HELD.tsv (call scan + bindings table, nothing compiled); that NFB24's six probe MATCHes still hold
with the widened pure-slot header (not re-run).

## Held / not started
U1 (Release / destructors / ??0CSalBaseVoice) and U2 (Sw ctor): HELD.tsv, resume steps in stage/README.md. Not started: the 0x00C6B9A0
respell, the four binder ports of the brief's item 3, the listener-class cut, F-NFB24-1, F-NFB25-2, the read-only regrade of B's rows
(no run here touches a row B's rows reference).
