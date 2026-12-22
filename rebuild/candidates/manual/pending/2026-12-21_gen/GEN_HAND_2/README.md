# GEN_HAND_2: ten libpk stand-ins take the names of their tables

Hand kit: each new source is compiled at the row path, and its leaf equals the landed leaf (bytes and relocation shape).

**libpk (no PDB or RTTI; DESCRIPTIVE, class names already landed on the same tables).**
- Visitor destructors 0x00C10730, 0x00C10760, 0x00C10770, 0x00C2ABD0: empty virtual destructors that leave only the base table store.
- 0x00C10740, slot 1 of the table 0x012B260C: the deleting destructor of the abstract base CItemVisitor (slot 0 is _purecall). It was landed as CVtable_012b260c, the table's address name. The three
  visitor destructors above emit a copy of this function under the name CItemVisitor, so the row must carry it too: one address, one name.
  One landed row still has another name for this base: 0x00C19D90 (CVisitorBase_00c19d90, a local model with one undefined slot v00). It is not in this kit, so the table 0x012B260C stays split.
- 0x00C2A620 keeps its name for now; only its source changes (see below).
- The five mailbox channel constructors 0x00C3A700, 0x00C3A720, 0x00C3A740, 0x00C3A760, 0x00C3A780 (CInstance Final, Format, Frame, Start, Stop).
- 0x00C10150 and 0x00C10190 keep their landed names and get the missing descriptive_names.tsv line.

**Corrected names.** The five channel constructors were `CThingNoiseDef::Transfer`.

**Class-rename rule.** Every class name used here is already landed on the same table; only single functions change class.

**Side moves.** The ten base and member constructors the channel constructors call (0x00C39290 to 0x00C39990 and 0x00C39D30 to 0x00C3A520) and the base table 0x012B4158 become standin: every caller now binds their one stand-in name. The tables 0x012B2614 and 0x012B261C become agree_descriptive. The four visitor destructors stay split until their deleting destructors 0x00C10820, 0x00C10840, 0x00C10860 and 0x00C2ABE0 land (lane NE2).

**0x00C2A620 becomes an include-only row (Option S) of SendState 0x00C2A7A0, under its present name.** SendState keeps `this` in edx across the constructor call. VC7.1 does that only when it compiled the constructor's body before the caller in the same unit and the body is no pick-any copy: six inline spellings all give SendState 82 bytes instead of 77. So retail defines the constructor in SendState's unit, as that landed unit already does. HEAD has the same strong definition in both rows (LNK2005); now both rows are the one unit. The class rename (CNavigatorStateMessage to CGridCursorUpdateVisitor) of 0x00C2A7A0, 0x00C2A620 and the funclet 0x01213599 follows in the next kit, because gate step 6b wants the parent unit unchanged in the kit that adds an include-only row. Until then 0x00C2ABD0 stays split.

**Homes of the ten functions (gate step 6b).** In the first build eight homes were strong definitions, while a landed unit already emits the same function as a pick-any copy, so gate step 6b would have refused the kit. Now each home is a pick-any copy too, and the landed units do not change.
- 0x00C3A700, 0x00C3A720, 0x00C3A740, 0x00C3A760, 0x00C3A780 are include-only rows (Option S) of the unit of 0x00C39130, which builds the objects inline. CATALOG_EDITS.tsv gives them that unit's own flags (`/EHsc`).
- 0x00C10730, 0x00C10760 (emitted by the unit of 0x00C104F0) and 0x00C10770 (by the unit of 0x00C10400) take the class from the shared visitor header (below): the destructor is implicit, as in those units, and a file-local helper that is never called makes the object emit it. They do not include the units, because those units carry a wrong copy of `~CItemList` 0x01210C80 (HEAD debt), which the rows would have taken over.
- 0x00C2ABD0 gets the same helper form.

**Catalog names.** ORACLE_EDITS.tsv gives the auto-re-candidates name of every renamed row.

**Tests.** The five channel constructors have behaviour tests that run the constructor from the row's object; the other callees of the included unit are empty stubs. The three visitor tests are the landed placeholders (they only print PASS).

**Shared visitor header (coordinator, 2026-12-22).** `rebuild/include/engine/CItemVisitor.h` is new: a descriptive libpk model (no PDB, no RTTI) of `CItemVisitor` and its three
visitors `CCollectAllItems`, `CCollectFreeMatchesA`, `CCollectFreeMatchesB`. The homes 0x00C10730, 0x00C10760 and 0x00C10770 include it. The landed rows 0x00C10720 and 0x00C10400
are switched to it; their whole objects are equal to HEAD's (proven under `SAMEOBJ`); in 0x00C10400 only
the numbers of the compiler's own `$T` labels differ. A later kit respells the item type of 0x00C10150 and 0x00C10190.

Three landed rows keep their local visitor model and are not in this kit:
- 0x00C104F0: on the header VC7.1 writes its COMDAT sections in another order. The object is equal symbol by symbol (bytes, selections, named relocations), but not as a whole object.
- 0x00C10150 and 0x00C10190: they spell the item `CVisitedItem`, so on the header their own symbols would change from `...PAUCVisitedItem@@@Z` to `...PAUCListItem@@@Z`. The vftables
  that 0x00C104F0 emits already reference the `CListItem` spelling, so those two selves are still open.

**How the six include-only rows are proven** (coordinator ruling 2026-12-22; `THIN.tsv` read by the build tool). 0x00C2A620 (unit 0x00C2A7A0) and the five channel constructors
0x00C3A700, 0x00C3A720, 0x00C3A740, 0x00C3A760, 0x00C3A780 (unit 0x00C39130): the row's own function equals HEAD's in bytes and relocations, and its whole object equals the unit's new
object symbol by symbol (section, selection, bytes, named relocations, undefined references; anonymous-namespace hashes aside).

Counts: whole object equal to HEAD's: 2 rows (0x00C10720, 0x00C10400). Whole object equal to the unit's new object, own function equal to HEAD's: 6 rows.

**One table line.** 0x00C39130 has the right leaf but no line in self_symbols.tsv, and reloc_bindings.tsv has only another caller's spelling for it. Its six unwind funclets do carry the name, so gate step 5 compared the constructor with the funclets and stopped the five channel rows that include its unit. The kit adds the missing reloc_bindings.tsv line (TABLE_CHANGES.tsv); the row itself does not change. GEN_GDEL_1 has two lines of the same kind.

**Two tables whose end the check cannot see.** VT_ACCEPT.tsv has five lines, written by hand for this kit with the coordinator's approval: 0x00C10730, 0x00C10740, 0x00C10760, 0x00C10770 (table 0x012B260C, CItemVisitor) and 0x00C2ABD0 (table 0x012B4158).
Neither table has RTTI. vtnortti.py reads each declared slot as OK and reports only that the dword after slot 1 is a code address. Both tables have exactly 2 slots, because the next address is a table of its own:
- 0x012B260C is stored at 0x00C100E2, and 0x012B2614 separately at 0x00C106CA (CCollectFreeMatchesA, bound by 0x00C104F0).
- 0x012B4158 is stored at 0x00C2AAE2, and 0x012B4160 separately at 0x00C2AAF2 (CGridCursorVisitor, bound by 0x00C37400).
Slot 0 of both is _purecall. DECLDIFF.tsv holds only its header line: the kit changes no emitted copy that needs a declaration.

**Undefined names.** Names that the kit's objects refer to and nothing defines: 21 at HEAD, 13 after the kit. New to the link: 0. (3 names are only new to these rows: a landed row already leaves them undefined.)

**Definer comparison (gate step 6b, both directions).** Run on the built objects with `strongdef_check.py` and `comdat_cmp.py`; log `logs/kit_6b.log`.
- New selves: 10. Landed units that define one of them: 8 copies:

| row | new self | selection here | landed definer | selection there | code identical | used there |
|---|---|---|---|---|---|---|
| 0x00C3A700 | `??0CInstanceFinalChannel@@QAE@XZ` | pick-any | 0x00C39130 | pick-any | yes | no |
| 0x00C3A720 | `??0CInstanceFormatChannel@@QAE@XZ` | pick-any | 0x00C39130 | pick-any | yes | no |
| 0x00C3A740 | `??0CInstanceFrameChannel@@QAE@XZ` | pick-any | 0x00C39130 | pick-any | yes | no |
| 0x00C3A760 | `??0CInstanceStartChannel@@QAE@XZ` | pick-any | 0x00C39130 | pick-any | yes | no |
| 0x00C3A780 | `??0CInstanceStopChannel@@QAE@XZ` | pick-any | 0x00C39130 | pick-any | yes | no |
| 0x00C10730 | `??1CCollectFreeMatchesA@@UAE@XZ` | pick-any | 0x00C104F0 | pick-any | yes | yes |
| 0x00C10760 | `??1CCollectFreeMatchesB@@UAE@XZ` | pick-any | 0x00C104F0 | pick-any | yes | yes |
| 0x00C10740 | `??_GCItemVisitor@@UAEPAXI@Z` | pick-any | 0x00C104F0 | pick-any | yes | yes |

- Functions of other landed rows that the kit's objects emit: 7:

| row | function | selection here | home | selection of the home | code identical | origin |
|---|---|---|---|---|---|---|
| 0x00C10400 | `??1CCollectAllItems@@UAE@XZ` | pick-any | 0x00C10770 | pick-any | yes | HEAD had it |
| 0x00C10400 | `??_GCItemVisitor@@UAEPAXI@Z` | pick-any | 0x00C10740 | pick-any | yes | HEAD had it |
| 0x00C10730 | `??_GCItemVisitor@@UAEPAXI@Z` | pick-any | 0x00C10740 | pick-any | yes | new |
| 0x00C10740 | `??1CCollectAllItems@@UAE@XZ` | pick-any | 0x00C10770 | pick-any | yes | new |
| 0x00C10760 | `??_GCItemVisitor@@UAEPAXI@Z` | pick-any | 0x00C10740 | pick-any | yes | new |
| 0x00C10770 | `??_GCItemVisitor@@UAEPAXI@Z` | pick-any | 0x00C10740 | pick-any | yes | new |
| 0x00C2ABD0 | `??_GCVtable_012b4158@@UAEPAXI@Z` | pick-any | 0x00C2AC00 | pick-any | yes | new |

## Landing
- Queue subject: `land: ten libpk stand-ins take the names of their tables (GEN kit GEN_HAND_2)`
- Body: `All names are DESCRIPTIVE: the class names are already landed on the same tables. Sources move to the shared headers where one exists; every leaf keeps its bytes.`
