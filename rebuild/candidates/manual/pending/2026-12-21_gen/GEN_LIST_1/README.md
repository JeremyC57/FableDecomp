# GEN_LIST_1: the libpk list tables of seven item types take the names of the shared PKCTRList<T>

98 rows. libpk has no PDB and no RTTI, so all names are descriptive. The template, its slot map and its method names are those of libpk/PKCTRList.h; the item type of a table is the one
its slot 10, a landed ForEach row, already carries. A deleting destructor of such a list emits the whole table, so every slot of the table must carry its real name before the object links:
hence whole tables in one kit.

| class | table | slot 4, deleting destructor | destructor | slot 10 | slots 5 to 9 and 11 to 15 |
|---|---|---|---|---|---|
| PKCTRList<CDriverGroup> | 0x012B2308 | 0x00C0F490 | 0x00C0EFA0 | 0x00C0FAE0 (landed) | 0x00C0F3C0 0x00C0F3D0 0x00C0F3E0 0x00C0F400 0x00C0F420 0x00C0F440 0x00C0F450 0x00C0F460 0x00C0F470 0x00C0F480 |
| PKCTRList<CGridCursor> | 0x012B4210 | 0x00C2B010 | 0x00C2ACC0 | 0x00C2B180 (landed) | 0x00C2AF40 0x00C2AF50 0x00C2AF60 0x00C2AF80 0x00C2AFA0 0x00C2AFC0 0x00C2AFD0 0x00C2AFE0 0x00C2AFF0 0x00C2B000 |
| PKCTRList<CSoundEmitter> | 0x012B44C8 | 0x00C2C0A0 | 0x00C2BF90 | 0x00C2C0D0 (landed) | 0x00C2BFD0 0x00C2BFE0 0x00C2BFF0 0x00C2C010 0x00C2C030 0x00C2C050 0x00C2C060 0x00C2C070 0x00C2C080 0x00C2C090 |
| PKCTRList<CAmbientEmitter> | 0x012B50F0 | 0x00C36890 | 0x00C36790 | 0x00C368C0 (landed) | 0x00C367C0 0x00C367D0 0x00C367E0 0x00C36800 0x00C36820 0x00C36840 0x00C36850 0x00C36860 0x00C36870 0x00C36880 |
| PKCTRList<CAmbientSource> | 0x012B5298 | 0x00C38040 | 0x00C37F40 | 0x00C38070 (landed) | 0x00C37F70 0x00C37F80 0x00C37F90 0x00C37FB0 0x00C37FD0 0x00C37FF0 0x00C38000 0x00C38010 0x00C38020 0x00C38030 |
| PKCTRList<CAmbientEvent> | 0x012B7BC8 | 0x00C451F0 | 0x00C450F0 | 0x00C45220 (landed) | 0x00C45120 0x00C45130 0x00C45140 0x00C45160 0x00C45180 0x00C451A0 0x00C451B0 0x00C451C0 0x00C451D0 0x00C451E0 |
| PKCTRList<CSegment> | 0x012B4740 | 0x00C2DDC0 | 0x00C2DCC0 | 0x00C2DDF0 (landed) | 0x00C2DCF0 0x00C2DD00 0x00C2DD10 0x00C2DD30 0x00C2DD50 0x00C2DD70 0x00C2DD80 0x00C2DD90 0x00C2DDA0 0x00C2DDB0 |

Slots of these tables that already had the right name are not in the kit.

**The keyed list of CSegment, table 0x012B4788.** 0x00C2DFC0 and 0x00C2DDE0 were landed as PKCTRList<CSegment>. That table has its own functions in slots 0 to 3, 16 and 17, so it is not the abstract
list; the abstract one is 0x012B4740 (slots 0 to 3 _purecall). It is not CSegmentList either: that is the next table, 0x012B47D0, with its own landed constructor and destructors. The tables 0x012B4788
and 0x012B47D0 hold the same functions in slots 0 to 3 and 16 and differ in slot 4. So 0x012B4788 is the class between the two: PKCTRKeyedList<CSegment, CString, &CSegment::GetName>, new header
libpk/PKCTRKeyedList.h. The template name is that of the 16 landed comparator rows (0x00C0A010 and others). GetName is an invented inline getter for the member at +8.

| address | old name | new name (member of the keyed list) |
|---|---|---|
| 0x00C2DFC0 | deleting destructor of PKCTRList<CSegment> | deleting destructor |
| 0x00C2DDE0 | destructor of PKCTRList<CSegment> | destructor |
| 0x00C2DF40 0x00C2DF60 0x00C2DF80 0x00C2DFA0 | CSegmentNameComparator::Equal, Less, EqualToKey, LessThanKey | IsEqual, IsLess, IsKeyEqual, IsKeyLess |
| 0x00C2DEB0 | CSegmentList::TransferAllFrom | TransferAllFrom |
| 0x00C2DF20 | generated name | FindByKey |

**Which class owns which destructor (read from Fable.exe with owner_of.py).** 0x00C2DCC0 and 0x00C2DDE0 are two bodies with the same 7 bytes (store 0x012B1AB0, return).
- 0x00C2DDE0 is called by the deleting destructor 0x00C2DFC0 and by the unwind funclets 0x01213B60, 0x01213B80, 0x01213BA8 and 0x01213BDE. The only pointer to 0x00C2DFC0 is 0x012B4798, slot 4 of table 0x012B4788.
  The only instruction that stores this table is in the constructor 0x00C2DE90. This is the table with its own functions in slots 0 to 3, 16 and 17: the keyed list.
- 0x00C2DCC0 is called only by the deleting destructor 0x00C2DDC0. The only pointer to 0x00C2DDC0 is 0x012B4750, slot 4 of table 0x012B4740. The only instruction that stores that table is in the
  constructor 0x00C2DCD0. Slots 0 to 3 are _purecall: the abstract PKCTRList<CSegment>.

**Self renames given in HAND.tsv (3 lines, approved by the coordinator).** 0x00C2DDE0 (its own self) and 0x00C2DFC0 (its own self and its callee 0x00C2DDE0). The new objects also hold the functions of the base
class PKCTRList<CSegment>, so the old names stay in them and the build tool does not take the rename from the table alone. The three pairs are the same as in the kit's table. leafeq.py --retail-addr passes for
both rows (7 bytes and 1 relocation; 30 bytes and 2 relocations), and pk_all finds no unequal copy.

**Funclet rows in HAND.tsv (4 lines).** 0x01213B60, 0x01213B80, 0x01213BA8 and 0x01213BDE call 0x00C2DDE0 directly, and at HEAD they bind it as ~PKCTRList<CSegment>. The build tool lets that name move to
0x00C2DCC0 only when every row that uses it at 0x00C2DDE0 gives it up, so each funclet row names the pair. In the new object the funclet calls the keyed list's destructor where retail's operand is 0x00C2DDE0, and
does not use the old name (`funclet_call.py`, retail calls at 0x01213B63, 0x01213B83, 0x01213BAB, 0x01213BE1). These four and 0x00C2DFC0 are all the rows that bind the old name there (census of HEAD).

**Repaired emitters (DECLDIFF.tsv).** 0x00C2DA20, 0x00C2DBE0, 0x00C2DFE0, 0x00C2E030 and 0x00C2E080 include libpk/CSegmentFile.h. Their own functions keep every byte; the CSegmentList table in them now
names the keyed list's functions. In 0x00C2E080 the base destructors stay out of line, so that it emits no 31-byte form of their deleting destructors. The other units that include the header
(73 units and 31 funclet units looked at) compile to the same object. The unwind funclets of the five are in THIN.tsv.

**Five more Find and Remove rows.** 0x00C09E80 0x00C0F2F0 0x00C23590 0x00C237B0 0x00C238A0 come from lane NE3's kit NE3_LIST_1, which does not land (one owner for the list family). Sources and
evidence are NE3's.

**Shared headers.** New libpk/PKCTRKeyedList.h; libpk/CSegmentFile.h gets the class between; engine/CString.h gets the opt-in FABLE_RETAIL_CSTRING_COMPARE (one declaration, one inline conversion).

**Tables without RTTI.** `vtnortti.py` read every slot of every table against retail; records in VT_ACCEPT.tsv, logs/vt_<address>.expected and logs/vtnortti_<address>.txt. No landed row stores these
eight tables, so their addresses come from the slot-4 function (list in the kit's work folder, checked against retail by the tool).

**Tests.** Those that only printed PASS or tested the old stand-in are replaced.

**0x00C09890** is slot 4 of the root table 0x012B1AB0 (slots 0 to 3 _purecall). HEAD's bindings already call that table CTypedListBase's, so its deleting destructor takes the same class; every unit that
emits the root's vtable references it.

**Funclet rows without a self line.** 0x01213BA0, 0x01213BA8 and 0x01213BB0 are include-only EH funclet rows that `self_symbols.tsv` has no line for. The own-function check of the build takes the self of their parent, 0x00C2DA20, `??0CSegmentFile@@QAE@PAXK@Z`, which is also their landed Leaf line: the own function of a funclet row is its parent's.

**Undefined names.** Names that the kit's objects refer to and nothing defines: 62 at HEAD, 46 after the kit. New to the link: 0.

**Definer comparison (gate step 6b, both directions).** Run on the built objects with `strongdef_check.py` and `comdat_cmp.py`; log `logs/kit_6b.log`.
- New selves: 85. Landed units that define one of them: 39 copies:

| row | new self | selection here | landed definer | selection there | code identical | used there |
|---|---|---|---|---|---|---|
| 0x00C09890 | `??_GCTypedListBase@@UAEPAXI@Z` | pick-any | 0x00C098B0 | pick-any | yes | yes |
| 0x00C09890 | `??_GCTypedListBase@@UAEPAXI@Z` | pick-any | 0x00C09DE0 | pick-any | yes | yes |
| 0x00C09890 | `??_GCTypedListBase@@UAEPAXI@Z` | pick-any | 0x00C09E00 | pick-any | yes | yes |
| 0x00C09890 | `??_GCTypedListBase@@UAEPAXI@Z` | pick-any | 0x00C0EF80 | pick-any | yes | yes |
| 0x00C09890 | `??_GCTypedListBase@@UAEPAXI@Z` | pick-any | 0x00C0F030 | pick-any | yes | yes |
| 0x00C09890 | `??_GCTypedListBase@@UAEPAXI@Z` | pick-any | 0x00C0F070 | pick-any | yes | yes |
| 0x00C09890 | `??_GCTypedListBase@@UAEPAXI@Z` | pick-any | 0x00C0F160 | pick-any | yes | yes |
| 0x00C09890 | `??_GCTypedListBase@@UAEPAXI@Z` | pick-any | 0x00C0F180 | pick-any | yes | yes |
| 0x00C09890 | `??_GCTypedListBase@@UAEPAXI@Z` | pick-any | 0x00C0F270 | pick-any | yes | yes |
| 0x00C09890 | `??_GCTypedListBase@@UAEPAXI@Z` | pick-any | 0x00C15160 | pick-any | yes | yes |
| 0x00C09890 | `??_GCTypedListBase@@UAEPAXI@Z` | pick-any | 0x00C15290 | pick-any | yes | yes |
| 0x00C09890 | `??_GCTypedListBase@@UAEPAXI@Z` | pick-any | 0x00C15380 | pick-any | yes | yes |
| 0x00C09890 | `??_GCTypedListBase@@UAEPAXI@Z` | pick-any | 0x00C2CBD0 | pick-any | yes | yes |
| 0x00C09890 | `??_GCTypedListBase@@UAEPAXI@Z` | pick-any | 0x00C2CD90 | pick-any | yes | yes |
| 0x00C09890 | `??_GCTypedListBase@@UAEPAXI@Z` | pick-any | 0x00C2F380 | pick-any | yes | yes |
| 0x00C09890 | `??_GCTypedListBase@@UAEPAXI@Z` | pick-any | 0x00C2F390 | pick-any | yes | yes |
| 0x00C09890 | `??_GCTypedListBase@@UAEPAXI@Z` | pick-any | 0x00C2F3A0 | pick-any | yes | yes |
| 0x00C09890 | `??_GCTypedListBase@@UAEPAXI@Z` | pick-any | 0x00C2F4A0 | pick-any | yes | yes |
| 0x00C09890 | `??_GCTypedListBase@@UAEPAXI@Z` | pick-any | 0x00C2F590 | pick-any | yes | yes |
| 0x00C09890 | `??_GCTypedListBase@@UAEPAXI@Z` | pick-any | 0x00C2F5B0 | pick-any | yes | yes |
| 0x00C09890 | `??_GCTypedListBase@@UAEPAXI@Z` | pick-any | 0x00C2F6A0 | pick-any | yes | yes |
| 0x00C09890 | `??_GCTypedListBase@@UAEPAXI@Z` | pick-any | 0x00C2F6C0 | pick-any | yes | yes |
| 0x00C09890 | `??_GCTypedListBase@@UAEPAXI@Z` | pick-any | 0x00C2F7B0 | pick-any | yes | yes |
| 0x00C09890 | `??_GCTypedListBase@@UAEPAXI@Z` | pick-any | 0x00C30AB0 | pick-any | yes | yes |
| 0x00C09890 | `??_GCTypedListBase@@UAEPAXI@Z` | pick-any | 0x00C30AC0 | pick-any | yes | yes |
| 0x00C09890 | `??_GCTypedListBase@@UAEPAXI@Z` | pick-any | 0x00C30BB0 | pick-any | yes | yes |
| 0x00C09890 | `??_GCTypedListBase@@UAEPAXI@Z` | pick-any | 0x00C3ACC0 | pick-any | yes | yes |
| 0x00C09890 | `??_GCTypedListBase@@UAEPAXI@Z` | pick-any | 0x00C3ACD0 | pick-any | yes | yes |
| 0x00C09890 | `??_GCTypedListBase@@UAEPAXI@Z` | pick-any | 0x00C3ADC0 | pick-any | yes | yes |
| 0x00C09890 | `??_GCTypedListBase@@UAEPAXI@Z` | pick-any | 0x00C3B250 | pick-any | yes | yes |
| 0x00C09890 | `??_GCTypedListBase@@UAEPAXI@Z` | pick-any | 0x00C3B260 | pick-any | yes | yes |
| 0x00C09890 | `??_GCTypedListBase@@UAEPAXI@Z` | pick-any | 0x00C3B350 | pick-any | yes | yes |
| 0x00C09890 | `??_GCTypedListBase@@UAEPAXI@Z` | pick-any | 0x00C475E0 | pick-any | yes | yes |
| 0x00C09890 | `??_GCTypedListBase@@UAEPAXI@Z` | pick-any | 0x00C475F0 | pick-any | yes | yes |
| 0x00C09890 | `??_GCTypedListBase@@UAEPAXI@Z` | pick-any | 0x00C47600 | pick-any | yes | yes |
| 0x00C09890 | `??_GCTypedListBase@@UAEPAXI@Z` | pick-any | 0x00C476F0 | pick-any | yes | yes |
| 0x00C09890 | `??_GCTypedListBase@@UAEPAXI@Z` | pick-any | 0x00C47710 | pick-any | yes | yes |
| 0x00C09890 | `??_GCTypedListBase@@UAEPAXI@Z` | pick-any | 0x00C47800 | pick-any | yes | yes |
| 0x00C09890 | `??_GCTypedListBase@@UAEPAXI@Z` | pick-any | 0x012139E3 | pick-any | yes | yes |

- Functions of other landed rows that the kit's objects emit: 70:

| row | function | selection here | home | selection of the home | code identical | origin |
|---|---|---|---|---|---|---|
| 0x00C0EAD0 | `??_GCDriver@@QAEPAXI@Z` | pick-any | 0x00C0EEF0 | pick-any | yes | HEAD had it |
| 0x00C0EFA0 | `??_GCTypedListBase@@UAEPAXI@Z` | pick-any | 0x00C09890 | pick-any | yes | new |
| 0x00C0F490 | `??_GCTypedListBase@@UAEPAXI@Z` | pick-any | 0x00C09890 | pick-any | yes | new |
| 0x00C2ACC0 | `??_GCTypedListBase@@UAEPAXI@Z` | pick-any | 0x00C09890 | pick-any | yes | new |
| 0x00C2B010 | `??_GCTypedListBase@@UAEPAXI@Z` | pick-any | 0x00C09890 | pick-any | yes | new |
| 0x00C2BF90 | `??_GCTypedListBase@@UAEPAXI@Z` | pick-any | 0x00C09890 | pick-any | yes | new |
| 0x00C2C0A0 | `??_GCTypedListBase@@UAEPAXI@Z` | pick-any | 0x00C09890 | pick-any | yes | new |
| 0x00C2DA20 | `??1?$PKCTRKeyedList@UCSegment@@VCString@@$1?GetName@1@QBEABV2@XZ@@UAE@XZ` | pick-any | 0x00C2DDE0 | pick-any | yes | new |
| 0x00C2DA20 | `??1?$PKCTRList@UCSegment@@@@UAE@XZ` | pick-any | 0x00C2DCC0 | pick-any | yes | HEAD had it |
| 0x00C2DA20 | `??_G?$PKCTRKeyedList@UCSegment@@VCString@@$1?GetName@1@QBEABV2@XZ@@UAEPAXI@Z` | pick-any | 0x00C2DFC0 | pick-any | yes | new |
| 0x00C2DA20 | `??_G?$PKCTRList@UCSegment@@@@UAEPAXI@Z` | pick-any | 0x00C2DDC0 | pick-any | yes | HEAD had it |
| 0x00C2DA20 | `??_GCTypedListBase@@UAEPAXI@Z` | pick-any | 0x00C09890 | pick-any | yes | HEAD had it |
| 0x00C2DBE0 | `??1?$PKCTRKeyedList@UCSegment@@VCString@@$1?GetName@1@QBEABV2@XZ@@UAE@XZ` | pick-any | 0x00C2DDE0 | pick-any | yes | new |
| 0x00C2DBE0 | `??1?$PKCTRList@UCSegment@@@@UAE@XZ` | pick-any | 0x00C2DCC0 | pick-any | yes | HEAD had it |
| 0x00C2DBE0 | `??_GCTypedListBase@@UAEPAXI@Z` | pick-any | 0x00C09890 | pick-any | yes | HEAD had it |
| 0x00C2DCC0 | `??_GCTypedListBase@@UAEPAXI@Z` | pick-any | 0x00C09890 | pick-any | yes | new |
| 0x00C2DDC0 | `??_GCTypedListBase@@UAEPAXI@Z` | pick-any | 0x00C09890 | pick-any | yes | new |
| 0x00C2DDE0 | `??1?$PKCTRList@UCSegment@@@@UAE@XZ` | pick-any | 0x00C2DCC0 | pick-any | yes | HEAD had it |
| 0x00C2DDE0 | `??_GCTypedListBase@@UAEPAXI@Z` | pick-any | 0x00C09890 | pick-any | yes | HEAD had it |
| 0x00C2DFC0 | `??_G?$PKCTRList@UCSegment@@@@UAEPAXI@Z` | pick-any | 0x00C2DDC0 | pick-any | yes | HEAD had it |
| 0x00C2DFC0 | `??_GCTypedListBase@@UAEPAXI@Z` | pick-any | 0x00C09890 | pick-any | yes | HEAD had it |
| 0x00C2DFE0 | `??1?$PKCTRKeyedList@UCSegment@@VCString@@$1?GetName@1@QBEABV2@XZ@@UAE@XZ` | pick-any | 0x00C2DDE0 | pick-any | yes | new |
| 0x00C2DFE0 | `??1?$PKCTRList@UCSegment@@@@UAE@XZ` | pick-any | 0x00C2DCC0 | pick-any | yes | HEAD had it |
| 0x00C2DFE0 | `??_G?$PKCTRKeyedList@UCSegment@@VCString@@$1?GetName@1@QBEABV2@XZ@@UAEPAXI@Z` | pick-any | 0x00C2DFC0 | pick-any | yes | new |
| 0x00C2DFE0 | `??_G?$PKCTRList@UCSegment@@@@UAEPAXI@Z` | pick-any | 0x00C2DDC0 | pick-any | yes | HEAD had it |
| 0x00C2DFE0 | `??_GCTypedListBase@@UAEPAXI@Z` | pick-any | 0x00C09890 | pick-any | yes | HEAD had it |
| 0x00C2E030 | `??1?$PKCTRKeyedList@UCSegment@@VCString@@$1?GetName@1@QBEABV2@XZ@@UAE@XZ` | pick-any | 0x00C2DDE0 | pick-any | yes | new |
| 0x00C2E030 | `??1?$PKCTRList@UCSegment@@@@UAE@XZ` | pick-any | 0x00C2DCC0 | pick-any | yes | HEAD had it |
| 0x00C2E030 | `??_GCTypedListBase@@UAEPAXI@Z` | pick-any | 0x00C09890 | pick-any | yes | HEAD had it |
| 0x00C2E080 | `??_G?$PKCTRKeyedList@UCSegment@@VCString@@$1?GetName@1@QBEABV2@XZ@@UAEPAXI@Z` | pick-any | 0x00C2DFC0 | pick-any | yes | new |
| 0x00C2E080 | `??_G?$PKCTRList@UCSegment@@@@UAEPAXI@Z` | pick-any | 0x00C2DDC0 | pick-any | yes | new |
| 0x00C2E080 | `??_GCTypedListBase@@UAEPAXI@Z` | pick-any | 0x00C09890 | pick-any | yes | HEAD had it |
| 0x00C36790 | `??_GCTypedListBase@@UAEPAXI@Z` | pick-any | 0x00C09890 | pick-any | yes | new |
| 0x00C36890 | `??_GCTypedListBase@@UAEPAXI@Z` | pick-any | 0x00C09890 | pick-any | yes | new |
| 0x00C37F40 | `??_GCTypedListBase@@UAEPAXI@Z` | pick-any | 0x00C09890 | pick-any | yes | new |
| 0x00C38040 | `??_GCTypedListBase@@UAEPAXI@Z` | pick-any | 0x00C09890 | pick-any | yes | new |
| 0x00C450F0 | `??_GCTypedListBase@@UAEPAXI@Z` | pick-any | 0x00C09890 | pick-any | yes | new |
| 0x00C451F0 | `??_GCTypedListBase@@UAEPAXI@Z` | pick-any | 0x00C09890 | pick-any | yes | new |
| 0x01213B60 | `??1?$PKCTRKeyedList@UCSegment@@VCString@@$1?GetName@1@QBEABV2@XZ@@UAE@XZ` | pick-any | 0x00C2DDE0 | pick-any | yes | new |
| 0x01213B60 | `??1?$PKCTRList@UCSegment@@@@UAE@XZ` | pick-any | 0x00C2DCC0 | pick-any | yes | HEAD had it |
| 0x01213B60 | `??_G?$PKCTRKeyedList@UCSegment@@VCString@@$1?GetName@1@QBEABV2@XZ@@UAEPAXI@Z` | pick-any | 0x00C2DFC0 | pick-any | yes | new |
| 0x01213B60 | `??_G?$PKCTRList@UCSegment@@@@UAEPAXI@Z` | pick-any | 0x00C2DDC0 | pick-any | yes | HEAD had it |
| 0x01213B60 | `??_GCTypedListBase@@UAEPAXI@Z` | pick-any | 0x00C09890 | pick-any | yes | HEAD had it |
| 0x01213B80 | `??1?$PKCTRKeyedList@UCSegment@@VCString@@$1?GetName@1@QBEABV2@XZ@@UAE@XZ` | pick-any | 0x00C2DDE0 | pick-any | yes | new |
| 0x01213B80 | `??1?$PKCTRList@UCSegment@@@@UAE@XZ` | pick-any | 0x00C2DCC0 | pick-any | yes | HEAD had it |
| 0x01213B80 | `??_GCTypedListBase@@UAEPAXI@Z` | pick-any | 0x00C09890 | pick-any | yes | HEAD had it |
| 0x01213BA0 | `??1?$PKCTRKeyedList@UCSegment@@VCString@@$1?GetName@1@QBEABV2@XZ@@UAE@XZ` | pick-any | 0x00C2DDE0 | pick-any | yes | new |
| 0x01213BA0 | `??1?$PKCTRList@UCSegment@@@@UAE@XZ` | pick-any | 0x00C2DCC0 | pick-any | yes | HEAD had it |
| 0x01213BA0 | `??_G?$PKCTRKeyedList@UCSegment@@VCString@@$1?GetName@1@QBEABV2@XZ@@UAEPAXI@Z` | pick-any | 0x00C2DFC0 | pick-any | yes | new |
| 0x01213BA0 | `??_G?$PKCTRList@UCSegment@@@@UAEPAXI@Z` | pick-any | 0x00C2DDC0 | pick-any | yes | HEAD had it |
| 0x01213BA0 | `??_GCTypedListBase@@UAEPAXI@Z` | pick-any | 0x00C09890 | pick-any | yes | HEAD had it |
| 0x01213BA8 | `??1?$PKCTRKeyedList@UCSegment@@VCString@@$1?GetName@1@QBEABV2@XZ@@UAE@XZ` | pick-any | 0x00C2DDE0 | pick-any | yes | new |
| 0x01213BA8 | `??1?$PKCTRList@UCSegment@@@@UAE@XZ` | pick-any | 0x00C2DCC0 | pick-any | yes | HEAD had it |
| 0x01213BA8 | `??_G?$PKCTRKeyedList@UCSegment@@VCString@@$1?GetName@1@QBEABV2@XZ@@UAEPAXI@Z` | pick-any | 0x00C2DFC0 | pick-any | yes | new |
| 0x01213BA8 | `??_G?$PKCTRList@UCSegment@@@@UAEPAXI@Z` | pick-any | 0x00C2DDC0 | pick-any | yes | HEAD had it |
| 0x01213BA8 | `??_GCTypedListBase@@UAEPAXI@Z` | pick-any | 0x00C09890 | pick-any | yes | HEAD had it |
| 0x01213BB0 | `??1?$PKCTRKeyedList@UCSegment@@VCString@@$1?GetName@1@QBEABV2@XZ@@UAE@XZ` | pick-any | 0x00C2DDE0 | pick-any | yes | new |
| 0x01213BB0 | `??1?$PKCTRList@UCSegment@@@@UAE@XZ` | pick-any | 0x00C2DCC0 | pick-any | yes | HEAD had it |
| 0x01213BB0 | `??_G?$PKCTRKeyedList@UCSegment@@VCString@@$1?GetName@1@QBEABV2@XZ@@UAEPAXI@Z` | pick-any | 0x00C2DFC0 | pick-any | yes | new |
| 0x01213BB0 | `??_G?$PKCTRList@UCSegment@@@@UAEPAXI@Z` | pick-any | 0x00C2DDC0 | pick-any | yes | HEAD had it |
| 0x01213BB0 | `??_GCTypedListBase@@UAEPAXI@Z` | pick-any | 0x00C09890 | pick-any | yes | HEAD had it |
| 0x01213BC8 | `??1?$PKCTRKeyedList@UCSegment@@VCString@@$1?GetName@1@QBEABV2@XZ@@UAE@XZ` | pick-any | 0x00C2DDE0 | pick-any | yes | new |
| 0x01213BC8 | `??1?$PKCTRList@UCSegment@@@@UAE@XZ` | pick-any | 0x00C2DCC0 | pick-any | yes | HEAD had it |
| 0x01213BC8 | `??_GCTypedListBase@@UAEPAXI@Z` | pick-any | 0x00C09890 | pick-any | yes | HEAD had it |
| 0x01213BD0 | `??1?$PKCTRKeyedList@UCSegment@@VCString@@$1?GetName@1@QBEABV2@XZ@@UAE@XZ` | pick-any | 0x00C2DDE0 | pick-any | yes | new |
| 0x01213BD0 | `??1?$PKCTRList@UCSegment@@@@UAE@XZ` | pick-any | 0x00C2DCC0 | pick-any | yes | HEAD had it |
| 0x01213BD0 | `??_GCTypedListBase@@UAEPAXI@Z` | pick-any | 0x00C09890 | pick-any | yes | HEAD had it |
| 0x01213BDE | `??1?$PKCTRKeyedList@UCSegment@@VCString@@$1?GetName@1@QBEABV2@XZ@@UAE@XZ` | pick-any | 0x00C2DDE0 | pick-any | yes | new |
| 0x01213BDE | `??1?$PKCTRList@UCSegment@@@@UAE@XZ` | pick-any | 0x00C2DCC0 | pick-any | yes | HEAD had it |
| 0x01213BDE | `??_GCTypedListBase@@UAEPAXI@Z` | pick-any | 0x00C09890 | pick-any | yes | HEAD had it |

**Header policy (coordinator, 2026-12-22).** 0x00C2E7A0 is not edited by the kit. Its local PKCAutoDeleteArray became avoidable when NE3_NR6_C landed libpk/PKCAutoDeleteArray.h, so it is graded with HEAD's policy (HDR_AS_HEAD.txt). It should move to that header in a later kit.

## Landing
- Queue subject: `land: the libpk list tables of seven item types take the PKCTRList names, and CSegment gets its keyed list (GEN kit GEN_LIST_1)`
- Body: `Deleting destructors, destructors and forwarders of seven PKCTRList tables under one template name per slot; table 012b4788 is the keyed list between PKCTRList<CSegment> and CSegmentList. All names descriptive (no PDB or RTTI in libpk).`
