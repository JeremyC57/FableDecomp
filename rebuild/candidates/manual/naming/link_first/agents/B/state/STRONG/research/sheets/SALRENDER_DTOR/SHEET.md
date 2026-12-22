# SALRENDER_DTOR: the six CSalRender* deleting destructors that call the six named destructors

## Names
- 00c554e0 ??1CSalRenderPanDelaySSE2@@UAE@XZ (right at HEAD). GameCODA 2.10 SDK; landed by CX1_SALDTOR_1 with its descriptive line.
- 00c55510 ??1CSalRenderPanSSE2@@UAE@XZ (right at HEAD). GameCODA 2.10 SDK; landed by CX1_SALDTOR_1 with its descriptive line.
- 00c55540 ??1CSalRenderDisableSSE2@@UAE@XZ (right at HEAD). GameCODA 2.10 SDK; landed by CX1_SALDTOR_1 with its descriptive line.
- 00c55570 ??1CSalRenderPanDelayMMX@@UAE@XZ (right at HEAD). GameCODA 2.10 SDK; landed by CX1_SALDTOR_1 with its descriptive line.
- 00c555a0 ??1CSalRenderPanMMX@@UAE@XZ (right at HEAD). GameCODA 2.10 SDK; landed by CX1_SALDTOR_1 with its descriptive line.
- 00c555d0 ??1CSalRenderDisableMMX@@UAE@XZ (right at HEAD). GameCODA 2.10 SDK; landed by CX1_SALDTOR_1 with its descriptive line.

## Rows to edit (6; symbols and opt-ins: rows.tsv)
- 00c554c0 (draft, NOT compiled: /opt/fable_lane/sr/sheets/SALRENDER_DTOR/src/00c554c0.cpp): ??_G of the shared header class, slot 0 of vftable 0x012B8A64; it calls the landed destructor 00c554e0.
- 00c554f0 (draft, NOT compiled: /opt/fable_lane/sr/sheets/SALRENDER_DTOR/src/00c554f0.cpp): ??_G of the shared header class, slot 0 of vftable 0x012B8A78; it calls the landed destructor 00c55510.
- 00c55520 (draft, NOT compiled: /opt/fable_lane/sr/sheets/SALRENDER_DTOR/src/00c55520.cpp): ??_G of the shared header class, slot 0 of vftable 0x012B8A8C; it calls the landed destructor 00c55540.
- 00c55550 (draft, NOT compiled: /opt/fable_lane/sr/sheets/SALRENDER_DTOR/src/00c55550.cpp): ??_G of the shared header class, slot 0 of vftable 0x012B8AA0; it calls the landed destructor 00c55570.
- 00c55580 (draft, NOT compiled: /opt/fable_lane/sr/sheets/SALRENDER_DTOR/src/00c55580.cpp): ??_G of the shared header class, slot 0 of vftable 0x012B8AB4; it calls the landed destructor 00c555a0.
- 00c555b0 (draft, NOT compiled: /opt/fable_lane/sr/sheets/SALRENDER_DTOR/src/00c555b0.cpp): ??_G of the shared header class, slot 0 of vftable 0x012B8AC8; it calls the landed destructor 00c555d0.

## Settled: do not decide again
- A has released the six rows; they stand under a claim of B dated 2026-12-22.
- Names: A's research, wt_coord/rebuild/candidates/manual/naming/link_first/agents/NR: NR6/PROPOSALS.tsv for 00c554c0, NR2/PROPOSALS.tsv for the other five; verdict DESCRIPTIVE, kind sdk. One source, so all six descriptive lines of tables.tsv are needed.
- Form: scaffolding in the row itself, as the landed ??_G rows 0x00456851 and its family. NOT a thin row of 00c55270: a ??_G row made thin is the gthin shape, which EXTRA_RULES (gate rules for home changes, point 2) does not approve for new rows. An earlier version of this sheet had the thin form; do not use it without a ruling of main.
- Default construction, not the copy form of 0x00456851: the header constructor is inline and empty, a copy would pull CSalMutex copies.
- Copies to compare: ??_G, ??1 and, if emitted, ??0 of each class against 00c55270, the homes 00c554e0 .. 00c555d0 and the constructor rows 00c55070 .. 00c55110. ??1 of 00c55270 is already recorded IDENTICAL with each home (CX1_SALDTOR_1 logs).
- Not part of this kit: 00c6d350, 00c6e1d0, 00c6ecb0 (the ??_G of the three base classes) carry the same stand-in and are still with A.

## Read or inferred
- Read: all twelve rows, the headers, retail bytes of 00c554c0, both PROPOSALS files, the CX1_SALDTOR_1 logs.
- Inferred: that ??_G calls ~CSalRender{X} and does not expand its jump. The unit 00c55270 emits these ??1 copies and has no other user for them. If a row does expand it (call to the base destructor), stop and report.

STATUS: READY TO TRY (one row first, 00c554c0; the other five have the same text)
