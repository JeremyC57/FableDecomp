# B_CUTSCENECOPY_1: five rows call the homes of the string tree functions instead of their own differing copies

Account B link-first kit (B7). Built with `respell_batch.py prep / build --headers` (hand row edits; `logs/B_CUTSCENECOPY_1.tsv`, `logs/HAND.tsv`, `logs/edits.patch`).
Built at __BASE__. Gated at __GATED__.

**Problem.** VC7.1 emits a copy of every inline tree function a row uses, in the row's own mode. In these rows the copy has other bytes than retail's function, and code of the row calls it. A link that takes such a copy first does not hold retail's body. Follow-up of B_CHARLESS_1, which left the used copy of `CCharString::operator<` in 0x00CBFB7D, and of B_FINDSYMBOL_1.

**Rows (5).** Only the functions named here are declared instead of defined; the row then calls the home.

| Row | Copies that go (size of the copy; home and its size) |
|---|---|
| 0x00CBFB7D RunCutsceneMacro | `CCharString::operator<` (37; 0x0042A990, 39), `CBasicString<char>::operator<` (58; 0x00429950), `_Rb_tree_iterator<CCharString>::operator--` (17; 0x004AA220), `_M_find` of four maps keyed by CCharString (73 each; 0x0042B467 and 0x00CD2B86, 92; 0x007ACC90 and 0x009AB5D0, 112), and the identical copy of `insert_unique` 0x004AC380 |
| 0x00603000 CTCInventoryMap::CreateMiniMapMarkers | `_M_find` (83; 0x0042B467, 92) |
| 0x0064A639 CDrawGuildSeal::Draw | `_M_find` (75; 0x0042B467, 92) |
| 0x00595CC1 CFrontEndManager::ConstructFileDescription | `_M_find` (73; 0x0042B467, 92) |
| 0x009C46B0 CFileInstaller::IsCompressedFilename | `_M_find` (112, other code; 0x009AB5D0, 112) |

Four rows need one line, the existing opt-in `FABLE_RETAIL_STLP_TREE_MFIND_DECL`. 0x00CBFB7D has that line too, loses `FABLE_RETAIL_CCHARSTRING_LESS_INLINE` and `FABLE_RETAIL_CBASICSTRING_LESS_BODY`, and sets the new opt-in.
In all five objects no other function changes (whole objects compared before and after); the small tree helpers that only the removed copies used go with them.

**Order.** The text of 0x00CBFB7D stands on the one that B_CALLERNAMES_4 lands (`operator[]` 0x00519230 by `extern template`, fable_map.h read under `optimize("t")`) and on the two `_M_clear` declarations of B_FILLN_1.

**Shared header.** stlport/fable_map.h: one add-only opt-in, off by default, `FABLE_RETAIL_CUTSCENE_STRING_INSERT_UNIQUE_DECL_ONLY`, inside the block `FABLE_RETAIL_CUTSCENE_STRING_CONTAINER_OWNERS`: the specialization `insert_unique` of the CCharString tree is declared, not defined. Why it is needed: with `operator<` only declared, the row's copy of that function shrinks from 254 bytes, identical to the home 0x004AC380, to 155. No static assert stands below the block. User: 0x00CBFB7D.

**Homes.** No home changes, and no name gets a new home. __OUTSIDE__

**Used differing copies of 0x00CBFB7D, before and after.** `logs/USED_COPIES.tsv` lists every copy in the object that differs from retail, with name, home, size and whether code refers to it. The row is compiled for size, most homes for speed. At HEAD code refers to 51 of them; 7 go (the table above), 44 stay. For all 44 the bytes and the callees are equal to HEAD's object. None is added, none is changed.

**Used differing copies of the five homes that stay in other landed rows** (all definers compiled and compared):
- `insert_unique` 0x004AC380 (254 bytes): 0x009C47A0 (202) and 0x00501450 (155), as at HEAD. Tried with the function only declared: 0x009C47A0 has 1940 bytes, retail 1915; 0x00501450 has retail's 1334 bytes with other code. So both stay.
  Both copies do what the home does. The same steps stand in the same order in the disassembly of our objects: walk from the root and compare the key with each node, go left when it is less, else right; when the last step went left and the node is the leftmost, insert there, else step back with `operator--` 0x004AA220; compare that node with the key; when it is less, call `_M_insert` with (x, y, key, 0) and return its iterator with true, else return the found node with false. In 0x009C47A0 the two `_M_insert` calls share one tail and the key's address stays in a register. In 0x00501450 they share a tail too, and the comparison is a call of `CCharString::operator<` 0x0042A990, which the home holds expanded.
- `_M_find` 0x0042B467 (92 bytes): 0x0041E6D3 (73), as at HEAD, with no cure yet. The opt-in FABLE_RETAIL_STLP_TREE_MFIND_DECL, which the other rows take, also turns the second `_M_find` of that row (map<unsigned long, CUIState>) into a declaration, and the row then has 35,667 bytes against 35,651. This corrects the README of B_FINDSYMBOL_1, which says that the row stands in another kit.
- `_M_find` 0x00CD2B86, 0x007ACC90, 0x009AB5D0: none left.

**EXPECTED_MOVES (__NM__).** __MOVES__

**Tests.** Unchanged (`logs/kit_tests.log`).

**Left.** The 28 copies of `CCharString::operator<` that differ from 0x0042A990 and that nothing refers to (README of B_CHARLESS_1); 0x009C47A0, 0x00501450 and 0x0041E6D3 above.

## Landing

- Queue subject: land: B_CUTSCENECOPY_1, RunCutsceneMacro and four other rows call the homes of the string tree functions instead of their own differing copies, 5 rows
- Body: 5 rows, one add-only opt-in in stlport/fable_map.h. Gated alone, because of the header. After B_CHARLESS_1.
