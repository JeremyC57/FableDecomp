# B_REFPAIRS_1: five CODA reverb slot functions and eight STLport / CCountedPointer functions get their names

Account B link-first kit (B4; tables refpairs B6 and B7, sheets FWD_LIGHTNING and SAL_REVERB). Built with `respell_batch.py prep / build` (hand row edits; `logs/B_REFPAIRS_1.tsv`, `logs/HAND.tsv`, `logs/edits.patch`).
Built at 103f6e0d3c. Gated at 06fe9ae974. No shared header, no compiler flag and no test changes.

15 rows. All are in LINK_BREAKING_OPEN.

**1. Five slot functions of the CODA reverb classes.** They were landed as DoNothing_<address> and ReturnFalse_<address> of a made-up class T. In retail they stand in the class tables below. No landed row binds them by name yet; the rows that emit those tables follow in B_SALREVERB_1.

| Home | Name | Evidence |
|---|---|---|
| 0x00C6AC10 | CSalReverb::IsSoftware | slot 3 of 0x012B95A8, 0x012B95C4, 0x012BEDF4; symbol and body in SalBaseReverb.obj |
| 0x00C540E0 | CSalReverb::AddSwInput | slot 4 of the same tables and of 0x012B89C8; symbol and body in SalBaseReverb.obj |
| 0x00C71740 | CSalOpenALReverb::Process | slot 6 of 0x012BEDF4; symbol and body in SalOpenALReverb.obj |
| 0x00C6AC00 | CSalReverb::Release | slot 2 of 0x012B95A8 and 0x012B95C4; see below |
| 0x00C540F0 | CSalBaseReverb::GetFrame | slot 7 of 0x012B95C4 and 0x012B89C8; symbol in SalBaseReverb.obj, last slot of the class's table |

The objects are those of the GameCODA SDK 2.10 (CODAApi.lib). No PDB has these classes, so each name has a line in descriptive_names.tsv (DESCRIPTIVE.tsv).
Release is not a symbol of the SDK for this class: there the slot is pure. The name is that of the derived class's override in the same slot (slot 2 of 0x012B95C4 against slot 2 of 0x012B89C8, 0x00C54170).
B_SALREVERB_1 uses the same names.

**2. Seven homes that landed rows also hold a differing copy of.**

| Home | Name | Was |
|---|---|---|
| 0x005BC080 | std::vector<std::vector<std::pair<long,long> > >::~vector | OnReadFinished |
| 0x005BC0A3 | _M_clear of the same vector | OnReadFinished |
| 0x004DA6F7 | CCountedPointer<CTCLightningNode::CLightningBranch>::~CCountedPointer | _Forward |
| 0x004D799A | ReleaseData of the same pointer | ~CCountedPointer of a made-up pointee class |
| 0x00440BD0 | std::__destroy_aux, pair<C3DVector,CCharString> | the same with a made-up record class |
| 0x0053CC6A | std::__destroy_aux, map<unsigned long,NUISystem::CUIState> | _Destroy_range_pair |
| 0x005B26E9 | std::__destroy_aux, CDefPointer<const CThingBaseDef> | _Destroy_range_CFlash |

Each is an explicit instantiation of the shared template. The landed callers bind these names already.
0x004D799A is not one of the pairs: 0x004DA6F7 is a jump to it, and the two need the same class.
0x004DBEE7 still calls 0x004D799A by its stand-in name; it goes with another list.

**3. Three callers.**
- 0x0053CDA0 calls 0x0053CC6A. It was CActiveFile_OnReadFinished; its only caller, _M_insert_overflow 0x0053CEF6, binds the name _M_clear of vector<map<unsigned long,NUISystem::CUIState> >, which it has now.
- 0x007223D0 (~CTCHeroMorph) calls 0x005B26E9. Its Tattoos vector has CDefPointer<const CThingBaseDef> elements instead of the stand-in CFlash.
- 0x00721240 (reserve of that vector) held a copy of 0x005B26E9 of its own, 50 bytes against 29, through an explicit instantiation. That line goes, the function is declared only, and the call reaches the home.

**DIFFCOPY_REF.tsv** (eleven lines, agreed by account A). Nine landed rows hold a copy of a home that differs from retail and that their own code refers to. All eleven copies are at HEAD already under exactly this name; the kit changes none. Each line says what was tried. Either the row itself then differs from retail, or, for 0x00768210 and 0x007F2DC0, the row still matches but others get worse: the include rows 0x0076BA70 and 0x0076BAC0 differ, or copies of 0x007F3E90 and 0x007F47F0 do.

| Home | Rows with the copy | Bytes, copy and retail |
|---|---|---|
| 0x005BC080 | 0x005B76D1 0x005B8743 | 30, 35 |
| 0x005BC0A3 | 0x005B76D1 0x005B8743 | 30, 35 |
| 0x004DA6F7 | 0x007F2DC0 | 53, 5 |
| 0x00440BD0 | 0x00656837 | 29, 36 |
| 0x0053CC6A | 0x0053CD69 | 29, 27 |
| 0x005B26E9 | 0x007676A0 | 50, 29 |
| 0x005B26E9 | 0x00768210 0x0076BA70 0x0076BAC0 | 51, 29 |

`DIFFCOPY_OK.txt` names all fifteen outside copies that step 6b counts, with bytes and catalog positions: these eleven and four that nothing refers to (three of 0x004D799A, one more of 0x004DA6F7). `logs/copies.txt`.

**Homes that change from strong to pick-any.** Template members are pick-any COMDATs.
Homes: 0x004DA6F7, 0x005BC080, 0x005BC0A3, 0x0053CC6A, 0x0053CDA0, 0x005B26E9.

**Tests.** As at HEAD. `logs/kit_tests.log`.

**Proof that the leaves are unchanged.** `logs/leafeq.txt`: every row's leaf against its HEAD object, and the pick-any copies that differ from retail (NEQ) at HEAD and now.

**Moves.** EXPECTED_MOVES.tsv.

## Landing

- Queue subject: land: B_REFPAIRS_1, five CODA reverb slot functions and eight vector, range-destroy and counted-pointer functions get their names
- Body: 15 rows. Eight functions landed under stand-in names are STLport members and range destructors or CCountedPointer members of named types, five are slot functions of CSalReverb, CSalBaseReverb and CSalOpenALReverb. Eleven differing copies in landed rows are listed in DIFFCOPY_REF.tsv.
