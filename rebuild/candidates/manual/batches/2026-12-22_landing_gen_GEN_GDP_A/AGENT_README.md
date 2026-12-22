# GEN_GDP_A: the 23 adapter classes of PKCTRList<T>::ForEach

PKCTRList<T>::ForEach builds a small adapter on the stack and passes it to the container; the adapter takes a reference to the entry and gives the item to the caller's visitor.
There is one adapter class per item type. They are instances of one template now, PKCTRItemAdapter<T>: T is the item type that the landed PKCTRList<T>::ForEach carries which stores the table, and each
of the 23 tables has another T. The template name is invented in libpk's style (libpk has no PDB and no RTTI), so all names are descriptive (coordinator's approval, 2026-12-22).

| table | item type | slot 0, Visit | slot 1, deleting destructor | destructor | ForEach |
|---|---|---|---|---|---|
| 0x012B1C88 | CListItem | 0x00C0A120 | 0x00C0A140 | 0x00C0A0F0 | 0x00C0A0A0 |
| 0x012B1D44 | CScriptHost | 0x00C0A410 | 0x00C0A430 | 0x00C0A400 | 0x00C0A3B0 |
| 0x012B2348 | CBufferedSample | 0x00C0F540 | 0x00C0F560 | 0x00C0F530 | 0x00C0F4E0 |
| 0x012B2398 | CDriver | 0x00C0F740 | 0x00C0F760 | 0x00C0F730 | 0x00C0F6E0 |
| 0x012B23E8 | CQueuedEvent | 0x00C0F940 | 0x00C0F960 | 0x00C0F930 | 0x00C0F8E0 |
| 0x012B2438 | CDriverGroup | 0x00C0FB40 | 0x00C0FB60 | 0x00C0FB30 | 0x00C0FAE0 |
| 0x012B3AAC | CPooledResource | 0x00C24380 | 0x00C243A0 | 0x00C24370 | 0x00C24320 |
| 0x012B3AB4 | CSoundControl | 0x00C24430 | 0x00C24450 | 0x00C24420 | 0x00C243D0 |
| 0x012B3ABC | CSoundEvent | 0x00C244E0 | 0x00C24500 | 0x00C244D0 | 0x00C24480 |
| 0x012B4250 | CSoundResource | 0x00C2B090 | 0x00C2B0B0 | 0x00C2B080 | 0x00C2B030 |
| 0x012B4258 | CResourceEntry | 0x00C2B130 | 0x00C2B150 | 0x00C2B120 | 0x00C2B0D0 |
| 0x012B4260 | CGridCursor | 0x00C2B1E0 | 0x00C2B200 | 0x00C2B1D0 | 0x00C2B180 |
| 0x012B4508 | CSoundEmitter | 0x00C2C130 | 0x00C2C150 | 0x00C2C120 | 0x00C2C0D0 |
| 0x012B7C08 | CAmbientEvent | 0x00C45280 | 0x00C452A0 | 0x00C45270 | 0x00C45220 |
| 0x012B4780 | CSegment | 0x00C2DE50 | 0x00C2DE70 | 0x00C2DE40 | 0x00C2DDF0 |
| 0x012B4A68 | CEventRecord | 0x00C2FE80 | 0x00C2FEA0 | 0x00C2FE70 | 0x00C2FE20 |
| 0x012B4C70 | CLoadMessage | 0x00C30C40 | 0x00C30C60 | 0x00C30C30 | 0x00C30BE0 |
| 0x012B5130 | CAmbientEmitter | 0x00C36920 | 0x00C36940 | 0x00C36910 | 0x00C368C0 |
| 0x012B52D8 | CAmbientSource | 0x00C380D0 | 0x00C380F0 | 0x00C380C0 | 0x00C38070 |
| 0x012B5528 | SDriverIndexNode | 0x00C3AE50 | 0x00C3AE70 | 0x00C3AE40 | 0x00C3ADF0 |
| 0x012B5600 | SSampleIndexNode | 0x00C3B3E0 | 0x00C3B400 | 0x00C3B3D0 | 0x00C3B380 |
| 0x012B7DA8 | SRegionNode | 0x00C46B50 | 0x00C46B70 | 0x00C46B40 | 0x00C46AF0 |
| 0x012B7EF0 | CAmbientChannel | 0x00C47940 | 0x00C47960 | 0x00C47930 | 0x00C478E0 |

**Evidence for each T**, all read in the exe: the ForEach row that stores the adapter's table is slot 10 of these list tables; the landed names in their other slots carry the same T.

| T | list tables with that ForEach in slot 10 | landed members on T in the same tables |
|---|---|---|
| CListItem | 0x012B1B78 0x012B1BC0 0x012B1C40 0x012B1D50 0x012B1D98 | slot 0 0x00C09D20 IsEqual; slot 1 0x00C09D50 IsLess; slot 2 0x00C09D70 IsKeyEqual and 7 more |
| CScriptHost | 0x012B1C00 0x012B1C98 0x012B1DE0 | slot 16 0x00C0A1B0 TransferAllFrom |
| CBufferedSample | 0x012B2248 0x012B2440 0x012B2560 | slot 4 0x00C0F160 ?_G?$PKCTRList; slot 5 0x00C0F090 MorphToArray; slot 6 0x00C0F0A0 MorphToTree and 9 more |
| CDriver | 0x012B2288 0x012B2350 0x012B2488 | slot 4 0x00C0F270 ?_G?$PKCTRList; slot 5 0x00C0F1A0 MorphToArray; slot 6 0x00C0F1B0 MorphToTree and 9 more |
| CQueuedEvent | 0x012B22C8 0x012B23A0 0x012B24D0 | slot 16 0x00C0F7D0 TransferAllFrom |
| CDriverGroup | 0x012B2308 0x012B23F0 0x012B2518 | slot 8 0x00C0F400 Remove; slot 16 0x00C0F9D0 TransferAllFrom |
| CPooledResource | 0x012B3938 0x012B3BF8 0x012B3EC8 | slot 0 0x00C24D10 IsEqual; slot 1 0x00C24D40 IsLess; slot 2 0x00C24D60 IsKeyEqual and 2 more |
| CSoundControl | 0x012B3978 0x012B3C40 0x012B3F10 | slot 0 0x00C24E70 IsEqual; slot 1 0x00C24EA0 IsLess; slot 2 0x00C24EC0 IsKeyEqual and 3 more |
| CSoundEvent | 0x012B39B8 0x012B3AC8 0x012B3B10 0x012B3C88 0x012B3CD0 0x012B3D18 0x012B3F58 | slot 16 0x00C24F40 TransferAllFrom |
| CSoundResource | 0x012B4190 0x012B4268 0x012B4388 0x012B7C58 0x012B7CE8 | slot 8 0x00C2AD60 Remove; slot 16 0x00C45440 TransferAllFrom |
| CResourceEntry | 0x012B41D0 0x012B42B0 0x012B42F8 0x012B43D0 0x012B4418 0x012B51F0 0x012B5238 | slot 8 0x00C2AE70 Remove; slot 16 0x00C2B530 TransferAllFrom |
| CGridCursor | 0x012B4210 0x012B4340 0x012B4460 | slot 0 0x00C2B750 Equal; slot 1 0x00C2B780 Less; slot 2 0x00C2B7B0 EqualToKey and 3 more |
| CSoundEmitter | 0x012B44C8 0x012B4510 0x012B4558 0x012B45A0 0x012B45E8 | slot 0 0x00C2C250 IsEqual; slot 1 0x00C2C270 IsLess; slot 2 0x00C2C290 IsKeyEqual and 3 more |
| CAmbientEvent | 0x012B7BC8 0x012B7C10 0x012B7CA0 | slot 8 0x00C45160 Remove; slot 16 0x00C452F0 TransferAllFrom |
| CSegment | 0x012B4740 0x012B4788 0x012B47D0 | slot 0 0x00C2DF40 Equal; slot 1 0x00C2DF60 Less; slot 2 0x00C2DF80 EqualToKey and 8 more |
| CEventRecord | 0x012B4A18 0x012B4B00 0x012B4BD8 | slot 4 0x00C2F7B0 ?_G?$PKCTRList; slot 5 0x00C2F6E0 MorphToArray; slot 6 0x00C2F6F0 MorphToTree and 9 more |
| CLoadMessage | 0x012B4C30 0x012B4C78 0x012B4CC0 | slot 4 0x00C30BB0 ?_G?$PKCTRList; slot 5 0x00C30AE0 MorphToArray; slot 6 0x00C30AF0 MorphToTree and 9 more |
| CAmbientEmitter | 0x012B50F0 0x012B5138 0x012B5180 | slot 8 0x00C36800 Remove; slot 16 0x00C36980 TransferAllFrom |
| CAmbientSource | 0x012B5298 0x012B52E0 0x012B5328 | slot 7 0x00C37F90 Find; slot 8 0x00C37FB0 Remove; slot 16 0x00C38130 TransferAllFrom |
| SDriverIndexNode | 0x012B54E8 0x012B5530 0x012B5578 | slot 4 0x00C3ADC0 ?_G?$PKCTRList; slot 5 0x00C3ACF0 MorphToArray; slot 6 0x00C3AD00 MorphToTree and 9 more |
| SSampleIndexNode | 0x012B55C0 0x012B5608 0x012B5650 | slot 4 0x00C3B350 ?_G?$PKCTRList; slot 5 0x00C3B280 MorphToArray; slot 6 0x00C3B290 MorphToTree and 9 more |
| SRegionNode | 0x012B7D68 0x012B7DB0 0x012B7DF8 | slot 8 0x00C46A30 Remove; slot 11 0x00C46A70 GetFirst; slot 12 0x00C46A80 GetLast and 3 more |
| CAmbientChannel | 0x012B7EA8 0x012B7F40 0x012B7FD0 | slot 4 0x00C47800 ?_G?$PKCTRList; slot 5 0x00C47730 MorphToArray; slot 6 0x00C47740 MorphToTree and 9 more |

**0x00C46AF0** was landed as CCaller_00c46af0::Call_00c46af0. It is slot 10 of the list tables 0x012B7D68, 0x012B7DB0 and 0x012B7DF8, whose slots 8 and 11 to 15 are landed as members of
PKCTRList<SRegionNode>, so it is PKCTRList<SRegionNode>::ForEach. Same bytes, now on the shared header; its unwind funclet 0x012155B0 follows.

**Shared header.** `libpk/PKCTRList.h` gets the template under the opt-in FABLE_RETAIL_ITEM_ADAPTERS. Five models of single adapters (CParam_<table> over a stand-in item type) go out of it: no landed
unit used them. The two others there, CParam_012b3ba0 and CParam_012b3bf0, stay: their rows are not in this kit.

**Repaired emitters (DECLDIFF.tsv).** 22 ForEach rows had a local model of the adapter with one slot (`v00`, never defined, so an unresolved name) and a non-virtual
destructor that stored the adapter's own table. Retail's destructor stores the base table 0x012B1C90, and retail's unwind funclet jumps to that function. The rows now use the shared classes. The ForEach
functions themselves are unchanged, byte for byte. The unwind funclets of these rows include them (THIN.tsv).

**/EHsc.** Retail has the 30-byte deleting destructor that calls the destructor. VC7.1 emits that pair only under /EHsc; without it the destructor is expanded (31 bytes) and no copy of it
is emitted. CATALOG_EDITS.tsv sets the flag for these rows.

**Generated names replaced.** Most of the slot-0 rows were generated link-only names (ForwardToMemberVirtual_<address>).

**Tests.** The tests of the destructor and slot rows are new: the old ones only printed PASS or tested another class.

**Declared after a stop.** The first build stopped on 0x00C46AF0, PKCTRList<SRegionNode>::ForEach, which had no DECLDIFF lines. Its 20 lines are of the kinds already declared for its 22 sibling ForEach rows (the local one-slot adapter model gives way to the shared template PKCTRItemAdapter); four of them are the row's own function and its `__ehhandler$` thunk under their new names, which the siblings do not have because their names stay. HAND.tsv names the thunk pair (map only).

**Funclet rows (23).** 0x01210CC0, 0x01210D40, 0x01211180, 0x012111C0, 0x01211200, 0x01211240, 0x01212F90, 0x01212FB0, 0x01212FD0, 0x01213670, 0x01213690, 0x012136B0, 0x01213870, 0x01215400, 0x01213B40, 0x01213DB0, 0x01213FD0, 0x012144B0, 0x012146F0, 0x01214D10, 0x01214DA0, 0x012155B0, 0x012156F0: include-only rows of the ForEach units. The own function of such a row is its parent's, which stores the adapter's vftable, so HAND.tsv repeats the parent's own planned pairs for it: 25 lines, target `-`, written by a script (`funclet_hand.py`) from the kit's table for the parent; it stops when a pair of the parent is not planned. 22 rows take the vftable pair; 0x012155B0, the funclet of 0x00C46AF0, takes three, and its self follows the parent's new name.

0x012155B0 is also in INCL.tsv, so its new self makes no binding at its own address: an included row defines nothing.

**0x012B1C90 stays split.** The kit's 23 destructors now bind the base table as `??_7CVtable_012b1c90@@6B@`, but seven other landed rows still bind it as `??_7T@@6B@`, so the tracker does not move that address with this kit.

**Tool change used by this build (approved by the coordinator, 2026-12-22).** `rb_ne2.py` built the HEAD object of an include-only row from the kit's edited parent; it now uses the parent's HEAD text. Tests:
- Positive: for all 23 funclet rows the HEAD object equals (a) the landed row compiled in a clean HEAD tree and (b) the parent's object in the link probe of 60702875d4, which holds none for include-only rows. Compared: every section but `.debug$S`, all relocations and symbols. The `$L` / `$T` labels are paired by their place, because the probe compiled the parent file itself and its counter is one lower.
- Negative: in a scratch copy of the kit 0x01210CC0 got one extra function; the tool's check stops it with `ruling (b): differs from the new object of the parent 00c0a0a0: added ?GDP_NegativeTest@@YAHH@Z`. The verdict was read by running the tool's own `NE_ruling` on that build's objects. The row's real text goes through the check in this kit's build.

**Tables without RTTI.** Each unit holds two class tables of two slots: that of its item adapter and the base table 0x012B1C90. libpk has no RTTI, and these tables lie directly one after the other. `vtnortti.py` read 184 tables in 92 rows slot by slot against retail, all equal. It takes the end of a table from its next-table rule: a table ends where a retail instruction stores the next address as a table (coordinator, commit b0644bb547). The 92 rows have their VT_ACCEPT.tsv lines from that reading; the witnesses are in logs/vtnortti_<address>.txt.

**Exception data of the ForEach copies.** For each ForEach copy that this kit declares, the exception data was compared with retail and is equal: the handler stub, the function info, the unwind map and the funclet (declcopies.py).

**Undefined names.** Names that the kit's objects refer to and nothing defines: 51 at HEAD, 5 after the kit. New to the link: 0.

**Definer comparison (gate step 6b, both directions).** Run on the built objects with `strongdef_check.py` and `comdat_cmp.py`; log `logs/kit_6b.log`.
- New selves: 71. Landed units that define one of them: 0 copies.
- Functions of other landed rows that the kit's objects emit: 231:

| row | function | selection here | home | selection of the home | code identical | origin |
|---|---|---|---|---|---|---|
| 0x00C0A0A0 | `??1?$PKCTRItemAdapter@UCListItem@@@@UAE@XZ` | pick-any | 0x00C0A0F0 | pick-any | yes | new |
| 0x00C0A0A0 | `??_G?$PKCTRItemAdapter@UCListItem@@@@UAEPAXI@Z` | pick-any | 0x00C0A140 | pick-any | yes | new |
| 0x00C0A0A0 | `??_GCVtable_012b1c90@@UAEPAXI@Z` | pick-any | 0x00C0A100 | pick-any | yes | new |
| 0x00C0A0F0 | `??_G?$PKCTRItemAdapter@UCListItem@@@@UAEPAXI@Z` | pick-any | 0x00C0A140 | pick-any | yes | new |
| 0x00C0A0F0 | `??_GCVtable_012b1c90@@UAEPAXI@Z` | pick-any | 0x00C0A100 | pick-any | yes | new |
| 0x00C0A140 | `??1?$PKCTRItemAdapter@UCListItem@@@@UAE@XZ` | pick-any | 0x00C0A0F0 | pick-any | yes | new |
| 0x00C0A140 | `??_GCVtable_012b1c90@@UAEPAXI@Z` | pick-any | 0x00C0A100 | pick-any | yes | new |
| 0x00C0A3B0 | `??1?$PKCTRItemAdapter@VCScriptHost@@@@UAE@XZ` | pick-any | 0x00C0A400 | pick-any | yes | new |
| 0x00C0A3B0 | `??_G?$PKCTRItemAdapter@VCScriptHost@@@@UAEPAXI@Z` | pick-any | 0x00C0A430 | pick-any | yes | new |
| 0x00C0A3B0 | `??_GCVtable_012b1c90@@UAEPAXI@Z` | pick-any | 0x00C0A100 | pick-any | yes | new |
| 0x00C0A400 | `??_G?$PKCTRItemAdapter@VCScriptHost@@@@UAEPAXI@Z` | pick-any | 0x00C0A430 | pick-any | yes | new |
| 0x00C0A400 | `??_GCVtable_012b1c90@@UAEPAXI@Z` | pick-any | 0x00C0A100 | pick-any | yes | new |
| 0x00C0A430 | `??1?$PKCTRItemAdapter@VCScriptHost@@@@UAE@XZ` | pick-any | 0x00C0A400 | pick-any | yes | new |
| 0x00C0A430 | `??_GCVtable_012b1c90@@UAEPAXI@Z` | pick-any | 0x00C0A100 | pick-any | yes | new |
| 0x00C0F4E0 | `??1?$PKCTRItemAdapter@UCBufferedSample@@@@UAE@XZ` | pick-any | 0x00C0F530 | pick-any | yes | new |
| 0x00C0F4E0 | `??_G?$PKCTRItemAdapter@UCBufferedSample@@@@UAEPAXI@Z` | pick-any | 0x00C0F560 | pick-any | yes | new |
| 0x00C0F4E0 | `??_GCVtable_012b1c90@@UAEPAXI@Z` | pick-any | 0x00C0A100 | pick-any | yes | new |
| 0x00C0F530 | `??_G?$PKCTRItemAdapter@UCBufferedSample@@@@UAEPAXI@Z` | pick-any | 0x00C0F560 | pick-any | yes | new |
| 0x00C0F530 | `??_GCVtable_012b1c90@@UAEPAXI@Z` | pick-any | 0x00C0A100 | pick-any | yes | new |
| 0x00C0F560 | `??1?$PKCTRItemAdapter@UCBufferedSample@@@@UAE@XZ` | pick-any | 0x00C0F530 | pick-any | yes | new |
| 0x00C0F560 | `??_GCVtable_012b1c90@@UAEPAXI@Z` | pick-any | 0x00C0A100 | pick-any | yes | new |
| 0x00C0F6E0 | `??1?$PKCTRItemAdapter@UCDriver@@@@UAE@XZ` | pick-any | 0x00C0F730 | pick-any | yes | new |
| 0x00C0F6E0 | `??_G?$PKCTRItemAdapter@UCDriver@@@@UAEPAXI@Z` | pick-any | 0x00C0F760 | pick-any | yes | new |
| 0x00C0F6E0 | `??_GCVtable_012b1c90@@UAEPAXI@Z` | pick-any | 0x00C0A100 | pick-any | yes | new |
| 0x00C0F730 | `??_G?$PKCTRItemAdapter@UCDriver@@@@UAEPAXI@Z` | pick-any | 0x00C0F760 | pick-any | yes | new |
| 0x00C0F730 | `??_GCVtable_012b1c90@@UAEPAXI@Z` | pick-any | 0x00C0A100 | pick-any | yes | new |
| 0x00C0F760 | `??1?$PKCTRItemAdapter@UCDriver@@@@UAE@XZ` | pick-any | 0x00C0F730 | pick-any | yes | new |
| 0x00C0F760 | `??_GCVtable_012b1c90@@UAEPAXI@Z` | pick-any | 0x00C0A100 | pick-any | yes | new |
| 0x00C0F8E0 | `??1?$PKCTRItemAdapter@UCQueuedEvent@@@@UAE@XZ` | pick-any | 0x00C0F930 | pick-any | yes | new |
| 0x00C0F8E0 | `??_G?$PKCTRItemAdapter@UCQueuedEvent@@@@UAEPAXI@Z` | pick-any | 0x00C0F960 | pick-any | yes | new |
| 0x00C0F8E0 | `??_GCVtable_012b1c90@@UAEPAXI@Z` | pick-any | 0x00C0A100 | pick-any | yes | new |
| 0x00C0F930 | `??_G?$PKCTRItemAdapter@UCQueuedEvent@@@@UAEPAXI@Z` | pick-any | 0x00C0F960 | pick-any | yes | new |
| 0x00C0F930 | `??_GCVtable_012b1c90@@UAEPAXI@Z` | pick-any | 0x00C0A100 | pick-any | yes | new |
| 0x00C0F960 | `??1?$PKCTRItemAdapter@UCQueuedEvent@@@@UAE@XZ` | pick-any | 0x00C0F930 | pick-any | yes | new |
| 0x00C0F960 | `??_GCVtable_012b1c90@@UAEPAXI@Z` | pick-any | 0x00C0A100 | pick-any | yes | new |
| 0x00C0FAE0 | `??1?$PKCTRItemAdapter@UCDriverGroup@@@@UAE@XZ` | pick-any | 0x00C0FB30 | pick-any | yes | new |
| 0x00C0FAE0 | `??_G?$PKCTRItemAdapter@UCDriverGroup@@@@UAEPAXI@Z` | pick-any | 0x00C0FB60 | pick-any | yes | new |
| 0x00C0FAE0 | `??_GCVtable_012b1c90@@UAEPAXI@Z` | pick-any | 0x00C0A100 | pick-any | yes | new |
| 0x00C0FB30 | `??_G?$PKCTRItemAdapter@UCDriverGroup@@@@UAEPAXI@Z` | pick-any | 0x00C0FB60 | pick-any | yes | new |
| 0x00C0FB30 | `??_GCVtable_012b1c90@@UAEPAXI@Z` | pick-any | 0x00C0A100 | pick-any | yes | new |
| 0x00C0FB60 | `??1?$PKCTRItemAdapter@UCDriverGroup@@@@UAE@XZ` | pick-any | 0x00C0FB30 | pick-any | yes | new |
| 0x00C0FB60 | `??_GCVtable_012b1c90@@UAEPAXI@Z` | pick-any | 0x00C0A100 | pick-any | yes | new |
| 0x00C24320 | `??1?$PKCTRItemAdapter@VCPooledResource@@@@UAE@XZ` | pick-any | 0x00C24370 | pick-any | yes | new |
| 0x00C24320 | `??_G?$PKCTRItemAdapter@VCPooledResource@@@@UAEPAXI@Z` | pick-any | 0x00C243A0 | pick-any | yes | new |
| 0x00C24320 | `??_GCVtable_012b1c90@@UAEPAXI@Z` | pick-any | 0x00C0A100 | pick-any | yes | new |
| 0x00C24370 | `??_G?$PKCTRItemAdapter@VCPooledResource@@@@UAEPAXI@Z` | pick-any | 0x00C243A0 | pick-any | yes | new |
| 0x00C24370 | `??_GCVtable_012b1c90@@UAEPAXI@Z` | pick-any | 0x00C0A100 | pick-any | yes | new |
| 0x00C243A0 | `??1?$PKCTRItemAdapter@VCPooledResource@@@@UAE@XZ` | pick-any | 0x00C24370 | pick-any | yes | new |
| 0x00C243A0 | `??_GCVtable_012b1c90@@UAEPAXI@Z` | pick-any | 0x00C0A100 | pick-any | yes | new |
| 0x00C243D0 | `??1?$PKCTRItemAdapter@VCSoundControl@@@@UAE@XZ` | pick-any | 0x00C24420 | pick-any | yes | new |
| 0x00C243D0 | `??_G?$PKCTRItemAdapter@VCSoundControl@@@@UAEPAXI@Z` | pick-any | 0x00C24450 | pick-any | yes | new |
| 0x00C243D0 | `??_GCVtable_012b1c90@@UAEPAXI@Z` | pick-any | 0x00C0A100 | pick-any | yes | new |
| 0x00C24420 | `??_G?$PKCTRItemAdapter@VCSoundControl@@@@UAEPAXI@Z` | pick-any | 0x00C24450 | pick-any | yes | new |
| 0x00C24420 | `??_GCVtable_012b1c90@@UAEPAXI@Z` | pick-any | 0x00C0A100 | pick-any | yes | new |
| 0x00C24450 | `??1?$PKCTRItemAdapter@VCSoundControl@@@@UAE@XZ` | pick-any | 0x00C24420 | pick-any | yes | new |
| 0x00C24450 | `??_GCVtable_012b1c90@@UAEPAXI@Z` | pick-any | 0x00C0A100 | pick-any | yes | new |
| 0x00C24480 | `??1?$PKCTRItemAdapter@UCSoundEvent@@@@UAE@XZ` | pick-any | 0x00C244D0 | pick-any | yes | new |
| 0x00C24480 | `??_G?$PKCTRItemAdapter@UCSoundEvent@@@@UAEPAXI@Z` | pick-any | 0x00C24500 | pick-any | yes | new |
| 0x00C24480 | `??_GCVtable_012b1c90@@UAEPAXI@Z` | pick-any | 0x00C0A100 | pick-any | yes | new |
| 0x00C244D0 | `??_G?$PKCTRItemAdapter@UCSoundEvent@@@@UAEPAXI@Z` | pick-any | 0x00C24500 | pick-any | yes | new |
| 0x00C244D0 | `??_GCVtable_012b1c90@@UAEPAXI@Z` | pick-any | 0x00C0A100 | pick-any | yes | new |
| 0x00C24500 | `??1?$PKCTRItemAdapter@UCSoundEvent@@@@UAE@XZ` | pick-any | 0x00C244D0 | pick-any | yes | new |
| 0x00C24500 | `??_GCVtable_012b1c90@@UAEPAXI@Z` | pick-any | 0x00C0A100 | pick-any | yes | new |
| 0x00C2B030 | `??1?$PKCTRItemAdapter@UCSoundResource@@@@UAE@XZ` | pick-any | 0x00C2B080 | pick-any | yes | new |
| 0x00C2B030 | `??_G?$PKCTRItemAdapter@UCSoundResource@@@@UAEPAXI@Z` | pick-any | 0x00C2B0B0 | pick-any | yes | new |
| 0x00C2B030 | `??_GCVtable_012b1c90@@UAEPAXI@Z` | pick-any | 0x00C0A100 | pick-any | yes | new |
| 0x00C2B080 | `??_G?$PKCTRItemAdapter@UCSoundResource@@@@UAEPAXI@Z` | pick-any | 0x00C2B0B0 | pick-any | yes | new |
| 0x00C2B080 | `??_GCVtable_012b1c90@@UAEPAXI@Z` | pick-any | 0x00C0A100 | pick-any | yes | new |
| 0x00C2B0B0 | `??1?$PKCTRItemAdapter@UCSoundResource@@@@UAE@XZ` | pick-any | 0x00C2B080 | pick-any | yes | new |
| 0x00C2B0B0 | `??_GCVtable_012b1c90@@UAEPAXI@Z` | pick-any | 0x00C0A100 | pick-any | yes | new |
| 0x00C2B0D0 | `??1?$PKCTRItemAdapter@UCResourceEntry@@@@UAE@XZ` | pick-any | 0x00C2B120 | pick-any | yes | new |
| 0x00C2B0D0 | `??_G?$PKCTRItemAdapter@UCResourceEntry@@@@UAEPAXI@Z` | pick-any | 0x00C2B150 | pick-any | yes | new |
| 0x00C2B0D0 | `??_GCVtable_012b1c90@@UAEPAXI@Z` | pick-any | 0x00C0A100 | pick-any | yes | new |
| 0x00C2B120 | `??_G?$PKCTRItemAdapter@UCResourceEntry@@@@UAEPAXI@Z` | pick-any | 0x00C2B150 | pick-any | yes | new |
| 0x00C2B120 | `??_GCVtable_012b1c90@@UAEPAXI@Z` | pick-any | 0x00C0A100 | pick-any | yes | new |
| 0x00C2B150 | `??1?$PKCTRItemAdapter@UCResourceEntry@@@@UAE@XZ` | pick-any | 0x00C2B120 | pick-any | yes | new |
| 0x00C2B150 | `??_GCVtable_012b1c90@@UAEPAXI@Z` | pick-any | 0x00C0A100 | pick-any | yes | new |
| 0x00C2B180 | `??1?$PKCTRItemAdapter@UCGridCursor@@@@UAE@XZ` | pick-any | 0x00C2B1D0 | pick-any | yes | new |
| 0x00C2B180 | `??_G?$PKCTRItemAdapter@UCGridCursor@@@@UAEPAXI@Z` | pick-any | 0x00C2B200 | pick-any | yes | new |
| 0x00C2B180 | `??_GCVtable_012b1c90@@UAEPAXI@Z` | pick-any | 0x00C0A100 | pick-any | yes | new |
| 0x00C2B1D0 | `??_G?$PKCTRItemAdapter@UCGridCursor@@@@UAEPAXI@Z` | pick-any | 0x00C2B200 | pick-any | yes | new |
| 0x00C2B1D0 | `??_GCVtable_012b1c90@@UAEPAXI@Z` | pick-any | 0x00C0A100 | pick-any | yes | new |
| 0x00C2B200 | `??1?$PKCTRItemAdapter@UCGridCursor@@@@UAE@XZ` | pick-any | 0x00C2B1D0 | pick-any | yes | new |
| 0x00C2B200 | `??_GCVtable_012b1c90@@UAEPAXI@Z` | pick-any | 0x00C0A100 | pick-any | yes | new |
| 0x00C2C0D0 | `??1?$PKCTRItemAdapter@VCSoundEmitter@@@@UAE@XZ` | pick-any | 0x00C2C120 | pick-any | yes | new |
| 0x00C2C0D0 | `??_G?$PKCTRItemAdapter@VCSoundEmitter@@@@UAEPAXI@Z` | pick-any | 0x00C2C150 | pick-any | yes | new |
| 0x00C2C0D0 | `??_GCVtable_012b1c90@@UAEPAXI@Z` | pick-any | 0x00C0A100 | pick-any | yes | new |
| 0x00C2C120 | `??_G?$PKCTRItemAdapter@VCSoundEmitter@@@@UAEPAXI@Z` | pick-any | 0x00C2C150 | pick-any | yes | new |
| 0x00C2C120 | `??_GCVtable_012b1c90@@UAEPAXI@Z` | pick-any | 0x00C0A100 | pick-any | yes | new |
| 0x00C2C150 | `??1?$PKCTRItemAdapter@VCSoundEmitter@@@@UAE@XZ` | pick-any | 0x00C2C120 | pick-any | yes | new |
| 0x00C2C150 | `??_GCVtable_012b1c90@@UAEPAXI@Z` | pick-any | 0x00C0A100 | pick-any | yes | new |
| 0x00C2DDF0 | `??1?$PKCTRItemAdapter@UCSegment@@@@UAE@XZ` | pick-any | 0x00C2DE40 | pick-any | yes | new |
| 0x00C2DDF0 | `??_G?$PKCTRItemAdapter@UCSegment@@@@UAEPAXI@Z` | pick-any | 0x00C2DE70 | pick-any | yes | new |
| 0x00C2DDF0 | `??_GCVtable_012b1c90@@UAEPAXI@Z` | pick-any | 0x00C0A100 | pick-any | yes | new |
| 0x00C2DE40 | `??_G?$PKCTRItemAdapter@UCSegment@@@@UAEPAXI@Z` | pick-any | 0x00C2DE70 | pick-any | yes | new |
| 0x00C2DE40 | `??_GCVtable_012b1c90@@UAEPAXI@Z` | pick-any | 0x00C0A100 | pick-any | yes | new |
| 0x00C2DE70 | `??1?$PKCTRItemAdapter@UCSegment@@@@UAE@XZ` | pick-any | 0x00C2DE40 | pick-any | yes | new |
| 0x00C2DE70 | `??_GCVtable_012b1c90@@UAEPAXI@Z` | pick-any | 0x00C0A100 | pick-any | yes | new |
| 0x00C2FE20 | `??1?$PKCTRItemAdapter@UCEventRecord@@@@UAE@XZ` | pick-any | 0x00C2FE70 | pick-any | yes | new |
| 0x00C2FE20 | `??_G?$PKCTRItemAdapter@UCEventRecord@@@@UAEPAXI@Z` | pick-any | 0x00C2FEA0 | pick-any | yes | new |
| 0x00C2FE20 | `??_GCVtable_012b1c90@@UAEPAXI@Z` | pick-any | 0x00C0A100 | pick-any | yes | new |
| 0x00C2FE70 | `??_G?$PKCTRItemAdapter@UCEventRecord@@@@UAEPAXI@Z` | pick-any | 0x00C2FEA0 | pick-any | yes | new |
| 0x00C2FE70 | `??_GCVtable_012b1c90@@UAEPAXI@Z` | pick-any | 0x00C0A100 | pick-any | yes | new |
| 0x00C2FEA0 | `??1?$PKCTRItemAdapter@UCEventRecord@@@@UAE@XZ` | pick-any | 0x00C2FE70 | pick-any | yes | new |
| 0x00C2FEA0 | `??_GCVtable_012b1c90@@UAEPAXI@Z` | pick-any | 0x00C0A100 | pick-any | yes | new |
| 0x00C30BE0 | `??1?$PKCTRItemAdapter@UCLoadMessage@@@@UAE@XZ` | pick-any | 0x00C30C30 | pick-any | yes | new |
| 0x00C30BE0 | `??_G?$PKCTRItemAdapter@UCLoadMessage@@@@UAEPAXI@Z` | pick-any | 0x00C30C60 | pick-any | yes | new |
| 0x00C30BE0 | `??_GCVtable_012b1c90@@UAEPAXI@Z` | pick-any | 0x00C0A100 | pick-any | yes | new |
| 0x00C30C30 | `??_G?$PKCTRItemAdapter@UCLoadMessage@@@@UAEPAXI@Z` | pick-any | 0x00C30C60 | pick-any | yes | new |
| 0x00C30C30 | `??_GCVtable_012b1c90@@UAEPAXI@Z` | pick-any | 0x00C0A100 | pick-any | yes | new |
| 0x00C30C60 | `??1?$PKCTRItemAdapter@UCLoadMessage@@@@UAE@XZ` | pick-any | 0x00C30C30 | pick-any | yes | new |
| 0x00C30C60 | `??_GCVtable_012b1c90@@UAEPAXI@Z` | pick-any | 0x00C0A100 | pick-any | yes | new |
| 0x00C368C0 | `??1?$PKCTRItemAdapter@VCAmbientEmitter@@@@UAE@XZ` | pick-any | 0x00C36910 | pick-any | yes | new |
| 0x00C368C0 | `??_G?$PKCTRItemAdapter@VCAmbientEmitter@@@@UAEPAXI@Z` | pick-any | 0x00C36940 | pick-any | yes | new |
| 0x00C368C0 | `??_GCVtable_012b1c90@@UAEPAXI@Z` | pick-any | 0x00C0A100 | pick-any | yes | new |
| 0x00C36910 | `??_G?$PKCTRItemAdapter@VCAmbientEmitter@@@@UAEPAXI@Z` | pick-any | 0x00C36940 | pick-any | yes | new |
| 0x00C36910 | `??_GCVtable_012b1c90@@UAEPAXI@Z` | pick-any | 0x00C0A100 | pick-any | yes | new |
| 0x00C36940 | `??1?$PKCTRItemAdapter@VCAmbientEmitter@@@@UAE@XZ` | pick-any | 0x00C36910 | pick-any | yes | new |
| 0x00C36940 | `??_GCVtable_012b1c90@@UAEPAXI@Z` | pick-any | 0x00C0A100 | pick-any | yes | new |
| 0x00C38070 | `??1?$PKCTRItemAdapter@VCAmbientSource@@@@UAE@XZ` | pick-any | 0x00C380C0 | pick-any | yes | new |
| 0x00C38070 | `??_G?$PKCTRItemAdapter@VCAmbientSource@@@@UAEPAXI@Z` | pick-any | 0x00C380F0 | pick-any | yes | new |
| 0x00C38070 | `??_GCVtable_012b1c90@@UAEPAXI@Z` | pick-any | 0x00C0A100 | pick-any | yes | new |
| 0x00C380C0 | `??_G?$PKCTRItemAdapter@VCAmbientSource@@@@UAEPAXI@Z` | pick-any | 0x00C380F0 | pick-any | yes | new |
| 0x00C380C0 | `??_GCVtable_012b1c90@@UAEPAXI@Z` | pick-any | 0x00C0A100 | pick-any | yes | new |
| 0x00C380F0 | `??1?$PKCTRItemAdapter@VCAmbientSource@@@@UAE@XZ` | pick-any | 0x00C380C0 | pick-any | yes | new |
| 0x00C380F0 | `??_GCVtable_012b1c90@@UAEPAXI@Z` | pick-any | 0x00C0A100 | pick-any | yes | new |
| 0x00C3ADF0 | `??1?$PKCTRItemAdapter@USDriverIndexNode@@@@UAE@XZ` | pick-any | 0x00C3AE40 | pick-any | yes | new |
| 0x00C3ADF0 | `??_G?$PKCTRItemAdapter@USDriverIndexNode@@@@UAEPAXI@Z` | pick-any | 0x00C3AE70 | pick-any | yes | new |
| 0x00C3ADF0 | `??_GCVtable_012b1c90@@UAEPAXI@Z` | pick-any | 0x00C0A100 | pick-any | yes | new |
| 0x00C3AE40 | `??_G?$PKCTRItemAdapter@USDriverIndexNode@@@@UAEPAXI@Z` | pick-any | 0x00C3AE70 | pick-any | yes | new |
| 0x00C3AE40 | `??_GCVtable_012b1c90@@UAEPAXI@Z` | pick-any | 0x00C0A100 | pick-any | yes | new |
| 0x00C3AE70 | `??1?$PKCTRItemAdapter@USDriverIndexNode@@@@UAE@XZ` | pick-any | 0x00C3AE40 | pick-any | yes | new |
| 0x00C3AE70 | `??_GCVtable_012b1c90@@UAEPAXI@Z` | pick-any | 0x00C0A100 | pick-any | yes | new |
| 0x00C3B380 | `??1?$PKCTRItemAdapter@USSampleIndexNode@@@@UAE@XZ` | pick-any | 0x00C3B3D0 | pick-any | yes | new |
| 0x00C3B380 | `??_G?$PKCTRItemAdapter@USSampleIndexNode@@@@UAEPAXI@Z` | pick-any | 0x00C3B400 | pick-any | yes | new |
| 0x00C3B380 | `??_GCVtable_012b1c90@@UAEPAXI@Z` | pick-any | 0x00C0A100 | pick-any | yes | new |
| 0x00C3B3D0 | `??_G?$PKCTRItemAdapter@USSampleIndexNode@@@@UAEPAXI@Z` | pick-any | 0x00C3B400 | pick-any | yes | new |
| 0x00C3B3D0 | `??_GCVtable_012b1c90@@UAEPAXI@Z` | pick-any | 0x00C0A100 | pick-any | yes | new |
| 0x00C3B400 | `??1?$PKCTRItemAdapter@USSampleIndexNode@@@@UAE@XZ` | pick-any | 0x00C3B3D0 | pick-any | yes | new |
| 0x00C3B400 | `??_GCVtable_012b1c90@@UAEPAXI@Z` | pick-any | 0x00C0A100 | pick-any | yes | new |
| 0x00C44D80 | `??_GCVtable_012b4150@@UAEPAXI@Z` | pick-any | 0x00C2AB70 | pick-any | yes | HEAD had it |
| 0x00C45220 | `??1?$PKCTRItemAdapter@VCAmbientEvent@@@@UAE@XZ` | pick-any | 0x00C45270 | pick-any | yes | new |
| 0x00C45220 | `??_G?$PKCTRItemAdapter@VCAmbientEvent@@@@UAEPAXI@Z` | pick-any | 0x00C452A0 | pick-any | yes | new |
| 0x00C45220 | `??_GCVtable_012b1c90@@UAEPAXI@Z` | pick-any | 0x00C0A100 | pick-any | yes | new |
| 0x00C45270 | `??_G?$PKCTRItemAdapter@VCAmbientEvent@@@@UAEPAXI@Z` | pick-any | 0x00C452A0 | pick-any | yes | new |
| 0x00C45270 | `??_GCVtable_012b1c90@@UAEPAXI@Z` | pick-any | 0x00C0A100 | pick-any | yes | new |
| 0x00C452A0 | `??1?$PKCTRItemAdapter@VCAmbientEvent@@@@UAE@XZ` | pick-any | 0x00C45270 | pick-any | yes | new |
| 0x00C452A0 | `??_GCVtable_012b1c90@@UAEPAXI@Z` | pick-any | 0x00C0A100 | pick-any | yes | new |
| 0x00C46AF0 | `??1?$PKCTRItemAdapter@USRegionNode@@@@UAE@XZ` | pick-any | 0x00C46B40 | pick-any | yes | new |
| 0x00C46AF0 | `??_G?$PKCTRItemAdapter@USRegionNode@@@@UAEPAXI@Z` | pick-any | 0x00C46B70 | pick-any | yes | new |
| 0x00C46AF0 | `??_GCVtable_012b1c90@@UAEPAXI@Z` | pick-any | 0x00C0A100 | pick-any | yes | new |
| 0x00C46B40 | `??_G?$PKCTRItemAdapter@USRegionNode@@@@UAEPAXI@Z` | pick-any | 0x00C46B70 | pick-any | yes | new |
| 0x00C46B40 | `??_GCVtable_012b1c90@@UAEPAXI@Z` | pick-any | 0x00C0A100 | pick-any | yes | new |
| 0x00C46B70 | `??1?$PKCTRItemAdapter@USRegionNode@@@@UAE@XZ` | pick-any | 0x00C46B40 | pick-any | yes | new |
| 0x00C46B70 | `??_GCVtable_012b1c90@@UAEPAXI@Z` | pick-any | 0x00C0A100 | pick-any | yes | new |
| 0x00C478E0 | `??1?$PKCTRItemAdapter@VCAmbientChannel@@@@UAE@XZ` | pick-any | 0x00C47930 | pick-any | yes | new |
| 0x00C478E0 | `??_G?$PKCTRItemAdapter@VCAmbientChannel@@@@UAEPAXI@Z` | pick-any | 0x00C47960 | pick-any | yes | new |
| 0x00C478E0 | `??_GCVtable_012b1c90@@UAEPAXI@Z` | pick-any | 0x00C0A100 | pick-any | yes | new |
| 0x00C47930 | `??_G?$PKCTRItemAdapter@VCAmbientChannel@@@@UAEPAXI@Z` | pick-any | 0x00C47960 | pick-any | yes | new |
| 0x00C47930 | `??_GCVtable_012b1c90@@UAEPAXI@Z` | pick-any | 0x00C0A100 | pick-any | yes | new |
| 0x00C47960 | `??1?$PKCTRItemAdapter@VCAmbientChannel@@@@UAE@XZ` | pick-any | 0x00C47930 | pick-any | yes | new |
| 0x00C47960 | `??_GCVtable_012b1c90@@UAEPAXI@Z` | pick-any | 0x00C0A100 | pick-any | yes | new |
| 0x01210CC0 | `??1?$PKCTRItemAdapter@UCListItem@@@@UAE@XZ` | pick-any | 0x00C0A0F0 | pick-any | yes | new |
| 0x01210CC0 | `??_G?$PKCTRItemAdapter@UCListItem@@@@UAEPAXI@Z` | pick-any | 0x00C0A140 | pick-any | yes | new |
| 0x01210CC0 | `??_GCVtable_012b1c90@@UAEPAXI@Z` | pick-any | 0x00C0A100 | pick-any | yes | new |
| 0x01210D40 | `??1?$PKCTRItemAdapter@VCScriptHost@@@@UAE@XZ` | pick-any | 0x00C0A400 | pick-any | yes | new |
| 0x01210D40 | `??_G?$PKCTRItemAdapter@VCScriptHost@@@@UAEPAXI@Z` | pick-any | 0x00C0A430 | pick-any | yes | new |
| 0x01210D40 | `??_GCVtable_012b1c90@@UAEPAXI@Z` | pick-any | 0x00C0A100 | pick-any | yes | new |
| 0x01211180 | `??1?$PKCTRItemAdapter@UCBufferedSample@@@@UAE@XZ` | pick-any | 0x00C0F530 | pick-any | yes | new |
| 0x01211180 | `??_G?$PKCTRItemAdapter@UCBufferedSample@@@@UAEPAXI@Z` | pick-any | 0x00C0F560 | pick-any | yes | new |
| 0x01211180 | `??_GCVtable_012b1c90@@UAEPAXI@Z` | pick-any | 0x00C0A100 | pick-any | yes | new |
| 0x012111C0 | `??1?$PKCTRItemAdapter@UCDriver@@@@UAE@XZ` | pick-any | 0x00C0F730 | pick-any | yes | new |
| 0x012111C0 | `??_G?$PKCTRItemAdapter@UCDriver@@@@UAEPAXI@Z` | pick-any | 0x00C0F760 | pick-any | yes | new |
| 0x012111C0 | `??_GCVtable_012b1c90@@UAEPAXI@Z` | pick-any | 0x00C0A100 | pick-any | yes | new |
| 0x01211200 | `??1?$PKCTRItemAdapter@UCQueuedEvent@@@@UAE@XZ` | pick-any | 0x00C0F930 | pick-any | yes | new |
| 0x01211200 | `??_G?$PKCTRItemAdapter@UCQueuedEvent@@@@UAEPAXI@Z` | pick-any | 0x00C0F960 | pick-any | yes | new |
| 0x01211200 | `??_GCVtable_012b1c90@@UAEPAXI@Z` | pick-any | 0x00C0A100 | pick-any | yes | new |
| 0x01211240 | `??1?$PKCTRItemAdapter@UCDriverGroup@@@@UAE@XZ` | pick-any | 0x00C0FB30 | pick-any | yes | new |
| 0x01211240 | `??_G?$PKCTRItemAdapter@UCDriverGroup@@@@UAEPAXI@Z` | pick-any | 0x00C0FB60 | pick-any | yes | new |
| 0x01211240 | `??_GCVtable_012b1c90@@UAEPAXI@Z` | pick-any | 0x00C0A100 | pick-any | yes | new |
| 0x01212F90 | `??1?$PKCTRItemAdapter@VCPooledResource@@@@UAE@XZ` | pick-any | 0x00C24370 | pick-any | yes | new |
| 0x01212F90 | `??_G?$PKCTRItemAdapter@VCPooledResource@@@@UAEPAXI@Z` | pick-any | 0x00C243A0 | pick-any | yes | new |
| 0x01212F90 | `??_GCVtable_012b1c90@@UAEPAXI@Z` | pick-any | 0x00C0A100 | pick-any | yes | new |
| 0x01212FB0 | `??1?$PKCTRItemAdapter@VCSoundControl@@@@UAE@XZ` | pick-any | 0x00C24420 | pick-any | yes | new |
| 0x01212FB0 | `??_G?$PKCTRItemAdapter@VCSoundControl@@@@UAEPAXI@Z` | pick-any | 0x00C24450 | pick-any | yes | new |
| 0x01212FB0 | `??_GCVtable_012b1c90@@UAEPAXI@Z` | pick-any | 0x00C0A100 | pick-any | yes | new |
| 0x01212FD0 | `??1?$PKCTRItemAdapter@UCSoundEvent@@@@UAE@XZ` | pick-any | 0x00C244D0 | pick-any | yes | new |
| 0x01212FD0 | `??_G?$PKCTRItemAdapter@UCSoundEvent@@@@UAEPAXI@Z` | pick-any | 0x00C24500 | pick-any | yes | new |
| 0x01212FD0 | `??_GCVtable_012b1c90@@UAEPAXI@Z` | pick-any | 0x00C0A100 | pick-any | yes | new |
| 0x01213670 | `??1?$PKCTRItemAdapter@UCSoundResource@@@@UAE@XZ` | pick-any | 0x00C2B080 | pick-any | yes | new |
| 0x01213670 | `??_G?$PKCTRItemAdapter@UCSoundResource@@@@UAEPAXI@Z` | pick-any | 0x00C2B0B0 | pick-any | yes | new |
| 0x01213670 | `??_GCVtable_012b1c90@@UAEPAXI@Z` | pick-any | 0x00C0A100 | pick-any | yes | new |
| 0x01213690 | `??1?$PKCTRItemAdapter@UCResourceEntry@@@@UAE@XZ` | pick-any | 0x00C2B120 | pick-any | yes | new |
| 0x01213690 | `??_G?$PKCTRItemAdapter@UCResourceEntry@@@@UAEPAXI@Z` | pick-any | 0x00C2B150 | pick-any | yes | new |
| 0x01213690 | `??_GCVtable_012b1c90@@UAEPAXI@Z` | pick-any | 0x00C0A100 | pick-any | yes | new |
| 0x012136B0 | `??1?$PKCTRItemAdapter@UCGridCursor@@@@UAE@XZ` | pick-any | 0x00C2B1D0 | pick-any | yes | new |
| 0x012136B0 | `??_G?$PKCTRItemAdapter@UCGridCursor@@@@UAEPAXI@Z` | pick-any | 0x00C2B200 | pick-any | yes | new |
| 0x012136B0 | `??_GCVtable_012b1c90@@UAEPAXI@Z` | pick-any | 0x00C0A100 | pick-any | yes | new |
| 0x01213870 | `??1?$PKCTRItemAdapter@VCSoundEmitter@@@@UAE@XZ` | pick-any | 0x00C2C120 | pick-any | yes | new |
| 0x01213870 | `??_G?$PKCTRItemAdapter@VCSoundEmitter@@@@UAEPAXI@Z` | pick-any | 0x00C2C150 | pick-any | yes | new |
| 0x01213870 | `??_GCVtable_012b1c90@@UAEPAXI@Z` | pick-any | 0x00C0A100 | pick-any | yes | new |
| 0x01213B40 | `??1?$PKCTRItemAdapter@UCSegment@@@@UAE@XZ` | pick-any | 0x00C2DE40 | pick-any | yes | new |
| 0x01213B40 | `??_G?$PKCTRItemAdapter@UCSegment@@@@UAEPAXI@Z` | pick-any | 0x00C2DE70 | pick-any | yes | new |
| 0x01213B40 | `??_GCVtable_012b1c90@@UAEPAXI@Z` | pick-any | 0x00C0A100 | pick-any | yes | new |
| 0x01213DB0 | `??1?$PKCTRItemAdapter@UCEventRecord@@@@UAE@XZ` | pick-any | 0x00C2FE70 | pick-any | yes | new |
| 0x01213DB0 | `??_G?$PKCTRItemAdapter@UCEventRecord@@@@UAEPAXI@Z` | pick-any | 0x00C2FEA0 | pick-any | yes | new |
| 0x01213DB0 | `??_GCVtable_012b1c90@@UAEPAXI@Z` | pick-any | 0x00C0A100 | pick-any | yes | new |
| 0x01213FD0 | `??1?$PKCTRItemAdapter@UCLoadMessage@@@@UAE@XZ` | pick-any | 0x00C30C30 | pick-any | yes | new |
| 0x01213FD0 | `??_G?$PKCTRItemAdapter@UCLoadMessage@@@@UAEPAXI@Z` | pick-any | 0x00C30C60 | pick-any | yes | new |
| 0x01213FD0 | `??_GCVtable_012b1c90@@UAEPAXI@Z` | pick-any | 0x00C0A100 | pick-any | yes | new |
| 0x012144B0 | `??1?$PKCTRItemAdapter@VCAmbientEmitter@@@@UAE@XZ` | pick-any | 0x00C36910 | pick-any | yes | new |
| 0x012144B0 | `??_G?$PKCTRItemAdapter@VCAmbientEmitter@@@@UAEPAXI@Z` | pick-any | 0x00C36940 | pick-any | yes | new |
| 0x012144B0 | `??_GCVtable_012b1c90@@UAEPAXI@Z` | pick-any | 0x00C0A100 | pick-any | yes | new |
| 0x012146F0 | `??1?$PKCTRItemAdapter@VCAmbientSource@@@@UAE@XZ` | pick-any | 0x00C380C0 | pick-any | yes | new |
| 0x012146F0 | `??_G?$PKCTRItemAdapter@VCAmbientSource@@@@UAEPAXI@Z` | pick-any | 0x00C380F0 | pick-any | yes | new |
| 0x012146F0 | `??_GCVtable_012b1c90@@UAEPAXI@Z` | pick-any | 0x00C0A100 | pick-any | yes | new |
| 0x01214D10 | `??1?$PKCTRItemAdapter@USDriverIndexNode@@@@UAE@XZ` | pick-any | 0x00C3AE40 | pick-any | yes | new |
| 0x01214D10 | `??_G?$PKCTRItemAdapter@USDriverIndexNode@@@@UAEPAXI@Z` | pick-any | 0x00C3AE70 | pick-any | yes | new |
| 0x01214D10 | `??_GCVtable_012b1c90@@UAEPAXI@Z` | pick-any | 0x00C0A100 | pick-any | yes | new |
| 0x01214DA0 | `??1?$PKCTRItemAdapter@USSampleIndexNode@@@@UAE@XZ` | pick-any | 0x00C3B3D0 | pick-any | yes | new |
| 0x01214DA0 | `??_G?$PKCTRItemAdapter@USSampleIndexNode@@@@UAEPAXI@Z` | pick-any | 0x00C3B400 | pick-any | yes | new |
| 0x01214DA0 | `??_GCVtable_012b1c90@@UAEPAXI@Z` | pick-any | 0x00C0A100 | pick-any | yes | new |
| 0x01215400 | `??1?$PKCTRItemAdapter@VCAmbientEvent@@@@UAE@XZ` | pick-any | 0x00C45270 | pick-any | yes | new |
| 0x01215400 | `??_G?$PKCTRItemAdapter@VCAmbientEvent@@@@UAEPAXI@Z` | pick-any | 0x00C452A0 | pick-any | yes | new |
| 0x01215400 | `??_GCVtable_012b1c90@@UAEPAXI@Z` | pick-any | 0x00C0A100 | pick-any | yes | new |
| 0x012155B0 | `??1?$PKCTRItemAdapter@USRegionNode@@@@UAE@XZ` | pick-any | 0x00C46B40 | pick-any | yes | new |
| 0x012155B0 | `??_G?$PKCTRItemAdapter@USRegionNode@@@@UAEPAXI@Z` | pick-any | 0x00C46B70 | pick-any | yes | new |
| 0x012155B0 | `??_GCVtable_012b1c90@@UAEPAXI@Z` | pick-any | 0x00C0A100 | pick-any | yes | new |
| 0x012156F0 | `??1?$PKCTRItemAdapter@VCAmbientChannel@@@@UAE@XZ` | pick-any | 0x00C47930 | pick-any | yes | new |
| 0x012156F0 | `??_G?$PKCTRItemAdapter@VCAmbientChannel@@@@UAEPAXI@Z` | pick-any | 0x00C47960 | pick-any | yes | new |
| 0x012156F0 | `??_GCVtable_012b1c90@@UAEPAXI@Z` | pick-any | 0x00C0A100 | pick-any | yes | new |

### One name at two addresses (SELF_MULTI_OK.tsv)

`SELF_MULTI_OK.tsv` excuses one pair in gate step 3c: 0x012155B0 is an EH unwind funclet row whose source only includes the source of
0x00C46AF0, so its self line is the parent's name. At HEAD both rows already carry one name (`?Call_00c46af0@CCaller_00c46af0@@QAEXPAX@Z`);
the kit gives both the parent's new name. The row has no object code of its own, so the link has one definition. `gdel/self_multi.py` made
the list; it refuses a pair unless the two rows share one self at HEAD, share one new self, the row is only the include, and its header
and its address (0x0120xxxx / 0x0121xxxx) say that it is an unwind funclet.

## Landing
- Queue subject: `land: the adapter classes of the libpk list enumeration become instances of one template, PKCTRItemAdapter<T> (GEN kit GEN_GDP_A)`
- Body: `23 adapter classes: Visit, deleting destructor and destructor are members of PKCTRItemAdapter<T>, T being the item type of the list whose ForEach row builds the adapter; the ForEach rows use the shared model, whose table has retail's two slots. All names descriptive (no PDB or RTTI in libpk).`
