# B_LOGICERROR_1: two std exception classes of the sound library take their real names, `std::logic_error` and `std::length_error`

Account B kit (B4). 19 rows. 0x00C28870 is built from the text that kit B_STRONG_30 landed (4a4e5d48d5): only its include, its local vector model, its flags lines and one comment change. Built with `respell_batch.py prep / build`, then completed by hand, because the kit also changes the flags and toolset of its rows. Built at 5d829ed97b. Gated at 7bc4b27ffb.

**Problem.** libpk, the sound library, uses the VC7.1 Dinkumware STL. Seven functions of its `std::logic_error` and `std::length_error` were landed under names that other code owns: `CCardPositionsDef` (four rows),
`CChunkedFileChunk`, `CVtable_012b2644` and `CLandscapeBackgroundPatch`. They called each other under further names, so 0x00C10940, 0x00C10A10 and 0x00C13A00 were split. `CCardPositionsDef` is a real, unrelated definition class (0x004EBE96).

**Evidence.** The exe names both classes. ThrowInfo 0x0136AA24 lists length_error, logic_error, exception:

| CatchableType | Type name | Size | Copy function | Vtable | Slots |
|---|---|---|---|---|---|
| 0x0136A9DC | `.?AVlogic_error@std@@` | 0x28 | 0x00C13A00 | 0x012B263C | 0x00C109B0, 0x00C109A0 |
| 0x0136A9F8 | `.?AVlength_error@std@@` | 0x28 | 0x00C13D20 | 0x012B2644 | 0x00C109F0, 0x00C109A0 |

Second source: the genuine VS .NET 2003 `<stdexcept>` (SHA-1 pinned in tools/decomp_pipeline/libsig/vs2003_include.sha1). Compiled with /EHsc /MD on the genuine toolset, it gives each retail body under exactly these names.

**Rows.**

| Row | Was | Name |
|---|---|---|
| 0x00C108E0 | `CCardPositionsDef` constructor | `??0logic_error@std@@QAE@ABV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@1@@Z` |
| 0x00C10940 | `CCardPositionsDef_00c10940` destructor | `??1logic_error@std@@UAE@XZ` |
| 0x00C109B0 | `CCardPositionsDef` deleting destructor | `??_Glogic_error@std@@UAEPAXI@Z` |
| 0x00C13A00 | `CCardPositionsDef_00c13a00` copy constructor | `??0logic_error@std@@QAE@ABV01@@Z` |
| 0x00C109F0 | `CLandscapeBackgroundPatch_vector_deleting_destructor` | `??_Glength_error@std@@UAEPAXI@Z` |
| 0x00C10A10 | `CChunkedFileChunk::Dtor` | `??1length_error@std@@UAE@XZ` |
| 0x00C13D20 | `CVtable_012b2644` constructor | `??0length_error@std@@QAE@ABV01@@Z` |
| 0x00C109A0 | `std::logic_error::what` | unchanged; now emitted from the header |
| 0x00C13840, 0x00C138F0 | `vector::_Xlen` | unchanged; the local exception / string / logic_error model becomes `<stdexcept>` |
| 0x01211400, 0x01211420, 0x012118C0 | unwind rows of 0x00C108E0, 0x00C10940, 0x00C13A00 | follow their parent's name |
| 0x01211880, 0x01211889, 0x012118A0, 0x012118A9 | unwind rows of the two `_Xlen` rows | only the catalog flags and toolset change (with the matching comment lines) |
| 0x00C28870 | `PKCHandleBasedMemoryPool::PartialDefragment` | unchanged; its local vector and logic_error model becomes `<vector>` |
| 0x012134D1 | unwind row of 0x00C28870 | only the catalog flags and toolset change (with the matching comment lines) |

**Fix.** The first eight rows include `<stdexcept>` and hold one small function, in an unnamed namespace, that makes the compiler emit the graded copy. It is scaffolding, not retail. All 19 rows move to the flags and toolset of the landed
libpk rows 0x00C28DC0 and 0x00C28E50: `/EHsc /MD`, `Compiler = 'rtm-vs2003'` (CATALOG_EDITS.tsv). 0x00C28870 and 0x012134D1 also take `/Gr`, as 0x00C28DC0 has it: the members of the genuine
`<vector>` that retail calls at 0x00C28FC0 and 0x00C29290 are fastcall.

**0x00C28870.** Its `_Insert_n` copy (0x00C295B0) differed from retail at HEAD, 482 bytes against 481, and is now equal. Its `GrowFreeArea` copy (0x00C286F0) differs as at HEAD; nothing here touches it. The class PKCHandleBasedMemoryPool stays
modelled in the row, as landed: libpk/PKCHandleBasedMemoryPool.h brings its own small `std::vector`, which cannot be used together with `<vector>`, or a nested CHeader, which changes the landed names. HDR_AS_HEAD.txt lists the row for that reason: HEAD's text has the same warning, and the kit adds none (gate step 1e).

**Proof.** Every graded function is unchanged against HEAD apart from the names: `logs/leafeq.txt`, 19 of 19 PASS, HEAD compiled with HEAD's own flags and toolset. For the eight unwind rows the compared section is the unwind block itself, and the
FuncInfo record it loads is equal too. pk_all: no NEQ copy in any row but `GrowFreeArea` in 0x00C28870 and 0x012134D1, as at HEAD.

**Home changes (strong -> pick-any, through the vendor header).** In retail these are inline or compiler-generated members of a library class, so they were pick-any there too.
- Declared in `<stdexcept>` with an in-class body: 0x00C108E0, 0x00C10940, 0x00C109A0, 0x00C10A10. The two destructors are ordinary in-class destructors, not implicit ones.
- Compiler-generated deleting destructors: 0x00C109B0 (already pick-any at HEAD) and 0x00C109F0 (a strong free function at HEAD).
- Implicit copy constructors: 0x00C13A00 and 0x00C13D20, under the owner's four conditions (2026-12-19, extended to copy constructors 2026-12-22):
  1. Compiler-generated: Ego_r.pdb, FableWin.pdb and Ego_d.pdb all flag both constructors [COMPGEN] (`tpi_flags.py '^std::(logic_error|length_error)$'`). Those records belong to a newer Dinkumware (size 0xC, an extra `const char*` constructor,
     implicit destructors), so they do not describe retail's version by themselves. For retail's version: the pinned VS 2003 header declares no copy constructor for either class, and the exe's CatchableTypes name 0x00C13A00 and 0x00C13D20.
  2. Retail bytes: 0x00C13A00 copies the exception base and `_Str`; 0x00C13D20 calls 0x00C13A00. Each stores only its own class's vtable.
  3. Match: RELOCATION_MATCH, 89 and 25 bytes.
  4. Name: the symbols the compiler gives on the genuine header; the class names come from the exe's type descriptors.

**One object per unit.** OPTION_S.tsv lists the eight unwind rows with the parent whose source they include, so gate step 7b links one of the two objects, not both.

**Vtables (VT_ACCEPT.tsv, 11 rows).** `vtgate2` looks a vtable up through its RTTI locator. The dword before each of these two tables is not one: libpk's std classes have a type descriptor only for throwing, so the tool reports
"retail vftable not found". `vtnortti` takes the address from reloc_bindings instead (`logs/vtnortti_*.txt`): every slot is right and the deleting destructors are equal to retail, 30 bytes. Its one BAD line is RETAIL_LONGER for logic_error:
the dword after slot 1 of 0x012B263C is 0x00C109F0, code, and the tool takes it for a third slot. It is slot 0 of the next table, 0x012B2644, which is length_error's. `logs/vt_*.expected` are the recorded verdicts.
The rows 0x00C13840, 0x00C138F0, 0x00C28870 and their unwind rows have the same verdict as at HEAD.

**Copies.** `logs/PA.txt` compares every copy of the eight functions that a kit row or 0x00C28DC0, 0x00C28E50 or 0x00C298D0 emits with its home: 85 of 85 IDENTICAL. At HEAD the `~logic_error` and `what` copies of 0x00C13840 and 0x00C138F0 differed
from the header's, and `what` was strong in 0x00C109A0 while three landed rows already emitted it. Both are fixed here.

**New table line.** 0x00C109A0 carried its `// Leaf:` line but had no line in self_symbols.tsv and no binding, so the first gate run stopped at step 5: sixteen rows reach a `what` copy with no recorded address.
SELF_SYMBOLS.tsv and TABLE_CHANGES.tsv now record `?what@logic_error@std@@UBEPBDXZ` at 0x00C109A0 (slot 1 of both vtables). Every copy then grades EQ there.

**Not in the kit.** The function at 0x00C109D0 calls 0x00C108E0 and looks like the length_error(const std::string&) constructor; it has no landed row.
The `module` cell of 0x00C109B0 in rebuild/manifest/functions.tsv keeps `CCardPositionsDef`: relabel_tab.py only accepts a catalog block with `Module` right after `Address`, and this block has `CompilerFlags` between them.
Its catalog Module and oracle name are corrected (CATALOG_EDITS.tsv, ORACLE_EDITS.tsv).
The selves of the two `_Xlen` rows keep the public letter (QBE). The genuine `<vector>` declares `_Xlen` protected (IBE), as 0x00C28DC0 shows. That is a separate name fix; nothing here depends on it.

**One name, one address.** SELF_MULTI_OK.tsv lists the three parent / unwind row pairs. They share a symbol at HEAD already; the kit respells it on both sides (form of CX_D8_PKCTROperations_1).

**Tests.** The tests of 0x00C28870 and 0x012134D1 are the landed ones. Eleven tests now use the genuine class instead of a counter model: message copied, message freed, vtable set, deletion through the exception base. The six tests of the `_Xlen` rows and their unwind rows are unchanged.
`logs/kit_tests.log` was made by `kit_tests.py` with the rtm-vs2003 toolset selected first, because the tool reads the catalog flags but not `Compiler`. Exact command, with S and W set as
for kit_tests.py: `python3 logs/kt_ts.py rtm-vs2003 B_LOGICERROR_1` (the small wrapper is in the kit). With the default (WinDDK) headers, nine of the new tests fail: its `<stdexcept>` is another version.
The full gate selects the toolset from the catalog.

**Headers.** None changed. **Descriptive names.** None. **Left.** 0 lines.

## Landing
- Queue subject: `land: std::logic_error and std::length_error replace four borrowed class names in the sound library, 19 rows, 10 tracker moves (kit B_LOGICERROR_1)`
- Body: `The exe's CatchableTypes 0x0136A9DC and 0x0136A9F8 name the two classes and their copy constructors 0x00C13A00 and 0x00C13D20, and the genuine VS 2003 <stdexcept> compiles to the retail bodies. 0x00C108E0, 0x00C10940, 0x00C109A0, 0x00C109B0, 0x00C109F0, 0x00C10A10, 0x00C13A00 and 0x00C13D20 are emitted from that header, vector::_Xlen 0x00C13840 and 0x00C138F0 use it too, PartialDefragment 0x00C28870 uses the genuine <vector>, and the eight unwind rows follow. Graded functions unchanged. Built at 5d829ed97b.`
