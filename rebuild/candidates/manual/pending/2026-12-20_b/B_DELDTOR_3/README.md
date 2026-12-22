# B_DELDTOR_3: 28 rows, deleting destructors and class-table slots under their own names, and the units that filled those class tables wrongly

Account B link-first kit (B6), six rows of sheet OWNNAMES_DELDTOR_1 with fifteen rows that fill or emit the same class tables, and the CCombatAbilityBlockingData unit of sheet SET_EWEAPONCLASS with ~_Rb_tree 0x00451B07 and its caller 0x00465C54. Built at eb2d94976f. Gated at 9752b487c7. Header opt-ins, off by default.

**Problem.** Deleting destructors carry the name of the root class whose class table they store, so several bodies share one symbol. Other units derive from stand-in bases (`CBase`, `CBaseClassNative`, `CThreadedFileRequest`, `Native::Movable`) or use local models with short tables, so their class tables differ from retail's.

**Fix.**
- **Landscape patch.** 0x00BE6090 is ~CLandscapeBackgroundPatch on the shared classes. 0x00BE65A0, 0x00BE8DC0, 0x00BE63F0 and 0x00BE8DB0 are slots 1, 4, 6 and 8 of its table 0x012A803C and take their PDB names; 0x00BE5CA0 is the InvalidateEdge overload that slot 6 calls.
- **Bank file data.** 0x009D61F0 is ~CBankFileAsyncData on the shared classes. 0x009D8180 is its deleting destructor and 0x009D80A0 the thunk for the second base; both are thin rows of the constructor 0x009D5D30, which stores the two tables.
- **File callback.** 0x009BDBE0, the constructor of CThreadedFileCallback, was a strong definition on a local model and clashed in the link with the copies of 0x009D5D30, 0x009D5DF0, 0x00ADD1C0 and 0x00ADD240. These four clashes exist at HEAD; the kit cures them. It is the out-of-line copy of the header's inline constructor now. 0x009BDC30, 0x009BDC00 and 0x009BDC10 are slots 0, 1 and 2 of CThreadedFileCallback's table 0x0129B388. 0x009D5DF0, 0x00ADD1C0 and 0x00ADD240 emit copies of 0x009BDC30; with the compiler-generated destructor of the shared header these equal it. 0x00ADD5D0, the deleting destructor of the derived CLHFileCompletionCallback, takes its own name; 0x00ADD1C0 and 0x00ADD240 reach their copies of it through the class table 0x0129F084.
- **Script functions.** 0x00D1FA00, 0x00D85B40 and 0x00D9F6C0 use engine/CScriptThing.h, so the table 0x01238C8C has its 79 slots and 0x01231710 its own name.
- **Combat ability blocking data.** 0x00453DE0, 0x00453E16 and 0x00453E1A stand in a row in retail: the constructor, GetCombatAbilityDataType and the destructor of CCombatAbilityBlockingData. 0x004549B2 is its deleting destructor. One unit on the shared headers gives all four: 0x00453DE0 has the text, the other three are thin rows of it. 0x00739760, the copy constructor, uses the same classes, so its class table and its copies equal the homes.

**One wrong binding.** reloc_bindings.tsv had ~set<EWeaponClass> at 0x00451B07, because 0x00453E1A called that address by this name. 0x00451B07 is ~_Rb_tree. Retail's ~set is the 5-byte jump to it at 0x0045358B, directly after set<EWeaponClass>::set() 0x00453572; nothing calls it and no row covers it. 0x00453E1A now calls ~_Rb_tree, TABLE_CHANGES.tsv deletes the line, and NOHOME_BOOK.tsv books the name at 0x0045358B. The copies in the five rows of this unit and in 0x00465C54 equal it. Gate step 3d checks that.

0x00451B07 itself had the stand-in `list_T_00451b07`. It is the explicit instantiation of ~_Rb_tree from stlport/fable_map.h now, in the form of 0x004301F3. Three references in the exe show the tree type: 0x00453E1A calls it on the member ValidBlockWeaponTypes, a set<EWeaponClass> in the type record of Ego_r.pdb; 0x0045358B jumps to it; 0x00465C54 calls it on a set of the same type. Its callee 0x004512DA has the clear() of the same tree as its landed name, which its other caller 0x00461BF0 binds too. No PDB name set lists the instance, so it takes a descriptive line, basis one-source:caller-binding.
0x00465C54 calls ~_Rb_tree and emitted a copy with clear() expanded, 54 bytes against 23. It defines FABLE_RETAIL_STLP_TREE_CLEAR_OUTOFLINE now, an opt-in the header already had, so its copy of 0x00451B07 equals the home and its wrong copy of _M_erase 0x00450930 is gone.

**Names.**

| Row | Reference | Name in |
|---|---|---|
| 0x00BE65A0, 0x00BE63F0, 0x00BE8DB0 | slots 1, 6, 8 of 0x012A803C | Ego_r.pdb, FableWin.pdb |
| 0x00BE8DC0 | slot 4 of 0x012A803C | FableWin.pdb |
| 0x00BE5CA0 | called by 0x00BE63F0 | Ego_r.pdb, FableWin.pdb |
| 0x009D8180 | slot 0 of 0x0129B8B4 | Ego_r.pdb, FableWin.pdb |
| 0x009D80A0 | slot 0 of 0x0129B8A0 | the compiler's spelling of the thunk, as 0x0041C6E0 |
| 0x009BDC30, 0x009BDC00, 0x009BDC10 | slots 0, 1, 2 of 0x0129B388 | FableWin.pdb |
| 0x00ADD5D0 | slot 0 of 0x0129F084 | the type descriptor of the table; the class is in no PDB name set |
| 0x004549B2 | slot 0 of 0x01232DEC | FableWin.pdb; Ego_r.pdb (??_E) |
| 0x00453E16 | slot 3 of 0x01232DEC | FableWin.pdb |
| 0x00453DE0 | called by 0x00453E2D | Ego_r.pdb, FableWin.pdb |

0x00BE6090, 0x009D61F0, 0x00453E1A and 0x00739760: Ego_r.pdb and FableWin.pdb; their callers bind these names already.
Option S rows (OPTION_S.tsv): 0x009D8180 and 0x009D80A0 of 0x009D5D30; 0x00453E16, 0x00453E1A and 0x004549B2 of 0x00453DE0; 0x00ADD5D0 of 0x00ADD1C0. 0x009BDC30 is a unit of its own.
The destructor of CCombatAbilityBlockingData is compiler-generated in all three PDBs as well. Retail has it out of line at 0x00453E1A, 19 bytes that destroy the weapon set and store the base's class table, not its own.
The destructor of CThreadedFileCallback is compiler-generated in Ego_r.pdb, FableWin.pdb and Ego_d.pdb (`tpi_flags.py`: [COMPGEN]). It has no body of its own in retail; 0x009BDC30 and 0x009D61F0 expand it, and 0x009D61F0 stores no table of CThreadedFileCallback.

**Class tables of CBankFileAsyncData.** The type descriptor puts CThreadedFileCallback at offset 0 and CMovableResource at offset 4. 0x009D61F0 bound the two tables under `CBaseClassNonCopyable` and `CThreadedFileRequest`; it now has the names of the landed constructor: `??_7CBankFileAsyncData@@6BCThreadedFileCallback@@@` (0x0129B8B4) and `??_7CBankFileAsyncData@@6BCMovableResource@@@` (0x0129B8A0).

**Class-table check.** On the kit's objects vtgate2.py says "GATE2 OK" for every row with a class table. VT_ACCEPT.tsv has no line. The tables that left an object are those of the local stand-in classes.

**Inline control.** `#pragma inline_depth(0)` stands round scaffold functions in 0x00453DE0, 0x00739760 and 0x009BDBE0, so that VC7.1 emits a member that it would otherwise expand; none of these functions is retail code. In the three script functions retail calls the copy constructor 0x004ABE90 and the destructor 0x004AA840 of the script thing inside the filter object, and expands the copy at the by-value call. `#pragma inline_depth(1)` stands round the filter's constructor and `inline_depth(0)` round its destructor for that (EXTRA_RULES, owner 2026-11-08); each row has its `// Inline-budget:` line. 0x00D9F6C0 had the pragma at HEAD, with depth 0 for both. With these two depths the unreferenced copies of the filter's destructor and deleting destructor are the ones of HEAD. The trials without it, size of the function in bytes:

| Row | Retail | plain inline | /d2inlT20 | T40 | T60 | T80 | T100 | T145 | /d2inlS5 | S10 | S15 | S25 |
|---|---|---|---|---|---|---|---|---|---|---|---|---|
| 0x00D1FA00 | 557 | 612 | 508 | 604 | 573 | 612 | 689 | 716 | 612 | 612 | 612 | 612 |
| 0x00D85B40 | 1112 | 1176 | 984 | 1032 | 1064 | 1176 | 1176 | 1148 | 1176 | 1148 | 1148 | 1148 |
| 0x00D9F6C0 | 1720 | 1784 | 1704 | 1752 | 1752 | 1784 | 1864 | 1880 | 1784 | 1784 | 1784 | 1784 |

**Header changes.** All opt-ins are off by default.

| Header | Opt-in | Text |
|---|---|---|
| engine/CCombatAbilityBlockingData.h | FABLE_RETAIL_CCOMBATABILITYBLOCKINGDATA_COMPGEN_DTOR | leaves the destructor undeclared, so it is implicit |
| engine/CLandscapeBackgroundPatch.h | FABLE_RETAIL_LANDSCAPE_BACKGROUND_PATCH_VIRTUALS | the destructor, seven overrides and one overload, declarations; the inline class operator delete of 0x00BE8E60 |
| engine/CPatchTesselationEdgeStrip.h | FABLE_RETAIL_CPATCHTESSELATIONEDGESTRIP_DTOR | one declaration |
| engine/CPatchTesselationEdgeStrip.h | FABLE_RETAIL_CPATCHTESSELATIONEDGESTRIP_RELOCATEDATA | one declaration |
| engine/CThreadedFileCallback.h | FABLE_RETAIL_CTHREADEDFILECALLBACK_COMPGEN_DTOR | leaves the destructor undeclared, so it is implicit |

The builder compiled all 526 landed rows that include one of the four edited headers, directly or through another header; 23 objects differ, and all 23 are rows of this kit. Outside this kit no row defines an opt-in; the size assert of engine/CThreadedFileCallback.h is pinned to its old line number for that (FABLE_STATIC_ASSERT_AT).

**Home changes.** Strong to pick-any, bytes unchanged. Homes: 0x00451B07 (template instance), 0x009BDBE0 (inline in the shared header), 0x00453E16 (inline in the shared header), 0x00453E1A (compiler-generated), and the deleting destructors 0x009BDC30, 0x009D8180 and 0x00ADD5D0, pick-any as every `??_G`.
Every landed row that defines one of the new names was compiled and compared with its home (`logs/DEFINERS.tsv`, 46 pairs). All are identical.

**Tests.** Unchanged. All 28 pass.

**Proof.** Every edited row grades MATCH or RELOCATION_MATCH, and its graded function equals HEAD's under the respelt names (LEAFEQ.tsv).

**Debt.** None.

**Copies without a landed row.** NOHOME_BOOK.tsv books ~set<EWeaponClass> at 0x0045358B (above) and two deleting destructors that are reached through a stored class table: ??_GCMovableResource at 0x009D5110 (slot 0 of 0x0129B860; reloc_bindings.tsv has the address under the ??_E alias, and the type descriptor of the table names CMovableResource) and ??_GCLandscapeBackgroundPatch at 0x00BE8E60 (slot 0 of 0x012A803C). All copies equal retail.

**Left.**
- 0x00465C54 keeps its copy of the tree constructor 0x00451ADD, which differs from the home as it does at HEAD.
- 0x00D9F6C0 defines the CTimer constructor and destructor as strong functions against the pick-any homes 0x00CD4450 and 0x00CD4470, as it does at HEAD.
- 0x00D408B0 (CSpeedFriend::Main) keeps its text. On the shared headers it matches and its tables are right, but its unreferenced copy of 0x00CDDB10 loses the base table store it has today.
- 0x0067F710, 0x0067F770, 0x0067F7B0, 0x00BDF720, 0x00BDFB50, 0x00BFAA80, 0x00BFAC70 and 0x00BFBC50 of the sheet go to B_DELDTOR_4, after the kit that names the hit-location slots and 0x00BDF6D0.
- 0x00A2F190, 0x00B8DA80, 0x00BB99A0, 0x00BC2280, 0x00BF73A0 and 0x00BF8D10 put `v00` into slot 0 of CMovableResource's table.

**Moves.** EXPECTED_MOVES.tsv (29).

## Landing
- Queue subject: `land: 28 rows, deleting destructors and virtual slots of four classes take their own names and their class tables the right slots, 29 tracker moves`
- Body: `Link-first (account B, B6, kit B_DELDTOR_3): deleting destructors and virtual functions that carried stand-in names become the PDB functions they are (landscape patch, bank file, file callback and combat ability classes), and script and resource units use the shared base classes. Leaves unchanged; five new header opt-ins, off by default. Built at eb2d94976f.`
