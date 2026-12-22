# LISTSIZE_1 (SR26, HEAD 5af3fec296): the two `Count@List` rows are std::list<..>::size(); 75 wrong uses
Replaces the lines of 0042b636 / 0042b677 (and the "waits for 0041e6d3" remark) in PLACEMENT_2. Two edited rows, no header edit; may ride in any other kit.
## Names (read)
- 0042b636 = `?size@?$list@PAVCActionParam@NUISystem@@V?$allocator@PAVCActionParam@NUISystem@@@std@@@std@@QBEIXZ`. FableWin 0x01B11232; retail's only caller 0041e6d3 (60 calls) passes CAction +4 = UIActionParams, Ego_r list<CActionParam*>.
- 0042b677 = `?size@?$list@JV?$allocator@J@std@@@std@@QBEIXZ`. FableWin 0x01B1156E; same caller (15 calls), CAction +8 = ThingActionParams, list<long>.
The two are byte twins (also 0042b707, 0065f17b, 004b87d0 ..); the caller tells them apart. 0041e6d3 already binds both names, each to the right address (reloc_bindings).
## Rows to edit
- 0042b636, 0042b677: whole file replaced by src/<addr>.cpp = the text of the landed 0042b707 (same 16 bytes, same flags) with the other element type. Strong becomes pick-any: explicit instantiation from the shared STLport header.
- Tests stay as they are. Catalog Module: `std::list<NUISystem::CActionParam*,std::allocator<NUISystem::CActionParam*>_>` / `std::list<long,std::allocator<long>_>`, name `size` (as 0042b707).
## 0041e6d3, no edit needed
Its object holds its own 46-byte copy of both names. That copy is there at HEAD (nothing is gained), and A's build leaves out a copy that is not the home's (A, 13:37). If step 6b stops on it: one try, add
`#define FABLE_RETAIL_STLP_LIST_SIZE_DECL` before its includes (fable_containers.h 2339: size() declared only). Keep it only if the leaf (about 34 KB, near c2's tuple limit) still matches; otherwise leave the row and write the reason above into DIFFCOPY_OK.txt.
The other definers of list<long>::size (compare.tsv, 6 rows) emit copies at HEAD too; none is edited.
STATUS: READY
