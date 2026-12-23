# B_FASTCOMPARE_1: the sorts and lookups of the string maps call CCharString::FastCompare, not the text order

Account B link-first kit (B7). Built with `respell_batch.py prep / build` (hand row edits; `logs/B_FASTCOMPARE_1.tsv`, `logs/HAND.tsv`, `logs/edits.patch`).
Built at __BASE__. Gated at __GATED__.

**Problem.** 0x009E6530 is `CCharString::FastCompare`: the name is in all three PDBs and the landed home has it. It orders by block, then by length, then by 32-bit words. 36 landed rows call it in retail and bound it as `CCharString::operator<` (35 rows) or `SymbolString::operator<` (0x009E6FA0). The bytes match, but a link gives these calls the pick-any `operator<` of other files, which orders by text.
The landed neighbours (LowerBound 0x009E6910 and eight more) have the right name. So until this kit is in, a link sorts most of these maps by text and searches them by FastCompare, and a name can be missed or a wrong entry returned. The maps are the symbol map, the helper points and dummy objects of a mesh, and the script bindings.

**How the rows were found.** Every E8 call to 0x009E6530 in Fable.exe, compared with the names that the landed objects bind. After this kit no landed row binds another name there. Seven more callers in the exe have no catalog row.

**Rows.**
- Symbol map: 0x009E5120, 0x009E51C0, 0x009E67C0, 0x009E6C20, 0x009E6C80, 0x009E6DB0, 0x009E6FA0, 0x009E7B40, 0x009E7D30.
- Mesh helper points and dummy objects: 0x00A6EFD0, 0x00A6F0F0, 0x00A6F1D0, 0x00A6F290, 0x00A6F2F0, 0x00A6F5B0, 0x00A6F610, 0x00A6F690, 0x00A6F6F0, 0x00A6FA20, 0x00A6FB40, 0x00A70F40, 0x00A72300, 0x00A72380, 0x00A72FA0, 0x00A730E0.
- Script bindings: 0x00CB7D60, 0x00CB8960, 0x00CBA190, 0x00CBA1F0, 0x00CBA620, 0x00CBA9B0, 0x00CBAC70, 0x00CBB860, 0x00CBC3C0, 0x00CBD0F0, 0x00CBDAD0.

**Change.** In 33 rows one word: the row's CCharString model declares `FastCompare` instead of `operator<`, and the comparator calls it; comments follow.
0x009E5120 `CSymbolMap::GetSymbolSLONG` and 0x009E51C0 `CSymbolMap::SymbolExists` drop their local models and use the container their neighbour 0x009E5170 already has, `CVectorMap<CCharString, CSymbolInfo, CCompareString<CSymbolInfo> >`, whose functor calls FastCompare. 0x009E6FA0 calls FastCompare of the shared CCharString. Existing opt-ins, no header edit.

**Table.** TABLE_CHANGES.tsv deletes both wrong names for 0x009E6530, and the local name of 0x009E6910 that 0x009E5120 and 0x009E51C0 had.

**Copies.** `logs/ALLCOPIES.txt`. __OUTSIDE__

**Homes.** No home changes between strong and pick-any.

**EXPECTED_MOVES (__NM__).** __MOVES__

**Tests.** Four edited with their rows (`logs/kit_tests.log`). 0x009E5120 and 0x009E51C0: FastCompare in retail's order instead of an `operator<` by text; the map is in that order and not in text order, so a comparator by text fails; more missing names and the empty map are new. 0x009E6FA0 held a copy of the function and now links the row's object. 0x00A6F290: the callee it defines has the new name. The others are unchanged.

## Landing

- Queue subject: land: B_FASTCOMPARE_1, the sorts and lookups of the symbol map, the mesh points and the script bindings call FastCompare 0x009E6530 by its name, 36 rows
- Body: 36 rows, no header edit. A link gave these calls the pick-any operator<, which orders by text, while LowerBound searched by FastCompare. One kit, because each row alone leaves the maps sorted and searched by two orders. No order with other kits.
