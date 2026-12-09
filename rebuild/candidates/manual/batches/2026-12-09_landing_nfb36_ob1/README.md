# Landing nfb36_ob1 (2026-12-09, account A, agent NFB36): the CSalOutputDsReverb unit flag /Ob1 (D-NFB35-5)

Three rows, bytes unchanged. 0x00C56D30, 0x00C56E40 and 0x00C56D70 had no CompilerFlags; each takes `/O2 /Oy /W3 /Ob1`, the unit flag
0x00C56D60 already carries (RN-NFB35-6). Each row source changes only its `// Flags:` line and one comment line; the selves are unchanged.
- The leaf bytes are the same with or without /Ob1, so this is unit fidelity only. Ruling RN-NFB36-1 (coordinator): accepted, it follows
  RN-NFB35-6.
- No header, table, self, descriptive, T3 or tracker change. pkland 0 findings; the ??_GCSalOutputDsReverb copy is EQ at 0x00C56E40.
