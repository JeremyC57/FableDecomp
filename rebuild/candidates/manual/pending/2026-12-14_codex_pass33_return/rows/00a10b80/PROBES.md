# Word-wrap integration for 00A10390 and 00A10B80

Both test_port failures have independent production-object tests. The line finder checks the callback sequence, line end and next pointer on 38,691 inputs. The narrow method checks 8,192 token arrays, 44,176 output spans, repeat allocation, CP1252, UTF-8 and conversion failure. A separate diagnostic run exercises 24,578 heap fallbacks. The normal builds keep the actual stack allocation. The __alloca_probe warning refers to the compiler's existing __chkstk alias at 00BFEA30.

## Names and callers

The frozen tree requires two native-wide boundaries. The 00497A60 call at +40h uses WordWrap_FindNextLineW and 00A0FD90 stores the GetWidthW pointer at +6. The landed 00A10560 catalog entry already specifies native wide characters. Its +4 and +128h operands independently confirm both spellings. All four fields are verified in ../00a10390/equivalence/CALLERS.tsv. No proposed row adds /Zc:wchar_t. The entry uses the existing WordWrapWideChar.h type at those boundaries. Inside the algorithm the shared header uses unsigned short code units as required by NAMING_FIRST_TIME. An all-native control passed but would have changed four existing helper names and two registry entries without need. Keep the existing 00A10310 and 00A10A60 registry records.

Apply the nine companion sources together. Rows with no BINDINGS edits share the header or remove duplicate strong definitions. Three spelling changes remain.

| Witness | Change | Basis |
| --- | --- | --- |
| 00A10350 | WordWrap_FindNonWhiteSpaceBackward to file-local FindNonWhiteSpaceBackward | FableWin 030D8FB0 and Ego_r 00B79DE0 use the unprefixed static name. The calls in 00A10390 reach this exact 53-byte body. |
| 00A10720 | WordWrap_TokenizeW return type long to int | Both FableWin 030D9330 and Ego_r 00B7A1D0 encode H. Keep the lane's G parameter spelling. |
| 00A10800 | WordWrap_CanBreakAt to WordWrap_CanBreakLineAt at 00A102B0 | FableWin 030D82C0, Ego_r 00B79D30 and the current owner all agree. |

The first two previous labels have no registered inbound binding. The third correction updates the single older caller. The forward search in the test is selectable and removed in the integrated link. No global or callback relabel is required.

## Emitted copies and tests

FableWin stream 1258 clears fInlSpec for the break routine. Keep the single ordinary external owner at 00A102B0. The original four predicate-owner sources each also emitted that strong routine. A caller with the former inline header definition produced LNK2005 against the real owner. A file-local version changed ten bytes in its emitted copy. The shared header now exposes the same break expression for the owner and its four expanded callers. The arguments are simple pointers with no side effects. A local bool in the line finder restores the 458-byte sequence from the 459-byte direct-condition control.

The three static predicate owners are kept by anonymous helpers that call only their own leaf. Taking a pointer to the predicate instead changes the argument convention and adds five bytes. File-local tests include the production source once. Each of the three predicates passes every 16-bit value for all eight options, 524,288 cases each. The backward search uses the same test-link pattern. Both searches pass 33,614 checks each. The public break test passes 3,456 checks. The three tokenizer tests pass 8,193, 8,194 and 4,096 cases. The wide member's unusual +1 byte cursor is retained. Its test computes the expected results from bytes and includes padding before and after the text.

../00a10390/GROUP_SELECTIONS.tsv records all 11 selected functions, 2,985 bytes and 65 fields per link order. Both executables reran the wide finder tests plus 4,096 cross-checks of the free and member tokenizers. The test for 00A10800 also passed with the 00A102B0 object in both orders. The four file-local bodies may fold to other objects. Each selected copy was checked along with the actual addresses in the linked image.
