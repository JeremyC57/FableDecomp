# C32V notes (2026-12-11)

Setup: tools in tools/ (grade.sh, gp.py = gen_payload + overrides, gates.py, pk.sh, linkdup.sh, trksim.sh, mkrun.sh, mkfiles.py, own.py,
strip_alt.py, qname.py). Triage of the 93 non-held bucket A rows in work/t0,tA,tB,tC: all 93 MATCH / RELOCATION_MATCH + PASS strict, no sweep.
Gate failures found in triage (triage_summary.tsv): tracker new splits (units), pk NEQ (script rows: CScriptGameResourceObject* dtors),
LNK2005 vs landed strong definers of header inlines (p31 "strong duplicate" gate), CODE tails (BOUNDS), active /alternatename in 4 tests.
Note: reloc_identity.labels() needs csv.field_size_limit raised, or it throws and a row reads 0 pairs (fixed in gates.py; GOTCHA).

## r1 (closed): 9 rows ready
00A43ED0, 00797750, 00797740, 009322B0, 00419CA0, 00A43E80, 00419D30, 007FA230, 00A43DF0. All gates pass; 0 new splits; no table lines;
3 tests lose inactive /alternatename pragma lines only. runs/r1.
r1 follow-up: the GATES test column now reads how each test reaches the row (tools/hostmodel.sh: includes-row / header-instance /
body-copy / model-only). 0x00797740 / 0x00797750 are model-only and go to ruling R-HOSTMODEL. Test-object identity of the pragma strip is in
evidence/TEST_STRIP_IDENTITY.txt. The 0x00A43E80 README wording is fixed (explicit `std::_Destroy<CLipSyncFrameData>` pulls in the `??_G`).
Link gate extended: definers = self/Leaf definers + landed rows at pk_all EQ addresses, all compiled (no_object=0).

## r2 (closed): 9 rows ready
00C69A70, 00A77780, 00939670, 00C6E050, 008818A0, 0088AC90, 00A44420, 0062D190 (T1B, BOUNDS line), 006E3890. All gates pass: strict and
non-strict grades, pk 0 NEQ, 22 definers with 0 duplicates, vtgate2 OK on 00939670, tracker 7 moves and 0 new splits. 8 TABLE adds (the
anonymous ctor carries the exe RTTI hash), 1 DESCRIPTIVE line (00C6E050, GameCODA SDK), 1 BOUNDS line. 0062D190's test is a body-copy
(R-HOSTMODEL); its 13 inactive pragma lines are stripped, with an identity proof. runs/r2.
Fixed on the way: mkrun.sh did not create $K/def, so missing definers were never compiled (r1 had none missing). mkfiles.py's anonymous-hash
regex now starts at a letter (`??0X` matched `0X`).

## r3 (closed): 6 rows ready, 1 held
0092CB30, 00AB1CC0, 009673B0, 00837570, 00699670, 00DA8BF0. All gates pass (39 definers, 0 duplicates; vtgate2 OK on 009673B0; objcheck
clean; tracker 2 moves, 0 new splits; 1 TABLE add). 00DA8BF0's test is a body-copy (R-HOSTMODEL). 00766DD0 is held (gate: test). Its row
source has a `FABLE_TEST_AUGMENTATION_MODEL` switch that its test uses to compile the row over model types, and no landed row has such a
switch. The same scan finds 007F6200 (`FABLE_TEST_TARGET_UPDATE_STANDINS`), which was already held. runs/r3.

## BAKED rows (in-place): both held
0x00CD3F40 is held at the tracker gate: a new split at 0x0143E920. The row binds `?PClass@CScriptDefinitionManager@@1V...` (Ego_d name
set), while landed 0x0122AEB0, a generic stand-in body, binds `?g_pointer_0143e920@@`. Landing it needs a unit that ports 0x0122AEB0 as
PClass's atexit destructor (T3 nf366). That unit would close the 0x00CD3F40 part of nf415. 0x0099A410 is held at LNK2005:
`??1CBaseClass@@UAE@XZ` against landed 0x0099A2E0, and `?Uninitialise@CInitBaseClass@@IAEXXZ` against landed 0x0099A360. Every other gate
passes for both. tools/trksim.sh now handles catalog rows in place: it maps the HEAD Source to the new text and replaces the self line.

## r5 (closed): 2 rows ready, with BOUNDS lines
0x0099E690 and 0x006BB390. Their tail starts 0x0099E750 and 0x006BB4A0 come from function_partition UNREFERENCED_INCOMPLETE and
manifest-gaps. Five other CODE-tail rows have BOUNDS lines ready but are held on another gate:
- 0x00871A80, 0x00A36A80, 0x00A68DE0: LNK2005, found only by the full definer set; triage missed them.
- 0x007FF2F0: pk_all, a 28-B NEQ `??_GCCharString` at landed self addresses 0x004509F8 / 0x00CD22A4.
- 0x00A868C0: T3 nf298 entry 10 stays open, because caller 0x00A86B30 binds a stand-in.
Test ports: 0x00A36A80's one active /alternatename is unused, so it is stripped. 0x00A90260's private-member call was tried twice and
both tries were TCC_FAIL, so it stays held. 0x0096A8B0 (20 aliases) and 0x0096AC20 (3) need real ports (bucket B work); not started.
## final counts: bucket A 104 = 26 ready (r1 9, r2 9, r3 6, r5 2; 4 depend on R-HOSTMODEL) + 1 gates-pass-not-packaged (00a868c0) + 77 held. Buckets B/C/D not started. No run r4 (the BAKED pair was gated under that name; both held, dir removed).
