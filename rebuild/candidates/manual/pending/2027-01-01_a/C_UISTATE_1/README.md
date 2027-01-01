# C_UISTATE_1: the map of component states has the functions of Fable.exe in CreateMapMarkers, and its iterator step has its name

Four rows, all proven by the builder on 33abffbdde: 0x00429CFB, 0x005FF190 `CTCInventoryMap::CreateMapMarkers`, 0x005461D0 `CComponentContainer::Initialise`, 0x00546D90 `CTextContainer::Initialise`. Every own function keeps its bytes and call targets. Every copy of another function in the four objects that has a known address is equal to it now. No shared header changes, no new row, no asm, no volatile, no new compiler flag.

**What to read first**

- **This kit is no proof of a fault.** At HEAD 0x005FF190 held 16 functions in another form than Fable.exe, seven of them with a caller in the object. Nobody compared what they do, except `operator++` (62 bytes): in the emulator it did the same as 0x00429CFB in 296 of 296 runs (measured for C_ONE_LEFT3). Main decided that the byte cure is enough.
- **Seven pairs of `#pragma inline_depth(0)`** stand in the text of 0x005FF190 now, agreed by main. They are the seven of the landed row 0x0060C900, which carries the same function. See "Inline controls".
- **The order named six rows.** 0x005331A0, 0x0060C900, 0x0060EEB0 and 0x0061B610 hold no differing copy of this map's functions at this head, so they are not in the kit.
- **0x005461D0 and 0x00546D90 joined.** Under the new name of 0x00429CFB step 6b found an unused copy of `operator++` in them that differs (62 bytes for 17). They are cured here in place of an exception.

## Names

| Address | Name that stays | Name that goes | Basis |
|---|---|---|---|
| 0x00429CFB | `_Rb_tree_iterator<pair<const unsigned long, NUISystem::CUIState>, _Nonconst_traits<..> >::operator++` | `T::Fixup`, a stand-in | STLport 4.6 _tree.h; the landed caller 0x0041E6D3 binds this name. It gets a descriptive line, because no PDB has STLport's names |
| 0x004292C0 | `_Rb_global<bool>::_M_increment` | `_Helper`, only in the text of 0x00429CFB | STLport 4.6 _tree.c; the landed home has it |

The line `_Helper` goes from reloc_bindings.tsv. Both addresses move from split_unknown to agree_descriptive.

## 0x005FF190

The row takes eleven switches of its sibling 0x0060C900, whose copy of this function was equal at HEAD already, with its helpers. Eleven other switches of the sibling are not needed here. In the text of the function only the seven pragma pairs are new. Around it three things change:

- Two old switches go (`FABLE_RETAIL_CACTION_INLINE_CTOR`, `FABLE_RETAIL_CUISTATE_IMPLICIT_COPY`), and `engine/CTCInventoryQuests.h` is included as in the sibling.
- The local template body of `CDefinitionManager::GetDef` and the unused inline function `DefineRegionQuestMapDestructor` go. GetDef comes from engine/CDefinitionManager.h now, as in the sibling.
- The comments are shorter: the notes on the map destructor and on the old pragma regions went with the code they explained. The entry tests `!cards.empty()` and the one of the regions loop stood there at HEAD and are still needed; without them the function differs at the same size (logs/ablation.txt).

| Home | Function | HEAD | Now |
|---|---|---|---|
| 0x0042D5B1 | `map<unsigned long, CUIState>::operator[]` | 137, used | 83, equal |
| 0x0042D2C6 | `insert_unique` with a hint | 518, used | 319, equal |
| 0x0042CEE3 | `insert_unique` | 180, used | 134, equal |
| 0x0042CB08 | `_M_insert` | 202, used | 136, equal |
| 0x00429CFB | `operator++` | 62, used | 17, equal |
| 0x00429C6F | `CCountedPointer<CComponent>::Reset` | 103, used | 59, equal |
| 0x00429E29 | `CUIState` copy constructor | 99, used | not in the object, called outside |
| 0x004291DE, 0x004292C0, 0x004294E2, 0x00429C15, 0x00429C53, 0x0042AA96, 0x0042B312, 0x0042BDF0, 0x0042D4D3 | smaller members of the chain | another form, no caller | equal |

The full list, function by function, is logs/functions.tsv. Each of the eleven switches left out in turn gives a differing copy, another own function or no object (logs/ablation.txt).

## Inline controls

- **inline_depth(0), seven pairs in 0x005FF190**, each between `#ifdef _MSC_VER` and `#endif`, each round one call of `Reset` 0x00429C6F that Fable.exe makes. Reset has the size body of its home now, and VC7.1 would expand it at all nine places. Fable.exe does so at two (0x005FF8EC, 0x005FFD4B).

| Left out | Own function (Fable.exe 4,176 bytes) |
|---|---|
| pair at 0x005FF208 | 4,288 |
| pair at 0x005FF454 | 4,244 |
| pair at 0x005FF4E2 | 4,244 |
| pair at 0x005FF571 | 4,244 |
| pair at 0x005FF978 | 4,288 |
| pair at 0x005FF9B3 | 4,288 |
| pair at 0x005FF9E1 | 4,272 |
| all seven | 4,788 |

- No flag does it: without the pairs, `/d2inlT` 20, 30, 40, 50, 56, 60, 64, 68, 72, 76, 80 and 90 give 3,316 to 4,788 bytes and never the function (logs/d2inlT.txt).
- Two existing switches of fable_map.h keep `operator[]` and the tree walk out of line; the row's `// Inline-budget:` lines say why.
- 0x005461D0 and 0x00546D90 have STLport's text of `operator++` as a specialization in `#pragma optimize("s", on)`, as the landed row 0x00545F00. It only gives the copy its size form and is no fact about the original text. The own functions expand it as before.

## Tests

- 0x00429CFB: new, on the row's own object. 400 random trees of up to 12 nodes, every step in order, and the result is the iterator itself. HEAD's test only printed PASS. Four wrong variants, all rejected (logs/WRONG_VARIANTS.txt).
- The other three rows keep HEAD's tests (MODEL_TESTS.tsv). They run a model of the function and not the object; tests on the object are open work. Their own functions did not change a byte.

## Checks

```
3d: orphan_check rc 0
KIT_TESTS C_UISTATE_1 4 rows, 0 not PASS
OWNLINK C_UISTATE_1: 4 owner objects: new rc=0 LNK2005/LNK1169 lines=0; HEAD rc=0 LNK2005/LNK1169 lines=0; gained 0
strong-definition pre-check: 4 row objects, 55 self hits compiled, 0 clashes, 0 HEAD debt, 0 with a declared definer (judged by the link), 0 identical copies of a NODUPLICATES home fixed next (STRONGDEF.txt)
new-self check (S2_CST-2): 1 new selves (0 homes define no copy, 0 anonymous-namespace), 20 candidate objects read (17 landed compiled, 0 not compilable), 18 define the self: 18 identical pick-any copies, 0 T3 pick-any debt, 0 pre-existing outside copies liste
CALLTARGETS C_UISTATE_1: 168 references, 0 BAD, 0 BAD VALUE, 0 stand-in, 0 names without home or binding, 0 rows not read, 0 reviewed, 0 funclet rows left out
SLOT_CHECK OK: 0 generated rows, 0 in class-table slots, 0 with a real or possible name
PKGATE C_UISTATE_1 PASS
56778 rows read; orphans: 0
KIT_C_UISTATE_1_PRECHECK_PASS
strict leaf + headers: 4 / 4 MATCH or RELOCATION_MATCH with PASS
```

Stage hash 01b2591612e195bc36711bc81bb7643c421a9b43 (sha1 over path and sha1 of the 5 files in FILES.tsv).

- Strict warns that the label of 0x007022E0, which our text calls `CTCQuestCard::IsVignette`, names another class. That is so at HEAD.
- FINDINGS.tsv has one line: the builder predicted agree_std for 0x004292C0 and the tracker gives agree_descriptive. EXPECTED_MOVES.tsv has the tracker's value.
- The lines of RESIDUAL_OK.tsv are the builder's. By hand: MODEL.tsv's reasons, MODEL_TESTS.tsv and the note of the descriptive line.

**Not checked:** the full link, the game itself, and the behaviour of the old copies (above). Functions without a known address cannot be compared with Fable.exe; the six that this kit adds or changes are in 0x005FF190 and have no caller there (logs/functions.tsv).

LEFT.tsv is empty. Of C_ONE_LEFT3's LEFT.tsv this kit cures the lines for 0x005FF190, 0x00429CFB and 0x004292C0. The lines for 0x005331A0, 0x0060C900, 0x0060EEB0 and 0x0061B610 need nothing: compiled at 33abffbdde every copy with a known address in these four objects is equal. Other rows with this map were read only for `operator++` (step 6b: 18 objects, all identical).

## Landing

- Queue subject: `land: the component state map in CreateMapMarkers equals Fable.exe, and its iterator step has its name`
- Body: `0x00429CFB is operator++ of the map's iterator and no stand-in any more, and its helper 0x004292C0 has one name. CreateMapMarkers holds the map functions, Reset and the smaller members in the form of Fable.exe. Seven calls of Reset are kept out of line as in the landed sibling 0x0060C900. Two container rows lose an unused copy in another form. No own function changes a byte.`
