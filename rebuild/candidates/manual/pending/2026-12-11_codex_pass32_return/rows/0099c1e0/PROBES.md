# CWideString::Replace

The retail function covers 0099C1E0–0099C440 inclusive, ending in `ret 8` at 0099C43E. Fifteen padding bytes precede the next body at 0099C450. The 880-byte manifest range covers additional code.

The VC7.1 RTM build matches all 609 bytes and all 31 primary COFF fields. The object exports 56 function sections. Fifteen have retail ownership evidence and match at every byte after all 61 operand fields are resolved. The function uses no virtual call and the object emits no vtable.

## Source and compiler evidence

Ego_d puts the temporaries in BBBLibrary's lib_wide_string.obj. FableWin 02F65AD0 creates ret_str, reads the receiver and What through GetAsCharArray, initializes res and prev, and runs a loop with a search and an explicit failure break. The temporary owns the unmatched prefix through both appends and the update to prev. Protected SetString starts at 02F66A00. The initial 613-byte draft destroyed the prefix before appending With. Restoring the debug source order alone produced 635 bytes. Giving C2 the actual allocation and append implementations brought the size back to 609. The SetString sharing overload at 02F66970 resolves the final two operand-order bytes. The native primary uses ordinary /O2 /Oy /W3 with no per-row inline setting.

The STLport append(count) and forward-iterator append operations are separate. The range-append body uses the existing common STLport header. Its three POD copies expand in the native 306-byte owner. FableWin 02F69737 treats exactly −1 as the sentinel for null-terminated text. Both allocation constructors expand into the 121-byte AllocStringData and 128-byte MakeOwnCopyOfData. For scalar append callers, retaining the out-of-line uninitialized_fill_n body gives C2 correct information about writes through its arguments. The same source reproduces the 32-byte fill, 145-byte count append, 141-byte push_back and 203-byte character append.

The before/after records cover 21 existing owners. FindCharPos takes wchar_t, GetSubString returns CWideString by value, and the pooled empty UTF-16 literal replaces the former data aliases. The three range/length names in DESCRIPTIVE.tsv come from the STLport library and matching concrete owner and caller objects. Primary and copied sections from every port are audited independently. Across those objects, 126 mapped sections and 306 applied COFF fields match. BINDINGS.tsv in each port records all primary fields, including unchanged ones. The pre-existing optional MakeOwnCopyOfData spelling in 0099BC50 remains recorded by the input tracker under PROVEN_LANDED_WRONG.

## Executable checks

The standalone and separately linked VC7.1 tests each pass 4,096 UTF-16 cases and 36,580 checks. They exercise repeated and absent matches, deletion, receiver aliases, search/replacement aliases, shared backing stores and live handle counts. The native loop makes no progress for an empty search string, so the reference fixture uses nonempty patterns. A separate executable links the actual landed GetValidProfileName and its nine calls to the corrected Replace. It passes 1,024 cases and 2,048 checks.

Each corrected owner also runs a source-included and a separately linked 1,024-case fixture, with 27,412 checks per run. The fixture covers conversions, search and comparison, all concatenation overloads, numeric-range and text construction, fill, reserve, scalar growth, sliced results and copy-on-write. The linker map confirms the selected primary object for each fixture. Every direct native caller is listed in CALLERS.tsv. All twenty unchanged-header neighbor comparisons, including the 2,654-byte landscape neighbor at 00BE6F70, pass.
