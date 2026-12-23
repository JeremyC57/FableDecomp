# B_FASTCOMPARE_1: the sorts and lookups of the string maps call CCharString::FastCompare, not the text order

Account B link-first kit (B7). Built with `respell_batch.py prep / build` (hand row edits; `logs/B_FASTCOMPARE_1.tsv`, `logs/HAND.tsv`, `logs/edits.patch`).
Built at fa48c665c6. Gated at 69717128f3.

**Problem.** 0x009E6530 is `CCharString::FastCompare`: the name is in all three PDBs and the landed home has it. It orders by block, then by length, then by 32-bit words. 36 landed rows call it in retail and bound it as `CCharString::operator<` (35 rows) or `SymbolString::operator<` (0x009E6FA0). The bytes match, but a link gives these calls the pick-any `operator<` of other files, which orders by text.
The landed neighbours (LowerBound 0x009E6910 and eight more) have the right name. So until this kit is in, a link sorts most of these maps by text and searches them by FastCompare, and a name can be missed or a wrong entry returned. The maps are the symbol map, the helper points and dummy objects of a mesh, and the script bindings.

**How the rows were found.** Every E8 call to 0x009E6530 in Fable.exe, compared with the names that the landed objects bind. After this kit no landed row binds another name there. Seven more callers in the exe have no catalog row. A census of the symbol tables of all landed objects then found the 37th row, 0x006FA4E0.

**Rows.**
- Symbol map: 0x009E5120, 0x009E51C0, 0x009E67C0, 0x009E6C20, 0x009E6C80, 0x009E6DB0, 0x009E6FA0, 0x009E7B40, 0x009E7D30.
- The wrong copy: 0x006FA4E0 `NAnimationEvents::CManager::Load`.
- Mesh helper points and dummy objects: 0x00A6EFD0, 0x00A6F0F0, 0x00A6F1D0, 0x00A6F290, 0x00A6F2F0, 0x00A6F5B0, 0x00A6F610, 0x00A6F690, 0x00A6F6F0, 0x00A6FA20, 0x00A6FB40, 0x00A70F40, 0x00A72300, 0x00A72380, 0x00A72FA0, 0x00A730E0.
- Script bindings: 0x00CB7D60, 0x00CB8960, 0x00CBA190, 0x00CBA1F0, 0x00CBA620, 0x00CBA9B0, 0x00CBAC70, 0x00CBB860, 0x00CBC3C0, 0x00CBD0F0, 0x00CBDAD0.

**Change.** In 33 rows one word: the row's CCharString model declares `FastCompare` instead of `operator<`, and the comparator calls it; comments follow.
0x009E5120 `CSymbolMap::GetSymbolSLONG` and 0x009E51C0 `CSymbolMap::SymbolExists` drop their local models and use the container their neighbour 0x009E5170 already has, `CVectorMap<CCharString, CSymbolInfo, CCompareString<CSymbolInfo> >`, whose functor calls FastCompare. 0x009E6FA0 calls FastCompare of the shared CCharString.
0x006FA4E0 does not call FastCompare itself, but its object holds the body of `CSymbolMap::FindSymbol` (the row matches only when that body is visible: with a declaration alone it has 1448 bytes, retail 1444) and with it a pick-any copy of LowerBound 0x009E6910 that called `operator<`. The home 0x009E6910 is pick-any too and stands later in catalog order, so a link took the wrong copy for every caller. The row now sets the opt-ins of the homes 0x009E5170 and 0x009E6910 and has the text of 0x009E5170. Its copies of both functions are IDENTICAL to the homes (comdat_cmp.py). No other landed object defines another copy of LowerBound 0x009E6910: 0x009E5170 is the only other one.
Existing opt-ins, no header edit.

**Table.** TABLE_CHANGES.tsv deletes `SymbolString::operator<` for 0x009E6530 and the local name `CSymbolVectorMap::LowerBound` for 0x009E6910 (0x009E5120 and 0x009E51C0 had it).
The line `CCharString::operator<` for 0x009E6530 is wrong: operator< is another function, 0x0042A990 (39 bytes, no caller in the exe, no landed row yet). The builder keeps the line, with the witness 0x00428494, because landed objects define the name; 0x00428494 itself does not call 0x009E6530. The correction to 0x0042A990 follows apart. Until then the tracker lists two names for 0x009E6530.

**Census of `??MCCharString@@QBE_NABV0@@Z`** (symbol tables of all landed objects, kit applied):
- 224 objects define it, all as pick-any copies. They have seven shapes: 190 objects with 39 bytes, 14 with 40, 10 with 37, 4 with 49, 4 with another body of 39, one with 48 and one with 52. The first shape is the one of 0x0042A990; the other bodies are nowhere in Fable.exe as functions.
- No kit object refers to it. 33 other objects refer to it as an external (34 with 0x006FA4E0 at HEAD). In all 33 the call stands in another pick-any copy (`std::less`, `_M_find`, `lower_bound`, `insert_unique`, `map::operator[]`), never in the row's own function. The order by text is right there: these are the STL trees, and retail's `std::less<CCharString>` 0x0042AAB3 has operator< inlined.

**Copies.** `logs/ALLCOPIES.txt`. Copies that differ from their home inside a kit row (corrected at B's review): two rows, both the same as at HEAD. 0x006FA4E0 holds a `~CAFile` and a `~list<CStringParserCommentBoundaries>` of 5 bytes that nothing in its own code calls. 0x00CB8960 holds short stand-in bodies of its local `CEntityScriptMap::LowerBound` (19 bytes, retail 0x00CB9840) and `_M_insert_overflow` (53 bytes, retail 0x00CBC850), and its own code calls both. That is a fault for a plain link and goes into a later kit. The LowerBound copy in 0x006FA4E0, which differed at HEAD, is cured here. Step 6b compares 0 landed copies outside the kit: 0 are IDENTICAL to their homes.

**Homes.** No home changes between strong and pick-any.

**EXPECTED_MOVES (1).**
- split_unknown to agree_std: 0x009E6910.
Nothing gets worse.

**Tests.** Four edited with their rows (`logs/kit_tests.log`). 0x009E5120 and 0x009E51C0: FastCompare in retail's order instead of an `operator<` by text; the map is in that order and not in text order, so a comparator by text fails; more missing names and the empty map are new. 0x009E6FA0 held a copy of the function and now links the row's object. 0x00A6F290: the callee it defines has the new name. The others are unchanged.

**Left.** 0x006FA4E0 still has a second strong definition of `CSymbolMap::FindSymbol` beside its home 0x009E5170, as at HEAD: a link stops there (LNK2005). The follow-up B_FINDSYMBOL_1 defines it inline in the class, by an opt-in of engine/CSymbolMap.h for both rows.

## Landing

- Queue subject: land: B_FASTCOMPARE_1, the sorts and lookups of the symbol map, the mesh points and the script bindings call FastCompare 0x009E6530 by its name, 37 rows
- Body: 37 rows, no header edit. A link gave these calls the pick-any operator<, which orders by text, while LowerBound searched by FastCompare. One kit, because each row alone leaves the maps sorted and searched by two orders. No order with other kits.
