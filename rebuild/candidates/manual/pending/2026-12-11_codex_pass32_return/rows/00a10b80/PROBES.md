# WordWrap_String::TokenizeA at 00A10B80

Ego_r 00B7A6B0 and FableWin 030D9B00 name this member. Both type streams show a private const char pointer at offset zero, int token count at +4 and mutable first-token buffer at +8. The 12-byte declaration is shared with the six companion owners. Their exact PDB names and retail addresses are in NEW_NAMES.tsv.

The source follows the editor's size query, one stack allocation of UTF-16 code units, conversion, count-or-fill scan, per-token byte-size query and conversion into the selected buffer. The previous draft double-rounded the stack allocation. The actual array expressions lower to the scalar CRT operands at 00BFEA1A and 00BFE9BC on compiler 3077. Both cases retain C++ array lifetime semantics.

The retail body has 450 bytes and 18 operands, followed by 14 CC bytes. RESOLVED.tsv includes each character predicate, CanBreakLineAt, both constructors, the destructor, InitTokens, ClearTokens and the actual caller at 00A10DB0. Its 15-byte body tail-jumps to TokenizeA at 00A10DBA. The fixture physically links those owners and exercises the Win32 conversions for CP1252 and UTF-8. Each of the two original-code fixture builds counts and fills 8,192 arrays, checks 22,088 token boundaries and compares 44,176 output spans. Wibo lacks the code-page behavior required for this fixture. Wine in the x86 guest runs the test executables. See the separate runtime logs and link selections.

A third source-only fixture injects a failed stack allocation and forces the original heap fallback 24,578 times. It produces the same output for all 8,192 cases and also exercises invalid-code-page conversion failure with and without an output buffer. All three physical runs passed under Wine.

The narrow tokenizer and its compiled companions have no references to WordWrap_FindNextLineW or its width callback. SHARED_IDENTITIES.tsv verifies all four shared character-helper identities against freshly compiled independent stock sources, including every byte and physical field. Each uses the packet unsigned-short spelling. The narrow entry passes the complete v168 header equivalence sweep and the v172 whole-object rebuild.
